#include "tft_driver_common.h"

const tft_driver_t tft_driver_st7789s = {
    "ST7789S",
    "st7789s",
    TFT_DRIVER_ID_ST7789S,
    TFT_TRUE,
    {"parallel8080-8-high", TFT_BUS_PORT_HIGH_ONLY, TFT_TRUE}
};

