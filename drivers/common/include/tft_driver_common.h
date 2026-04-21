#ifndef TFT_DRIVER_COMMON_H
#define TFT_DRIVER_COMMON_H

#include "tft_bus.h"

typedef enum tft_driver_id_t {
    TFT_DRIVER_ID_ILI9225 = 0,
    TFT_DRIVER_ID_ILI9225B,
    TFT_DRIVER_ID_ILI9225C,
    TFT_DRIVER_ID_ILI9341,
    TFT_DRIVER_ID_ILI9340_COMPAT,
    TFT_DRIVER_ID_ST7775R,
    TFT_DRIVER_ID_ST7775RV,
    TFT_DRIVER_ID_R61503B,
    TFT_DRIVER_ID_R61503U,
    TFT_DRIVER_ID_ST7781R,
    TFT_DRIVER_ID_R61509V,
    TFT_DRIVER_ID_ILI9325D,
    TFT_DRIVER_ID_HX8309,
    TFT_DRIVER_ID_ST7789S,
    TFT_DRIVER_ID_SSD1297,
    TFT_DRIVER_ID_HX8340B,
    TFT_DRIVER_ID_HX8357A,
    TFT_DRIVER_ID_S6D0144
} tft_driver_id_t;

typedef struct tft_touch_calibration_t {
    tft_u16_t portrait_x_min;
    tft_u16_t portrait_x_span;
    tft_u16_t portrait_y_min;
    tft_u16_t portrait_y_span;
    tft_u16_t landscape_x_min;
    tft_u16_t landscape_x_span;
    tft_u16_t landscape_y_min;
    tft_u16_t landscape_y_span;
} tft_touch_calibration_t;

typedef struct tft_driver_t {
    const char *name;
    const char *family;
    tft_driver_id_t id;
    tft_bool_t uses_command8;
    tft_bus_config_t bus_config;
} tft_driver_t;

typedef struct tft_panel_profile_t {
    const char *legacy_macro;
    const char *panel_name;
    const tft_driver_t *driver;
    tft_u16_t native_width;
    tft_u16_t native_height;
    tft_u16_t portrait_x_offset;
    tft_u16_t portrait_y_offset;
    tft_u16_t landscape_x_offset;
    tft_u16_t landscape_y_offset;
    const tft_touch_calibration_t *touch_calibration;
} tft_panel_profile_t;

typedef struct tft_runtime_t {
    const tft_driver_t *driver;
    const tft_panel_profile_t *panel;
    tft_u16_t panel_id;
    tft_u16_t width;
    tft_u16_t height;
    tft_u16_t front_color;
    tft_u16_t back_color;
    tft_orientation_t orientation;
} tft_runtime_t;

extern tft_runtime_t g_tft_runtime;

extern const tft_driver_t tft_driver_ili9225;
extern const tft_driver_t tft_driver_ili9225b;
extern const tft_driver_t tft_driver_ili9225c;
extern const tft_driver_t tft_driver_ili9341;
extern const tft_driver_t tft_driver_ili9340_compat;
extern const tft_driver_t tft_driver_st7775r;
extern const tft_driver_t tft_driver_st7775rv;
extern const tft_driver_t tft_driver_r61503b;
extern const tft_driver_t tft_driver_r61503u;
extern const tft_driver_t tft_driver_st7781r;
extern const tft_driver_t tft_driver_r61509v;
extern const tft_driver_t tft_driver_ili9325d;
extern const tft_driver_t tft_driver_hx8309;
extern const tft_driver_t tft_driver_st7789s;
extern const tft_driver_t tft_driver_ssd1297;
extern const tft_driver_t tft_driver_hx8340b;
extern const tft_driver_t tft_driver_hx8357a;
extern const tft_driver_t tft_driver_s6d0144;

/* 返回当前运行时状态对象。 */
tft_runtime_t *tft_runtime(void);
/* 毫秒级忙等待延时。 */
void tft_delay_ms(tft_u16_t milliseconds);
/* 激活驱动和面板 profile。 */
void tft_driver_activate(const tft_driver_t *driver, const tft_panel_profile_t *panel);
/* 初始化当前驱动。 */
void tft_driver_init_active(void);
/* 设置当前驱动的显示方向。 */
void tft_driver_set_orientation_active(tft_orientation_t orientation);
/* 设置当前驱动的 GRAM 窗口。 */
void tft_driver_set_window_active(tft_u16_t sx, tft_u16_t sy, tft_u16_t ex, tft_u16_t ey);
/* 读取当前驱动上报的面板 ID。 */
tft_u16_t tft_driver_read_id_active(void);
/* 读取当前驱动上的像素颜色。 */
tft_u16_t tft_driver_read_pixel_active(tft_u16_t x, tft_u16_t y);

#endif

