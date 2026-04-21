#include "tft_driver_common.h"
#include "tft_color.h"

tft_runtime_t g_tft_runtime = {
    0, 0, 0, 0, 0, TFT_COLOR_WHITE, TFT_COLOR_BLACK, TFT_ORIENTATION_PORTRAIT
};

/* 默认关闭 HX8309 初始化后的底层色带探针。 */
#ifndef TFT_HX8309_POST_INIT_PATTERN_ENABLE
#define TFT_HX8309_POST_INIT_PATTERN_ENABLE 0
#endif

/* 返回全局运行时对象。 */
tft_runtime_t *tft_runtime(void)
{
    return &g_tft_runtime;
}

/* 毫秒级延时，供总线和初始化流程使用。 */
void tft_delay_ms(tft_u16_t milliseconds)
{
    tft_u16_t i;
    tft_u16_t j;

    for (i = 0; i < milliseconds; ++i) {
        for (j = 0; j < 110U; ++j) {
            TFT_NOP();
        }
    }
}

/* 写一个 16 位寄存器和 16 位数据。 */
static void tft_write_reg16_data16(tft_u16_t command, tft_u16_t data_value)
{
    tft_bus_write_command16(command);
    tft_bus_write_data16(data_value);
}

/* 写一个 8 位寄存器和 8 位数据。 */
static void tft_write_reg8_data8(tft_u8_t command, tft_u8_t data_value)
{
    tft_bus_write_command8(command);
    tft_bus_write_data8(data_value);
}

/* 写一个 8 位寄存器和 16 位数据。 */
static void tft_write_reg8_data16(tft_u8_t command, tft_u16_t data_value)
{
    tft_bus_write_command8(command);
    tft_bus_write_data16(data_value);
}

/* 在未显式固定命令宽度的路径里按驱动元数据分发命令写入。 */
static void tft_write_command_compat(tft_u16_t command)
{
    if (g_tft_runtime.driver->uses_command8 == TFT_TRUE) {
        tft_bus_write_command8((tft_u8_t)command);
    } else {
        tft_bus_write_command16(command);
    }
}

/* 在未显式固定命令宽度的路径里按驱动元数据分发寄存器写入。 */
static void tft_write_reg_compat(tft_u16_t command, tft_u16_t data_value)
{
    tft_write_command_compat(command);
    tft_bus_write_data16(data_value);
}

/* 根据面板和方向刷新当前运行时尺寸。 */
static void tft_apply_runtime_geometry(tft_orientation_t orientation)
{
    g_tft_runtime.orientation = orientation;
    if (orientation == TFT_ORIENTATION_PORTRAIT) {
        g_tft_runtime.width = g_tft_runtime.panel->native_width;
        g_tft_runtime.height = g_tft_runtime.panel->native_height;
    } else {
        g_tft_runtime.width = g_tft_runtime.panel->native_height;
        g_tft_runtime.height = g_tft_runtime.panel->native_width;
    }
}

/* HX8309 走原始普中驱动证据中的专用窗口入口。 */
static void tft_hx8309_set_window(tft_u16_t sx, tft_u16_t sy, tft_u16_t ex, tft_u16_t ey)
{
    tft_u16_t x_range;
    tft_u16_t y_range;
    tft_u16_t xy_start;

    x_range = (tft_u16_t)(((ex & 0x00FFU) << 8) | (sx & 0x00FFU));
    y_range = (tft_u16_t)(((ey & 0x00FFU) << 8) | (sy & 0x00FFU));

    if (g_tft_runtime.orientation == TFT_ORIENTATION_PORTRAIT) {
        xy_start = (tft_u16_t)(((sy & 0x00FFU) << 8) | (sx & 0x00FFU));
        tft_write_reg16_data16(0x0044U, x_range);
        tft_write_reg16_data16(0x0045U, y_range);
        tft_write_reg16_data16(0x0021U, xy_start);
    } else {
        xy_start = (tft_u16_t)(((sx & 0x00FFU) << 8) | (sy & 0x00FFU));
        tft_write_reg16_data16(0x0045U, x_range);
        tft_write_reg16_data16(0x0044U, y_range);
        tft_write_reg16_data16(0x0021U, xy_start);
    }

    tft_bus_write_command16(0x0022U);
}

/* 打开 HX8309 的整屏窗口，尺寸来自当前 runtime geometry。 */
static void tft_hx8309_prepare_full_window(void)
{
    tft_u16_t width;
    tft_u16_t height;

    width = (g_tft_runtime.width != 0U) ? g_tft_runtime.width : g_tft_runtime.panel->native_width;
    height = (g_tft_runtime.height != 0U) ? g_tft_runtime.height : g_tft_runtime.panel->native_height;
    tft_hx8309_set_window(0U, 0U, (tft_u16_t)(width - 1U), (tft_u16_t)(height - 1U));
}

