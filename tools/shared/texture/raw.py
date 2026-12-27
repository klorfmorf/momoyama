"""Convert uncompressed textures, stored row by row and followed by the palette, if any."""

import struct
from array import array
from itertools import batched

from tools.shared.binary import align_up, pad_to
from tools.shared.errors import AssetError
from tools.shared.texture.image import NO_PALETTE, Flaw, Image, format_of

SUFFIX = ".raw.png"  # For textures stored as uncompressed pixels
PALETTE_ALIGN = 8

# Included by mistake in two of the original textures (see Flaw)
DISPLAY_LIST_END = bytes.fromhex("B800000000000000")


def decode(data: bytes, name: str, width: int, height: int, flaw: Flaw | None = None) -> Image:
    expected = format_of(name)
    bits = expected.bits if expected else 16
    color_count = expected.color_count if expected else 0
    size = width * height * bits // 8
    palette_start = align_up(size, PALETTE_ALIGN)

    if flaw == Flaw.END_IN_FRONT:
        data = data[len(DISPLAY_LIST_END) :]
    elif flaw == Flaw.STRAY_END:
        palette_start += len(DISPLAY_LIST_END)

    if len(data) < size:
        raise AssetError(f"{name}: {width}x{height} pixels require {size} bytes, not {len(data)}")
    pixels = decode_pixels(data[:size], bits)
    palette = unpack_colors(data[palette_start : palette_start + 2 * color_count])
    mode = NO_PALETTE if bits <= 8 and not palette else 0
    return Image(bits, mode, width, height, pixels, list(palette), flaw)


def decode_pixels(data: bytes, bits: int) -> "array[int]":
    if bits == 16:
        return unpack_colors(data)
    if bits == 8:
        return array("H", list(data))

    pixels = array("H")
    for byte in data:
        pixels.append(byte >> 4)
        pixels.append(byte & 0xF)
    return pixels


def encode(image: Image) -> bytes:
    data = encode_pixels(image)
    if image.palette:
        data = pad_to(data, PALETTE_ALIGN)
        if image.flaw == Flaw.STRAY_END:
            data += DISPLAY_LIST_END
        data += pack_colors(image.palette)
    if image.flaw == Flaw.END_IN_FRONT:
        data = DISPLAY_LIST_END + data
    return data


def encode_pixels(image: Image) -> bytes:
    if image.bits > 8:
        return pack_colors(image.pixels)
    if image.bits == 8:
        return bytes(image.pixels.tolist())
    if image.width % 2:
        raise AssetError("the width of an uncompressed 4-bit texture must be even")
    return bytes((left << 4) | right for left, right in batched(image.pixels, 2))


def unpack_colors(data: bytes) -> "array[int]":
    return array("H", (swap(color) for (color,) in struct.iter_unpack(">H", data)))


def pack_colors(colors: "array[int] | list[int]") -> bytes:
    return struct.pack(f">{len(colors)}H", *map(swap, colors))


def swap(color: int) -> int:
    """Convert between RGBA5551 (used by the hardware) and GRBA5551 (used by PIC)."""
    upper_to_middle = (color >> 5) & 0x07C0
    middle_to_upper = (color & 0x07C0) << 5
    blue_and_alpha = color & 0x003F
    return middle_to_upper | upper_to_middle | blue_and_alpha
