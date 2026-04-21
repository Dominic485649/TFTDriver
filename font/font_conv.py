"""字体加载、字符收集与位图栅格化实现。"""

from __future__ import annotations

import json
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

WINDOWS_FONT_CANDIDATES = (
    "C:/Windows/Fonts/consola.ttf",
    "C:/Windows/Fonts/arial.ttf",
    "C:/Windows/Fonts/msyh.ttc",
    "C:/Windows/Fonts/simhei.ttf",
)


def _repo_root() -> Path:
    """返回仓库根目录。"""
    return Path(__file__).resolve().parents[1]


def resolve_path(path_value: str | None, base_dir: Path | None = None) -> Path | None:
    """把相对路径解析成绝对路径。"""
    if not path_value:
        return None
    candidate = Path(path_value)
    if candidate.is_absolute():
        return candidate
    if base_dir is not None:
        base_candidate = (base_dir / candidate).resolve()
        if base_candidate.exists():
            return base_candidate
    return (_repo_root() / candidate).resolve()


def resolve_font_path(font_value: str | None) -> Path:
    """定位输入字体文件。"""
    if font_value:
        font_path = resolve_path(font_value)
        if not font_path or not font_path.exists():
            raise SystemExit(f"Font file not found: {font_value}")
        return font_path

    for candidate in WINDOWS_FONT_CANDIDATES:
        path = Path(candidate)
        if path.exists():
            return path
    raise SystemExit("No input font specified and no common Windows font was found.")


def load_chars_file(chars_file: str | None) -> list[int]:
    """从字符文件读取码点集合。"""
    if not chars_file:
        return []
    chars_path = resolve_path(chars_file)
    if not chars_path or not chars_path.exists():
        raise SystemExit(f"Characters file not found: {chars_file}")
    return [ord(character) for character in chars_path.read_text(encoding="utf-8") if not character.isspace()]


def parse_unicode_range(range_value: str) -> list[int]:
    """解析单个 Unicode 范围。"""
    normalized = range_value.strip().upper().replace("U+", "")
    if "-" in normalized:
        start_text, end_text = normalized.split("-", 1)
        start_value = int(start_text, 16)
        end_value = int(end_text, 16)
        if end_value < start_value:
            raise SystemExit(f"Invalid unicode range: {range_value}")
        return list(range(start_value, end_value + 1))
    return [int(normalized, 16)]


def collect_codepoints(config: dict) -> list[int]:
    """收集并去重要导出的码点。"""
    codepoints: list[int] = []
    seen: set[int] = set()

    for codepoint in load_chars_file(config.get("chars_file")):
        if codepoint not in seen:
            seen.add(codepoint)
            codepoints.append(codepoint)

    for range_value in config.get("unicode_ranges", []):
        for codepoint in parse_unicode_range(range_value):
            if codepoint not in seen:
                seen.add(codepoint)
                codepoints.append(codepoint)

    if not codepoints:
        for codepoint in range(0x20, 0x7F):
            codepoints.append(codepoint)
    return codepoints


def quantize_alpha(alpha_value: int, bits_per_pixel: int) -> int:
    """把 8 位灰度量化到目标位深。"""
    levels = (1 << bits_per_pixel) - 1
    return int(round((alpha_value / 255.0) * levels))


def pack_values(values: list[int], bits_per_pixel: int) -> list[int]:
    """把位图像素按目标位深打包。"""
    if bits_per_pixel == 8:
        return values

    packed: list[int] = []
    current_byte = 0
    filled_bits = 0
    mask = (1 << bits_per_pixel) - 1

    for value in values:
        current_byte = (current_byte << bits_per_pixel) | (value & mask)
        filled_bits += bits_per_pixel
        if filled_bits == 8:
            packed.append(current_byte)
            current_byte = 0
            filled_bits = 0

    if filled_bits != 0:
        current_byte <<= 8 - filled_bits
        packed.append(current_byte)
    return packed


def rasterize_glyph(font: ImageFont.FreeTypeFont, codepoint: int, bits_per_pixel: int) -> dict:
    """把单个码点栅格化成紧凑位图和基础 metrics。"""
    character = chr(codepoint)
    bbox = font.getbbox(character)
    advance = int(round(font.getlength(character)))

    if bbox is None:
        return {
            "codepoint": codepoint,
            "width": 0,
            "height": 0,
            "advance_x": max(1, advance),
            "bearing_x": 0,
            "bearing_y": 0,
            "bitmap": [],
        }

    left, top, right, bottom = bbox
    width = max(0, right - left)
    height = max(0, bottom - top)

    if width == 0 or height == 0:
        return {
            "codepoint": codepoint,
            "width": 0,
            "height": 0,
            "advance_x": max(1, advance),
            "bearing_x": 0,
            "bearing_y": 0,
            "bitmap": [],
        }

    image = Image.new("L", (width, height), 0)
    draw = ImageDraw.Draw(image)
    draw.text((-left, -top), character, fill=255, font=font)
    raw_pixels = [quantize_alpha(value, bits_per_pixel) for value in image.getdata()]

    return {
        "codepoint": codepoint,
        "width": width,
        "height": height,
        "advance_x": max(1, advance),
        "bearing_x": 0,
        "bearing_y": 0,
        "bitmap": pack_values(raw_pixels, bits_per_pixel),
        "preview": image,
    }


def build_preview(glyphs: list[dict], pixel_size: int) -> Image.Image:
    """生成一个预览图，便于检查导出结果。"""
    preview = Image.new("L", (max(1, len(glyphs) * pixel_size), max(1, pixel_size)), 255)
    cursor_x = 0

    for glyph in glyphs:
        image = glyph.get("preview")
        if image is not None:
            preview.paste(image, (cursor_x, 0))
        cursor_x += max(1, glyph["advance_x"])
    return preview


def convert_font(config: dict) -> dict:
    """执行字体转换并返回可打包的数据集。"""
    preset_base = Path(config["_preset_path"]).resolve().parent if config.get("_preset_path") else _repo_root()
    font_path = resolve_font_path(config.get("font"))
    chars_file = config.get("chars_file")
    if chars_file:
        config["chars_file"] = str(resolve_path(chars_file, preset_base))

    font = ImageFont.truetype(str(font_path), size=int(config["size"]))
    codepoints = collect_codepoints(config)
    glyphs: list[dict] = []
    bitmap_data: list[int] = []
    bitmap_offset = 0

    for codepoint in codepoints:
        glyph = rasterize_glyph(font, codepoint, int(config["bpp"]))
        glyph["bitmap_offset"] = bitmap_offset
        bitmap_offset += len(glyph["bitmap"])
        bitmap_data.extend(glyph["bitmap"])
        glyphs.append(glyph)

    return {
        "name": config["name"],
        "font_path": str(font_path),
        "pixel_size": int(config["size"]),
        "bits_per_pixel": int(config["bpp"]),
        "line_height": int(config["size"]),
        "codepoints": codepoints,
        "glyphs": glyphs,
        "bitmap_data": bitmap_data,
        "preview_image": build_preview(glyphs, int(config["size"])),
        "config": json.loads(json.dumps(config)),
    }
