#include "public.h"
#include "tft_registry.h"
#include "tftlcd.h"

_tftlcd_data tftlcd_data = {0, 0, 0, 0};
tft_u16_t FRONT_COLOR = TFT_COLOR_WHITE;
tft_u16_t BACK_COLOR = TFT_COLOR_BLACK;

/* 将运行时状态同步回旧工程兼容结构。 */
static void tft_sync_legacy_state(void)
{
    tftlcd_data.width = g_tft_runtime.width;
    tftlcd_data.height = g_tft_runtime.height;
    tftlcd_data.id = g_tft_runtime.panel_id;
    tftlcd_data.dir = (tft_u8_t)g_tft_runtime.orientation;
}

/* 初始化当前选中的驱动、面板和总线。 */
void tft_init_selected(void)
{
    const tft_driver_t *driver = tft_registry_get_driver();
    const tft_panel_profile_t *panel = tft_registry_get_panel();

    tft_driver_activate(driver, panel);
    tft_driver_set_orientation_active(tft_registry_get_default_orientation());
    tft_driver_init_active();
    tft_sync_legacy_state();
}

/* 设置新的显示方向。 */
void tft_set_orientation(tft_orientation_t orientation)
{
    tft_driver_set_orientation_active(orientation);
    tft_sync_legacy_state();
}

/* 返回当前逻辑宽度。 */
tft_u16_t tft_width(void)
{
    return g_tft_runtime.width;
}

/* 返回当前逻辑高度。 */
tft_u16_t tft_height(void)
{
    return g_tft_runtime.height;
}

/* 返回当前面板 ID。 */
tft_u16_t tft_panel_id(void)
{
    return g_tft_runtime.panel_id;
}

/* 设置当前绘图窗口。 */
void LCD_Set_Window(tft_u16_t sx, tft_u16_t sy, tft_u16_t ex, tft_u16_t ey)
{
    tft_driver_set_window_active(sx, sy, ex, ey);
}

/* 发送兼容旧接口的命令。 */
void LCD_WriteCmd(tft_u16_t command)
{
    if (g_tft_runtime.driver->uses_command8 == TFT_TRUE) {
        tft_bus_write_command8((tft_u8_t)command);
    } else {
        tft_bus_write_command16(command);
    }
}

/* 发送兼容旧接口的数据。 */
void LCD_WriteData(tft_u16_t data_value)
{
    tft_bus_write_data16(data_value);
}

/* 发送兼容旧接口的命令加数据。 */
void LCD_WriteCmdData(tft_u16_t command, tft_u16_t data_value)
{
    LCD_WriteCmd(command);
    LCD_WriteData(data_value);
}

/* 发送兼容旧接口的颜色数据。 */
void LCD_WriteData_Color(tft_u16_t color_value)
{
    tft_bus_write_color(color_value);
}

/* 初始化旧工程接口。 */
void TFTLCD_Init(void)
{
    tft_init_selected();
}

/* 兼容旧工程的方向接口。 */
void LCD_Display_Dir(tft_u8_t direction)
{
    if (direction == 0U) {
        tft_set_orientation(TFT_ORIENTATION_PORTRAIT);
    } else {
        tft_set_orientation(TFT_ORIENTATION_LANDSCAPE);
    }
}

/* 清屏为单一颜色。 */
void tft_clear(tft_u16_t color_value)
{
    tft_fill_rect(0U, 0U, g_tft_runtime.width - 1U, g_tft_runtime.height - 1U, color_value);
}

/* 兼容旧工程的清屏接口。 */
void LCD_Clear(tft_u16_t color_value)
{
    tft_clear(color_value);
}

