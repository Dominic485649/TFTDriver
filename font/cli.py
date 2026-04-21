"""字体工具命令行入口。"""

from __future__ import annotations

import argparse
import json
from pathlib import Path

from font.font_conv import convert_font
from font.font_pack import write_font_artifacts


def build_parser() -> argparse.ArgumentParser:
    """构建字体工具参数解析器。"""
    parser = argparse.ArgumentParser(description="Convert a TTF/OTF font into TFTDriver .h/.c assets.")
    parser.add_argument("--preset", help="Preset name in font/presets or a JSON path.")
    parser.add_argument("--font", help="Input font file. If omitted, the tool auto-detects a common Windows font.")
    parser.add_argument("--name", help="Output font symbol name.")
    parser.add_argument("--size", type=int, help="Font pixel size.")
    parser.add_argument("--bpp", type=int, choices=(1, 2, 4, 8), help="Bitmap bits per pixel.")
    parser.add_argument("--chars-file", help="Text file that lists every character to export.")
    parser.add_argument("--unicode-range", action="append", default=[], help="Unicode range like U+0020-007E.")
    parser.add_argument("--output-dir", default="generated/fonts", help="Final output directory for .h/.c.")
    parser.add_argument("--module-cache-dir", default="font/generated", help="Module-local cache directory.")
    parser.add_argument("--header-template", default="font/templates/font_header.j2", help="Header template path.")
    parser.add_argument("--source-template", default="font/templates/font_source.j2", help="Source template path.")
    parser.add_argument("--preview-png", action="store_true", help="Write a preview PNG into the module cache.")
    return parser


def _resolve_preset_path(preset_value: str) -> Path:
    """把 preset 名称解析成实际 JSON 文件。"""
    candidate = Path(preset_value)
    if candidate.suffix.lower() == ".json" and candidate.exists():
        return candidate.resolve()
    return (Path(__file__).resolve().parent / "presets" / f"{preset_value}.json").resolve()


def load_preset(preset_value: str | None) -> dict:
    """加载 preset 配置。"""
    if not preset_value:
        return {}
    preset_path = _resolve_preset_path(preset_value)
    if not preset_path.exists():
        raise SystemExit(f"Preset not found: {preset_path}")
    data = json.loads(preset_path.read_text(encoding="utf-8"))
    data["_preset_path"] = str(preset_path)
    return data


def merge_config(args: argparse.Namespace) -> dict:
    """把 preset 和命令行参数合并成最终配置。"""
    preset_config = load_preset(args.preset)
    config = dict(preset_config)

    overrides = {
        "font": args.font,
        "name": args.name,
        "size": args.size,
        "bpp": args.bpp,
        "chars_file": args.chars_file,
        "unicode_ranges": args.unicode_range or preset_config.get("unicode_ranges", []),
        "output_dir": args.output_dir,
        "module_cache_dir": args.module_cache_dir,
        "header_template": args.header_template,
        "source_template": args.source_template,
        "preview_png": args.preview_png,
    }

    for key, value in overrides.items():
        if value not in (None, []):
            config[key] = value

    if "name" not in config or not config["name"]:
        raise SystemExit("Font name is required. Pass --name or define it in the preset.")
    if "size" not in config or not config["size"]:
        raise SystemExit("Font size is required. Pass --size or define it in the preset.")
    if "bpp" not in config or not config["bpp"]:
        raise SystemExit("Font bpp is required. Pass --bpp or define it in the preset.")
    return config


def main(argv: list[str] | None = None) -> int:
    """执行字体转换流程。"""
    parser = build_parser()
    args = parser.parse_args(argv)
    config = merge_config(args)
    font_data = convert_font(config)
    outputs = write_font_artifacts(font_data, config)
    print(f"Generated font header: {outputs['header']}")
    print(f"Generated font source: {outputs['source']}")
    if "manifest" in outputs:
        print(f"Cache manifest: {outputs['manifest']}")
    if "preview" in outputs:
        print(f"Preview image: {outputs['preview']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
