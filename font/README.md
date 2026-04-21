# Font Tool

## 中文概述

`fonttool.py` 用于把 `TTF/OTF` 字体转换成 `TFTDriver` 可直接编译的 `.h + .c` 字模文件。  
Pillow 只负责加载与栅格化字体；最终交付始终是项目自定义的 `glyph table + metrics + bitmap data`，不会依赖 Pillow 的内部 bitmap font 格式。

## English summary

`fonttool.py` converts `TTF/OTF` fonts into `.h + .c` assets that can be compiled directly by `TFTDriver`.  
Pillow is only used for font loading and rasterization; the final artifact is always the project's custom glyph/metrics/bitmap format.

## 参数/接口/命令

```powershell
python .\fonttool.py --preset ascii_8x16 --name demo_ascii_8x16
python .\fonttool.py --font C:\Windows\Fonts\msyh.ttc --size 16 --bpp 4 --chars-file .\font\samples\chars_demo_zh.txt --name demo_zh
python .\fonttool.py --font C:\Windows\Fonts\consola.ttf --size 18 --unicode-range U+0020-007E --unicode-range U+4E00-4E5F --name mixed_subset
```

- `--font`: 输入字体文件，支持 `TTF/OTF/TTC`
- `--preset`: 读取 `font/presets/*.json`
- `--size`: 字号像素高度
- `--chars-file`: 字符集合文件
- `--unicode-range`: Unicode 范围，例如 `U+4E00-9FFF`
- `--bpp`: 输出位深，支持 `1/2/4/8`
- `--output-dir`: 最终 `.h + .c` 输出目录，默认根目录 `generated/fonts`
- `--module-cache-dir`: 模块内缓存目录，默认 `font/generated`

## 限制与边界

- 默认不导出全量 Unicode，必须通过 `chars file` 或 `unicode range` 指定子集
- 当前 UTF-8 解码和 `tft_font_t` 运行时只覆盖 BMP 范围 `U+0000..U+FFFF`
- 如果系统未安装 `Jinja2`，工具会回退到内置模板渲染逻辑

## 示例

- `font/presets/ascii_8x16.json`: ASCII 8x16 示例
- `font/presets/gb2312_16.json`: 常用中文子集示例
- `font/presets/unicode_subset.json`: 混合 Unicode 子集示例

## TODO / Not covered yet

- 未加入 kerning 信息
- 未加入超大字库的分页输出
- 未对所有 Windows 字体文件做兼容性验证
