"""
Compress and decompress PIC, the game's compressed texture format.

A PIC stores the edges at which the color changes when the image is read row by row. All other
pixels have the same color as the preceding pixel. Each edge consists of:

    distance    number of pixels since the previous edge
    color       color starting at this pixel
    path        optional continuation of the edge in the following rows with the same color, with
                one horizontal step of -2 to 2 pixels per row

The stream ends with an edge past the last pixel. It is preceded by a header and, for paletted
images, the palette.
"""

import struct
from array import array
from collections.abc import Iterator
from typing import NamedTuple

from tools.shared.errors import AssetError
from tools.shared.texture.image import NO_PALETTE, VISIBLE_BLACK, Flaw, Image

MAGIC = b"PIC"
BLACK_IS_TRANSPARENT = b"0000"  # Header comment that marks color 0 as transparent
COMMENT_END = 0x1A
MODE_AND_SIZES = struct.Struct(">B3H")  # Mode (upper 4 bits), bits per pixel, width, height
BITS_PER_PIXEL = (4, 8, 15, 16)
MAX_HEIGHT = 512
MAX_WIDTH = 0xFFFF

# Path steps (horizontal offset, code, and code length in bits). The encoder tries them in this
# order. It never uses -2, although the decoder supports it
STEPS = ((-1, 0b01, 2), (0, 0b10, 2), (1, 0b11, 2), (2, 0b0011, 4))
PATH_END = (0b000, 3)

# With more than 8 bits per pixel, a tag bit precedes each color
CACHED_COLOR = 1
CACHE_SIZE = 128
CACHE_INDEX_BITS = 7


class Header(NamedTuple):
    size: int
    is_black_transparent: bool
    mode: int
    bits: int
    width: int
    height: int

    @property
    def color_count(self) -> int:
        has_palette = self.bits <= 8 and self.mode != NO_PALETTE
        return 1 << self.bits if has_palette else 0


def decode(data: bytes) -> Image:
    header = read_header(data)
    reader = Reader(data, header.size)

    palette = [visible(reader.bits(16), header) for _ in range(header.color_count)]
    pixels, is_edge = read_edges(reader, header)
    fill(pixels, is_edge)

    if header.bits == 15:
        pixels = array("H", (visible(color, header) for color in pixels))
    return Image(header.bits, header.mode, header.width, header.height, pixels, palette)


def read_header(data: bytes) -> Header:
    # Magic, comment, COMMENT_END, further text, two zero bytes, mode, bits, width, height
    if not data.startswith(MAGIC):
        raise AssetError("not a PIC: the magic is missing")
    comment_end = data.find(COMMENT_END)
    text_end = data.find(0, comment_end)
    mode_offset = text_end + 2
    if comment_end < 0 or text_end < 0 or mode_offset + MODE_AND_SIZES.size > len(data):
        raise AssetError("not a PIC: the header is truncated")

    comment = data[len(MAGIC) : comment_end]
    mode_byte, bits, width, height = MODE_AND_SIZES.unpack_from(data, mode_offset)
    if bits not in BITS_PER_PIXEL or width == 0 or height == 0:
        raise AssetError(f"invalid PIC: {width}x{height} pixels with {bits} bits")

    is_black_transparent = comment == BLACK_IS_TRANSPARENT
    size = mode_offset + MODE_AND_SIZES.size
    return Header(size, is_black_transparent, mode_byte >> 4, bits, width, height)


def visible(color: int, header: Header) -> int:
    """Set the lowest bit, which marks a color as visible and is not stored in the PIC."""
    is_transparent = color == 0 and header.is_black_transparent
    return color if is_transparent else color | 1


