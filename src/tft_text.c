#include <stdio.h>
#include <string.h>

#include "tftlcd.h"

/* 兼容旧字库的 ASCII 点阵声明。 */
extern const tft_u8_t TFT_CODE ascii_1206[95][12];
extern const tft_u8_t TFT_CODE ascii_1608[95][16];
extern const tft_u8_t TFT_CODE ascii_2412[95][36];

/* 根据字号返回旧 ASCII 点阵表和字节数。 */
static const tft_u8_t TFT_CODE *tft_text_select_ascii(char character, tft_u8_t size, tft_u8_t *bytes_per_char)
{
    tft_u8_t index = (tft_u8_t)(character - ' ');
    if ((character < ' ') || (character > '~')) {
        index = 0U;
    }

    switch (size) {
        case 12:
            *bytes_per_char = 12U;
            return &ascii_1206[index][0];
        case 16:
            *bytes_per_char = 16U;
            return &ascii_1608[index][0];
        case 24:
            *bytes_per_char = 36U;
            return &ascii_2412[index][0];
        default:
            *bytes_per_char = 0U;
            return 0;
    }
}

/* 将旧字号映射到内置字体对象。 */
static const tft_font_t *tft_text_font_from_size(tft_u8_t size)
{
    switch (size) {
        case 12:
            return &tft_font_ascii_12;
        case 16:
            return &tft_font_ascii_16;
        case 24:
            return &tft_font_ascii_24;
        default:
            return &tft_font_ascii_16;
    }
}

/* 将 0..255 的灰度值混合成 RGB565 颜色。 */
static tft_u16_t tft_text_blend_rgb565(tft_u16_t background_color, tft_u16_t foreground_color, tft_u8_t alpha)
{
    tft_u16_t bg_r = (tft_u16_t)((background_color >> 11) & 0x1FU);
    tft_u16_t bg_g = (tft_u16_t)((background_color >> 5) & 0x3FU);
    tft_u16_t bg_b = (tft_u16_t)(background_color & 0x1FU);
    tft_u16_t fg_r = (tft_u16_t)((foreground_color >> 11) & 0x1FU);
    tft_u16_t fg_g = (tft_u16_t)((foreground_color >> 5) & 0x3FU);
    tft_u16_t fg_b = (tft_u16_t)(foreground_color & 0x1FU);
    tft_u16_t out_r = (tft_u16_t)((((tft_u32_t)fg_r * alpha) + ((tft_u32_t)bg_r * (255U - alpha))) / 255U);
    tft_u16_t out_g = (tft_u16_t)((((tft_u32_t)fg_g * alpha) + ((tft_u32_t)bg_g * (255U - alpha))) / 255U);
    tft_u16_t out_b = (tft_u16_t)((((tft_u32_t)fg_b * alpha) + ((tft_u32_t)bg_b * (255U - alpha))) / 255U);

    return (tft_u16_t)((out_r << 11) | (out_g << 5) | out_b);
}

/* 按字库描述查找一个 Unicode 码点。 */
static const tft_glyph_t *tft_text_find_glyph(const tft_font_t *font, tft_u16_t codepoint)
{
    tft_u16_t index;

    if ((font == 0) || (font->glyphs == 0)) {
        return 0;
    }

    if (font->codepoints != 0) {
        for (index = 0U; index < font->glyph_count; ++index) {
            if (font->codepoints[index] == codepoint) {
                return &font->glyphs[index];
            }
        }
        return 0;
    }

    if ((codepoint < font->first_char) || (codepoint > font->last_char)) {
        return 0;
    }

    index = (tft_u16_t)(codepoint - font->first_char);
    return &font->glyphs[index];
}

/* 从紧凑位图里读取一个像素灰度。 */
static tft_u8_t tft_text_read_bitmap_value(const tft_font_t *font, const tft_glyph_t *glyph, tft_u16_t pixel_index)
{
    const tft_u8_t TFT_CODE *bitmap;
    tft_u8_t bits_per_pixel;
    tft_u32_t bit_offset;
    tft_u8_t shift;
    tft_u8_t mask;

    if ((font == 0) || (glyph == 0) || (font->bitmap_data == 0)) {
        return 0U;
    }

    bitmap = &font->bitmap_data[glyph->bitmap_offset];
    bits_per_pixel = font->bits_per_pixel;

    if (bits_per_pixel == 8U) {
        return bitmap[pixel_index];
    }

    bit_offset = (tft_u32_t)pixel_index * bits_per_pixel;
    shift = (tft_u8_t)(8U - bits_per_pixel - (bit_offset & 0x07U));
    mask = (tft_u8_t)((1U << bits_per_pixel) - 1U);
    return (tft_u8_t)((bitmap[bit_offset >> 3] >> shift) & mask);
}