/* 使用单色填充一个矩形区域。 */
void tft_fill_rect(tft_u16_t x0, tft_u16_t y0, tft_u16_t x1, tft_u16_t y1, tft_u16_t color_value)
{
    tft_u16_t width;
    tft_u16_t height;
    tft_u16_t i;
    tft_u16_t j;

    if ((x0 > x1) || (y0 > y1)) {
        return;
    }

    width = (tft_u16_t)(x1 - x0 + 1U);
    height = (tft_u16_t)(y1 - y0 + 1U);
    LCD_Set_Window(x0, y0, x1, y1);

    for (i = 0U; i < width; ++i) {
        for (j = 0U; j < height; ++j) {
            LCD_WriteData_Color(color_value);
        }
    }
}

/* 兼容旧工程的矩形填充接口。 */
void LCD_Fill(tft_u16_t x0, tft_u16_t y0, tft_u16_t x1, tft_u16_t y1, tft_u16_t color_value)
{
    tft_fill_rect(x0, y0, x1, y1, color_value);
}

/* 兼容旧工程的颜色数组填充接口。 */
void LCD_Color_Fill(tft_u16_t sx, tft_u16_t sy, tft_u16_t ex, tft_u16_t ey, tft_u16_t *color_buffer)
{
    tft_u16_t width;
    tft_u16_t height;
    tft_u16_t i;
    tft_u16_t j;

    width = (tft_u16_t)(ex - sx + 1U);
    height = (tft_u16_t)(ey - sy + 1U);
    LCD_Set_Window(sx, sy, ex, ey);

    for (i = 0U; i < height; ++i) {
        for (j = 0U; j < width; ++j) {
            LCD_WriteData_Color(color_buffer[(i * width) + j]);
        }
    }
}

/* 绘制一个像素。 */
void tft_draw_pixel(tft_u16_t x, tft_u16_t y, tft_u16_t color_value)
{
    LCD_Set_Window(x, y, x, y);
    LCD_WriteData_Color(color_value);
}

/* 兼容旧工程的前景色画点接口。 */
void LCD_DrawPoint(tft_u16_t x, tft_u16_t y)
{
    tft_draw_pixel(x, y, FRONT_COLOR);
}

/* 兼容旧工程的指定颜色画点接口。 */
void LCD_DrawFRONT_COLOR(tft_u16_t x, tft_u16_t y, tft_u16_t color_value)
{
    tft_draw_pixel(x, y, color_value);
}

/* 兼容旧工程的大点接口。 */
void LCD_DrawBigPoint(tft_u16_t x, tft_u16_t y, tft_u16_t color_value)
{
    tft_draw_pixel(x, y, color_value);
    tft_draw_pixel((tft_u16_t)(x + 1U), y, color_value);
    tft_draw_pixel(x, (tft_u16_t)(y + 1U), color_value);
    tft_draw_pixel((tft_u16_t)(x + 1U), (tft_u16_t)(y + 1U), color_value);
}

/* 读取一个像素。 */
tft_u16_t tft_read_pixel(tft_u16_t x, tft_u16_t y)
{
    return tft_driver_read_pixel_active(x, y);
}

/* 兼容旧工程的读点接口。 */
tft_u16_t LCD_ReadPoint(tft_u16_t x, tft_u16_t y)
{
    return tft_read_pixel(x, y);
}

/* 使用 Bresenham 算法绘制直线。 */
void tft_draw_line(tft_u16_t x0, tft_u16_t y0, tft_u16_t x1, tft_u16_t y1, tft_u16_t color_value)
{
    tft_s16_t dx = (tft_s16_t)x1 - (tft_s16_t)x0;
    tft_s16_t dy = (tft_s16_t)y1 - (tft_s16_t)y0;
    tft_s16_t sx = (dx >= 0) ? 1 : -1;
    tft_s16_t sy = (dy >= 0) ? 1 : -1;
    tft_s16_t err;

    if (dx < 0) {
        dx = (tft_s16_t)(-dx);
    }
    if (dy < 0) {
        dy = (tft_s16_t)(-dy);
    }

    err = (dx > dy) ? (tft_s16_t)(dx / 2) : (tft_s16_t)(-dy / 2);

    while (1) {
        tft_draw_pixel(x0, y0, color_value);
        if ((x0 == x1) && (y0 == y1)) {
            break;
        }
        if (err > -dx) {
            err -= dy;
            x0 = (tft_u16_t)((tft_s16_t)x0 + sx);
        }
        if (err < dy) {
            err += dx;
            y0 = (tft_u16_t)((tft_s16_t)y0 + sy);
        }
    }
}

