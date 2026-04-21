# TFTDriver

[中文快速入口](README.md) | [Documentation Index](doc/index.md)

## English summary

The Chinese [README.md](README.md) is the primary project homepage.

`TFTDriver` is a public source repository that rewrites and reorganizes the legacy Puzhong TFT driver package into a maintainable `SDCC + CMake + stcgal` workflow.

Important notes:

- The repository keeps the original evidence package as `TFT.zip` in the repository root
- The code was rewritten by Codex from legacy sources and is not guaranteed to work in every setup
- Only the `HX8309` route has targeted hardware bring-up convergence at this stage
- Other controllers are included, but should not be treated as hardware-validated yet
- The project uses `PolyForm Noncommercial 1.0.0`, so it is source-available but not OSI open source

## Quick build

```powershell
cmake --preset stc89c52-text-portrait
cmake --build --preset stc89c52-text-portrait
cmake --preset assets-only
cmake --build --preset assets-only
```

## Root tools

```powershell
python .\fonttool.py --help
python .\pictool.py --help
python .\flash.py --help
```

## Compatibility summary

- `TFT22_ILI9225B` / `TFT20_ILI9225` / `TFT20_ILI9225C` -> `ili9225` family
- `TFT22_ILI9340` / `TFT20_ILI9341` -> `ili9341` family
- `TFT20_ST7775R` / `TFT20_ST7775RV` -> `st7775` family
- `TFT22_R61503B` / `TFT20_R61503U` -> `r61503` family
- The remaining legacy entries map to standalone drivers; see [doc/drivers_and_profiles.md](doc/drivers_and_profiles.md)

## Documentation

- [Architecture](doc/architecture.md)
- [Drivers and Profiles](doc/drivers_and_profiles.md)
- [Build and Flash](doc/build_and_flash.md)
- [Memory Model](doc/memory_model.md)
- [Font Tool](doc/font_tool.md)
- [Picture Tool](doc/picture_tool.md)
- [Examples](doc/examples.md)
- [Boards and Porting](doc/porting_and_boards.md)
