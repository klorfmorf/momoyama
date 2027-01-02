"""
Compile a scenario script to C. Each line appends commands to the current block.

COMMANDS maps the syntax of each command to its Compiler method. All other lines are text.
"""

import re
from collections.abc import Callable
from functools import cache
from pathlib import Path

from tools.compile.scenario_output import Block, Command, Unit, label_name, scenario_c
from tools.compile.scenario_text import encode_text
from tools.shared.command_line import compile_file
from tools.shared.errors import SourceError, located
from tools.shared.generated import to_text
from tools.shared.paths import INCLUDE
from tools.shared.scenario.flags import flag_c
from tools.shared.scenario.script import (
    ASSIGNS,
    CALL_MESSAGE,
    COMMAND_CALLS,
    COMPARES,
    COMPARES_VARIABLE,
    CONTINUE,
    CONTROL_RE,
    DEFAULT_STRUCT,
    EMPTY,
    ENDINGS,
    FACES,
    FILE_IDS,
    FLAG_PREFIX,
    MENU,
    MENU_END,
    NEW_LINE,
    PAK_HEADER,
    SECOND_UNIT,
    SETTINGS,
    STRUCTS,
    VARIABLES,
    Assign,
    Op,
    has_character,
    script_lines,
)
from tools.shared.text import INTEGER, INTEGER_RE, is_number, plural

# A variable with an optional struct prefix or array index (save.day, pak_header[3])
VARIABLE = r"[A-Za-z_][\w.\[\]]*"


class Compiler:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.line = 0
        self.units = [Unit()]
        self.labels: set[str] = set()
        self.jumps: list[tuple[int, str]] = []
        self.externs: set[str] = set()
        self.text_count = 0

    def compile(self) -> str:
        with located(path=self.path):
            lines = list(script_lines(self.path))
            texts = [text for _, text in lines]
            # The last line has no following line, and an empty script has no lines
            next_lines = [*texts[1:], None] if lines else []
            for (self.line, line), next_line in zip(lines, next_lines, strict=True):
                with located(line=self.line):
                    self.compile_line(line, next_line)
            self.end_block()
            self.check_jumps()
            return to_text(scenario_c(self.path, self.units, self.externs))

    def compile_line(self, line: str, next_line: str | None) -> None:
        for pattern, method in COMMANDS:
            if match := pattern.fullmatch(line):
                method(self, *match.groups())
                return
        self.text_line(line, next_line)

    def check_jumps(self) -> None:
        for line, label in self.jumps:
            if label_name(label) not in self.labels:
                raise SourceError(f"label *{label} is not defined in this file", line=line)

    # Units and blocks

    def second_unit(self) -> None:
        self.end_block()
        self.units.append(Unit())

    def label(self, label: str) -> None:
        block = Block(label, self.line)
        if block.name in self.labels:
            raise SourceError(f"duplicate label *{label}")
        self.end_block()
        if not block.is_message:
            self.check_started()
        self.labels.add(block.name)
        self.units[-1].blocks.append(block)

    def end_block(self) -> None:
        if self.units[-1].blocks:
            self.add(Op.END)

    def check_started(self) -> None:
        if not self.units[-1].blocks:
            raise SourceError("expected the start of a message, such as *100")

    def add(self, op: Op, *words: int | str) -> None:
        self.check_started()
        values = [f"0x{word:X}" if isinstance(word, int) else word for word in (op, *words)]
        self.units[-1].blocks[-1].commands.append(Command(self.line, values))

    # Commands

    def end(self) -> None:
        self.add(Op.END)

    def goto(self, label: str) -> None:
        self.add(Op.JUMP, self.jump(label))

    def menu(self) -> None:
        self.add(Op.MENU)

    def menu_end(self) -> None:
        self.add(Op.MENU_END)

    def choice(self, label: str, text: str) -> None:
        self.add(Op.TEXT, self.text(encode_text(text)))
        self.add(Op.JUMP, self.jump(label))

    def assignment(self, variable: str, symbol: str, value: str) -> None:
        self.let(variable, ASSIGNS[symbol], value)

    def let(self, variable: str, assign: Assign, value: str) -> None:
        self.add(Op.LET, self.variable(variable), assign, value)

    def flag(self, name: str, state: str) -> None:
        self.add(Op.FLAG_ON if state == "on" else Op.FLAG_OFF, flag_c(name))

    def flag_condition(self, name: str, label: str) -> None:
        self.add(Op.FLAG_JUMP, flag_c(name), self.jump(label))

    def condition(self, variable: str, symbol: str, right: str, label: str) -> None:
        if symbol not in COMPARES:
            raise SourceError(
                f"invalid comparison {symbol!r} (expected one of {' '.join(COMPARES)})"
            )
        left = self.variable(variable)
        if right.startswith("#"):
            self.add(Op.IF, left, COMPARES_VARIABLE[symbol], self.variable(right.removeprefix("#")))
        else:
            self.add(Op.IF, left, COMPARES[symbol], right)
        self.goto(label)

    def call(self, name: str, argument: str | None) -> None:
        if argument:
            self.let("arg_1", Assign.SET, argument)
        self.externs.add(f"extern void {name}();")
        self.add(Op.CALL, f"(int){name}")

    def call_message(self, number: str) -> None:
        name = label_name(number)
        self.externs.add(f"extern int {name}[];")
        self.let("arg_1", Assign.SET_ADDRESS, f"(int){name}")
        self.let("arg_2", Assign.COPY, f"(int)&{FILE_IDS}[{self.find_file(number)}]")
        self.call(CALL_MESSAGE, None)

    def setting(self, name: str, text: str) -> None:
        values = text.split()
        if name in COMMAND_CALLS:
            self.check_values(name, values, 1)
            self.call(COMMAND_CALLS[name], values[0])
            return
        if name == "face":
            values = [str(FACES.get(value, value)) for value in values]
        self.check_values(name, values, len(SETTINGS[name]))
        for variable, value in zip(SETTINGS[name], values, strict=True):
            self.let(variable, Assign.SET, value)

    @staticmethod
    def check_values(name: str, values: list[str], count: int) -> None:
        if len(values) != count:
            raise SourceError(f"[{name}] takes {plural(count, 'value')}, not {len(values)}")
        for value in values:
            if not INTEGER_RE.fullmatch(value):
                raise SourceError(f"[{name}]: invalid value {value!r}")

    # Text

    def text_line(self, line: str, next_line: str | None) -> None:
        codes = encode_text(line.removesuffix(CONTINUE))
        # Must match text_line() in tools/extract/scenario.py, which omits implied NEW_LINE codes
        can_wrap = not line.endswith(CONTINUE) and has_character(codes) and codes[-1] not in ENDINGS
        if can_wrap and next_line is not None and is_text_or_menu(next_line):
            codes += (NEW_LINE,)
        self.add(Op.TEXT, self.text(codes))

    def text(self, codes: tuple[int, ...]) -> str:
        """Return the C expression for a text. Identical texts within a unit are stored once."""
        texts = self.units[-1].texts
        if codes not in texts:
            texts[codes] = f"s_text_{self.text_count}"
            self.text_count += 1
        return f"(int){texts[codes]}"

    # References

    def jump(self, label: str) -> str:
        self.jumps.append((self.line, label))
        return f"(int){label_name(label)}"

    def variable(self, name: str) -> str:
        if name.startswith(FLAG_PREFIX):
            raise SourceError(
                f"invalid use of a flag (expected #{name} = on|off, or if #{name} goto *100)"
            )
        if symbol := VARIABLES.get(name):
            self.externs.add(f"extern int {symbol};")
            return f"(int)&{symbol}"
        array_name, array_symbol = PAK_HEADER
        if name.startswith(f"{array_name}["):
            return f"(int)&{array_symbol}{name.removeprefix(array_name)}"
        for prefix, struct in STRUCTS.items():
            if name.startswith(prefix):
                return f"(int)&{struct.variable}.{name.removeprefix(prefix)}"
        return f"(int)&{DEFAULT_STRUCT.variable}.{name}"

    def find_file(self, number: str) -> int:
        """Return the index in g_scenario_script_file_ids of the script that defines a message."""
        for index, source in enumerate(scenario_files()):
            path = self.path.with_name(f"{source}{self.path.suffix}")
            if path.exists() and label_name(number) in message_names(path):
                return index
        raise SourceError(f"message *{number} is not defined in any script")


