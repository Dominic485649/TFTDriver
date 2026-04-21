# Picture Tool

## 中文概述

`pictool.py` 用于把 `PNG / BMP / JPG` 图片转换为 `TFTDriver` 可编译的 `.h + .c` 图片资源。  
最终产物默认写入根目录 `generated/pictures`；`picture/generated` 只用于缓存 manifest、预览图等中间结果。

## English summary

`pictool.py` converts `PNG / BMP / JPG` images into `.h + .c` assets that `TFTDriver` can compile directly.  
Final outputs go to `generated/pictures` by default, while `picture/generated` is only used for cache and previews.

## 参数/接口/命令

```powershell
python .\pictool.py --input .\picture\samples\picture_56.bmp --name demo_rgb565 --format rgb565
python .\pictool.py --input .\picture\samples\picture_56.bmp --name demo_gray4 --format gray4 --dither fs
python .\pictool.py --input .\picture\samples\picture_56.bmp --name demo_mono --format mono1 --byte-order be --transparent-color FFFFFF
```

- `--format rgb565|mono1|gray4|gray8`
- `--byte-order le|be`
- `--dither none|fs`
- `--transparent-color #RRGGBB|RRGGBB`
- `--size WIDTHxHEIGHT`
- `--resize-mode none|fit|crop|stretch`
- `--output-dir`: 最终输出目录，默认根目录 `generated/pictures`
- `--module-cache-dir`: 模块内缓存目录，默认 `picture/generated`

## 限制与边界

- 当前透明色使用 `RGB565 key` 跳色，不生成 alpha buffer
- `fs` 抖动主要针对 `mono1` 和 `gray4`，`rgb565` 默认不额外做误差扩散
- 大图资源建议通过 CMake target 或脚本提前离线生成

## 示例

- `picture/presets/rgb565_240x320.json`: RGB565 示例
- `picture/presets/mono_1bpp.json`: 单色位图示例
- `picture/presets/gray4.json`: 4-bit 灰度示例

## TODO / Not covered yet

- 未加入 RLE/压缩封装
- 未加入多帧动画资源打包
- 未对所有 JPG 颜色空间输入做硬件端显示验证
