#ifndef TOUCH_H
#define TOUCH_H

#include "public.h"

extern __sbit __at(0xA0) TOUCH_DOUT;
extern __sbit __at(0xA1) TOUCH_CLK;
extern __sbit __at(0xA2) TOUCH_DIN;
extern __sbit __at(0xA3) TOUCH_CS;
extern __sbit __at(0xA4) TOUCH_PEN;

#define XPT_CMD_X 0xD0
#define XPT_CMD_Y 0x90

typedef struct {
    u16 x;
    u16 y;
    u32 lcdx;
    u32 lcdy;
    u8 sta;
} XPT_XY;

extern TFT_XDATA XPT_XY xpt_xy;

/* 启动触摸 SPI 会话。 */
void TOUCH_SPI_Start(void);
/* 写一个触摸 SPI 字节。 */
void TOUCH_SPI_Write(u8 dat);
/* 读一个触摸 SPI 12 位值。 */
u16 TOUCH_SPI_Read(void);
/* 按命令读取一组 AD 数据。 */
u16 TOUCH_XPT_ReadData(u8 cmd);
/* 读取一组触摸坐标。 */
u8 TOUCH_XPT_ReadXY(void);
/* 扫描一次触摸状态。 */
u8 TOUCH_Scan(void);

#endif
