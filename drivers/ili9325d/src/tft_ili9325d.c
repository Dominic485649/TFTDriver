#include "tft_driver_common.h"

const tft_driver_t tft_driver_ili9325d = {
    "ILI9325D",
    "ili9325d",
    TFT_DRIVER_ID_ILI9325D,
    TFT_FALSE,
    {"parallel8080-8-low", TFT_BUS_PORT_LOW_ONLY, TFT_TRUE}
};