def read_edges(reader: "Reader", header: Header) -> tuple["array[int]", bytearray]:
    """Return the pixels, with only the edges colored, and a list of which pixels are edges."""
    bits = header.bits
    width = header.width
    size = width * header.height

    pixels = array("H", bytes(2 * size))
    is_edge = bytearray(size)
    recent = RecentColors()

    index = reader.distance() - 1
    while index < size:
        if bits <= 8:
            color = reader.bits(bits)
        elif reader.bits(1) == CACHED_COLOR:
            color = recent.use(reader.bits(CACHE_INDEX_BITS))
        else:
            color = reader.bits(bits)
            if bits == 15:
                color <<= 1  # Reserve space for the visible bit
            recent.add(color)

        pixels[index] = color
        is_edge[index] = True

        has_path = reader.bits(1)
        if has_path:
            x = index % width
            row = index - x
            for step in reader.steps():
                x += step
                row += width
                if 0 <= x < width and row < size:
                    pixels[row + x] = color
                    is_edge[row + x] = True

        index += reader.distance()
    return pixels, is_edge


def fill(pixels: "array[int]", is_edge: bytearray) -> None:
    """Extend each edge's color up to the next edge."""
    color = 0
    for index in range(len(pixels)):
        if is_edge[index]:
            color = pixels[index]
        else:
            pixels[index] = color


def encode(image: Image) -> bytes:
    for side, size, maximum in (
        ("width", image.width, MAX_WIDTH),
        ("height", image.height, MAX_HEIGHT),
    ):
        if not 0 < size <= maximum:
            raise AssetError(f"invalid {side} {size} (expected 1 to {maximum})")

    writer = Writer()
    is_black_transparent = True
    pixels = image.pixels
    if image.palette:
        # PICs do not store the visible bit. By default, the decoder treats color 0 as transparent
        # and all other colors as visible, so visible black (1) retains its bit to remain distinct.
        # If every color is visible, the header specifies this instead and black is stored as 0.
        is_opaque = all(color & 1 for color in image.palette)
        is_black_transparent = not (is_opaque and VISIBLE_BLACK in image.palette)
        for color in image.palette:
            keeps_visible_bit = color == VISIBLE_BLACK and is_black_transparent
            writer.bits(color if keeps_visible_bit else without_visible_bit(color), 16)
    elif image.bits == 15:
        pixels = array("H", map(without_visible_bit, pixels))
    write_edges(writer, image, pixels)

    comment = BLACK_IS_TRANSPARENT if is_black_transparent else b""
    mode_and_sizes = MODE_AND_SIZES.pack(image.mode << 4, image.bits, image.width, image.height)
    return MAGIC + comment + bytes([COMMENT_END, 0, 0]) + mode_and_sizes + writer.data()


def without_visible_bit(color: int) -> int:
    """Clear the visible bit. Transparent colors all become 0."""
    return color - 1 if color & 1 else 0


def write_edges(writer: "Writer", image: Image, pixels: "array[int]") -> None:
    bits = image.bits
    is_edge = find_edges(pixels)

    recent = RecentColors()
    # The cache index of each color. The cache initially contains only 0, which is a valid color for
    # 15 bits, but which the original encoder does not look up for 16 bits
    cached: dict[int, int] = {0: 0} if bits == 15 else {}

    previous = -1
    index = is_edge.find(1)
    while index >= 0:
        color = pixels[index]
        writer.distance(index - previous)
        previous = index

        if bits <= 8:
            writer.bits(color, bits)
        elif color in cached:
            writer.bits(CACHED_COLOR, 1)
            writer.bits(cached[color], CACHE_INDEX_BITS)
            recent.use(cached[color])
        else:
            # Write one additional bit, so that the color is preceded by 0, the tag of a literal
            # color. The visible bit is dropped for 15 bits.
            literal = color >> 1 if bits == 15 else color
            writer.bits(literal, 1 + bits)

            replaced = recent.oldest()
            replaced_color = recent.colors[replaced]
            if cached.get(replaced_color) == replaced:
                del cached[replaced_color]
            cached[color] = recent.add(color)

        # The original encoder did not create paths for transparent pixels
        can_have_path = bits != 16 or color != 0 or image.flaw == Flaw.BLACK_PATHS
        path = follow_path(pixels, is_edge, image.width, index) if can_have_path else []
        writer.bits(1 if path else 0, 1)
        if path:
            for code, length in [*path, PATH_END]:
                writer.bits(code, length)

        index = is_edge.find(1, index + 1)
    writer.distance(len(pixels) - previous)