/* 将字库里的像素值扩展到 0..255 灰度。 */
static tft_u8_t tft_text_expand_coverage(const tft_font_t *font, tft_u8_t raw_value)
{
    switch (font->bits_per_pixel) {
        case 1U:
            return (raw_value != 0U) ? 255U : 0U;
        case 2U:
            return (tft_u8_t)(raw_value * 85U);
        case 4U:
            return (tft_u8_t)(raw_value * 17U);
        default:
            return raw_value;
    }
}

/* 从 UTF-8 文本中读取下一个 BMP 码点。 */
static tft_u16_t tft_text_next_utf8_codepoint(const char **text)
{
    const unsigned char *cursor = (const unsigned char *)(*text);
    tft_u16_t codepoint;

    if ((cursor == 0) || (*cursor == '\0')) {
        return 0U;
    }

    if ((cursor[0] & 0x80U) == 0U) {
        *text += 1;
        return cursor[0];
    }

    if (((cursor[0] & 0xE0U) == 0xC0U) && (cursor[1] != '\0')) {
        codepoint = (tft_u16_t)(((cursor[0] & 0x1FU) << 6) | (cursor[1] & 0x3FU));
        *text += 2;
        return codepoint;
    }

    if (((cursor[0] & 0xF0U) == 0xE0U) && (cursor[1] != '\0') && (cursor[2] != '\0')) {
        codepoint = (tft_u16_t)(((cursor[0] & 0x0FU) << 12) | ((cursor[1] & 0x3FU) << 6) | (cursor[2] & 0x3FU));
        *text += 3;
        return codepoint;
    }

    *text += 1;
    return '?';
}

/* 计算字符串宽度。 */
tft_u16_t tft_text_measure_string(const char *text, const tft_font_t *font)
{
    tft_u16_t width = 0U;
    while ((text != 0) && (*text != '\0')) {
        const tft_glyph_t *glyph = tft_text_find_glyph(font, (tft_u16_t)(unsigned char)(*text));
        if (glyph != 0) {
            width = (tft_u16_t)(width + glyph->advance_x);
        } else {
            width = (tft_u16_t)(width + (font->pixel_size / 2U));
        }
        ++text;
    }
    return width;
}

/* 计算 UTF-8 字符串宽度。 */
tft_u16_t tft_text_measure_utf8_string(const char *text, const tft_font_t *font)
{
    tft_u16_t width = 0U;
    tft_u16_t codepoint;

    while ((text != 0) && (*text != '\0')) {
        const tft_glyph_t *glyph;
        codepoint = tft_text_next_utf8_codepoint(&text);
        if (codepoint == 0U) {
            break;
        }
        glyph = tft_text_find_glyph(font, codepoint);
        if (glyph != 0) {
            width = (tft_u16_t)(width + glyph->advance_x);
        } else {
            width = (tft_u16_t)(width + (font->pixel_size / 2U));
        }
    }

    return width;
}

/* 按新的字库对象绘制一个 Unicode 码点。 */
void tft_text_draw_codepoint(tft_u16_t x, tft_u16_t y, tft_u16_t codepoint, const tft_font_t *font, tft_u16_t color_value, tft_u16_t background_color)
{
    const tft_glyph_t *glyph = tft_text_find_glyph(font, codepoint);
    tft_u16_t row;
    tft_u16_t column;
    tft_u16_t origin_x;
    tft_u16_t origin_y;

    if ((glyph == 0) || (font == 0) || (font->bitmap_data == 0)) {
        return;
    }

    origin_x = (tft_u16_t)((tft_s16_t)x + glyph->bearing_x);
    origin_y = (tft_u16_t)((tft_s16_t)y + glyph->bearing_y);

    for (row = 0U; row < glyph->height; ++row) {
        for (column = 0U; column < glyph->width; ++column) {
            tft_u16_t pixel_index = (tft_u16_t)(row * glyph->width + column);
            tft_u8_t raw_value = tft_text_read_bitmap_value(font, glyph, pixel_index);
            tft_u8_t coverage = tft_text_expand_coverage(font, raw_value);
            tft_u16_t draw_color = tft_text_blend_rgb565(background_color, color_value, coverage);
            LCD_DrawFRONT_COLOR((tft_u16_t)(origin_x + column), (tft_u16_t)(origin_y + row), draw_color);
        }
    }
}

