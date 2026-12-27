"""Compile a .raw.png file to C array elements."""

import struct
from itertools import batched
from pathlib import Path

from tools.compile.texture import compile_texture
from tools.shared.command_line import compile_file
from tools.shared.generated import to_text
from tools.shared.texture.image import format_of

ELEMENTS_PER_LINE = 16


def compile_array(path: Path) -> str:
    data = compile_texture(path)
    if format_of(path.name):
        elements = [f"0x{byte:02X}," for byte in data]
    else:
        elements = [f"0x{color:04X}," for (color,) in struct.iter_unpack(">H", data)]

    lines = [" ".join(line) for line in batched(elements, ELEMENTS_PER_LINE)]
    return to_text(lines)


if __name__ == "__main__":
    compile_file(__doc__, compile_array)
