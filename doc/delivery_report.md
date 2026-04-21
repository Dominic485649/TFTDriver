# 交付报告 / Delivery Report

## 中文概述

本报告记录本轮 TFTDriver 重构交付范围：仓库结构、CMake/SDCC/stcgal 入口、全部旧型号宏映射、字体/图片转换工具、双语文档、示例与验证状态。新增实现遵循“公共层 + 驱动家族层 + profile 层 + board 层”，公共绘图、文字、图片和注册逻辑集中在 `src/` 与 `include/`，驱动按家族或独立控制器组织。

## English summary

This report captures the delivered TFTDriver refactor: repository layout, CMake/SDCC/stcgal entry points, full legacy panel macro mapping, font and picture conversion tools, bilingual documentation, examples, and verification status. The implementation follows a shared core, driver-family, profile, and board-layer design.

## 参数/接口/命令

### 新增文件列表

- 根目录入口：`README.md`、`README_en.md`、`CMakeLists.txt`、`CMakePresets.json`、`.gitignore`、`requirements.txt`、`fonttool.py`、`pictool.py`、`flash.py`
- CMake 与 MCU：`cmake/toolchain-sdcc.cmake`、`cmake/functions.cmake`、`cmake/mcu/stc89c52.cmake`、`cmake/mcu/stc89c516rd.cmake`、`cmake/mcu/stc12c5a60s2.cmake`、`cmake/mcu/stc15w4k32s4.cmake`、`cmake/mcu/stc8h8k64u.cmake`
- board 层：`boards/board_select.h`、`boards/generic_51_parallel8.h`、`boards/puzhong_a5_parallel8.h`
- 公共 API 与实现：`include/tft_types.h`、`include/tft_color.h`、`include/tft_config.h`、`include/tft_bus.h`、`include/tft_gfx.h`、`include/tft_text.h`、`include/tft_image.h`、`include/tft_registry.h`、`include/tftlcd.h`、`src/tft_bus_8080_8bit.c`、`src/tft_bus_8080_16bit.c`、`src/tft_gfx.c`、`src/tft_text.c`、`src/tft_image.c`、`src/tft_font_ascii_clean.c`、`src/tft_registry.c`
- 驱动公共层与家族层：`drivers/common/**`、`drivers/ili9225/**`、`drivers/ili9341/**`、`drivers/st7775/**`、`drivers/r61503/**`、`drivers/st7781r/**`、`drivers/r61509v/**`、`drivers/ili9325d/**`、`drivers/hx8309/**`、`drivers/st7789s/**`、`drivers/ssd1297/**`、`drivers/hx8340b/**`、`drivers/hx8357a/**`、`drivers/s6d0144/**`
- profile 层：`profiles/panel/*.h` 覆盖全部旧型号入口，`profiles/orientation/portrait.h`、`profiles/orientation/landscape.h`、`profiles/legacy/tft_legacy_select.h`
- 字体工具：`font/CMakeLists.txt`、`font/README.md`、`font/cli.py`、`font/font_conv.py`、`font/font_pack.py`、`font/presets/*.json`、`font/templates/*.j2`、`font/samples/*.txt`
- 图片工具：`picture/CMakeLists.txt`、`picture/README.md`、`picture/cli.py`、`picture/pic_conv.py`、`picture/pic_pack.py`、`picture/presets/*.json`、`picture/templates/*.j2`、`picture/samples/*.bmp`
- 示例与公共恢复代码：`examples/basic/*/main.c`、`examples/widget/*/main.c`、`examples/app/*/main.c`、`examples/common/support/*`、`examples/common/peripherals/*`、`examples/common/widgets/*`
- 文档：`doc/index.md`、`doc/architecture.md`、`doc/drivers_and_profiles.md`、`doc/build_and_flash.md`、`doc/memory_model.md`、`doc/font_tool.md`、`doc/picture_tool.md`、`doc/examples.md`、`doc/porting_and_boards.md`、`doc/delivery_report.md`
- 辅助工具与产物目录：`tools/flash_stcgal.ps1`、`tools/pack_hex.ps1`、`tools/env_check.py`、`tools/gen_assets.ps1`、`generated/fonts/`、`generated/pictures/`

### 修改文件列表