/* 兼容旧工程的默认颜色画线接口。 */
void LCD_DrawLine(tft_u16_t x1, tft_u16_t y1, tft_u16_t x2, tft_u16_t y2)
{
    tft_draw_line(x1, y1, x2, y2, FRONT_COLOR);
}

/* 兼容旧工程的指定颜色画线接口。 */
void LCD_DrawLine_Color(tft_u16_t x1, tft_u16_t y1, tft_u16_t x2, tft_u16_t y2, tft_u16_t color_value)
{
    tft_draw_line(x1, y1, x2, y2, color_value);
}

/* 兼容旧工程的十字标记接口。 */
void LCD_DrowSign(tft_u16_t x, tft_u16_t y, tft_u16_t color_value)
{
    LCD_DrawLine_Color((tft_u16_t)(x - 4U), y, (tft_u16_t)(x + 4U), y, color_value);
    LCD_DrawLine_Color(x, (tft_u16_t)(y - 4U), x, (tft_u16_t)(y + 4U), color_value);
}

/* 绘制矩形边框。 */
void tft_draw_rect(tft_u16_t x0, tft_u16_t y0, tft_u16_t x1, tft_u16_t y1, tft_u16_t color_value)
{
    tft_draw_line(x0, y0, x1, y0, color_value);
    tft_draw_line(x0, y0, x0, y1, color_value);
    tft_draw_line(x0, y1, x1, y1, color_value);
    tft_draw_line(x1, y0, x1, y1, color_value);
}

/* 兼容旧工程的矩形边框接口。 */
void LCD_DrawRectangle(tft_u16_t x1, tft_u16_t y1, tft_u16_t x2, tft_u16_t y2)
{
    tft_draw_rect(x1, y1, x2, y2, FRONT_COLOR);
}

/* 使用中点算法绘制圆。 */
void tft_draw_circle(tft_u16_t x0, tft_u16_t y0, tft_u8_t radius, tft_u16_t color_value)
{
    tft_s16_t a = 0;
    tft_s16_t b = (tft_s16_t)radius;
    tft_s16_t di = (tft_s16_t)(3 - ((tft_s16_t)radius << 1));

    while (a <= b) {
        tft_draw_pixel((tft_u16_t)(x0 + a), (tft_u16_t)(y0 - b), color_value);
        tft_draw_pixel((tft_u16_t)(x0 + b), (tft_u16_t)(y0 - a), color_value);
        tft_draw_pixel((tft_u16_t)(x0 + b), (tft_u16_t)(y0 + a), color_value);
        tft_draw_pixel((tft_u16_t)(x0 + a), (tft_u16_t)(y0 + b), color_value);
        tft_draw_pixel((tft_u16_t)(x0 - a), (tft_u16_t)(y0 + b), color_value);
        tft_draw_pixel((tft_u16_t)(x0 - b), (tft_u16_t)(y0 + a), color_value);
        tft_draw_pixel((tft_u16_t)(x0 - a), (tft_u16_t)(y0 - b), color_value);
        tft_draw_pixel((tft_u16_t)(x0 - b), (tft_u16_t)(y0 - a), color_value);
        ++a;
        if (di < 0) {
            di = (tft_s16_t)(di + (a << 2) + 6);
        } else {
            di = (tft_s16_t)(di + (((a - b) << 2) + 10));
            --b;
        }
    }
}

/* 兼容旧工程的圆形接口。 */
void LCD_Draw_Circle(tft_u16_t x0, tft_u16_t y0, tft_u8_t radius)
{
    tft_draw_circle(x0, y0, radius, FRONT_COLOR);
}

