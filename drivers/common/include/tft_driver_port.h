#ifndef TFT_DRIVER_PORT_H
#define TFT_DRIVER_PORT_H

#if defined(TFT_MCU_FAMILY_STC89)
#include <stc89.h>
#elif defined(TFT_MCU_FAMILY_STC12)
#include <stc12.h>
#else
#include <8051.h>
#include <compiler.h>
#endif

#ifndef TFT_CODE
#define TFT_CODE __code
#endif

#ifndef TFT_DATA
#define TFT_DATA __data
#endif

#ifndef TFT_IDATA
#define TFT_IDATA __idata
#endif

#ifndef TFT_PDATA
#define TFT_PDATA __pdata
#endif

#ifndef TFT_XDATA
#define TFT_XDATA __xdata
#endif

#define TFT_NOP() __asm nop __endasm

#endif