/* 可选的 HX8309 初始化后纯色带探针，只依赖底层总线与窗口写入。 */
static void tft_hx8309_write_bringup_pattern(void)
{
#if TFT_HX8309_POST_INIT_PATTERN_ENABLE
    static const tft_u16_t colors[6] = {
        TFT_COLOR_WHITE, TFT_COLOR_RED, TFT_COLOR_GREEN,
        TFT_COLOR_BLUE, TFT_COLOR_YELLOW, TFT_COLOR_MAGENTA
    };
    tft_u16_t width;
    tft_u16_t height;
    tft_u16_t x;
    tft_u16_t y;
    tft_u16_t band_index;

    width = g_tft_runtime.width;
    height = g_tft_runtime.height;
    if ((width == 0U) || (height == 0U)) {
        return;
    }

    tft_hx8309_prepare_full_window();
    tft_bus_begin_data16_stream();
    for (y = 0U; y < height; ++y) {
        band_index = (tft_u16_t)((y * 6U) / height);
        if (band_index >= 6U) {
            band_index = 5U;
        }

        for (x = 0U; x < width; ++x) {
            tft_bus_write_data16_stream(colors[band_index]);
        }
    }
    tft_bus_end_data16_stream();
#endif
}

/* 按 ZIP 中原始普中驱动的寄存器顺序执行 HX8309 最小初始化。 */
static void tft_driver_init_hx8309_minimal(void)
{
    tft_write_reg16_data16(0x0010U, 0x0000U);
    tft_write_reg16_data16(0x0011U, 0x0000U);
    tft_write_reg16_data16(0x0012U, 0x0000U);
    tft_write_reg16_data16(0x0013U, 0x0000U);
    tft_write_reg16_data16(0x0000U, 0x0001U);
    tft_delay_ms(20U);

    tft_write_reg16_data16(0x0011U, 0x0001U);
    tft_write_reg16_data16(0x0013U, 0x141CU);
    tft_write_reg16_data16(0x0012U, 0x0018U);
    tft_write_reg16_data16(0x0010U, 0x0044U);
    tft_delay_ms(20U);

    tft_write_reg16_data16(0x0010U, 0x0040U);
    tft_write_reg16_data16(0x0013U, 0x3413U);
    tft_delay_ms(20U);

    tft_write_reg16_data16(0x0008U, 0x0808U);
    tft_write_reg16_data16(0x0009U, 0x0001U);
    tft_write_reg16_data16(0x000BU, 0x0000U);
    tft_write_reg16_data16(0x0021U, 0x0000U);
    tft_write_reg16_data16(0x0023U, 0x0000U);
    tft_write_reg16_data16(0x0024U, 0x0000U);

    tft_write_reg16_data16(0x0030U, 0x0000U);
    tft_write_reg16_data16(0x0031U, 0x0000U);
    tft_write_reg16_data16(0x0032U, 0x0007U);
    tft_write_reg16_data16(0x0033U, 0x0007U);
    tft_write_reg16_data16(0x0034U, 0x0000U);
    tft_write_reg16_data16(0x0035U, 0x0000U);
    tft_write_reg16_data16(0x0036U, 0x0000U);
    tft_write_reg16_data16(0x0037U, 0x0000U);
    tft_write_reg16_data16(0x0038U, 0x0000U);
    tft_write_reg16_data16(0x0039U, 0x0000U);

    tft_write_reg16_data16(0x0001U, 0x011BU);
    tft_write_reg16_data16(0x0002U, 0x0700U);
    tft_write_reg16_data16(0x0003U, 0x6030U);
    tft_write_reg16_data16(0x0004U, 0x0000U);
    tft_write_reg16_data16(0x0005U, 0x0000U);

    tft_write_reg16_data16(0x0040U, 0x0000U);
    tft_write_reg16_data16(0x0041U, 0x00AFU);
    tft_write_reg16_data16(0x0042U, 0xDB00U);
    tft_write_reg16_data16(0x0043U, 0xDB00U);
    tft_write_reg16_data16(0x0044U, 0xAF00U);
    tft_write_reg16_data16(0x0045U, 0xDB00U);

    tft_write_reg16_data16(0x0010U, 0x4040U);
    tft_write_reg16_data16(0x0007U, 0x0005U);
    tft_delay_ms(20U);
    tft_write_reg16_data16(0x0007U, 0x0025U);
    tft_delay_ms(20U);
    tft_write_reg16_data16(0x0007U, 0x0027U);
    tft_delay_ms(20U);
    tft_write_reg16_data16(0x0007U, 0x0037U);
    tft_delay_ms(20U);
    tft_bus_write_command16(0x0022U);
}

