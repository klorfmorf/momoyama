"""Extract a demo's recorded controller input as a C array, terminated by an all-zero entry."""

import struct

from tools.extract.buttons import buttons_c
from tools.shared.errors import AssetError

KEY = struct.Struct(">H2bi")  # Buttons, stick x and y, duration in frames
END = (0, 0, 0, 0)


def extract_demo_keys(name: str, data: bytes) -> list[str]:
    if len(data) % KEY.size:
        raise AssetError(f"{name}: the size is not a multiple of {KEY.size} bytes")
    keys = list(KEY.iter_unpack(data))
    if END not in keys:
        raise AssetError(f"{name}: the demo has no end")
    end = keys.index(END)
    if keys[-2:] == [END, END]:
        keys.pop()  # Padding

    lines = ['#include "sys/joypad.h"', "", f"DemoKey g_{name}[] = {{"]
    for index, (held, x, y, duration) in enumerate(keys):
        line = f"    {{ {buttons_c(held)}, {x}, {y}, {duration} }},"
        if index == end and index < len(keys) - 1:
            line += "  // End of the demo (the remaining entries are not played)"
        lines.append(line)
    return [*lines, "};"]
