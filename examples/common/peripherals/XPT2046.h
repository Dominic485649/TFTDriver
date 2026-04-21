#ifndef XPT2046_H
#define XPT2046_H

#include "public.h"

typedef unsigned char uchar;
typedef unsigned int uint;
typedef unsigned long ulong;

extern __sbit __at(0xB4) DOUT;
extern __sbit __at(0xB7) CLK;
extern __sbit __at(0xB5) DIN;
extern __sbit __at(0xB6) CS;

/* 读取一个 AD 通道。 */
uint Read_AD_Data(uchar cmd);
/* 读取 SPI 数据。 */
uint SPI_Read(void);
/* 写入 SPI 数据。 */
void SPI_Write(uchar dat);

#endif