- `examples/common/peripherals/legacy_touch.c`：将触摸坐标状态 `xpt_xy` 放入 `TFT_XDATA`，减轻 small model 内部 RAM 压力。
- `examples/common/peripherals/touch.h`：同步 `xpt_xy` 的 `extern TFT_XDATA` 声明。
- `examples/common/peripherals/tft_touch_legacy.c`：补充 SDCC 位定义包装说明，并触发被包含恢复源码的重编译。
- `examples/app/temp_monitor/main.c`：补充 `<stdio.h>`，让恢复源码中的 `printf` 按 SDCC 正确原型编译。
- `examples/common/support/uart.h`、`examples/common/support/tft_uart.c`：新增 `putchar`，将 SDCC `printf` 输出重定向到 UART。
- `flash.py`：`--dry-run` 允许在未安装 `stcgal` 时完成命令层参数拼装验证。
- `.gitignore`：新增 `.work/`、`__pycache__/`、`*.pyc` 等本地缓存忽略项。
- `doc/build_and_flash.md`：补充 `--dry-run` 不依赖本机 `stcgal` 的说明。

### 兼容映射表

| 旧宏入口 | 新驱动 | 新 profile |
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

### 已执行验证

- `cmake --build --preset stc89c52-text-portrait`：通过，生成并打包 HEX。
- `cmake --build --preset stc89c516rd-button-led`：通过，生成并打包 HEX。
- `cmake --build --preset stc89c516rd-bmp-show`：通过，生成并打包 HEX。
- `cmake --build --preset stc12c5a60s2-temp-monitor`：通过，生成并打包 HEX。
- `cmake --build --preset stc12c5a60s2-adc-collector`：通过，生成并打包 HEX。
- `cmake --build --preset assets-only`：通过，默认最终输出到 `generated/fonts` 与 `generated/pictures`。
- `python fonttool.py --help`、`python pictool.py --help`、`python flash.py --help`：通过。
- `python flash.py ... --dry-run`：通过，在未安装 `stcgal` 时可验证参数拼装。
- `python tools/env_check.py`：Python、CMake、SDCC、packihx、Pillow 可用；Jinja2 与 stcgal 在当前环境未安装。
- `doc/*.md` 双语模板检查：通过。

## 限制与边界

- 当前驱动层已经覆盖全部旧宏入口和目录结构，但部分控制器初始化序列仍是公共最小初始化与 descriptor/profile 迁移，尚未完成所有恢复源码初始化表逐项归位。
- shared `8080` backend 已覆盖 8-bit 与 split-16 路线；HX8309 已按旧资料证据收敛到 `parallel8080-16 / TFT_BUS_PORT_SPLIT_16`，其余 split-16 控制器仍需更多实机验证。
- 字体工具使用 Pillow 仅做 TTF/OTF 加载与栅格化，最终交付为项目自定义 `.h + .c` 字模、metrics 与 bitmap，不依赖 Pillow bitmap font 作为最终格式。
- 图片工具支持 `--format rgb565|mono1|gray4|gray8`、`--byte-order le|be`、`--dither none|fs`、`--transparent-color`；透明色只生成 key metadata，绘制函数按 key 跳过像素，不生成 alpha buffer。
- 默认最终生成产物只写入根目录 `generated/fonts` 和 `generated/pictures`；`font/generated` 与 `picture/generated` 仅用于 manifest、预览图和调试缓存。

## 示例

```powershell
cmake --preset stc89c52-text-portrait
cmake --build --preset stc89c52-text-portrait
cmake --build --preset assets-only
python .\fonttool.py --preset ascii_8x16 --name demo_ascii_8x16
python .\pictool.py --preset rgb565_240x320 --input .\picture\samples\picture_56.bmp --name demo_picture_56
python .\flash.py --port COM3 --protocol stc12 --baud 115200 --handshake 2400 --firmware .\build\stc12c5a60s2-temp-monitor\packed\tft_example_app_temp_monitor.hex --dry-run
```

## TODO / Not covered yet

- 未进行真实 TFT 面板、电阻触摸、DS18B20、XPT2046、串口下载硬件验证。
- 未用真实硬件覆盖 `stc89/stc89a/stc12a/stc12b/stc12/stc15a/stc15/stc8/stc8d/stc8g/usb15` 全协议矩阵。
- 未逐个驱动、逐个旧宏入口构建全部 example 笛卡尔组合；当前验证集中在首批 preset。
- 未完全清理恢复源码中的历史编码注释和 widget 警告；保留原行为优先，避免在无硬件阶段重写逻辑。
- 未对 generated 资源文件添加机械注释，避免污染自动生成数据。