/* 按当前控制器类型读取面板 ID。 */
tft_u16_t tft_driver_read_id_active(void)
{
    switch (g_tft_runtime.driver->id) {
        case TFT_DRIVER_ID_HX8309:
            tft_bus_write_command16(0x0000U);
            return tft_bus_read_data16();
        case TFT_DRIVER_ID_ST7789S:
            tft_bus_write_command8(0xEFU);
            (void)tft_bus_read_data16();
            return tft_bus_read_data16();
        case TFT_DRIVER_ID_ILI9341:
        case TFT_DRIVER_ID_ILI9340_COMPAT:
            tft_bus_write_command8(0xD3U);
            (void)tft_bus_read_data16();
            return tft_bus_read_data16();
        default:
            tft_write_command_compat(0x0000U);
            (void)tft_bus_read_data16();
            return tft_bus_read_data16();
    }
}

/* 激活当前驱动和面板，并初始化总线。 */
void tft_driver_activate(const tft_driver_t *driver, const tft_panel_profile_t *panel)
{
    g_tft_runtime.driver = driver;
    g_tft_runtime.panel = panel;
    g_tft_runtime.front_color = TFT_COLOR_WHITE;
    g_tft_runtime.back_color = TFT_COLOR_BLACK;
    tft_bus_init(&driver->bus_config);
    tft_apply_runtime_geometry(TFT_ORIENTATION_PORTRAIT);
}

/* 初始化当前驱动。 */
void tft_driver_init_active(void)
{
    tft_bus_reset_pulse();
    tft_delay_ms(120U);

    if (g_tft_runtime.driver->id == TFT_DRIVER_ID_HX8309) {
        tft_driver_init_hx8309_minimal();
        g_tft_runtime.panel_id = 0U;
        tft_driver_set_orientation_active(g_tft_runtime.orientation);
        tft_hx8309_prepare_full_window();
        tft_hx8309_write_bringup_pattern();
        return;
    }

    g_tft_runtime.panel_id = tft_driver_read_id_active();
    tft_driver_set_orientation_active(g_tft_runtime.orientation);
}

/* 按旧工程迁移的方向寄存器设置。 */
void tft_driver_set_orientation_active(tft_orientation_t orientation)
{
    switch (g_tft_runtime.driver->id) {
        case TFT_DRIVER_ID_HX8309:
            tft_write_reg16_data16(0x0001U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x011BU : 0x001BU);
            break;
        case TFT_DRIVER_ID_R61503B:
            tft_write_reg16_data16(0x0001U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x0500U : 0x0400U);
            tft_write_reg16_data16(0x0003U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x1030U : 0x1038U);
            break;
        case TFT_DRIVER_ID_ILI9225:
        case TFT_DRIVER_ID_ILI9225B:
        case TFT_DRIVER_ID_ILI9225C:
            tft_write_reg16_data16(0x0001U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x011CU : 0x031CU);
            tft_write_reg16_data16(0x0003U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x1030U : 0x1038U);
            break;
        case TFT_DRIVER_ID_ST7781R:
        case TFT_DRIVER_ID_R61509V:
        case TFT_DRIVER_ID_ILI9325D:
        case TFT_DRIVER_ID_R61503U:
            tft_write_reg16_data16(0x0001U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x0100U : 0x0000U);
            tft_write_reg16_data16(0x0003U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x1030U : 0x1038U);
            break;
        case TFT_DRIVER_ID_ST7789S:
            tft_write_reg8_data8(0x36U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x10U : 0x60U);
            break;
        case TFT_DRIVER_ID_ILI9341:
        case TFT_DRIVER_ID_ILI9340_COMPAT:
            tft_write_reg8_data8(0x36U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x08U : 0x68U);
            break;
        case TFT_DRIVER_ID_ST7775R:
        case TFT_DRIVER_ID_ST7775RV:
            tft_write_reg16_data16(0x0001U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x011CU : 0x031CU);
            tft_write_reg16_data16(0x0003U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x1030U : 0x1038U);
            break;
        case TFT_DRIVER_ID_HX8340B:
            tft_write_reg8_data8(0x01U, 0x00U);
            break;
        case TFT_DRIVER_ID_HX8357A:
            tft_write_reg16_data16(0x0016U, (orientation == TFT_ORIENTATION_PORTRAIT) ? 0x0008U : 0x0048U);
            break;
        case TFT_DRIVER_ID_SSD1297:
            if (orientation == TFT_ORIENTATION_PORTRAIT) {
                tft_write_reg16_data16(0x0011U, 0x6830U);
                tft_write_reg16_data16(0x0001U, 0x2B3FU);
            } else {
                tft_write_reg16_data16(0x0011U, 0x6838U);
                tft_write_reg16_data16(0x0001U, 0x6B3FU);
            }
            break;
        case TFT_DRIVER_ID_S6D0144:
            if (orientation == TFT_ORIENTATION_PORTRAIT) {
                tft_write_reg16_data16(0x0003U, 0x1030U);
            } else {
                tft_write_reg16_data16(0x0003U, 0x1018U);
                tft_write_reg16_data16(0x0001U, 0x0714U);
            }
            break;
        default:
            break;
    }

    tft_apply_runtime_geometry(orientation);
}