def find_edges(pixels: "array[int]") -> bytearray:
    is_edge = bytearray(len(pixels))
    previous = 0
    for index, color in enumerate(pixels):
        is_edge[index] = color != previous
        previous = color
    return is_edge


def follow_path(
    pixels: "array[int]", is_edge: bytearray, width: int, start: int
) -> list[tuple[int, int]]:
    """
    Return the codes of the path that starts at an edge.

    The edges along the path are cleared, since the path already encodes them.
    """
    color = pixels[start]
    x = start % width
    row = start - x + width
    path = []
    while row < len(pixels):
        for step, code, length in STEPS:
            below = row + x + step
            if 0 <= x + step < width and is_edge[below] and pixels[below] == color:
                path.append((code, length))
                is_edge[below] = False
                x += step
                break
        else:
            break
        row += width
    return path


class RecentColors:
    """
    LRU cache of the last 128 colors, implemented as a circular doubly-linked list.

    Cached colors are encoded as their index, which requires fewer bits. The encoder and decoder
    update their caches identically.
    """

    def __init__(self) -> None:
        self.colors = [0] * CACHE_SIZE
        self.older = [(index + 1) % CACHE_SIZE for index in range(CACHE_SIZE)]
        self.newer = [(index - 1) % CACHE_SIZE for index in range(CACHE_SIZE)]
        self.newest = 0

    def oldest(self) -> int:
        # The list is circular, so the oldest entry comes after the newest
        return self.older[self.newest]

    def add(self, color: int) -> int:
        """Replace the oldest color and return its index."""
        self.newest = self.oldest()
        self.colors[self.newest] = color
        return self.newest

    def use(self, index: int) -> int:
        """Mark a color as the newest and return it."""
        older = self.older
        newer = self.newer
        newest = self.newest
        if index != newest:
            # Unlink the entry
            newer[older[index]] = newer[index]
            older[newer[index]] = older[index]

            # Insert it between the newest and the oldest
            oldest = older[newest]
            newer[oldest] = index
            older[index] = oldest
            older[newest] = index
            newer[index] = newest
            self.newest = index
        return self.colors[index]


class Reader:
    """Reads a big-endian bit stream."""

    def __init__(self, data: bytes, start: int) -> None:
        self.data = data
        self.position = start * 8

    def bits(self, count: int) -> int:
        start = self.position
        end = start + count
        self.position = end

        last_byte = (end + 7) // 8
        if last_byte > len(self.data):
            raise AssetError("the PIC data is truncated")
        value = int.from_bytes(self.data[start // 8 : last_byte], byteorder="big")
        unused_bits = last_byte * 8 - end
        return (value >> unused_bits) & ((1 << count) - 1)

    def distance(self) -> int:
        """Read a number encoded by Writer.distance()."""
        count = 1
        while self.bits(1):
            count += 1
        return self.bits(count) + (1 << count) - 1

    def steps(self) -> Iterator[int]:
        """Read the steps of a path. STEPS defines the codes."""
        while True:
            if code := self.bits(2):
                yield code - 2
            elif self.bits(1):
                yield 2 if self.bits(1) else -2
            else:
                return


class Writer:
    """Writes a big-endian bit stream."""

    def __init__(self) -> None:
        self.text: list[str] = []

    def bits(self, value: int, count: int) -> None:
        self.text.append(f"{value:0{count}b}")

    def distance(self, value: int) -> None:
        """
        Write a positive number with a unary length prefix.

        The leading 1 of value + 1 is implicit. The number of remaining bits is written in unary
        (ones terminated by a zero), followed by the bits. For example, 5 is written as 1 0 10
        (5 + 1 = 0b110).
        """
        count = (value + 1).bit_length() - 1
        self.text.append("1" * (count - 1) + "0")
        self.bits(value + 1 - (1 << count), count)

    def data(self) -> bytes:
        text = "".join(self.text)
        size = (len(text) + 7) // 8
        return int(text.ljust(size * 8, "0"), 2).to_bytes(size, byteorder="big")
