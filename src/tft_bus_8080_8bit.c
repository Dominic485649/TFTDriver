#include "tft_config.h"
#include "tft_bus.h"

static const tft_bus_config_t *g_tft_bus_config = 0;

/* common 层提供毫秒级忙等待；这里前置声明以避免头文件循环包含。 */
void tft_delay_ms(tft_u16_t milliseconds);

/*
 * 默认关闭读总线诊断，避免 RD 在最小显示链路 bring-up 时干扰写路径。
 * Disable read-bus diagnostics by default so RD stays harmless during bring-up.
 */
#ifndef TFT_BUS_ENABLE_READ_DIAG
#define TFT_BUS_ENABLE_READ_DIAG 0
#endif

/* 给 8051 并口留出更保守的建立/保持时间。 */
static void tft_bus_short_hold(void)
{
    tft_u8_t hold_index;

    for (hold_index = 0U; hold_index < 16U; ++hold_index) {
        TFT_NOP();
    }
}

/* 恢复控制线到稳定空闲态。 */
static void tft_bus_restore_idle_controls(void)
{
    TFT_CS = 1;
    TFT_RS = 1;
    TFT_WR = 1;
    TFT_RD = 1;
}

/* 预充电高低 8 位口，兼顾空闲高电平与读前安全态。 */
static void tft_bus_precharge_data_ports(void)
{
    TFT_BOARD_WRITE_PORT_H(0xFFU);
    TFT_BOARD_WRITE_PORT_L(0xFFU);
}

/* 当前配置是否允许执行读回。 */
static tft_bool_t tft_bus_can_read(void)
{
    if (g_tft_bus_config == 0) {
        return TFT_FALSE;
    }
    return g_tft_bus_config->supports_read;
}

/* 锁存一个写周期。 */
static void tft_bus_pulse_write(void)
{
    tft_bus_short_hold();
    TFT_WR = 0;
    tft_bus_short_hold();
    TFT_WR = 1;
    tft_bus_short_hold();
}

/* 通过板级 8 位端口写出一个字节。 */
static void tft_bus_write_byte(tft_u8_t value)
{
    if ((g_tft_bus_config != 0) && (g_tft_bus_config->port_mode == TFT_BUS_PORT_LOW_ONLY)) {
        TFT_BOARD_WRITE_PORT_L(value);
    } else {
        TFT_BOARD_WRITE_PORT_H(value);
    }
    tft_bus_pulse_write();
}

/* 根据当前端口模式写出一个 16 位数据字。 */
static void tft_bus_write_word_serial(tft_u16_t value)
{
    if ((g_tft_bus_config != 0) && (g_tft_bus_config->port_mode == TFT_BUS_PORT_SPLIT_16)) {
        TFT_BOARD_WRITE_PORT_H((tft_u8_t)(value >> 8));
        TFT_BOARD_WRITE_PORT_L((tft_u8_t)(value & 0x00FFU));
        tft_bus_pulse_write();
        return;
    }

    tft_bus_write_byte((tft_u8_t)(value >> 8));
    tft_bus_write_byte((tft_u8_t)(value & 0x00FFU));
}

/* 初始化 8 位 8080 总线的空闲电平。 */
void tft_bus_init(const tft_bus_config_t *config)
{
    g_tft_bus_config = config;
    tft_bus_restore_idle_controls();
    TFT_RST = 1;
    tft_bus_precharge_data_ports();
    tft_bus_short_hold();
}

/* 发送 8 位命令。 */
void tft_bus_write_command8(tft_u8_t command)
{
    TFT_CS = 0;
    TFT_RS = 0;
    TFT_RD = 1;
    tft_bus_write_byte(command);
    tft_bus_restore_idle_controls();
}

/* 发送 16 位命令。 */
void tft_bus_write_command16(tft_u16_t command)
{
    TFT_CS = 0;
    TFT_RS = 0;
    TFT_RD = 1;
    tft_bus_write_word_serial(command);
    tft_bus_restore_idle_controls();
}

/* 发送 8 位数据。 */
void tft_bus_write_data8(tft_u8_t data_value)
{
    TFT_CS = 0;
    TFT_RS = 1;
    TFT_RD = 1;
    tft_bus_write_byte(data_value);
    tft_bus_restore_idle_controls();
}

/* 发送 16 位数据。 */
void tft_bus_write_data16(tft_u16_t data_value)
{
    TFT_CS = 0;
    TFT_RS = 1;
    TFT_RD = 1;
    tft_bus_write_word_serial(data_value);
    tft_bus_restore_idle_controls();
}

/* 开始连续 16 位数据写入，避免每个像素重复开关 CS。 */
void tft_bus_begin_data16_stream(void)
{
    TFT_CS = 0;
    TFT_RS = 1;
    TFT_WR = 1;
    TFT_RD = 1;
    tft_bus_short_hold();
}

/* 在连续数据流里写入一个 16 位数据字。 */
void tft_bus_write_data16_stream(tft_u16_t data_value)
{
    TFT_RS = 1;
    TFT_RD = 1;
    tft_bus_write_word_serial(data_value);
}

/* 结束连续 16 位数据写入并恢复总线空闲电平。 */
void tft_bus_end_data16_stream(void)
{
    tft_bus_short_hold();
    tft_bus_restore_idle_controls();
}

/* 发送 RGB565 颜色值。 */
void tft_bus_write_color(tft_u16_t color_value)
{
    tft_bus_write_data16(color_value);
}

/* 读取 16 位数据。 */
tft_u16_t tft_bus_read_data16(void)
{
#if TFT_BUS_ENABLE_READ_DIAG
    tft_u16_t value;

    if (tft_bus_can_read() == TFT_FALSE) {
        tft_bus_restore_idle_controls();
        return 0U;
    }

    tft_bus_precharge_data_ports();
    tft_bus_short_hold();
    TFT_CS = 0;
    TFT_RS = 1;
    TFT_WR = 1;
    TFT_RD = 0;
    tft_bus_short_hold();

    if ((g_tft_bus_config != 0) && (g_tft_bus_config->port_mode == TFT_BUS_PORT_SPLIT_16)) {
        value = ((tft_u16_t)TFT_BOARD_READ_PORT_H()) << 8;
        value |= TFT_BOARD_READ_PORT_L();
    } else if ((g_tft_bus_config != 0) && (g_tft_bus_config->port_mode == TFT_BUS_PORT_LOW_ONLY)) {
        value = ((tft_u16_t)TFT_BOARD_READ_PORT_L()) << 8;
        TFT_RD = 1;
        tft_bus_short_hold();
        TFT_RD = 0;
        tft_bus_short_hold();
        value |= TFT_BOARD_READ_PORT_L();
    } else {
        value = ((tft_u16_t)TFT_BOARD_READ_PORT_H()) << 8;
        TFT_RD = 1;
        tft_bus_short_hold();
        TFT_RD = 0;
        tft_bus_short_hold();
        value |= TFT_BOARD_READ_PORT_H();
    }

    TFT_RD = 1;
    tft_bus_short_hold();
    tft_bus_restore_idle_controls();
    return value;
#else
    tft_bus_restore_idle_controls();
    return 0U;
#endif
}

/* 产生 TFT 硬件复位脉冲。 */
void tft_bus_reset_pulse(void)
{
    TFT_RST = 1;
    tft_bus_restore_idle_controls();
    tft_bus_precharge_data_ports();
    tft_delay_ms(20U);
    TFT_RST = 0;
    tft_delay_ms(120U);
    TFT_RST = 1;
    tft_delay_ms(180U);
    tft_bus_restore_idle_controls();
}
