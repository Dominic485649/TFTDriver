#include "tft_driver_common.h"

const tft_driver_t tft_driver_ili9225c = {
    "ILI9225C",
    "ili9225",
    TFT_DRIVER_ID_ILI9225C,
    TFT_FALSE,
    {"parallel8080-8-low", TFT_BUS_PORT_LOW_ONLY, TFT_TRUE}
};

