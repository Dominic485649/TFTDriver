#ifndef TFT_REGISTRY_H
#define TFT_REGISTRY_H

#include "tft_driver_common.h"

/* 返回当前编译目标选中的驱动描述。 */
const tft_driver_t *tft_registry_get_driver(void);
/* 返回当前编译目标选中的面板 profile。 */
const tft_panel_profile_t *tft_registry_get_panel(void);
/* 返回当前编译目标的默认方向。 */
tft_orientation_t tft_registry_get_default_orientation(void);

#endif
