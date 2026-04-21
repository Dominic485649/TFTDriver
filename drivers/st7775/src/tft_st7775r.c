#include "tft_driver_common.h"

const tft_driver_t tft_driver_st7775r = {
    "ST7775R",
    "st7775",
    TFT_DRIVER_ID_ST7775R,
    TFT_FALSE,
    {"parallel8080-16", TFT_BUS_PORT_SPLIT_16, TFT_TRUE}
};

