#include "public.h"

__sbit __at(0xA7) TFT_CS;
__sbit __at(0xB3) TFT_RST;
__sbit __at(0xA6) TFT_RS;
__sbit __at(0xA5) TFT_WR;
__sbit __at(0xB2) TFT_RD;

/* 提供 legacy 外设代码可能引用的空操作符号。 */
void __nop_(void)
{
    TFT_NOP();
}

/* 提供旧工程兼容的 10us 延时。 */
void delay_10us(u16 us)
{
    while (us--) {
        TFT_NOP();
    }
}

/* 提供旧工程兼容的微秒延时。 */
void delay_us(u16 us)
{
    while (us--) {
        TFT_NOP();
    }
}

/* 提供旧工程兼容的毫秒延时。 */
void delay_ms(u16 ms)
{
    u16 i;
    u16 j;

    for (i = 0; i < ms; ++i) {
        for (j = 0; j < 110U; ++j) {
            TFT_NOP();
        }
    }
}
