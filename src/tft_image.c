#include "tftlcd.h"
#include "tft_color.h"

/* 将 8 位灰度值转换成 RGB565。 */
static tft_u16_t tft_gray8_to_rgb565(tft_u8_t gray)
{
    tft_u16_t red = (tft_u16_t)(gray >> 3);
    tft_u16_t green = (tft_u16_t)(gray >> 2);
    tft_u16_t blue = (tft_u16_t)(gray >> 3);
    return (tft_u16_t)((red << 11) | (green << 5) | blue);
}

/* 从紧凑位图里读取某个像素值。 */
static tft_u8_t tft_image_read_value(const tft_image_t *image, tft_u32_t pixel_index)
{
    tft_u32_t bit_offset;
    tft_u8_t shift;

    switch (image->format) {
        case TFT_IMAGE_FORMAT_MONO1:
            bit_offset = pixel_index;
            shift = (tft_u8_t)(7U - (bit_offset & 0x07U));
            return (tft_u8_t)((image->data[bit_offset >> 3] >> shift) & 0x01U);
        case TFT_IMAGE_FORMAT_GRAY4:
            bit_offset = pixel_index << 2;
            shift = (tft_u8_t)(4U - (bit_offset & 0x04U));
            return (tft_u8_t)((image->data[bit_offset >> 3] >> shift) & 0x0FU);
        case TFT_IMAGE_FORMAT_GRAY8:
            return image->data[pixel_index];
        default:
            return 0U;
    }
}

/* 将图片像素转换成 RGB565，供统一绘制路径使用。 */
static tft_u16_t tft_image_pixel_to_rgb565(const tft_image_t *image, tft_u32_t pixel_index)
{
    tft_u16_t offset;
    tft_u8_t low_byte;
    tft_u8_t high_byte;
    tft_u8_t gray_value;

    switch (image->format) {
        case TFT_IMAGE_FORMAT_RGB565:
            offset = (tft_u16_t)(pixel_index << 1);
            if (image->byte_order == TFT_BYTE_ORDER_BE) {
                high_byte = image->data[offset];
                low_byte = image->data[offset + 1U];
            } else {
                low_byte = image->data[offset];
                high_byte = image->data[offset + 1U];
            }
            return (tft_u16_t)(((tft_u16_t)high_byte << 8) | low_byte);
        case TFT_IMAGE_FORMAT_MONO1:
            return (tft_image_read_value(image, pixel_index) != 0U) ? TFT_COLOR_WHITE : TFT_COLOR_BLACK;
        case TFT_IMAGE_FORMAT_GRAY4:
            gray_value = (tft_u8_t)(tft_image_read_value(image, pixel_index) * 17U);
            return tft_gray8_to_rgb565(gray_value);
        case TFT_IMAGE_FORMAT_GRAY8:
            return tft_gray8_to_rgb565(tft_image_read_value(image, pixel_index));
        default:
            return 0U;
    }
}

/* 直接绘制 RGB565 图片对象。 */
void tft_image_draw_rgb565(tft_u16_t x, tft_u16_t y, tft_u16_t width, tft_u16_t height, const tft_u8_t TFT_CODE *data)
{
    tft_u32_t index = 0UL;
    tft_u32_t total = (tft_u32_t)width * (tft_u32_t)height * 2UL;

    LCD_Set_Window(x, y, (tft_u16_t)(x + width - 1U), (tft_u16_t)(y + height - 1U));
    while (index < total) {
        tft_u16_t color_value = (tft_u16_t)data[index + 1U] << 8;
        color_value |= data[index];
        LCD_WriteData_Color(color_value);
        index += 2UL;
    }
}

/* 绘制一个通用图片对象。 */
void tft_image_draw(tft_u16_t x, tft_u16_t y, const tft_image_t *image)
{
    tft_u32_t total_pixels;
    tft_u32_t index;

    if (image == 0) {
        return;
    }

    if ((image->format == TFT_IMAGE_FORMAT_RGB565) &&
        (image->byte_order == TFT_BYTE_ORDER_LE) &&
        (image->has_transparent_key == TFT_FALSE)) {
        tft_image_draw_rgb565(x, y, image->width, image->height, image->data);
        return;
    }

    total_pixels = (tft_u32_t)image->width * (tft_u32_t)image->height;
    for (index = 0UL; index < total_pixels; ++index) {
        tft_u16_t color_value = tft_image_pixel_to_rgb565(image, index);
        tft_u16_t draw_x = (tft_u16_t)(x + (index % image->width));
        tft_u16_t draw_y = (tft_u16_t)(y + (index / image->width));

        if ((image->has_transparent_key == TFT_TRUE) && (color_value == image->transparent_key)) {
            continue;
        }

        LCD_DrawFRONT_COLOR(draw_x, draw_y, color_value);
    }
}

/* 兼容旧工程的图片接口。 */
void LCD_ShowPicture(tft_u16_t x, tft_u16_t y, tft_u16_t width, tft_u16_t height, tft_u8_t *picture_data)
{
    tft_u32_t index = 0UL;
    tft_u32_t total = (tft_u32_t)width * (tft_u32_t)height * 2UL;

    LCD_Set_Window(x, y, (tft_u16_t)(x + width - 1U), (tft_u16_t)(y + height - 1U));
    while (index < total) {
        tft_u16_t color_value = (tft_u16_t)picture_data[index + 1U] << 8;
        color_value |= picture_data[index];
        LCD_WriteData_Color(color_value);
        index += 2UL;
    }
}