/* 画一个 ASCII 字符。 */
void tft_text_draw_char(tft_u16_t x, tft_u16_t y, char character, const tft_font_t *font, tft_u16_t color_value, tft_u16_t background_color)
{
    tft_u8_t bytes_per_char;
    const tft_u8_t TFT_CODE *bitmap = tft_text_select_ascii(character, font->pixel_size, &bytes_per_char);
    tft_u8_t byte_index;
    tft_u8_t bit_index;
    tft_u16_t y_origin = y;
    tft_u8_t data_byte;

    if ((font != 0) && (font->glyphs != 0) && (font->bitmap_data != 0)) {
        tft_text_draw_codepoint(x, y, (tft_u16_t)(unsigned char)character, font, color_value, background_color);
        return;
    }

    if (bitmap == 0) {
        return;
    }

    for (byte_index = 0U; byte_index < bytes_per_char; ++byte_index) {
        data_byte = bitmap[byte_index];
        for (bit_index = 0U; bit_index < 8U; ++bit_index) {
            if ((data_byte & 0x80U) != 0U) {
                LCD_DrawFRONT_COLOR(x, y, color_value);
            } else {
                LCD_DrawFRONT_COLOR(x, y, background_color);
            }
            data_byte <<= 1;
            ++y;
            if ((tft_u16_t)(y - y_origin) == font->pixel_size) {
                y = y_origin;
                ++x;
                break;
            }
        }
    }
}

/* 画一个 ASCII 字符串。 */
void tft_text_draw_string(tft_u16_t x, tft_u16_t y, const char *text, const tft_font_t *font, tft_u16_t color_value, tft_u16_t background_color)
{
    while ((text != 0) && (*text != '\0')) {
        tft_text_draw_char(x, y, *text, font, color_value, background_color);
        x = (tft_u16_t)(x + (font->pixel_size / 2U));
        ++text;
    }
}

/* 画一个 UTF-8 字符串。 */
void tft_text_draw_utf8_string(tft_u16_t x, tft_u16_t y, const char *text, const tft_font_t *font, tft_u16_t color_value, tft_u16_t background_color)
{
    while ((text != 0) && (*text != '\0')) {
        const tft_glyph_t *glyph;
        tft_u16_t codepoint = tft_text_next_utf8_codepoint(&text);
        if (codepoint == 0U) {
            break;
        }
        glyph = tft_text_find_glyph(font, codepoint);
        if (glyph != 0) {
            tft_text_draw_codepoint(x, y, codepoint, font, color_value, background_color);
            x = (tft_u16_t)(x + glyph->advance_x);
        } else {
            x = (tft_u16_t)(x + (font->pixel_size / 2U));
        }
    }
}

/* 兼容旧工程的单字符接口。 */
void LCD_ShowChar(tft_u16_t x, tft_u16_t y, tft_u8_t character, tft_u8_t size, tft_u8_t mode)
{
    (void)mode;
    tft_text_draw_char(x, y, (char)character, tft_text_font_from_size(size), FRONT_COLOR, BACK_COLOR);
}

/* 兼容旧工程的数字接口。 */
void LCD_ShowNum(tft_u16_t x, tft_u16_t y, tft_u32_t number, tft_u8_t len, tft_u8_t size)
{
    char buffer[16];
    (void)len;
    sprintf(buffer, "%lu", number);
    LCD_ShowString(x, y, tft_width(), tft_height(), size, (tft_u8_t *)buffer);
}

/* 兼容旧工程的补零数字接口。 */
void LCD_ShowxNum(tft_u16_t x, tft_u16_t y, tft_u32_t number, tft_u8_t len, tft_u8_t size, tft_u8_t mode)
{
    char format_buffer[10];
    char text_buffer[20];
    (void)mode;
    sprintf(format_buffer, "%%0%ulu", (unsigned long)len);
    sprintf(text_buffer, format_buffer, number);
    LCD_ShowString(x, y, tft_width(), tft_height(), size, (tft_u8_t *)text_buffer);
}

/* 兼容旧工程的字符串接口。 */
void LCD_ShowString(tft_u16_t x, tft_u16_t y, tft_u16_t width, tft_u16_t height, tft_u8_t size, tft_u8_t *text)
{
    (void)width;
    (void)height;
    tft_text_draw_string(x, y, (const char *)text, tft_text_font_from_size(size), FRONT_COLOR, BACK_COLOR);
}

/* 兼容旧工程的汉字接口。 */
void LCD_ShowFontHZ(tft_u16_t x, tft_u16_t y, tft_u8_t *text)
{
    while ((text != 0) && (*text != '\0')) {
        /* 当前默认内置中文字库仅保留占位接口，建议用 fonttool 生成子集字库替换。 */
        LCD_DrawRectangle(x, y, (tft_u16_t)(x + 29U), (tft_u16_t)(y + 31U));
        LCD_DrawLine_Color((tft_u16_t)(x + 4U), (tft_u16_t)(y + 4U), (tft_u16_t)(x + 25U), (tft_u16_t)(y + 27U), FRONT_COLOR);
        LCD_DrawLine_Color((tft_u16_t)(x + 25U), (tft_u16_t)(y + 4U), (tft_u16_t)(x + 4U), (tft_u16_t)(y + 27U), FRONT_COLOR);
        text += 2;
        x = (tft_u16_t)(x + 32U);
    }
}
