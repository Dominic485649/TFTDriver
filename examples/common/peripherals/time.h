#ifndef LEGACY_TIME_H
#define LEGACY_TIME_H

#include "public.h"

/* 将十进制转为 BCD。 */
u8 Time_DecToBcd(u8 value);
/* 将 BCD 转为十进制。 */
u8 Time_BcdToDec(u8 value);

#endif

