#ifndef UART_H
#define UART_H

#include "public.h"

#define UART_REC_LEN 16

extern u8 UART_RX_BUF[UART_REC_LEN];
extern u16 UART_RX_STA;

/* 初始化串口 1。 */
void UART_Init(void);
/* 开关串口中断。 */
void UART_Cmd(FunctionalState ensta);
/* 发送一个字节。 */
void UART_SendData(u8 dat);
/* 发送一个字符串。 */
void UART_SendString(u8 *pbuf);
/* 供 SDCC printf 回调到串口输出。 */
int putchar(int character);

#endif
