#include "tft_driver_common.h"

extern const tft_bus_config_t *tft_ili9225_high_bus(void);

const tft_driver_t tft_driver_ili9225 = {
    "ILI9225",
    "ili9225",
    TFT_DRIVER_ID_ILI9225,
    TFT_FALSE,
    {"parallel8080-8-high", TFT_BUS_PORT_HIGH_ONLY, TFT_TRUE}
};