# Command syntax. The first matching pattern is used
COMMANDS: list[tuple[re.Pattern[str], Callable[..., None]]] = [
    (re.compile(pattern, re.ASCII), method)
    for pattern, method in (
        (r"\*(\w+)", Compiler.label),
        (r"end", Compiler.end),
        (r"goto \*(\w+)", Compiler.goto),
        (rf"if #{FLAG_PREFIX}(\w+) goto \*(\w+)", Compiler.flag_condition),
        (rf"if #({VARIABLE}) (\S+) ({INTEGER}|#{VARIABLE}) goto \*(\w+)", Compiler.condition),
        (rf"#{FLAG_PREFIX}(\w+) = (on|off)", Compiler.flag),
        (rf"#({VARIABLE}) (=|\+=|-=) ({INTEGER})", Compiler.assignment),
        (r"\[call \*(\d+)\]", Compiler.call_message),
        (rf"\[call (\w+)(?: ({INTEGER}))?\]", Compiler.call),
        (rf"\[({'|'.join([*SETTINGS, *COMMAND_CALLS])})((?: [\w-]+)+)\]", Compiler.setting),
        (re.escape(MENU), Compiler.menu),
        (r"\[choice \*(\w+)\] (.*)", Compiler.choice),
        (re.escape(MENU_END), Compiler.menu_end),
        (re.escape(SECOND_UNIT), Compiler.second_unit),
    )
]


def is_text_or_menu(line: str) -> bool:
    """Return whether a line starts a menu or contains visible text."""
    if line == MENU:
        return True
    if line == EMPTY or any(pattern.fullmatch(line) for pattern, _ in COMMANDS):
        return False
    return CONTROL_RE.sub("", line.removesuffix(CONTINUE)) != ""


@cache
def scenario_files() -> list[str]:
    """Return the scripts in g_scenario_script_file_ids order, with the temporary script last."""
    files = (INCLUDE / "files.h").read_text(encoding="utf-8")
    sources = []
    for kind in ("SCENARIO", "TEMP_SCENARIO"):
        pattern = rf"^{kind}\(\w+, FILE_\w+, ([\w.]+)\)"
        sources += re.findall(pattern, files, re.MULTILINE | re.ASCII)
    return sources


@cache
def message_names(path: Path) -> set[str]:
    labels = (line.removeprefix("*") for _, line in script_lines(path) if line.startswith("*"))
    return {label_name(label) for label in labels if is_number(label)}


if __name__ == "__main__":
    compile_file(
        "Compile a scenario script (data/<version>/txt/*.sc) to C.",
        lambda path: Compiler(path).compile(),
    )
