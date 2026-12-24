import struct
from functools import cache

from tools.assets.buttons import buttons_c
from tools.assets.errors import AssetError
from tools.assets.file_list import files
from tools.assets.generated import header, write_files
from tools.assets.paths import DATA

KEY = struct.Struct(">H2bi")
END = (0, 0, 0, 0)


def extract_demo_keys(name: str, data: bytes) -> list[str]:
    keys = list(KEY.iter_unpack(data))
    if keys[-2:] == [END, END]:
        keys.pop()
    if keys[-1] != END:
        raise AssetError("the last key is not the end")
    lines = [f"    {{ {buttons_c(held)}, {x}, {y}, {time} }}," for held, x, y, time in keys]
    if (end := keys.index(END)) < len(keys) - 1:
        lines[end] += "  // The demo ends here: the rest is not played."
    return ['#include "data/demo_keys/demo_keys.h"', "", f"DemoKey g_{name}[] = {{", *lines, "};"]


@cache
def write_header() -> None:
    names = [file.name for file in files() if file.kind == "demo_keys"]
    lines = ['#include "common.h"', '#include "sys/joypad.h"', "", *(f"extern DemoKey g_{name}[];" for name in names)]
    write_files(DATA / "demo_keys", "demo_keys/header", {"demo_keys.h": header("demo_keys", lines)})
