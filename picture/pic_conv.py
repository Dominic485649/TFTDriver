"""图片读取、缩放与像素格式转换实现。"""

from __future__ import annotations

import json
from pathlib import Path

from PIL import Image, ImageOps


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


def parse_size(size_value: str | None) -> tuple[int, int] | None:
    """解析 WIDTHxHEIGHT 形式的尺寸参数。"""
    if not size_value:
        return None
    width_text, height_text = size_value.lower().split("x", 1)
    return int(width_text), int(height_text)


def parse_transparent_color(color_value: str | None) -> tuple[int, int, int] | None:
    """解析透明色键。"""
    if not color_value:
        return None
    normalized = color_value.strip().replace("#", "")
    if len(normalized) != 6:
        raise SystemExit(f"Invalid transparent color: {color_value}")
    return tuple(int(normalized[index : index + 2], 16) for index in (0, 2, 4))


def resize_image(image: Image.Image, size: tuple[int, int] | None, resize_mode: str) -> Image.Image:
    """按指定策略调整图片尺寸。"""
    if size is None or resize_mode == "none":
        return image.copy()
    if resize_mode == "fit":
        return ImageOps.contain(image, size)
    if resize_mode == "crop":
        return ImageOps.fit(image, size)
    if resize_mode == "stretch":
        return image.resize(size)
    raise SystemExit(f"Unsupported resize mode: {resize_mode}")


def apply_gray4_dither(image: Image.Image) -> Image.Image:
    """对灰度图应用简单 Floyd-Steinberg 抖动。"""
    source = image.convert("L")
    output = source.copy()
    pixels = output.load()
    width, height = output.size

    for y in range(height):
        for x in range(width):
            old_value = pixels[x, y]
            new_value = round(old_value / 17.0) * 17
            error = old_value - new_value
            pixels[x, y] = int(max(0, min(255, new_value)))
            if x + 1 < width:
                pixels[x + 1, y] = int(max(0, min(255, pixels[x + 1, y] + error * 7 / 16)))
            if x > 0 and y + 1 < height:
                pixels[x - 1, y + 1] = int(max(0, min(255, pixels[x - 1, y + 1] + error * 3 / 16)))
            if y + 1 < height:
                pixels[x, y + 1] = int(max(0, min(255, pixels[x, y + 1] + error * 5 / 16)))
            if x + 1 < width and y + 1 < height:
                pixels[x + 1, y + 1] = int(max(0, min(255, pixels[x + 1, y + 1] + error * 1 / 16)))
    return output


def rgb_to_rgb565(red: int, green: int, blue: int) -> int:
    """把 24 位 RGB 转成 RGB565。"""
    return ((red >> 3) << 11) | ((green >> 2) << 5) | (blue >> 3)


def pack_bits(values: list[int], bits_per_pixel: int) -> list[int]:
    """把低位深像素打包成字节数组。"""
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


def encode_pixels(image: Image.Image, config: dict) -> tuple[list[int], int | None]:
    """按目标格式编码像素，并返回透明色键。"""
    byte_order = config.get("byte_order", "le")
    transparent_rgb = parse_transparent_color(config.get("transparent_color"))
    transparent_key = rgb_to_rgb565(*transparent_rgb) if transparent_rgb else None
    output_format = config["format"]

    if output_format == "rgb565":
        pixels: list[int] = []
        for red, green, blue in image.convert("RGB").getdata():
            rgb565 = rgb_to_rgb565(red, green, blue)
            if byte_order == "be":
                pixels.extend([(rgb565 >> 8) & 0xFF, rgb565 & 0xFF])
            else:
                pixels.extend([rgb565 & 0xFF, (rgb565 >> 8) & 0xFF])
        return pixels, transparent_key

    if output_format == "mono1":
        if config.get("dither") == "fs":
            monochrome = image.convert("1")
            values = [1 if value else 0 for value in monochrome.getdata()]
        else:
            grayscale = image.convert("L")
            values = [1 if value >= 128 else 0 for value in grayscale.getdata()]
        return pack_bits(values, 1), transparent_key

    if output_format == "gray4":
        grayscale = apply_gray4_dither(image) if config.get("dither") == "fs" else image.convert("L")
        values = [int(round(value / 17.0)) for value in grayscale.getdata()]
        return pack_bits(values, 4), transparent_key

    if output_format == "gray8":
        return list(image.convert("L").getdata()), transparent_key

    raise SystemExit(f"Unsupported format: {output_format}")


def convert_picture(config: dict) -> dict:
    """执行图片转换并返回可打包的数据集。"""
    preset_base = Path(config["_preset_path"]).resolve().parent if config.get("_preset_path") else _repo_root()
    input_path = resolve_path(config["input"], preset_base)
    if not input_path or not input_path.exists():
        raise SystemExit(f"Input image not found: {config['input']}")

    image = Image.open(input_path).convert("RGB")
    resized = resize_image(image, parse_size(config.get("size")), config.get("resize_mode", "none"))
    pixel_data, transparent_key = encode_pixels(resized, config)

    return {
        "name": config["name"],
        "width": resized.width,
        "height": resized.height,
        "format": config["format"],
        "byte_order": config.get("byte_order", "le"),
        "has_transparent_key": transparent_key is not None,
        "transparent_key": transparent_key or 0,
        "data": pixel_data,
        "preview_image": resized,
        "config": json.loads(json.dumps(config)),
    }
