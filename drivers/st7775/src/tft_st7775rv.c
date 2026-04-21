#include "tft_driver_common.h"

const tft_driver_t tft_driver_st7775rv = {
    "ST7775RV",
    "st7775",
    TFT_DRIVER_ID_ST7775RV,
    TFT_FALSE,
    {"parallel8080-8-low", TFT_BUS_PORT_LOW_ONLY, TFT_TRUE}
};

