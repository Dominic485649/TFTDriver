#include "tft_driver_common.h"

const tft_driver_t tft_driver_s6d0144 = {
    "S6D0144",
    "s6d0144",
    TFT_DRIVER_ID_S6D0144,
    TFT_FALSE,
    {"parallel8080-16", TFT_BUS_PORT_SPLIT_16, TFT_TRUE}
};
