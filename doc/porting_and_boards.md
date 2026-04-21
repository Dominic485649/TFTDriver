# Porting And Boards

## 中文概述

board 层负责总线引脚、控制脚和默认 GPIO 空闲状态；MCU 层负责 `SDCC` 编译选项、时钟和芯片族宏。  
`generic_51_parallel8` 是最小模板，`puzhong_a5_parallel8` 是恢复资料中的板级落地示例。

## English summary

The board layer owns bus pins, control pins, and default GPIO idle states, while the MCU layer owns `SDCC` compile flags, clock defaults, and MCU-family macros.  
`generic_51_parallel8` is the minimal template, and `puzhong_a5_parallel8` is the board-specific example inherited from the recovered package.

## 参数/接口/命令

- board 头文件：
  - `boards/generic_51_parallel8.h`
  - `boards/puzhong_a5_parallel8.h`
  - `boards/board_select.h`
- MCU 配置：
  - `cmake/mcu/stc89c52.cmake`
  - `cmake/mcu/stc89c516rd.cmake`
  - `cmake/mcu/stc12c5a60s2.cmake`
  - `cmake/mcu/stc15w4k32s4.cmake`
  - `cmake/mcu/stc8h8k64u.cmake`
- 扩展路径：
  - 新 MCU：新增 `cmake/mcu/<chip>.cmake`
  - 新板卡：新增 `boards/<board>.h` 并补 CMake option
  - 新面板：新增 driver/profile 并在 registry 中注册

## 限制与边界

- 当前 board 头仍以 `generic_51_parallel8` / `puzhong_a5_parallel8` 命名，但 shared 8080 backend 同时覆盖 8-bit 与 `TFT_BUS_PORT_SPLIT_16`
- HX8309 当前主线使用 `parallel8080-16`，由高低 8 位口共同组成 split-16 路线
- `STC15 / STC8` 已预留编译入口，但未完成同等级硬件验证
- 如果板卡使用不同的数据总线分配，需要同步检查高低口预充电、读写方向切换和 `RD/WR` 时序
- 默认 `TFT_BUS_ENABLE_READ_DIAG=0`，若板级需要启用读回诊断，应结合实机确认 RD 与端口高阻语义

## 示例

```powershell
cmake -S . -B build/custom -DTFT_MCU=STC12C5A60S2 -DTFT_BOARD=puzhong_a5_parallel8 -DTFT_PANEL=TFT24_ST7781R -DTFT_EXAMPLE=app/temp_monitor
```

## TODO / Not covered yet

- 未补充 STC15 / STC8 的专用 board 头与例程
- 未补充 16-bit 并口板卡的正式示例 target
