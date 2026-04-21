#ifndef TFT_TEXT_H
#define TFT_TEXT_H

#include "tft_driver_common.h"

typedef struct tft_glyph_t {
    tft_u16_t codepoint;
    tft_u16_t bitmap_offset;
    tft_u8_t width;
    tft_u8_t height;
    tft_u8_t advance_x;
    tft_s16_t bearing_x;
    tft_s16_t bearing_y;
} tft_glyph_t;

typedef struct tft_font_t {
    const char *name;
    tft_u8_t pixel_size;
    tft_u8_t bits_per_pixel;
    tft_u8_t first_char;
    tft_u8_t last_char;
    tft_u8_t line_height;
    tft_u16_t glyph_count;
    const tft_u16_t TFT_CODE *codepoints;
    const tft_glyph_t *glyphs;
    const tft_u8_t TFT_CODE *bitmap_data;
} tft_font_t;

extern const tft_font_t tft_font_ascii_12;
extern const tft_font_t tft_font_ascii_16;
extern const tft_font_t tft_font_ascii_24;

/* 绘制单个 ASCII 字符。 */
void tft_text_draw_char(tft_u16_t x, tft_u16_t y, char character, const tft_font_t *font, tft_u16_t color_value, tft_u16_t background_color);
/* 绘制单个 Unicode 码点。 */
void tft_text_draw_codepoint(tft_u16_t x, tft_u16_t y, tft_u16_t codepoint, const tft_font_t *font, tft_u16_t color_value, tft_u16_t background_color);
/* 绘制 ASCII 字符串。 */
void tft_text_draw_string(tft_u16_t x, tft_u16_t y, const char *text, const tft_font_t *font, tft_u16_t color_value, tft_u16_t background_color);
/* 绘制 UTF-8 字符串。 */
void tft_text_draw_utf8_string(tft_u16_t x, tft_u16_t y, const char *text, const tft_font_t *font, tft_u16_t color_value, tft_u16_t background_color);
/* 计算 ASCII 字符串像素宽度。 */
tft_u16_t tft_text_measure_string(const char *text, const tft_font_t *font);
/* 计算 UTF-8 字符串像素宽度。 */
tft_u16_t tft_text_measure_utf8_string(const char *text, const tft_font_t *font);

#endif
