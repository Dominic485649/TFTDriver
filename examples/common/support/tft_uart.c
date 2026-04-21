#include "uart.h"

#define RELOAD_COUNT 0xFA

u8 UART_RX_BUF[UART_REC_LEN];
u16 UART_RX_STA = 0U;

/* 初始化串口 1 为 9600 波特率。 */
void UART_Init(void)
{
    SCON = 0x50;
    TMOD = 0x20;
    PCON = 0x80;
    TH1 = RELOAD_COUNT;
    TL1 = TH1;
    EA = 1;
    TR1 = 1;
    TI = 1;
}

/* 开关串口中断。 */
void UART_Cmd(FunctionalState ensta)
{
    ES = ensta;
}

/* 发送一个字节。 */
void UART_SendData(u8 dat)
{
    ES = 0;
    TI = 0;
    SBUF = dat;
    while (TI == 0) {
    }
    TI = 0;
    ES = 1;
}

/* 发送一个字符串。 */
void UART_SendString(u8 *pbuf)
{
    while (*pbuf != '\0') {
        UART_SendData(*pbuf);
        delay_10us(5U);
        ++pbuf;
    }
}

/* 将 printf 的单字符输出重定向到 UART。 */
int putchar(int character)
{
    UART_SendData((u8)character);
    return character;
}

/* 处理串口接收中断。 */
void UART_IRQn(void) __interrupt(4)
{
    u8 data_value;

    if (RI == 0) {
        return;
    }

    RI = 0;
    data_value = SBUF;
    if ((UART_RX_STA & 0x8000U) != 0U) {
        return;
    }

    if ((UART_RX_STA & 0x4000U) != 0U) {
        if (data_value != 0x0AU) {
            UART_RX_STA = 0U;
        } else {
            UART_RX_STA |= 0x8000U;
        }
        return;
    }

    if (data_value == 0x0DU) {
        UART_RX_STA |= 0x4000U;
        return;
    }

    UART_RX_BUF[UART_RX_STA & 0x3FFFU] = data_value;
    ++UART_RX_STA;
    if (UART_RX_STA >= (UART_REC_LEN - 1U)) {
        UART_RX_STA = 0U;
    }
}