/* 根据驱动类型设置 GRAM 窗口。 */
void tft_driver_set_window_active(tft_u16_t sx, tft_u16_t sy, tft_u16_t ex, tft_u16_t ey)
{
    switch (g_tft_runtime.driver->id) {
        case TFT_DRIVER_ID_HX8309:
            tft_hx8309_set_window(sx, sy, ex, ey);
            break;
        case TFT_DRIVER_ID_ILI9341:
        case TFT_DRIVER_ID_ILI9340_COMPAT:
            tft_bus_write_command8(0x2AU);
            tft_bus_write_data16(sx);
            tft_bus_write_data16(ex);
            tft_bus_write_command8(0x2BU);
            tft_bus_write_data16(sy);
            tft_bus_write_data16(ey);
            tft_bus_write_command8(0x2CU);
            break;
        case TFT_DRIVER_ID_ST7789S:
            tft_bus_write_command8(0x2AU);
            tft_bus_write_data16(sx);
            tft_bus_write_data16(ex);
            tft_bus_write_command8(0x2BU);
            tft_bus_write_data16(sy);
            tft_bus_write_data16(ey);
            tft_bus_write_command8(0x2CU);
            break;
        case TFT_DRIVER_ID_HX8340B:
        case TFT_DRIVER_ID_HX8357A:
            tft_write_reg8_data8(0x02U, (tft_u8_t)(sx >> 8));
            tft_write_reg8_data8(0x03U, (tft_u8_t)(sx & 0xFFU));
            tft_write_reg8_data8(0x04U, (tft_u8_t)(ex >> 8));
            tft_write_reg8_data8(0x05U, (tft_u8_t)(ex & 0xFFU));
            tft_write_reg8_data8(0x06U, (tft_u8_t)(sy >> 8));
            tft_write_reg8_data8(0x07U, (tft_u8_t)(sy & 0xFFU));
            tft_write_reg8_data8(0x08U, (tft_u8_t)(ey >> 8));
            tft_write_reg8_data8(0x09U, (tft_u8_t)(ey & 0xFFU));
            if (g_tft_runtime.driver->id == TFT_DRIVER_ID_HX8357A) {
                tft_write_reg16_data16(0x0080U, sx >> 8);
                tft_write_reg16_data16(0x0081U, sx & 0xFFU);
                tft_write_reg16_data16(0x0082U, sy >> 8);
                tft_write_reg16_data16(0x0083U, sy & 0xFFU);
            }
            tft_bus_write_command8(0x22U);
            break;
        default:
            tft_write_reg_compat(0x0050U, sx);
            tft_write_reg_compat(0x0051U, ex);
            tft_write_reg_compat(0x0052U, sy);
            tft_write_reg_compat(0x0053U, ey);
            tft_write_reg_compat(0x0020U, sx);
            tft_write_reg_compat(0x0021U, sy);
            tft_write_command_compat(0x0022U);
            break;
    }
}

/* 读取某个像素颜色，未完全迁移时返回控制器原始值。 */
tft_u16_t tft_driver_read_pixel_active(tft_u16_t x, tft_u16_t y)
{
    if ((x >= g_tft_runtime.width) || (y >= g_tft_runtime.height)) {
        return 0U;
    }

    tft_driver_set_window_active(x, y, x, y);

    switch (g_tft_runtime.driver->id) {
        case TFT_DRIVER_ID_ILI9341:
        case TFT_DRIVER_ID_ILI9340_COMPAT:
            tft_bus_write_command8(0x2EU);
            (void)tft_bus_read_data16();
            return tft_bus_read_data16();
        case TFT_DRIVER_ID_HX8340B:
            tft_bus_write_command8(0x22U);
            (void)tft_bus_read_data16();
            return tft_bus_read_data16();
        default:
            tft_write_command_compat(0x0022U);
            (void)tft_bus_read_data16();
            (void)tft_bus_read_data16();
            return tft_bus_read_data16();
    }
}
