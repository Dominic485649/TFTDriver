# Drivers And Profiles

## 中文概述

本仓库保留全部旧型号宏入口，并把它们映射到新的驱动家族或独立驱动，再叠加 panel profile。  
映射表中的控制器归类是仓库新设计；具体初始化来源优先参考恢复源码中的旧工程逻辑。

## English summary

The repository keeps every legacy panel macro entry and maps it to a new driver family or standalone driver plus a panel profile.  
The mapping structure is a repository-level redesign, while low-level behavior is inherited from the recovered legacy sources whenever available.

## 参数/接口/命令

| Legacy macro | New driver | Panel profile |
| --- | --- | --- |
| `TFT22_ILI9225B` | `tft_driver_ili9225b` | `tft_panel_tft22_ili9225b` |
| `TFT22_ILI9340` | `tft_driver_ili9340_compat` | `tft_panel_tft22_ili9340` |
| `TFT24_ST7781R` | `tft_driver_st7781r` | `tft_panel_tft24_st7781r` |
| `TFT26_R61509V` | `tft_driver_r61509v` | `tft_panel_tft26_r61509v` |
| `TFT26_ILI9325D` | `tft_driver_ili9325d` | `tft_panel_tft26_ili9325d` |
| `TFT22_R61503B` | `tft_driver_r61503b` | `tft_panel_tft22_r61503b` |
| `TFT20_HX8309` | `tft_driver_hx8309` | `tft_panel_tft20_hx8309` |
| `TFT24_ST7789S` | `tft_driver_st7789s` | `tft_panel_tft24_st7789s` |
| `TFT24_SSD1297` | `tft_driver_ssd1297` | `tft_panel_tft24_ssd1297` |
| `TFT20_ILI9225` | `tft_driver_ili9225` | `tft_panel_tft20_ili9225` |
| `TFT20_ILI9341` | `tft_driver_ili9341` | `tft_panel_tft20_ili9341` |
| `TFT20_ST7775R` | `tft_driver_st7775r` | `tft_panel_tft20_st7775r` |
| `TFT20_ST7775RV` | `tft_driver_st7775rv` | `tft_panel_tft20_st7775rv` |
| `TFT20_ILI9225C` | `tft_driver_ili9225c` | `tft_panel_tft20_ili9225c` |
| `TFT20_R61503U` | `tft_driver_r61503u` | `tft_panel_tft20_r61503u` |
| `TFT20_HX8340B` | `tft_driver_hx8340b` | `tft_panel_tft20_hx8340b` |
| `TFT24_HX8357A` | `tft_driver_hx8357a` | `tft_panel_tft24_hx8357a` |
| `TFT18_S6D0144` | `tft_driver_s6d0144` | `tft_panel_tft18_s6d0144` |

- 家族划分：
  - `ili9225`: `ILI9225 / ILI9225B / ILI9225C`
  - `ili9341`: `ILI9341` + `ILI9340` compat
  - `st7775`: `ST7775R / ST7775RV`
  - `r61503`: `R61503B / R61503U`
- 独立驱动：
  - `ST7781R / R61509V / ILI9325D / HX8309 / ST7789S / SSD1297 / HX8340B / HX8357A / S6D0144`

- HX8309 专项说明：
  - bring-up 以恢复包 `tftlcd.c` 中的原始初始化表和窗口寄存器写法为准
  - 主线路径使用 `parallel8080-16` 与 `TFT_BUS_PORT_SPLIT_16`
  - GRAM 窗口专用入口为 `0x44 / 0x45 / 0x21 / 0x22`
  - 读 ID 保留 `0x0000` 路径，但默认初始化不依赖 RD 读回

- 公共兼容层说明：
  - shared 8080 backend 已支持连续 16-bit 数据流接口
  - 未显式固定命令宽度的路径按 `uses_command8 + bus profile` 分发 8/16-bit 调取
  - `TFT_BUS_ENABLE_READ_DIAG` 默认关闭，优先保证最小显示写链路稳定

## 限制与边界

- panel profile 主要描述分辨率、偏移和触摸校准，不复制整套公共绘图代码
- `TFT22_ILI9340` 在新结构中通过 `ili9340 compat` 入口复用 `ili9341` 家族
- 触摸校准参数只对恢复源码中有真实常量的面板完整迁移，其他保持占位或未覆盖状态

## 示例

```c
#define TFT24_ST7781R 1
#include "tftlcd.h"
```

```powershell
cmake -S . -B build/manual -DTFT_MCU=STC89C516RD -DTFT_PANEL=TFT24_ST7781R -DTFT_EXAMPLE=basic/button_led
```

## TODO / Not covered yet

- 部分控制器的读 ID 行为仍需更多面板样本验证
- profile 的触摸校准仍未覆盖全部旧型号入口
