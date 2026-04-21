# Memory Model

## 中文概述

本仓库默认面向 `SDCC MCS-51 small` 模型设计，并把大资源尽量放到 `__code`。  
这是仓库新设计新增的约定，用于让字体、图片、查找表和初始化表不挤占宝贵的片内 RAM。

## English summary

The repository is designed around the `SDCC MCS-51 small` model by default, with large assets kept in `__code` whenever possible.  
This is a repository-level convention that keeps fonts, pictures, lookup tables, and initialization tables out of scarce on-chip RAM.

## 参数/接口/命令

### SDCC MCS-51 模型

| 模型 | 默认数据区倾向 | 适用场景 |
| --- | --- | --- |
| `small` | 片内 `__data` | 默认首选，适合无 framebuffer、离线资源在 `__code` 的项目 |
| `medium` | 片内 `__pdata` | 需要分页外部 RAM 但仍控制访问模式时 |
| `large` | `__xdata` | 可变数据明显增大时 |
| `huge` | 扩展 `__xdata`/大地址空间 | 特殊超大数据模型，首批工程默认不使用 |

### 存储类别使用约定

- `__data`：热路径小标量、ISR 共享状态、频繁访问的小 struct
- `__idata`：片内 RAM 中的次热点临时对象
- `__pdata`：分页外部数据，当前仓库只保留扩展点，不作为首批默认依赖
- `__xdata`：可变大缓冲或必须放外部 RAM 的数据
- `__code`：字体、图片、初始化表、查找表、常量字符串

### 各 example 默认内存模型

- `basic/text_portrait`: `small`
- `basic/text_landscape`: `small`
- `basic/hanzi_show`: `small`
- `basic/draw_2d`: `small`
- `basic/bmp_show`: `small`
- `basic/button_led`: `small`
- `widget/progressbar`: `small`
- `widget/edit`: `small`
- `widget/multiedit`: `small`
- `widget/button`: `small`
- `widget/graph`: `small`
- `app/temp_monitor`: `small`
- `app/adc_collector`: `small`

## 限制与边界

- 当前首批 preset 全部固定为 `TFT_MEMORY_MODEL=small`
- 如果后续某个 example 需要较大的可变缓冲，应先评估能否把资源改成 `__code` 常量，再考虑切换到 `medium/large`
- 字体和图片工具生成的 `.h + .c` 默认按常量资源方式使用，目标就是优先落在 `__code`

## 示例

```powershell
cmake -S . -B build/manual -DTFT_MEMORY_MODEL=large -DTFT_MCU=STC12C5A60S2 -DTFT_PANEL=TFT24_ST7781R -DTFT_EXAMPLE=app/temp_monitor
```

```c
static TFT_DATA unsigned char uart_state;
static TFT_XDATA unsigned char sample_buffer[256];
static const TFT_CODE unsigned char lookup_table[] = { 0x00, 0x01, 0x02 };
```

## TODO / Not covered yet

- 未对 `medium/large/huge` 做完整示例编译矩阵
- 未补充不同 SDCC 版本在 MCS-51 模型下的代码尺寸差异统计
