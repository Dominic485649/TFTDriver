#include "tft_driver_common.h"

const tft_driver_t tft_driver_ili9340_compat = {
    "ILI9340-compat",
    "ili9341",
    TFT_DRIVER_ID_ILI9340_COMPAT,
    TFT_TRUE,
    {"parallel8080-8-high", TFT_BUS_PORT_HIGH_ONLY, TFT_TRUE}
};

