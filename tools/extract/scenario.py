"""
Decompile a scenario to a script. The format is described in tools/shared/scenario/script.py.

Each file contains its texts, followed by its commands. Two of the files consist of two such units.
config/<version>/scenario.txt lists the texts and messages of each unit.
"""

import struct
from collections.abc import Iterator
from typing import NamedTuple, Protocol

from tools.extract.symbol_files import check_symbols, symbol_data, symbols_of
from tools.shared.binary import align_up
from tools.shared.errors import AssetError
from tools.shared.scenario.characters import CHARACTERS
from tools.shared.scenario.flags import flag_name
from tools.shared.scenario.script import (
    ASSIGNS,
    CALL_MESSAGE,
    COMMAND_CALLS,
    COMPARES,
    COMPARES_VARIABLE,
    CONTINUE,
    CONTROLS,
    EMPTY,
    ENDINGS,
    FACES,
    FLAG_PREFIX,
    MENU,
    MENU_END,
    NEW_LINE,
    OP_WORDS,
    SECOND_UNIT,
    SETTINGS,
    SPACE,
    TEXT_END,
    Assign,
    Op,
    has_character,
)
from tools.shared.text import signed

ASSIGN_NAMES: dict[int, str] = {code: symbol for symbol, code in ASSIGNS.items()}
COMPARE_NAMES = {code: symbol for symbol, code in COMPARES.items()}
COMPARE_VARIABLE_NAMES = {code: symbol for symbol, code in COMPARES_VARIABLE.items()}
CONTROL_NAMES = {code: name for name, code in CONTROLS.items()}
FACE_NAMES = {number: name for name, number in FACES.items()}
CALL_COMMANDS = {function: command for command, function in COMMAND_CALLS.items()}

type Codes = tuple[int, ...]


class Command(NamedTuple):
    address: int
    words: tuple[int, ...]


class Unit(NamedTuple):
    texts: dict[int, Codes]
    commands: list[Command]


class Line(NamedTuple):
    """A script line. Texts are stored as codes, since their format depends on the next line."""

    text: str = ""
    codes: Codes | None = None
    is_label: bool = False


END = Line("end")


class CodeSymbols(Protocol):
    """Implemented in tools/extract/code_symbols.py."""

    def function(self, address: int) -> str: ...

    def variable(self, address: int) -> str: ...

    def message(self, file: str, address: int) -> int | None: ...

    def file_at(self, address: int) -> str: ...


def read_units(file: str, data: bytes, start: int) -> list[Unit]:
    symbols = symbols_of("scenario", file)
    check_symbols(symbols, data, start)

    units: list[Unit] = []
    for symbol in symbols:
        content = symbol_data(symbol, data, start)
        if symbol.kind == "texts":
            units.append(Unit(read_texts(content, symbol.address), []))
        else:
            units[-1].commands.extend(read_commands(content, symbol.address))
    return units


def read_texts(data: bytes, start: int) -> dict[int, Codes]:
    texts: dict[int, Codes] = {}
    offset = 0
    while offset < len(data):
        codes = tuple(read_text(data, offset))
        texts[start + offset] = codes
        offset += align_up(2 * (len(codes) + 1), 4)
    return texts


def read_text(data: bytes, offset: int) -> Iterator[int]:
    """Yield a text's character codes up to its terminator."""
    while offset + 2 <= len(data):
        code = int.from_bytes(data[offset : offset + 2], byteorder="big")
        if code == TEXT_END:
            return
        yield code
        offset += 2
    raise AssetError("the data ends inside a text")


def read_commands(data: bytes, start: int) -> Iterator[Command]:
    offset = 0
    while offset < len(data):
        word = int.from_bytes(data[offset : offset + 4], byteorder="big")
        address = start + offset
        if word not in OP_WORDS:
            raise AssetError(f"unknown command 0x{word:X} at 0x{address:08X}")
        word_count = OP_WORDS[Op(word)]
        if offset + 4 * word_count > len(data):
            raise AssetError(f"the message ends inside the command at 0x{address:08X}")
        yield Command(address, struct.unpack_from(f">{word_count}I", data, offset))
        offset += 4 * word_count


