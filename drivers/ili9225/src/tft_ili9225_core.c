#include "tft_driver_common.h"

static const tft_bus_config_t g_ili9225_bus_high8 = {
    "parallel8080-8-high",
    TFT_BUS_PORT_HIGH_ONLY,
    TFT_TRUE
};

static const tft_bus_config_t g_ili9225_bus_low8 = {
    "parallel8080-8-low",
    TFT_BUS_PORT_LOW_ONLY,
    TFT_TRUE
};

const tft_bus_config_t *tft_ili9225_high_bus(void)
{
    return &g_ili9225_bus_high8;
}

const tft_bus_config_t *tft_ili9225_low_bus(void)
{
    return &g_ili9225_bus_low8;
}

