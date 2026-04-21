#include "tft_driver_common.h"

const tft_driver_t tft_driver_hx8340b = {
    "HX8340B",
    "hx8340b",
    TFT_DRIVER_ID_HX8340B,
    TFT_TRUE,
    {"parallel8080-8-high", TFT_BUS_PORT_HIGH_ONLY, TFT_TRUE}
};

