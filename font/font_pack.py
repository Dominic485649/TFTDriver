"""字体导出打包逻辑。"""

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
        sanitized = f"font_{sanitized}"
    return sanitized or "generated_font"


def format_u8_array(values: list[int], values_per_line: int = 12) -> str:
    """把字节列表格式化成 C 数组文本。"""
    lines = []
    for index in range(0, len(values), values_per_line):
        chunk = values[index : index + values_per_line]
        lines.append(", ".join(f"0x{value:02X}" for value in chunk))
    return ",\n    ".join(lines) if lines else "0x00"


def format_u16_array(values: list[int], values_per_line: int = 8) -> str:
    """把 16 位列表格式化成 C 数组文本。"""
    lines = []
    for index in range(0, len(values), values_per_line):
        chunk = values[index : index + values_per_line]
        lines.append(", ".join(f"0x{value:04X}" for value in chunk))
    return ",\n    ".join(lines) if lines else "0x0000"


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

#include "tft_text.h"

extern const tft_u16_t TFT_CODE {context['identifier']}_codepoints[{context['glyph_count']}];
extern const tft_glyph_t {context['identifier']}_glyphs[{context['glyph_count']}];
extern const tft_u8_t TFT_CODE {context['identifier']}_bitmap[{context['bitmap_length']}];
extern const tft_font_t {context['identifier']};

#endif
"""


def build_source(context: dict) -> str:
    """在无 Jinja2 时生成源文件。"""
    return f"""#include "{context['header_name']}"

const tft_u16_t TFT_CODE {context['identifier']}_codepoints[{context['glyph_count']}] = {{
    {context['codepoints_text']}
}};

const tft_glyph_t {context['identifier']}_glyphs[{context['glyph_count']}] = {{
{context['glyph_rows']}
}};

const tft_u8_t TFT_CODE {context['identifier']}_bitmap[{context['bitmap_length']}] = {{
    {context['bitmap_text']}
}};

const tft_font_t {context['identifier']} = {{
    "{context['symbol_name']}",
    {context['pixel_size']}U,
    {context['bits_per_pixel']}U,
    0U,
    0U,
    {context['line_height']}U,
    {context['glyph_count']}U,
    {context['identifier']}_codepoints,
    {context['identifier']}_glyphs,
    {context['identifier']}_bitmap
}};
"""


def write_font_artifacts(font_data: dict, config: dict) -> dict:
    """把字体数据写成 .h/.c/manifest/preview。"""
    repo_root = Path(__file__).resolve().parents[1]
    output_dir = (repo_root / config.get("output_dir", "generated/fonts")).resolve()
    cache_dir = (repo_root / config.get("module_cache_dir", "font/generated")).resolve()
    header_template = (repo_root / config.get("header_template", "font/templates/font_header.j2")).resolve()
    source_template = (repo_root / config.get("source_template", "font/templates/font_source.j2")).resolve()

    output_dir.mkdir(parents=True, exist_ok=True)
    cache_dir.mkdir(parents=True, exist_ok=True)

    identifier = sanitize_identifier(font_data["name"])
    header_name = f"{identifier}.h"
    source_name = f"{identifier}.c"

    glyph_rows = []
    for glyph in font_data["glyphs"]:
        glyph_rows.append(
            "    { 0x%04X, 0x%04X, %uU, %uU, %uU, %d, %d }"
            % (
                glyph["codepoint"],
                glyph["bitmap_offset"],
                glyph["width"],
                glyph["height"],
                glyph["advance_x"],
                glyph["bearing_x"],
                glyph["bearing_y"],
            )
        )

    context = {
        "guard": f"{identifier.upper()}_H",
        "identifier": identifier,
        "header_name": header_name,
        "symbol_name": font_data["name"],
        "pixel_size": font_data["pixel_size"],
        "bits_per_pixel": font_data["bits_per_pixel"],
        "line_height": font_data["line_height"],
        "glyph_count": len(font_data["glyphs"]),
        "bitmap_length": max(1, len(font_data["bitmap_data"])),
        "codepoints_text": format_u16_array(font_data["codepoints"]),
        "glyph_rows": ",\n".join(glyph_rows) if glyph_rows else "    { 0x0000, 0x0000, 0U, 0U, 0U, 0, 0 }",
        "bitmap_text": format_u8_array(font_data["bitmap_data"]),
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
    manifest_path.write_text(json.dumps(font_data, ensure_ascii=False, indent=2, default=str), encoding="utf-8")

    outputs = {
        "header": str(header_path),
        "source": str(source_path),
        "manifest": str(manifest_path),
    }

    if config.get("preview_png"):
        preview_path = cache_dir / f"{identifier}.png"
        font_data["preview_image"].save(preview_path)
        outputs["preview"] = str(preview_path)

    return outputs
