#ifndef TFT_LEGACY_SELECT_H
#define TFT_LEGACY_SELECT_H

#include "tft_driver_common.h"

#if defined(TFT22_ILI9225B)
#include "profiles/panel/tft22_ili9225b.h"
#elif defined(TFT22_ILI9340)
#include "profiles/panel/tft22_ili9340.h"
#elif defined(TFT24_ST7781R)
#include "profiles/panel/tft24_st7781r.h"
#elif defined(TFT26_R61509V)
#include "profiles/panel/tft26_r61509v.h"
#elif defined(TFT26_ILI9325D)
#include "profiles/panel/tft26_ili9325d.h"
#elif defined(TFT22_R61503B)
#include "profiles/panel/tft22_r61503b.h"
#elif defined(TFT20_HX8309)
#include "profiles/panel/tft20_hx8309.h"
#elif defined(TFT24_ST7789S)
#include "profiles/panel/tft24_st7789s.h"
#elif defined(TFT24_SSD1297)
#include "profiles/panel/tft24_ssd1297.h"
#elif defined(TFT20_ILI9225)
#include "profiles/panel/tft20_ili9225.h"
#elif defined(TFT20_ILI9341)
#include "profiles/panel/tft20_ili9341.h"
#elif defined(TFT20_ST7775R)
#include "profiles/panel/tft20_st7775r.h"
#elif defined(TFT20_ST7775RV)
#include "profiles/panel/tft20_st7775rv.h"
#elif defined(TFT20_ILI9225C)
#include "profiles/panel/tft20_ili9225c.h"
#elif defined(TFT20_R61503U)
#include "profiles/panel/tft20_r61503u.h"
#elif defined(TFT20_HX8340B)
#include "profiles/panel/tft20_hx8340b.h"
#elif defined(TFT24_HX8357A)
#include "profiles/panel/tft24_hx8357a.h"
#else
#include "profiles/panel/tft18_s6d0144.h"
#endif

#if defined(TFT_ORIENTATION_landscape)
#include "profiles/orientation/landscape.h"
#else
#include "profiles/orientation/portrait.h"
#endif

#endif
