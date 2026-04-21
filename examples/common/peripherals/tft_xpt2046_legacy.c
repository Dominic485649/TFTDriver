#include "XPT2046.h"

__sbit __at(0xB4) DOUT;
__sbit __at(0xB7) CLK;
__sbit __at(0xB5) DIN;
__sbit __at(0xB6) CS;

#include "legacy_xpt2046.c"

