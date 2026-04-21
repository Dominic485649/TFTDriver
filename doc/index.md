# Documentation Index

## 中文概述

`doc/` 目录提供 `TFTDriver` 的详细双语文档。每份文档都遵循统一模板：中文概述、English summary、参数/接口/命令、限制与边界、示例、TODO / Not covered yet。

## English summary

The `doc/` directory contains the detailed bilingual documentation for `TFTDriver`. Every document follows the same template: Chinese overview, English summary, parameters/interfaces/commands, limits and boundaries, examples, and TODO / Not covered yet.

## 参数/接口/命令

- [architecture.md](architecture.md): 架构分层、公共层、驱动家族层、profile 层、board 层
- [drivers_and_profiles.md](drivers_and_profiles.md): 全部 legacy 宏入口与新驱动/profile 映射
- [build_and_flash.md](build_and_flash.md): CMake、SDCC、stcgal、`flash.py`
- [memory_model.md](memory_model.md): SDCC MCS-51 内存模型与存储约定
- [font_tool.md](font_tool.md): 字体工具和输出格式
- [picture_tool.md](picture_tool.md): 图片工具和输出格式
- [examples.md](examples.md): 示例组织与默认选择
- [porting_and_boards.md](porting_and_boards.md): 板级层、MCU 层和扩展点
- [delivery_report.md](delivery_report.md): 本轮交付清单、兼容映射、验证结果与未覆盖项

## 限制与边界

- 文档会明确区分“恢复源码真实继承”“仓库新设计新增”“尚未硬件验证”
- 文档中的烧录协议矩阵描述 `flash.py` 支持范围与上游 `stcgal` 支持范围，不等同于全部已经完成硬件验证

## 示例

```powershell
start .\README.md
start .\README_en.md
start .\doc\build_and_flash.md
```

## TODO / Not covered yet

- 未来可补充更细的驱动迁移差异表
- 未来可补充每个 example 的屏幕截图与资源清单
