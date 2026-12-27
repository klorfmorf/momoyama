"""
Extract the OCS files, which script object movement. config/<version>/ocs.txt lists the arrays,
each of which has one of the following types:

    program    commands and their arguments (EC_WAIT, 20)
    steps      path consisting of points
    buttons    simulated controller input (buttons and duration)
"""

import struct
from collections.abc import Iterator

from tools.extract.buttons import buttons_c
from tools.extract.ocs_commands import COMMANDS, GOTO
from tools.extract.symbol_files import (
    FileSymbol,
    check_symbols,
    load_file_symbols,
    symbol_data,
    symbols_of,
)
from tools.shared.binary import FILE_ADDRESS
from tools.shared.errors import AssetError
from tools.shared.generated import header_lines

C_TYPES = {"program": "short", "steps": "OCS_W", "buttons": "OCS_BUTTON_W"}

# Flags stored in a step's speed
OCS_END = 0x8000
OCS_NEXT = 0x4000


def declaration(symbol: FileSymbol) -> str:
    return f"{C_TYPES[symbol.kind]} {symbol.name}[]"


def ocs_header() -> list[str]:
    lines = [
        "// Programs, steps, and buttons of the OCS files",
        "",
        '#include "common.h"',
        '#include "enemy/ene_ctrl.h"',
        '#include "enemy/ocs_player.h"',
    ]
    file = None
    for symbol in load_file_symbols("ocs"):
        if symbol.file != file:
            file = symbol.file
            lines += ["", f"// {file}"]
        lines.append(f"extern {declaration(symbol)};")
    return header_lines("ocs", lines)


def extract_ocs(file: str, data: bytes) -> list[str]:
    symbols = symbols_of("ocs", file)
    check_symbols(symbols, data, FILE_ADDRESS)

    lines = ['#include "ocs/ocs.h"']
    for symbol in symbols:
        array = symbol_data(symbol, data, FILE_ADDRESS)
        match symbol.kind:
            case "program":
                rows = program(array)
            case "steps":
                rows = steps(array)
            case _:
                rows = buttons(array)
        lines += ["", f"{declaration(symbol)} = {{", *(f"    {row}" for row in rows), "};"]
    return lines


def program(data: bytes) -> Iterator[str]:
    values = struct.unpack(f">{len(data) // 2}h", data)
    commands: dict[int, tuple[str, ...]] = {}
    index = 0
    while index < len(values):
        command = COMMANDS.get(values[index])
        if command is None:
            raise AssetError(f"unknown OCS command {values[index]} at index {index}")
        name, argument_count = command
        end = index + 1 + argument_count
        if end > len(values):
            raise AssetError(f"the program ends inside {name} at index {index}")
        commands[index] = (name, *map(str, values[index + 1 : end]))
        index = end

    # Goto arguments are command indices, so annotate each target with its index
    targets = {int(arguments[0]) for name, *arguments in commands.values() if name == GOTO}
    for index, words in commands.items():
        line = f"{', '.join(words)},"
        if index in targets:
            line += f"  // {index}"
        yield line


def steps(data: bytes) -> Iterator[str]:
    for x, y, z, speed in struct.iter_unpack(">3hH", data):
        words = [str(speed & ~(OCS_END | OCS_NEXT))]
        if speed & OCS_END:
            words.append("OCS_END")
        if speed & OCS_NEXT:
            words.append("OCS_NEXT")
        yield f"{{ {x}, {y}, {z}, {' + '.join(words)} }},"


def buttons(data: bytes) -> Iterator[str]:
    for held, duration in struct.iter_unpack(">2H", data):
        yield f"{{ {buttons_c(held)}, {duration} }},"
