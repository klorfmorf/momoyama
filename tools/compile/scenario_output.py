"""
Format a compiled scenario as C:

    static unsigned short s_text_0[] = { 0x28, 0x49, 0xFFFF };
    int scenario_message_100[] = {
        0x8010, (int)s_text_0,
        0x8008,
    };

Each label starts a block. Messages are global, while other labels are static (s_label_100_1[2]).
"""

from collections.abc import Iterable, Iterator
from dataclasses import dataclass, field
from pathlib import Path
from typing import NamedTuple

from tools.shared.binary import align_up
from tools.shared.scenario.script import (
    DEFAULT_STRUCT,
    WAVE_NOS,
    PAK_HEADER,
    STRUCTS,
    TEXT_END,
    UNIT_ALIGN,
)
from tools.shared.text import is_number, line_directive


class Command(NamedTuple):
    line: int
    words: list[str]


@dataclass
class Block:
    label: str
    line: int
    commands: list[Command] = field(default_factory=list)

    @property
    def is_message(self) -> bool:
        return is_number(self.label)

    @property
    def name(self) -> str:
        return label_name(self.label)

    @property
    def size(self) -> int:
        return sum(len(command.words) for command in self.commands)


@dataclass
class Unit:
    texts: dict[tuple[int, ...], str] = field(default_factory=dict)
    blocks: list[Block] = field(default_factory=list)

    @property
    def bytes(self) -> int:
        """Return the compiled size, including the terminator and padding of each text."""
        size = sum(4 * block.size for block in self.blocks)
        for codes in self.texts:
            size += align_up(2 * (len(codes) + 1), 4)
        return size


def label_name(label: str) -> str:
    """Return the C name of a label. Numeric labels are messages."""
    if is_number(label):
        return f"scenario_message_{int(label)}"
    return f"s_label_{label}"


def scenario_c(path: Path, units: list[Unit], externs: Iterable[str]) -> list[str]:
    blocks = [block for unit in units for block in unit.blocks]
    structs = [*STRUCTS.values(), DEFAULT_STRUCT]
    messages = [block for block in blocks if block.is_message]
    labels = [block for block in blocks if not block.is_message]

    lines = ['#include "common.h"', '#include "save_flags.h"']
    lines += dict.fromkeys(f'#include "{struct.header}"' for struct in structs)
    lines += [
        "",
        *(f"extern {struct.ctype} {struct.variable};" for struct in structs),
        f"extern unsigned char {PAK_HEADER[1]}[];",
        f"extern unsigned int {WAVE_NOS}[];",
        *sorted({*externs, *(f"extern int {block.name}[];" for block in messages)}),
        "",
        *(f"static int {block.name}[{block.size}];" for block in labels),
    ]

    end = 0
    for number, unit in enumerate(units):
        start = align_up(end, UNIT_ALIGN)
        if start > end:
            lines += ["", f"static int s_align_{number}[{(start - end) // 4}] = {{ 0 }};"]
        end = start + unit.bytes

        lines += ["", *text_lines(unit)]
        for block in unit.blocks:
            lines += ["", *block_lines(block, path)]
    return lines


def text_lines(unit: Unit) -> Iterator[str]:
    for codes, name in unit.texts.items():
        values = ", ".join(f"0x{code:X}" for code in (*codes, TEXT_END))
        yield f"static unsigned short {name}[] = {{ {values} }};"


def block_lines(block: Block, path: Path) -> list[str]:
    if block.is_message:
        definition = f"int {block.name}[]"
    else:
        definition = f"static int {block.name}[{block.size}]"

    lines = [line_directive(block.line, path), f"{definition} = {{"]
    for line, words in block.commands:
        lines += [line_directive(line, path), f"    {', '.join(words)},"]
    return [*lines, "};"]
