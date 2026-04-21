#ifndef GENERIC_51_PARALLEL8_H
#define GENERIC_51_PARALLEL8_H

#include "tft_types.h"

/*
 * 通用 51 并口板级默认沿用普中 A5 的引脚分配。
 * 如果你的硬件连线不同，可直接修改本文件中的位定义。
 */
extern __sbit __at(0xA7) TFT_CS;
extern __sbit __at(0xB3) TFT_RST;
extern __sbit __at(0xA6) TFT_RS;
extern __sbit __at(0xA5) TFT_WR;
extern __sbit __at(0xB2) TFT_RD;

/* 写入高 8 位数据端口。 */
#define TFT_BOARD_WRITE_PORT_H(value) do { P1 = (value); } while (0)
/* 写入低 8 位数据端口。 */
#define TFT_BOARD_WRITE_PORT_L(value) do { P0 = (value); } while (0)
/* 读取高 8 位数据端口。 */
#define TFT_BOARD_READ_PORT_H()       (P1)
/* 读取低 8 位数据端口。 */
#define TFT_BOARD_READ_PORT_L()       (P0)

#endif
