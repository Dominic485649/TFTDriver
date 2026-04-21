#include "tft_registry.h"

static const tft_touch_calibration_t g_touch_cal_176x220 = {250U, 3700U, 350U, 3500U, 350U, 3500U, 250U, 3700U};
static const tft_touch_calibration_t g_touch_cal_240x320 = {336U, 3328U, 240U, 3412U, 240U, 3412U, 336U, 3328U};
static const tft_touch_calibration_t g_touch_cal_r61509v = {240U, 3850U, 200U, 3950U, 200U, 3950U, 240U, 3850U};
static const tft_touch_calibration_t g_touch_cal_ili9325d = {600U, 3550U, 250U, 3850U, 250U, 3850U, 600U, 3550U};

/* 只实例化当前构建目标真正需要的 panel profile。 */
#if defined(TFT22_ILI9225B)
static const tft_panel_profile_t g_selected_panel = {"TFT22_ILI9225B", "2.2 ILI9225B", &tft_driver_ili9225b, 176U, 220U, 0U, 0U, 0U, 0U, &g_touch_cal_176x220};
#elif defined(TFT22_ILI9340)
static const tft_panel_profile_t g_selected_panel = {"TFT22_ILI9340", "2.2 ILI9340", &tft_driver_ili9340_compat, 240U, 320U, 0U, 0U, 0U, 0U, 0};
#elif defined(TFT24_ST7781R)
static const tft_panel_profile_t g_selected_panel = {"TFT24_ST7781R", "2.4 ST7781R", &tft_driver_st7781r, 240U, 320U, 0U, 0U, 0U, 0U, &g_touch_cal_240x320};
#elif defined(TFT26_R61509V)
static const tft_panel_profile_t g_selected_panel = {"TFT26_R61509V", "2.6 R61509V", &tft_driver_r61509v, 240U, 400U, 0U, 0U, 0U, 0U, &g_touch_cal_r61509v};
#elif defined(TFT26_ILI9325D)
static const tft_panel_profile_t g_selected_panel = {"TFT26_ILI9325D", "2.6 ILI9325D", &tft_driver_ili9325d, 240U, 320U, 0U, 0U, 0U, 0U, &g_touch_cal_ili9325d};
#elif defined(TFT22_R61503B)
static const tft_panel_profile_t g_selected_panel = {"TFT22_R61503B", "2.2 R61503B", &tft_driver_r61503b, 176U, 220U, 0U, 0U, 0U, 0U, &g_touch_cal_176x220};
#elif defined(TFT20_HX8309)
static const tft_panel_profile_t g_selected_panel = {"TFT20_HX8309", "2.0 HX8309", &tft_driver_hx8309, 176U, 220U, 0U, 0U, 0U, 0U, &g_touch_cal_176x220};
#elif defined(TFT24_ST7789S)
static const tft_panel_profile_t g_selected_panel = {"TFT24_ST7789S", "2.4 ST7789S", &tft_driver_st7789s, 240U, 320U, 0U, 0U, 0U, 0U, &g_touch_cal_240x320};
#elif defined(TFT24_SSD1297)
static const tft_panel_profile_t g_selected_panel = {"TFT24_SSD1297", "2.4 SSD1297", &tft_driver_ssd1297, 240U, 320U, 0U, 0U, 0U, 0U, &g_touch_cal_240x320};
#elif defined(TFT20_ILI9225)
static const tft_panel_profile_t g_selected_panel = {"TFT20_ILI9225", "2.0 ILI9225", &tft_driver_ili9225, 176U, 220U, 0U, 0U, 0U, 0U, &g_touch_cal_176x220};
#elif defined(TFT20_ILI9341)
static const tft_panel_profile_t g_selected_panel = {"TFT20_ILI9341", "2.0 ILI9341", &tft_driver_ili9341, 240U, 320U, 0U, 0U, 0U, 0U, 0};
#elif defined(TFT20_ST7775R)
static const tft_panel_profile_t g_selected_panel = {"TFT20_ST7775R", "2.0 ST7775R", &tft_driver_st7775r, 176U, 220U, 0U, 0U, 0U, 0U, 0};
#elif defined(TFT20_ST7775RV)
static const tft_panel_profile_t g_selected_panel = {"TFT20_ST7775RV", "2.0 ST7775RV", &tft_driver_st7775rv, 176U, 220U, 0U, 0U, 0U, 0U, 0};
#elif defined(TFT20_ILI9225C)
static const tft_panel_profile_t g_selected_panel = {"TFT20_ILI9225C", "2.0 ILI9225C", &tft_driver_ili9225c, 176U, 220U, 0U, 0U, 0U, 0U, 0};
#elif defined(TFT20_R61503U)
static const tft_panel_profile_t g_selected_panel = {"TFT20_R61503U", "2.0 R61503U", &tft_driver_r61503u, 176U, 220U, 0U, 0U, 0U, 0U, 0};
#elif defined(TFT20_HX8340B)
static const tft_panel_profile_t g_selected_panel = {"TFT20_HX8340B", "2.0 HX8340B", &tft_driver_hx8340b, 176U, 220U, 0U, 0U, 0U, 0U, 0};
#elif defined(TFT24_HX8357A)
static const tft_panel_profile_t g_selected_panel = {"TFT24_HX8357A", "2.4 HX8357A", &tft_driver_hx8357a, 320U, 240U, 0U, 0U, 0U, 0U, 0};
#else
static const tft_panel_profile_t g_selected_panel = {"TFT18_S6D0144", "1.8 S6D0144", &tft_driver_s6d0144, 128U, 160U, 0U, 0U, 0U, 0U, 0};
#endif

/* 返回当前编译目标绑定的驱动。 */
const tft_driver_t *tft_registry_get_driver(void)
{
    return g_selected_panel.driver;
}

/* 返回当前编译目标绑定的 panel profile。 */
const tft_panel_profile_t *tft_registry_get_panel(void)
{
    return &g_selected_panel;
}

/* 返回当前构建的默认方向。 */
tft_orientation_t tft_registry_get_default_orientation(void)
{
#if defined(TFT_ORIENTATION_landscape)
    return TFT_ORIENTATION_LANDSCAPE;
#else
    return TFT_ORIENTATION_PORTRAIT;
#endif
}
