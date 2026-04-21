# Picture Tool

## 中文概述

图片工具把 `PNG / BMP / JPG` 输入转换成项目自定义的 `.h + .c` 图片资源，并输出 `tft_image_t` 所需 metadata。  
最终默认只把可编译产物写到根目录 `generated/pictures`。

## English summary

The picture tool converts `PNG / BMP / JPG` input files into project-specific `.h + .c` assets and emits the metadata needed by `tft_image_t`.  
By default, final compilable outputs only go into the root `generated/pictures` directory.

## 参数/接口/命令

- 主入口：`python .\pictool.py ...`
- 强制格式参数：
  - `--format rgb565|mono1|gray4|gray8`
  - `--byte-order le|be`
  - `--dither none|fs`
  - `--transparent-color #RRGGBB|RRGGBB`
- 其他常用参数：
  - `--size WIDTHxHEIGHT`
  - `--resize-mode none|fit|crop|stretch`
  - `--input`
  - `--name`
  - `--output-dir`
  - `--module-cache-dir`

## 限制与边界

- 透明色仅生成透明键 metadata，绘制时按 key 跳过像素，不生成 alpha buffer
- `rgb565` 支持 `le/be` 两种字节序
- `fs` 抖动优先覆盖 `mono1` 与 `gray4`，`rgb565` 当前不做额外误差扩散

## 示例

```powershell
python .\pictool.py --input .\picture\samples\picture_56.bmp --name demo_rgb565 --format rgb565 --byte-order le
python .\pictool.py --input .\picture\samples\picture_56.bmp --name demo_mono --format mono1 --byte-order be --dither fs
python .\pictool.py --input .\picture\samples\picture_56.bmp --name demo_gray4 --format gray4 --dither fs --transparent-color FFFFFF
```

## TODO / Not covered yet

- 未加入压缩存储格式
- 未加入动画序列或 sprite sheet 导出
