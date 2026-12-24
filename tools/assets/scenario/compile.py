import re
from dataclasses import dataclass, field
from difflib import get_close_matches
from functools import cache
from pathlib import Path
from typing import NamedTuple

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import SourceError, located
from tools.assets.file_list import files
from tools.assets.generated import to_text
from tools.assets.paths import ROOT
from tools.assets.scenario.flags import HEADER as FLAGS_HEADER
from tools.assets.scenario.flags import flag_c
from tools.assets.scenario.script import (
    ASSIGNS,
    CALL_MESSAGE,
    CHARACTER_COUNT,
    COMMAND_CALLS,
    COMPARES,
    COMPARES_VARIABLE,
    CONTINUE,
    CONTROL_RE,
    CONTROLS,
    COPY,
    EMPTY,
    ENDINGS,
    FACES,
    FIRST_CHARACTER,
    FLAG_PREFIX,
    MENU_END,
    NEW_LINE,
    PAK_HEADER,
    SECOND_UNIT,
    SET,
    SET_ADDRESS,
    SETTINGS,
    SPACE,
    STRUCTS,
    TEXT_END,
    VARIABLES,
    WAVE_TABLE,
    Op,
    has_character,
    script_lines,
    script_name,
    wave_order,
)
from tools.assets.text import line_directive

UNIT_ALIGN = 16
NAME = r"[A-Za-z_][\w.\[\]]*"
NUMBER = r"-?\d+"

LABEL = re.compile(r"\*(\w+)", re.ASCII)
GOTO = re.compile(r"goto \*(\w+)")
CHOICE = re.compile(r"\[choice \*(\w+)\] (.*)")
ASSIGNMENT = re.compile(rf"#({NAME}) (=|\+=|-=) ({NUMBER})")
CONDITION = re.compile(rf"if #({NAME}) (\S+) ({NUMBER}|#{NAME}) goto \*(\w+)")
FLAG_CONDITION = re.compile(rf"if #{re.escape(FLAG_PREFIX)}(\w+) goto \*(\w+)")
FLAG = re.compile(rf"#{re.escape(FLAG_PREFIX)}(\w+) = (on|off)")
MESSAGE_CALL = re.compile(r"\[call \*(\d+)\]")
CALL = re.compile(rf"\[call (\w+)(?: ({NUMBER}))?\]")
SETTING = re.compile(rf"\[({'|'.join([*SETTINGS, *COMMAND_CALLS])})((?: [\w-]+)+)\]")
SIMPLE = {"[menu]": Op.MENU, MENU_END: Op.MENU_END, "end": Op.END}
COMMANDS = (LABEL, GOTO, CHOICE, ASSIGNMENT, CONDITION, FLAG_CONDITION, FLAG, MESSAGE_CALL, CALL, SETTING)
MISTAKE = re.compile(r"[*#].*|(?:if (?:not )?(?:#|flag )|goto ).*|\[[a-z][^\]]*\]")
BRACKETS = re.compile(r"\[/?(\w+)\]")
COLOR = re.compile(r"<\w+>")
COLORS = [name for name in CONTROLS if COLOR.fullmatch(name)]
CONTROL_WORDS = [name.strip("[/]") for name in CONTROLS if name.startswith("[")]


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
        return self.label.isdecimal()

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
    def size(self) -> int:
        texts = sum((2 * (len(codes) + 1) + 3) & ~3 for codes in self.texts)
        return texts + 4 * sum(block.size for block in self.blocks)


def label_name(label: str) -> str:
    return f"scenario_message_{int(label)}" if label.isdecimal() else f"s_label_{label}"


@cache
def message_names(path: Path) -> set[str]:
    labels = (LABEL.fullmatch(line) for _, line in script_lines(path))
    return {label_name(match[1]) for match in labels if match and match[1].isdecimal()}


