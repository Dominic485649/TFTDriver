#include "tft_driver_common.h"

const tft_driver_t tft_driver_ili9225b = {
    "ILI9225B",
    "ili9225",
    TFT_DRIVER_ID_ILI9225B,
    TFT_FALSE,
    {"parallel8080-8-high", TFT_BUS_PORT_HIGH_ONLY, TFT_TRUE}
};

