import re
import struct
from collections.abc import Callable
from functools import cache
from itertools import groupby
from typing import NamedTuple

from tools.assets.buttons import buttons_c
from tools.assets.errors import AssetError, SourceError
from tools.assets.generated import header, write_files
from tools.assets.ocs.commands import COMMANDS, GOTO
from tools.assets.paths import CONFIG, DATA
from tools.assets.symbol_files import parse_lines

SYMBOL_RE = re.compile(r"g_ocs_([a-z]+)_(\d+) = (0x[0-9A-Fa-f]+); // file:(\w+) type:(\w+)")
ADDRESS_MASK = 0xFFFFFF
FILE_ALIGN = 16

C_TYPES = {"program": "short", "steps": "OCS_W", "buttons": "OCS_BUTTON_W"}
STEP_FLAGS = {"OCS_END": 0x8000, "OCS_NEXT": 0x4000}


class Symbol(NamedTuple):
    number: str
    address: int
    file: str
    kind: str

    @property
    def name(self) -> str:
        return f"g_ocs_{self.kind}_{self.number}"


@cache
def load_symbols() -> tuple[Symbol, ...]:
    path = CONFIG / "ocs.txt"
    symbols = []
    for line, match in parse_lines(path, SYMBOL_RE):
        prefix, number, address, file, kind = match.groups()
        if kind not in C_TYPES or prefix != kind:
            raise SourceError(f"the type has to be {', '.join(C_TYPES)}, and in the name", path=path, line=line)
        symbols.append(Symbol(number, int(address, 16) & ADDRESS_MASK, file, kind))
    return tuple(symbols)


def extract_ocs(file: str, data: bytes) -> list[str]:
    symbols = sorted((symbol for symbol in load_symbols() if symbol.file == file), key=lambda symbol: symbol.address)
    if not symbols or symbols[0].address:
        raise AssetError("the first name has to be at 0x08000000")
    lines = ['#include "data/ocs/ocs.h"']
    ends = [*(symbol.address for symbol in symbols[1:]), len(data)]
    for symbol, end in zip(symbols, ends, strict=True):
        align = 4 if end < len(data) else FILE_ALIGN
        content = FORMATS[symbol.kind](data[symbol.address : end], align)
        lines += ["", f"{C_TYPES[symbol.kind]} {symbol.name}[] = {{", *(f"    {line}" for line in content), "};"]
    return lines


def without_padding(data: bytes, unit: int, align: int) -> bytes:
    size = len(data)
    while size > unit and size - unit > len(data) - align and not any(data[size - unit : size]):
        size -= unit
    return data[:size]


def program(data: bytes, align: int) -> list[str]:
    values = struct.unpack(f">{len(data) // 2}h", data)
    commands = {}
    index = 0
    while index < len(values) and (any(values[index:]) or 2 * (len(values) - index) >= align):
        command = COMMANDS.get(values[index])
        if command is None or index + command.size > len(values):
            raise AssetError(f"no command {values[index]}")
        commands[index] = (command.name, values[index + 1 : index + command.size])
        index += command.size
    targets = {arguments[0] for name, arguments in commands.values() if name == GOTO}
    if targets - commands.keys():
        raise AssetError("a goto leads to no command")
    lines = []
    for index, (name, arguments) in commands.items():
        comment = f"  // {index}" if index in targets else ""
        lines.append(f"{', '.join(map(str, (name, *arguments)))},{comment}")
    return lines


def steps(data: bytes, align: int) -> list[str]:
    lines = []
    for x, y, z, speed in struct.iter_unpack(">3hH", without_padding(data, 8, align)):
        flags = [name for name, flag in STEP_FLAGS.items() if speed & flag]
        speed &= ~sum(STEP_FLAGS.values())
        lines.append(f"{{ {x}, {y}, {z}, {' + '.join([str(speed), *flags])} }},")
    return lines


def buttons(data: bytes, align: int) -> list[str]:
    content = without_padding(data, 4, align)
    if any(content[-4:]):
        content = data[: len(content) + 4]
    pairs = struct.iter_unpack(">2H", content)
    return [f"{{ {buttons_c(held)}, {time} }}," for held, time in pairs]


FORMATS: dict[str, Callable[[bytes, int], list[str]]] = {"program": program, "steps": steps, "buttons": buttons}


@cache
def write_header() -> None:
    lines = ['#include "common.h"', '#include "enemy/ene_ctrl.h"', '#include "enemy/ocs_player.h"']
    for file, group in groupby(load_symbols(), key=lambda symbol: symbol.file):
        lines += ["", f"// {file}", *(f"extern {C_TYPES[symbol.kind]} {symbol.name}[];" for symbol in group)]
    write_files(DATA / "ocs", "ocs/header", {"ocs.h": header("ocs", lines)})
