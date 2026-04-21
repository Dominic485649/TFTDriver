#include "tft_driver_common.h"

const tft_driver_t tft_driver_ssd1297 = {
    "SSD1297",
    "ssd1297",
    TFT_DRIVER_ID_SSD1297,
    TFT_FALSE,
    {"parallel8080-16", TFT_BUS_PORT_SPLIT_16, TFT_TRUE}
};

