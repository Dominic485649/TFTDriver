# Font Tool

## 中文概述

字体工具把 `TTF/OTF/TTC` 输入转换成项目自定义的 `.h + .c` 字模文件，内容包含 `codepoints / glyph table / metrics / bitmap data`。  
Pillow 只用于加载字体与栅格化，不作为最终交付格式。

## English summary

The font tool converts `TTF/OTF/TTC` input files into project-specific `.h + .c` font assets containing `codepoints / glyph table / metrics / bitmap data`.  
Pillow is only used for loading and rasterization, never as the final delivery format.

## 参数/接口/命令

- 主入口：`python .\fonttool.py ...`
- 常用参数：
  - `--font`
  - `--preset`
  - `--name`
  - `--size`
  - `--chars-file`
  - `--unicode-range`
  - `--bpp`
  - `--output-dir`
  - `--module-cache-dir`
- 默认最终输出目录：`generated/fonts`
- 模块缓存目录：`font/generated`

## 限制与边界

- 默认不会导出全量 Unicode，必须显式给出子集
- 当前运行时 UTF-8 解码只覆盖 BMP 范围
- 内置 ASCII 字体仍保留 legacy 兼容路径；新生成字体优先走 `tft_font_t` / `tft_glyph_t`

## 示例

```powershell
python .\fonttool.py --preset ascii_8x16 --name demo_ascii_8x16
python .\fonttool.py --font C:\Windows\Fonts\msyh.ttc --size 16 --bpp 1 --chars-file .\font\samples\chars_demo_zh.txt --name demo_zh_16
python .\fonttool.py --font C:\Windows\Fonts\consola.ttf --size 18 --bpp 4 --unicode-range U+0020-007E --unicode-range U+2500-257F --name demo_box
```

## TODO / Not covered yet

- 未加入 kerning 与 ligature 处理
- 未加入多字库自动分页或银行切换策略
