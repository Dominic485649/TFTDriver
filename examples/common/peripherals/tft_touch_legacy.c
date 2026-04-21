#include "touch.h"

__sbit __at(0xA0) TOUCH_DOUT;
__sbit __at(0xA1) TOUCH_CLK;
__sbit __at(0xA2) TOUCH_DIN;
__sbit __at(0xA3) TOUCH_CS;
__sbit __at(0xA4) TOUCH_PEN;

/* 引入恢复源码的触摸实现，包装文件负责提供 SDCC 位定义。 */
#include "legacy_touch.c"
