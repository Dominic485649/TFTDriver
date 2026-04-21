#include "tft_config.h"
#include "tft_bus.h"

/* 锁存一个 16 位并口写周期。 */
static void tft_bus16_pulse(void)
{
    TFT_WR = 0;
    TFT_NOP();
    TFT_WR = 1;
}

/* 并行写出 16 位数据。 */
static void tft_bus16_write_word(tft_u16_t value)
{
    TFT_BOARD_WRITE_PORT_H((tft_u8_t)(value >> 8));
    TFT_BOARD_WRITE_PORT_L((tft_u8_t)(value & 0x00FFU));
    tft_bus16_pulse();
}

/* 初始化 16 位 8080 总线。 */
void tft_bus16_init(const tft_bus_config_t *config)
{
    (void)config;
}

/* 发送 16 位并口命令。 */
void tft_bus16_write_command16(tft_u16_t command)
{
    TFT_CS = 0;
    TFT_RS = 0;
    TFT_RD = 1;
    tft_bus16_write_word(command);
    TFT_CS = 1;
}

/* 发送 16 位并口数据。 */
void tft_bus16_write_data16(tft_u16_t data_value)
{
    TFT_CS = 0;
    TFT_RS = 1;
    TFT_RD = 1;
    tft_bus16_write_word(data_value);
    TFT_CS = 1;
}

/* 读取 16 位并口数据。 */
tft_u16_t tft_bus16_read_data16(void)
{
    tft_u16_t value;
    TFT_CS = 0;
    TFT_RS = 1;
    TFT_RD = 0;
    TFT_NOP();
    value = ((tft_u16_t)TFT_BOARD_READ_PORT_H()) << 8;
    value |= TFT_BOARD_READ_PORT_L();
    TFT_RD = 1;
    TFT_CS = 1;
    return value;
}

