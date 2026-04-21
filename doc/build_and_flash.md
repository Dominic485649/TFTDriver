# Build And Flash

## 中文概述

本仓库使用 `CMake + SDCC + stcgal`。`CMakePresets.json` 固化了首批常用 configure/build preset；个人本地覆盖应放在 `CMakeUserPresets.json`，不进入仓库。  
`flash.py` 与 `tools/flash_stcgal.ps1` 只做参数包装，底层协议能力以 `stcgal` 上游为准。

## English summary

The repository uses `CMake + SDCC + stcgal`. `CMakePresets.json` stores the common configure/build presets, while personal overrides should live in `CMakeUserPresets.json` and stay out of version control.  
`flash.py` and `tools/flash_stcgal.ps1` are thin wrappers; actual protocol support comes from upstream `stcgal`.

## 参数/接口/命令

- 常用 CMake cache 变量：
  - `TFT_MCU`
  - `TFT_BOARD`
  - `TFT_PANEL`
  - `TFT_ORIENTATION`
  - `TFT_EXAMPLE`
  - `TFT_MEMORY_MODEL`
- 常用 preset：
  - `stc89c52-text-portrait`
  - `stc89c516rd-button-led`
  - `stc89c516rd-bmp-show`
  - `stc12c5a60s2-temp-monitor`
  - `stc12c5a60s2-adc-collector`
  - `assets-only`
- 烧录入口：
  - `python .\flash.py --port COM3 --protocol stc89 --baud 115200 --handshake 2400 --firmware .\build\...\target.hex`
  - `.\tools\flash_stcgal.ps1 -Port COM3 -Protocol stc89 -Baud 115200 -Handshake 2400 -Firmware .\build\...\target.hex`
  - `--dry-run` 只验证参数拼装，不要求本机已经安装 `stcgal`

### stcgal 协议矩阵

| 协议名 | 目标 MCU 家族 | `flash.py` 直接支持 | stcgal 上游支持依据 | 本仓库命令层验证状态 | 本仓库硬件验证状态 |
| --- | --- | --- | --- | --- | --- |
| `stc89` | `STC89` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |
| `stc89a` | `STC89A` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |
| `stc12a` | `STC12A` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |
| `stc12b` | `STC12B` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |
| `stc12` | `STC12` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |
| `stc15a` | `STC15A` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |
| `stc15` | `STC15` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |
| `stc8` | `STC8` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |
| `stc8d` | `STC8D` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |
| `stc8g` | `STC8G` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |
| `usb15` | `STC15 USB ISP` | Yes | Upstream `stcgal/frontend.py` protocol choices | Wrapped in CLI, help path covered | Not covered yet |

## 限制与边界

- “命令层验证”指 wrapper 参数枚举、参数透传和帮助输出可用
- “硬件验证”指实际串口或 USB ISP 下载成功；当前文档默认不把上游支持写成仓库硬件已验证
- `assets-only` 只验证资源转换 target，不代表 MCU 固件构建完成

## 示例

```powershell
cmake --preset stc89c52-text-portrait
cmake --build --preset stc89c52-text-portrait
cmake --preset assets-only
cmake --build --preset assets-only
python .\flash.py --port COM4 --protocol stc12 --baud 115200 --handshake 2400 --firmware .\build\stc89c52-text-portrait\packed\tft_example_basic_text_portrait.hex --dry-run
```

## TODO / Not covered yet

- 未完成真实串口硬件下载验证矩阵
- 未补充全部 `stcgal` 版本差异说明
