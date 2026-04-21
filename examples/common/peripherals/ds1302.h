#ifndef DS1302_H
#define DS1302_H

#include "public.h"

typedef struct {
    u8 year;
    u8 month;
    u8 date;
    u8 hour;
    u8 minute;
    u8 second;
    u8 week;
} ds1302_time_t;

/* 初始化 DS1302。 */
void DS1302_Init(void);
/* 写一个字节。 */
void DS1302_Write_Byte(u8 dat);
/* 读一个字节。 */
u8 DS1302_Read_Byte(void);
/* 写寄存器。 */
void DS1302_Write(u8 address, u8 dat);
/* 读寄存器。 */
u8 DS1302_Read(u8 address);
/* 设置当前时间。 */
void DS1302_SetTime(ds1302_time_t *time_value);
/* 读取当前时间。 */
void DS1302_GetTime(ds1302_time_t *time_value);

#endif

