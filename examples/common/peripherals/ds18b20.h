#ifndef DS18B20_H
#define DS18B20_H

#include "public.h"

extern __sbit __at(0xB7) DS18B20_DQ_OUT;

/* 初始化 DS18B20。 */
u8 DS18B20_Init(void);
/* 获取温度值。 */
float DS18B20_GetTemperture(void);
/* 启动一次温度转换。 */
void DS18B20_Start(void);
/* 写一个字节。 */
void DS18B20_Write_Byte(u8 dat);
/* 读一个字节。 */
u8 DS18B20_Read_Byte(void);
/* 读一个位。 */
u8 DS18B20_Read_Bit(void);
/* 检测器件是否存在。 */
u8 DS18B20_Check(void);
/* 复位器件。 */
void DS18B20_Reset(void);

#endif
