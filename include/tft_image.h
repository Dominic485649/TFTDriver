#ifndef TFT_IMAGE_H
#define TFT_IMAGE_H

#include "tft_driver_common.h"

typedef enum tft_image_format_t {
    TFT_IMAGE_FORMAT_RGB565 = 0,
    TFT_IMAGE_FORMAT_MONO1 = 1,
    TFT_IMAGE_FORMAT_GRAY4 = 2,
    TFT_IMAGE_FORMAT_GRAY8 = 3
} tft_image_format_t;

typedef enum tft_byte_order_t {
    TFT_BYTE_ORDER_LE = 0,
    TFT_BYTE_ORDER_BE = 1
} tft_byte_order_t;

typedef struct tft_image_t {
    const char *name;
    tft_u16_t width;
    tft_u16_t height;
    tft_image_format_t format;
    tft_byte_order_t byte_order;
    tft_bool_t has_transparent_key;
    tft_u16_t transparent_key;
    const tft_u8_t TFT_CODE *data;
} tft_image_t;

/* 绘制一个图片对象。 */
void tft_image_draw(tft_u16_t x, tft_u16_t y, const tft_image_t *image);
/* 直接绘制 RGB565 原始数组。 */
void tft_image_draw_rgb565(tft_u16_t x, tft_u16_t y, tft_u16_t width, tft_u16_t height, const tft_u8_t TFT_CODE *data);

#endif

