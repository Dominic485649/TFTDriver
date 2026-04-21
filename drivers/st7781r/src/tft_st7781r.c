#include "tft_driver_common.h"

const tft_driver_t tft_driver_st7781r = {
    "ST7781R",
    "st7781r",
    TFT_DRIVER_ID_ST7781R,
    TFT_FALSE,
    {"parallel8080-16", TFT_BUS_PORT_SPLIT_16, TFT_TRUE}
};

