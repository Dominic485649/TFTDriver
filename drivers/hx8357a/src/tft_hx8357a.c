#include "tft_driver_common.h"

const tft_driver_t tft_driver_hx8357a = {
    "HX8357A",
    "hx8357a",
    TFT_DRIVER_ID_HX8357A,
    TFT_FALSE,
    {"parallel8080-16", TFT_BUS_PORT_SPLIT_16, TFT_TRUE}
};

