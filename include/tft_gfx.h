#ifndef TFT_GFX_H
#define TFT_GFX_H

#include "tft_driver_common.h"

/* 初始化当前选择的驱动、面板和总线。 */
void tft_init_selected(void);
/* 切换显示方向并更新运行时尺寸。 */
void tft_set_orientation(tft_orientation_t orientation);
/* 获取当前显示宽度。 */
tft_u16_t tft_width(void);
/* 获取当前显示高度。 */
tft_u16_t tft_height(void);
/* 获取当前面板 ID。 */
tft_u16_t tft_panel_id(void);
/* 清屏为指定颜色。 */
void tft_clear(tft_u16_t color_value);
/* 在指定区域填充单色。 */
void tft_fill_rect(tft_u16_t x0, tft_u16_t y0, tft_u16_t x1, tft_u16_t y1, tft_u16_t color_value);
/* 绘制单个像素。 */
void tft_draw_pixel(tft_u16_t x, tft_u16_t y, tft_u16_t color_value);
/* 读取单个像素颜色。 */
tft_u16_t tft_read_pixel(tft_u16_t x, tft_u16_t y);
/* 绘制直线。 */
void tft_draw_line(tft_u16_t x0, tft_u16_t y0, tft_u16_t x1, tft_u16_t y1, tft_u16_t color_value);
/* 绘制矩形边框。 */
void tft_draw_rect(tft_u16_t x0, tft_u16_t y0, tft_u16_t x1, tft_u16_t y1, tft_u16_t color_value);
/* 绘制圆形边框。 */
void tft_draw_circle(tft_u16_t x0, tft_u16_t y0, tft_u8_t radius, tft_u16_t color_value);

#endif