class Script:
    def __init__(
        self, *, name: str, file: str, start: int, data: bytes, symbols: CodeSymbols
    ) -> None:
        self.name = name
        self.file = file
        self.units = read_units(file, data, start)
        self.symbols = symbols
        self.texts = {
            address: codes for unit in self.units for address, codes in unit.texts.items()
        }
        self.labels: dict[int, str] = {}
        for unit in self.units:
            self.labels |= self.find_labels(unit.commands)

    def lines(self) -> list[str]:
        lines = [f"// {self.name}"]
        for unit in self.units:
            if unit is not self.units[0]:
                lines += ["", SECOND_UNIT]
            lines += self.format(list(self.unit_lines(unit.commands)))
        return lines

    def find_labels(self, commands: list[Command]) -> dict[int, str]:
        """Name messages by number, and other jump targets <preceding message>_<count>."""
        targets = {
            command.words[-1] for command in commands if command.words[0] in (Op.JUMP, Op.FLAG_JUMP)
        }
        labels = {}
        message: int | None = None
        count = 0
        for command in commands:
            number = self.symbols.message(self.file, command.address)
            if number is not None:
                message = number
                count = 0
                labels[command.address] = str(number)
            elif command.address in targets:
                if message is None:
                    raise AssetError(f"label at 0x{command.address:08X} before the first message")
                count += 1
                labels[command.address] = f"{message}_{count}"
        return labels

    def label(self, address: int) -> str:
        if address not in self.labels:
            raise AssetError(f"jump to 0x{address:08X}, which is not a command")
        return self.labels[address]

    def text(self, address: int) -> Codes:
        if address not in self.texts:
            raise AssetError(f"no text at 0x{address:08X}")
        return self.texts[address]

    def unit_lines(self, commands: list[Command]) -> Iterator[Line]:
        index = 0
        in_menu = False
        while index < len(commands):
            if label := self.labels.get(commands[index].address):
                yield Line(f"*{label}", is_label=True)
            words = [command.words for command in commands[index : index + 3]]
            count, line = self.choice(words) if in_menu else self.statement(words)
            yield line
            if line.text in (MENU, MENU_END):
                in_menu = line.text == MENU
            index += count

    # These translate the next commands to a single line and return the number of commands consumed

    def statement(self, words: list[tuple[int, ...]]) -> tuple[int, Line]:
        variable = self.symbols.variable
        match words:
            case [(Op.TEXT, text), *_]:
                return 1, Line(codes=self.text(text))
            case [(Op.END,), *_]:
                return 1, END
            case [(Op.MENU,), *_]:
                return 1, Line(MENU)

            case [(Op.JUMP, target), *_]:
                return 1, Line(f"goto *{self.label(target)}")
            case [(Op.FLAG_JUMP, flag, target), *_]:
                return 1, Line(f"if #{FLAG_PREFIX}{flag_name(flag)} goto *{self.label(target)}")
            case [(Op.IF, left, compare, right), (Op.JUMP, target), *_]:
                if compare in COMPARE_NAMES:
                    condition = f"{COMPARE_NAMES[compare]} {signed(right, 32)}"
                elif compare in COMPARE_VARIABLE_NAMES:
                    condition = f"{COMPARE_VARIABLE_NAMES[compare]} #{variable(right)}"
                else:
                    raise AssetError(f"unknown comparison 0x{compare:X}")
                return 2, Line(f"if #{variable(left)} {condition} goto *{self.label(target)}")

            case [(Op.FLAG_ON, flag), *_]:
                return 1, Line(f"#{FLAG_PREFIX}{flag_name(flag)} = on")
            case [(Op.FLAG_OFF, flag), *_]:
                return 1, Line(f"#{FLAG_PREFIX}{flag_name(flag)} = off")

            case [(Op.CALL, function), *_]:
                return 1, Line(f"[call {self.symbols.function(function)}]")
            case [
                (Op.LET, first, Assign.SET_ADDRESS, address),
                (Op.LET, second, Assign.COPY, file),
                (Op.CALL, function),
                *_,
            ]:
                return 3, self.message_call((first, second), function, address, file)
            case [(Op.LET, argument, Assign.SET, value), (Op.CALL, function), *_] if (
                variable(argument) == "arg_1"
            ):
                name = self.symbols.function(function)
                command = CALL_COMMANDS.get(name, f"call {name}")
                return 2, Line(f"[{command} {signed(value, 32)}]")
            case [(Op.LET, name, assign, value), *_]:
                if setting := self.setting(words):
                    return setting
                if assign not in ASSIGN_NAMES:
                    raise AssetError(f"unknown assignment 0x{assign:X}")
                return 1, Line(f"#{variable(name)} {ASSIGN_NAMES[assign]} {signed(value, 32)}")
        raise AssetError(f"unknown command 0x{words[0][0]:X}")

    def message_call(
        self, variables: tuple[int, int], function: int, address: int, file: int
    ) -> Line:
        """Format a call to a message in another file."""
        first, second = variables
        # symbol_addrs.txt does not list arg_2, which immediately follows arg_1 in every version
        has_arguments = self.symbols.variable(first) == "arg_1" and second == first + 4
        function_name = self.symbols.function(function)
        if not has_arguments or function_name != CALL_MESSAGE:
            raise AssetError(
                f"expected a call of {CALL_MESSAGE} with arg_1 and arg_2, not of {function_name} "
                f"with 0x{first:08X} and 0x{second:08X}"
            )

        number = self.symbols.message(self.symbols.file_at(file), address)
        if number is None:
            raise AssetError(f"no message at 0x{address:08X} of the called file")
        return Line(f"[call *{number}]")

    def setting(self, words: list[tuple[int, ...]]) -> tuple[int, Line] | None:
        """Combine consecutive assignments to a setting's variables, such as [pos 1 2]."""
        assigned: list[tuple[str, int]] = []
        for command in words:
            match command:
                case (Op.LET, variable, Assign.SET, value):
                    assigned.append((self.symbols.variable(variable), signed(value, 32)))
                case _:
                    break

        for setting, variables in SETTINGS.items():
            group = assigned[: len(variables)]
            if tuple(name for name, _ in group) != variables:
                continue
            if setting == "face":
                values = [FACE_NAMES.get(value, str(value)) for _, value in group]
            else:
                values = [str(value) for _, value in group]
            return len(variables), Line(f"[{setting} {' '.join(values)}]")
        return None

    def choice(self, words: list[tuple[int, ...]]) -> tuple[int, Line]:
        match words:
            case [(Op.TEXT, text), (Op.JUMP, target), *_]:
                choice_text = plain_text(self.text(text)) or EMPTY
                return 2, Line(f"[choice *{self.label(target)}] {choice_text}")
        return 1, Line(MENU_END)

    # Text

    def format(self, lines: list[Line]) -> Iterator[str]:
        for line, following in zip(lines, [*lines[1:], Line(is_label=True)], strict=True):
            if line.is_label:
                yield ""
                yield line.text
            elif line is END and following.is_label:
                continue  # tools/compile/scenario.py adds an end before each label
            else:
                text = line.text if line.codes is None else text_line(line.codes, following)
                if text.endswith(" "):
                    text = text[:-1] + SPACE
                yield text


def text_line(codes: Codes, following: Line) -> str:
    """
    Format a line of text.

    tools/compile/scenario.py inserts a NEW_LINE between consecutive lines of text. Omit the
    NEW_LINE if the codes contain it, and add CONTINUE to suppress it otherwise.
    """
    if not has_character(codes):
        return plain_text(codes) or EMPTY

    next_is_text = following.codes is not None and has_character(following.codes)
    compiler_adds_new_line = following.text == MENU or next_is_text
    if not compiler_adds_new_line or codes[-1] in ENDINGS:
        return plain_text(codes)
    if codes[-1] == NEW_LINE:
        return plain_text(codes[:-1])
    return plain_text(codes) + CONTINUE


def plain_text(codes: Codes) -> str:
    return "".join(map(character, codes))


def character(code: int) -> str:
    if code < len(CHARACTERS):
        return CHARACTERS[code]
    if code not in CONTROL_NAMES:
        raise AssetError(f"unknown character code 0x{code:X}")
    return CONTROL_NAMES[code]
