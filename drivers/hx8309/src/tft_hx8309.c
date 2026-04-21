#include "tft_driver_common.h"

/*
 * HX8309 的主线有效路线来自旧普中驱动证据：命令/数据同时驱动高低 8 位口，
 * 因而在本仓继续归一到 shared 8080 backend 上的 split-16 配置。
 * The active HX8309 route follows the recovered Puzhong driver evidence:
 * commands and data drive both 8-bit ports together, so this repository keeps
 * it on the shared 8080 backend with the split-16 profile.
 */
const tft_driver_t tft_driver_hx8309 = {
    "HX8309",
    "hx8309",
    TFT_DRIVER_ID_HX8309,
    TFT_FALSE,
    {"parallel8080-16", TFT_BUS_PORT_SPLIT_16, TFT_TRUE}
};
