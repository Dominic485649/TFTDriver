#ifndef PUBLIC_H
#define PUBLIC_H

#include "tft_config.h"

typedef tft_u8_t u8;
typedef tft_u16_t u16;
typedef tft_u32_t u32;

#ifndef code
#define code TFT_CODE
#endif

#ifndef _nop_
#define _nop_() TFT_NOP()
#endif

#ifndef WHITE
#define WHITE TFT_COLOR_WHITE
#endif
#ifndef BLACK
#define BLACK TFT_COLOR_BLACK
#endif
#ifndef BLUE
#define BLUE TFT_COLOR_BLUE
#endif
#ifndef RED
#define RED TFT_COLOR_RED
#endif
#ifndef GREEN
#define GREEN TFT_COLOR_GREEN
#endif
#ifndef CYAN
#define CYAN TFT_COLOR_CYAN
#endif
#ifndef MAGENTA
#define MAGENTA TFT_COLOR_MAGENTA
#endif
#ifndef YELLOW
#define YELLOW TFT_COLOR_YELLOW
#endif
#ifndef BROWN
#define BROWN TFT_COLOR_BROWN
#endif
#ifndef GRAY
#define GRAY TFT_COLOR_GRAY
#endif

typedef enum {
    DISABLE = 0,
    ENABLE = 1
} FunctionalState;

/* 10us 级延时。 */
void delay_10us(u16 us);
/* 微秒级延时占位接口。 */
void delay_us(u16 us);
/* 毫秒级延时。 */
void delay_ms(u16 ms);

#endif
