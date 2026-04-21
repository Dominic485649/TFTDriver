#ifndef TFT_BUS_H
#define TFT_BUS_H

#include "tft_types.h"

typedef enum tft_bus_port_mode_t {
    TFT_BUS_PORT_HIGH_ONLY = 0,
    TFT_BUS_PORT_LOW_ONLY = 1,
    TFT_BUS_PORT_SPLIT_16 = 2
} tft_bus_port_mode_t;

typedef struct tft_bus_config_t {
    const char *name;
    tft_bus_port_mode_t port_mode;
    tft_bool_t supports_read;
} tft_bus_config_t;

/* 初始化当前选中总线的 GPIO 空闲状态。 */
void tft_bus_init(const tft_bus_config_t *config);
/* 发送 8 位命令。 */
void tft_bus_write_command8(tft_u8_t command);
/* 发送 16 位命令。 */
void tft_bus_write_command16(tft_u16_t command);
/* 发送 8 位数据。 */
void tft_bus_write_data8(tft_u8_t data_value);
/* 发送 16 位数据。 */
void tft_bus_write_data16(tft_u16_t data_value);
/* 开始连续 16 位数据写入，通常用于 GRAM flood。 */
/* Begin a continuous 16-bit data stream, usually for GRAM flood. */
void tft_bus_begin_data16_stream(void);
/* 在连续数据流中写入一个 16 位数据，不重复切换 CS。 */
/* Write one 16-bit value in a continuous data stream without toggling CS again. */
void tft_bus_write_data16_stream(tft_u16_t data_value);
/* 结束连续 16 位数据写入并恢复空闲电平。 */
/* End a continuous 16-bit data stream and restore idle levels. */
void tft_bus_end_data16_stream(void);
/* 发送 RGB565 颜色数据。 */
void tft_bus_write_color(tft_u16_t color_value);
/* 读取 16 位数据。 */
tft_u16_t tft_bus_read_data16(void);
/* 产生复位脉冲。 */
void tft_bus_reset_pulse(void);

#endif
