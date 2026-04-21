"""图片工具命令行入口。"""

from __future__ import annotations

import argparse
import json
from pathlib import Path

from picture.pic_conv import convert_picture
from picture.pic_pack import write_picture_artifacts


def build_parser() -> argparse.ArgumentParser:
    """构建图片工具参数解析器。"""
    parser = argparse.ArgumentParser(description="Convert an image into TFTDriver .h/.c assets.")
    parser.add_argument("--preset", help="Preset name in picture/presets or a JSON path.")
    parser.add_argument("--input", help="Input PNG/BMP/JPG file.")
    parser.add_argument("--name", help="Output image symbol name.")
    parser.add_argument("--size", help="Target size in WIDTHxHEIGHT.")
    parser.add_argument("--resize-mode", choices=("none", "fit", "crop", "stretch"), help="Resize behavior.")
    parser.add_argument("--format", choices=("rgb565", "mono1", "gray4", "gray8"), help="Output pixel format.")
    parser.add_argument("--byte-order", choices=("le", "be"), help="RGB565 byte order.")
    parser.add_argument("--dither", choices=("none", "fs"), help="Dither mode.")
    parser.add_argument("--transparent-color", help="Transparent color key in #RRGGBB or RRGGBB.")
    parser.add_argument("--output-dir", default="generated/pictures", help="Final output directory for .h/.c.")
    parser.add_argument("--module-cache-dir", default="picture/generated", help="Module-local cache directory.")
    parser.add_argument("--header-template", default="picture/templates/image_header.j2", help="Header template path.")
    parser.add_argument("--source-template", default="picture/templates/image_source.j2", help="Source template path.")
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
        "input": args.input,
        "name": args.name,
        "size": args.size,
        "resize_mode": args.resize_mode,
        "format": args.format,
        "byte_order": args.byte_order,
        "dither": args.dither,
        "transparent_color": args.transparent_color,
        "output_dir": args.output_dir,
        "module_cache_dir": args.module_cache_dir,
        "header_template": args.header_template,
        "source_template": args.source_template,
        "preview_png": args.preview_png,
    }

    for key, value in overrides.items():
        if value is not None:
            config[key] = value

    if "input" not in config or not config["input"]:
        raise SystemExit("Input image is required. Pass --input or define it in the preset.")
    if "name" not in config or not config["name"]:
        raise SystemExit("Image name is required. Pass --name or define it in the preset.")
    if "format" not in config or not config["format"]:
        raise SystemExit("Image format is required. Pass --format or define it in the preset.")
    config.setdefault("byte_order", "le")
    config.setdefault("dither", "none")
    config.setdefault("resize_mode", "none")
    return config


def main(argv: list[str] | None = None) -> int:
    """执行图片转换流程。"""
    parser = build_parser()
    args = parser.parse_args(argv)
    config = merge_config(args)
    picture_data = convert_picture(config)
    outputs = write_picture_artifacts(picture_data, config)
    print(f"Generated image header: {outputs['header']}")
    print(f"Generated image source: {outputs['source']}")
    if "manifest" in outputs:
        print(f"Cache manifest: {outputs['manifest']}")
    if "preview" in outputs:
        print(f"Preview image: {outputs['preview']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
