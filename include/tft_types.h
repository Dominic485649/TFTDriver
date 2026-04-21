#ifndef TFT_TYPES_H
#define TFT_TYPES_H

#include "tft_driver_port.h"

typedef unsigned char tft_u8_t;
typedef unsigned int tft_u16_t;
typedef unsigned long tft_u32_t;
typedef signed int tft_s16_t;

typedef enum tft_bool_t {
    TFT_FALSE = 0,
    TFT_TRUE = 1
} tft_bool_t;

typedef enum tft_orientation_t {
    TFT_ORIENTATION_PORTRAIT = 0,
    TFT_ORIENTATION_LANDSCAPE = 1
} tft_orientation_t;

#define TFT_ARRAY_SIZE(array_name) (sizeof(array_name) / sizeof((array_name)[0]))

#endif