class Compiler:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.line = 0
        self.units = [Unit()]
        self.labels: set[str] = set()
        self.jumps: list[tuple[int, str]] = []
        self.functions: set[str] = set()
        self.variables: set[str] = set()
        self.other_messages: set[str] = set()
        self.dependencies: set[Path] = set()
        self.text_count = 0

    def compile(self) -> str:
        with located(path=self.path):
            lines = list(script_lines(self.path))
            followers = [*(line for _, line in lines[1:]), None]
            for (self.line, line), following in zip(lines, followers, strict=False):
                with located(line=self.line):
                    self.compile_line(line, following)
            self.end_block()
            self.check_jumps()
            return self.output()

    def compile_line(self, line: str, following: str | None) -> None:
        if line == SECOND_UNIT:
            self.end_block()
            self.units.append(Unit())
        elif line in SIMPLE:
            self.add(SIMPLE[line])
        elif match := LABEL.fullmatch(line):
            self.label(match[1])
        elif match := GOTO.fullmatch(line):
            self.add(Op.JUMP, self.jump(match[1]))
        elif match := CHOICE.fullmatch(line):
            self.add(Op.TEXT, self.text(self.codes(match[2])))
            self.add(Op.JUMP, self.jump(match[1]))
        elif match := ASSIGNMENT.fullmatch(line):
            self.let(match[1], ASSIGNS[match[2]], match[3])
        elif match := FLAG_CONDITION.fullmatch(line):
            self.add(Op.FLAG_JUMP, self.flag(match[1]), self.jump(match[2]))
        elif match := CONDITION.fullmatch(line):
            self.condition(*match.groups())
        elif match := FLAG.fullmatch(line):
            self.add(Op.FLAG_ON if match[2] == "on" else Op.FLAG_OFF, self.flag(match[1]))
        elif match := MESSAGE_CALL.fullmatch(line):
            self.call_message(match[1])
        elif match := CALL.fullmatch(line):
            self.call(*match.groups())
        elif match := SETTING.fullmatch(line):
            self.setting(match[1], match[2].split())
        else:
            self.text_line(line, following)

    def label(self, label: str) -> None:
        block = Block(label, self.line)
        if block.name in self.labels:
            raise SourceError(f"there is another *{label}")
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
            raise SourceError("a message has to start first, like *100")

    def check_jumps(self) -> None:
        for line, label in self.jumps:
            if label_name(label) not in self.labels:
                raise SourceError(f"there is no *{label} in this file", line=line)

    def condition(self, variable: str, symbol: str, right: str, label: str) -> None:
        if symbol not in COMPARES:
            raise SourceError(f"{symbol!r} does not compare; use one of {' '.join(COMPARES)}")
        left = self.variable(variable)
        if right.startswith("#"):
            self.add(Op.IF, left, COMPARES_VARIABLE[symbol], self.variable(right.removeprefix("#")))
        else:
            self.add(Op.IF, left, COMPARES[symbol], right)
        self.add(Op.JUMP, self.jump(label))

    def call_message(self, number: str) -> None:
        self.let("arg_1", SET_ADDRESS, self.other_message(number))
        self.let("arg_2", COPY, f"(int)&{WAVE_TABLE}[{self.find_wave(number)}]")
        self.add(Op.CALL, self.function(CALL_MESSAGE))

    def call(self, name: str, argument: str | None) -> None:
        if argument:
            self.let("arg_1", SET, argument)
        self.add(Op.CALL, self.function(name))

    def setting(self, name: str, values: list[str]) -> None:
        names = SETTINGS.get(name, ("arg_1",))
        if len(names) != len(values):
            raise SourceError(f"[{name}] takes {len(names)} value{'s' * (len(names) > 1)}")
        for variable, value in zip(names, values, strict=True):
            if name == "face":
                value = str(FACES.get(value, value))
            if not re.fullmatch(NUMBER, value):
                raise SourceError(f"[{name}]: there is no {value!r}")
            self.let(variable, SET, value)
        if name in COMMAND_CALLS:
            self.add(Op.CALL, self.function(COMMAND_CALLS[name]))

    def text_line(self, line: str, following: str | None) -> None:
        codes = self.codes(line.removesuffix(CONTINUE))
        if (
            has_character(codes)
            and codes[-1] not in ENDINGS
            and not line.endswith(CONTINUE)
            and following is not None
            and self.continues(following)
        ):
            codes += (NEW_LINE,)
        self.add(Op.TEXT, self.text(codes))

    def continues(self, line: str) -> bool:
        if line == "[menu]":
            return True
        if line in SIMPLE or line in (EMPTY, SECOND_UNIT) or any(command.fullmatch(line) for command in COMMANDS):
            return False
        return bool(CONTROL_RE.sub("", line.removesuffix(CONTINUE)))

    def codes(self, text: str) -> tuple[int, ...]:
        if text == EMPTY:
            return ()
        text = text.replace(SPACE, " ")
        rest = CONTROL_RE.sub("<>", text)
        if MISTAKE.fullmatch(rest):
            raise SourceError(f"{text!r} is no command and no text")
        for word in BRACKETS.findall(rest):
            if names := get_close_matches(word.lower(), CONTROL_WORDS, n=1, cutoff=0.75):
                raise SourceError(f"[{word}] is unknown; is it [{names[0]}]?")
        if match := COLOR.search(rest):
            raise SourceError(f"there is no color {match[0]}; the colors are {' '.join(COLORS)}")
        codes: list[int] = []
        position = 0
        while position < len(text):
            if match := CONTROL_RE.match(text, position):
                codes.append(CONTROLS[match[0]])
                position = match.end()
                continue
            code = ord(text[position]) - ord(FIRST_CHARACTER)
            if code not in range(CHARACTER_COUNT):
                raise SourceError(f"the font has no {text[position]!r}")
            codes.append(code)
            position += 1
        return tuple(codes)

    def add(self, op: Op, *words: int | str) -> None:
        self.check_started()
        values = [f"0x{word:X}" if isinstance(word, int) else word for word in (op, *words)]
        self.units[-1].blocks[-1].commands.append(Command(self.line, values))

    def let(self, variable: str, operator: int, value: str) -> None:
        self.add(Op.LET, self.variable(variable), operator, value)

    def jump(self, label: str) -> str:
        self.jumps.append((self.line, label))
        return f"(int){label_name(label)}"

    def text(self, codes: tuple[int, ...]) -> str:
        texts = self.units[-1].texts
        if codes not in texts:
            texts[codes] = f"s_text_{self.text_count}"
            self.text_count += 1
        return f"(int){texts[codes]}"

    def flag(self, name: str) -> str:
        self.dependencies.add(FLAGS_HEADER.relative_to(ROOT))
        return flag_c(name)

    def variable(self, name: str) -> str:
        if name.startswith(FLAG_PREFIX):
            raise SourceError(f"a flag is only used like this: #{name} = on, = off, or if #{name} goto *100")
        if symbol := VARIABLES.get(name):
            self.variables.add(symbol)
            return f"(int)&{symbol}"
        if name.startswith(f"{PAK_HEADER[0]}["):
            return f"(int)&{PAK_HEADER[1]}{name.removeprefix(PAK_HEADER[0])}"
        prefix = next(prefix for prefix in STRUCTS if name.startswith(prefix))
        return f"(int)&{STRUCTS[prefix].variable}.{name.removeprefix(prefix)}"

    def function(self, name: str) -> str:
        self.functions.add(name)
        return f"(int){name}"

    def other_message(self, number: str) -> str:
        name = label_name(number)
        self.other_messages.add(name)
        return f"(int){name}"

    def find_wave(self, number: str) -> int:
        for index, file in enumerate(wave_order([file for file in files() if file.kind == "scenario"])):
            path = self.path.with_name(script_name(file.source or file.name))
            if path.exists() and label_name(number) in message_names(path):
                self.dependencies.add(path)
                return index
        raise SourceError(f"no script has *{number}")

    def output(self) -> str:
        blocks = [block for unit in self.units for block in unit.blocks]
        messages = {block.name for block in blocks if block.is_message}
        lines = [
            '#include "common.h"',
            '#include "save_flags.h"',
            *(f'#include "{header}"' for header in dict.fromkeys(struct.header for struct in STRUCTS.values())),
            "",
            *(f"extern {struct.ctype} {struct.variable};" for struct in STRUCTS.values()),
            f"extern unsigned char {PAK_HEADER[1]}[];",
            f"extern unsigned int {WAVE_TABLE}[];",
            *(f"extern int {name};" for name in sorted(self.variables)),
            *(f"extern void {name}();" for name in sorted(self.functions)),
            *(f"extern int {name}[];" for name in sorted(messages | self.other_messages)),
        ]
        if labels := [block for block in blocks if not block.is_message]:
            lines += ["", *(f"static int {block.name}[{block.size}];" for block in labels)]
        end = 0
        for index, unit in enumerate(self.units):
            padding = -end % UNIT_ALIGN
            if padding:
                lines += ["", f"static int s_align_{index}[{padding // 4}] = {{ 0 }};"]
            end += padding + unit.size
            lines.append("")
            for codes, name in unit.texts.items():
                values = ", ".join(f"0x{code:X}" for code in (*codes, TEXT_END))
                lines.append(f"static unsigned short {name}[] = {{ {values} }};")
            for block in unit.blocks:
                lines += ["", *self.block_lines(block)]
        return to_text(lines)

    def block_lines(self, block: Block) -> list[str]:
        definition = f"int {block.name}[]" if block.is_message else f"static int {block.name}[{block.size}]"
        lines = [line_directive(block.line, self.path), f"{definition} = {{"]
        for line, words in block.commands:
            lines += [line_directive(line, self.path), f"    {', '.join(words)},"]
        return [*lines, "};"]


def main() -> None:
    parser = make_parser("Compile a scenario script (data/txt/*.sc) to C.")
    parser.add_argument("source", type=Path, help="file to compile")
    parser.add_argument("out", type=Path, help="C file to write, with a list of what it needs in <out>.d")
    args = parser.parse_args()
    compiler = Compiler(args.source)
    with errors_to_exit():
        source = compiler.compile()
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(source, encoding="utf-8")
        dependencies = " ".join(map(str, sorted(compiler.dependencies)))
        Path(f"{args.out}.d").write_text(f"{args.out}: {dependencies}\n", encoding="utf-8")


if __name__ == "__main__":
    main()
