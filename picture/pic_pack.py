"""图片导出打包逻辑。"""

from __future__ import annotations

import json
import re
from pathlib import Path

try:
    from jinja2 import Environment, FileSystemLoader
except ImportError:  # pragma: no cover - fallback path is used when Jinja2 is missing
    Environment = None
    FileSystemLoader = None


def sanitize_identifier(name: str) -> str:
    """把任意名称转成 C 标识符。"""
    sanitized = re.sub(r"[^0-9A-Za-z_]", "_", name)
    if sanitized and sanitized[0].isdigit():
        sanitized = f"image_{sanitized}"
    return sanitized or "generated_image"


def format_u8_array(values: list[int], values_per_line: int = 12) -> str:
    """把字节列表格式化成 C 数组文本。"""
    lines = []
    for index in range(0, len(values), values_per_line):
        chunk = values[index : index + values_per_line]
        lines.append(", ".join(f"0x{value:02X}" for value in chunk))
    return ",\n    ".join(lines) if lines else "0x00"


def render_with_template(template_path: Path, context: dict) -> str:
    """优先使用 Jinja2 模板渲染输出。"""
    if Environment is None or FileSystemLoader is None:
        raise RuntimeError("Jinja2 unavailable")

    environment = Environment(loader=FileSystemLoader(str(template_path.parent)))
    template = environment.get_template(template_path.name)
    return template.render(**context)


def build_header(context: dict) -> str:
    """在无 Jinja2 时生成头文件。"""
    return f"""#ifndef {context['guard']}
#define {context['guard']}

#include "tft_image.h"

extern const tft_u8_t TFT_CODE {context['identifier']}_data[{context['data_length']}];
extern const tft_image_t {context['identifier']};

#endif
"""


def build_source(context: dict) -> str:
    """在无 Jinja2 时生成源文件。"""
    return f"""#include "{context['header_name']}"

const tft_u8_t TFT_CODE {context['identifier']}_data[{context['data_length']}] = {{
    {context['data_text']}
}};

const tft_image_t {context['identifier']} = {{
    "{context['symbol_name']}",
    {context['width']}U,
    {context['height']}U,
    {context['format_enum']},
    {context['byte_order_enum']},
    {context['has_transparent_key']},
    0x{context['transparent_key']:04X}U,
    {context['identifier']}_data
}};
"""


def write_picture_artifacts(picture_data: dict, config: dict) -> dict:
    """把图片数据写成 .h/.c/manifest/preview。"""
    repo_root = Path(__file__).resolve().parents[1]
    output_dir = (repo_root / config.get("output_dir", "generated/pictures")).resolve()
    cache_dir = (repo_root / config.get("module_cache_dir", "picture/generated")).resolve()
    header_template = (repo_root / config.get("header_template", "picture/templates/image_header.j2")).resolve()
    source_template = (repo_root / config.get("source_template", "picture/templates/image_source.j2")).resolve()

    output_dir.mkdir(parents=True, exist_ok=True)
    cache_dir.mkdir(parents=True, exist_ok=True)

    identifier = sanitize_identifier(picture_data["name"])
    header_name = f"{identifier}.h"
    source_name = f"{identifier}.c"

    format_map = {
        "rgb565": "TFT_IMAGE_FORMAT_RGB565",
        "mono1": "TFT_IMAGE_FORMAT_MONO1",
        "gray4": "TFT_IMAGE_FORMAT_GRAY4",
        "gray8": "TFT_IMAGE_FORMAT_GRAY8",
    }
    byte_order_map = {
        "le": "TFT_BYTE_ORDER_LE",
        "be": "TFT_BYTE_ORDER_BE",
    }

    context = {
        "guard": f"{identifier.upper()}_H",
        "identifier": identifier,
        "header_name": header_name,
        "symbol_name": picture_data["name"],
        "width": picture_data["width"],
        "height": picture_data["height"],
        "format_enum": format_map[picture_data["format"]],
        "byte_order_enum": byte_order_map[picture_data["byte_order"]],
        "has_transparent_key": "TFT_TRUE" if picture_data["has_transparent_key"] else "TFT_FALSE",
        "transparent_key": picture_data["transparent_key"],
        "data_length": max(1, len(picture_data["data"])),
        "data_text": format_u8_array(picture_data["data"]),
    }

    try:
        header_text = render_with_template(header_template, context)
        source_text = render_with_template(source_template, context)
    except RuntimeError:
        header_text = build_header(context)
        source_text = build_source(context)

    header_path = output_dir / header_name
    source_path = output_dir / source_name
    header_path.write_text(header_text, encoding="utf-8")
    source_path.write_text(source_text, encoding="utf-8")

    manifest_path = cache_dir / f"{identifier}.json"
    manifest_path.write_text(json.dumps(picture_data, ensure_ascii=False, indent=2, default=str), encoding="utf-8")

    outputs = {
        "header": str(header_path),
        "source": str(source_path),
        "manifest": str(manifest_path),
    }

    if config.get("preview_png"):
        preview_path = cache_dir / f"{identifier}.png"
        picture_data["preview_image"].save(preview_path)
        outputs["preview"] = str(preview_path)

    return outputs
