import struct
from typing import NamedTuple, Protocol

from tools.assets.errors import AssetError
from tools.assets.scenario.flags import flag_name
from tools.assets.scenario.script import (
    ASSIGNS,
    CALL_MESSAGE,
    CHARACTER_COUNT,
    COMMAND_CALLS,
    COMPARES,
    COMPARES_VARIABLE,
    CONTINUE,
    CONTROL_NAMES,
    COPY,
    EMPTY,
    ENDINGS,
    FACES,
    FIRST_CHARACTER,
    FLAG_PREFIX,
    MENU_END,
    NEW_LINE,
    OP_WORDS,
    SECOND_UNIT,
    SET,
    SET_ADDRESS,
    SETTINGS,
    SPACE,
    TEXT_END,
    Op,
    has_character,
)
from tools.assets.text import signed

SCENARIO_ALIGN = 16

ASSIGN_NAMES = {code: symbol for symbol, code in ASSIGNS.items()}
COMPARE_NAMES = {code: symbol for symbol, code in COMPARES.items()}
COMPARE_VARIABLE_NAMES = {code: symbol for symbol, code in COMPARES_VARIABLE.items()}
FACE_NAMES = {number: name for name, number in FACES.items()}
CALL_COMMANDS = {function: command for command, function in COMMAND_CALLS.items()}


def visible(line: str) -> str:
    return f"{line[:-1]}{SPACE}" if line.endswith(" ") else line


class Command(NamedTuple):
    address: int
    words: tuple[int, ...]


class Unit(NamedTuple):
    texts: dict[int, tuple[int, ...]]
    commands: list[Command]


class Line(NamedTuple):
    text: str = ""
    codes: tuple[int, ...] | None = None
    is_label: bool = False
    is_end: bool = False


class CodeSymbols(Protocol):
    def name(self, address: int) -> str:
        pass

    def variable(self, address: int) -> str:
        pass

    def message_numbers(self, wave: int, address: int) -> list[int]:
        pass

    def wave_at(self, address: int) -> int:
        pass


class Script:
    def __init__(self, *, name: str, wave: int, vram: int, data: bytes, code_symbols: CodeSymbols) -> None:
        self.name = name
        self.wave = wave
        self.vram = vram
        self.data = data
        self.code_symbols = code_symbols
        self.labels: dict[int, str] = {}

    def lines(self) -> list[str]:
        lines = [f"// {self.name}"]
        for index, unit in enumerate(self.parse()):
            if index:
                lines += ["", SECOND_UNIT]
            lines += self.unit_lines(unit)
        return lines

    def parse(self) -> list[Unit]:
        data = self.data
        units = []
        unit = Unit({}, [])
        offset = 0
        while any(data[offset:]):
            (word,) = struct.unpack_from(">I", data, offset)
            if word in OP_WORDS:
                words = struct.unpack_from(f">{OP_WORDS[word]}I", data, offset)
                unit.commands.append(Command(self.vram + offset, words))
                offset += 4 * len(words)
                continue
            if unit.commands:
                units.append(unit)
                unit = Unit({}, [])
                padding = -offset % SCENARIO_ALIGN
                if any(data[offset : offset + padding]) or not padding:
                    raise AssetError(f"unknown command 0x{word:X} at 0x{self.vram + offset:08X}")
                offset += padding
            codes: list[int] = []
            while not codes or codes[-1] != TEXT_END:
                codes += struct.unpack_from(">H", data, offset + 2 * len(codes))
            unit.texts[self.vram + offset] = tuple(codes[:-1])
            offset += (2 * len(codes) + 3) & ~3
        return [*units, unit]

    def unit_lines(self, unit: Unit) -> list[str]:
        self.labels |= self.find_labels(unit)
        items: list[Line] = []
        index = 0
        while index < len(unit.commands):
            address = unit.commands[index].address
            if address in self.labels:
                items.append(Line(f"*{self.labels[address]}", is_label=True))
            size, lines = self.line(unit, index)
            items += lines
            if any(command.address in self.labels for command in unit.commands[index + 1 : index + size]):
                raise AssetError(f"a label inside of the command at 0x{address:08X}")
            index += size
        return self.format_lines(items)

    def format_lines(self, items: list[Line]) -> list[str]:
        lines = []
        for item, following in zip(items, [*items[1:], Line(is_label=True)], strict=True):
            if item.is_label:
                lines += ["", item.text]
            elif item.codes is not None:
                lines.append(visible(self.text_line(item.codes, following)))
            elif not (item.is_end and following.is_label):
                lines.append(visible(item.text))
        return lines

    def find_labels(self, unit: Unit) -> dict[int, str]:
        targets = {command.words[-1] for command in unit.commands if command.words[0] in (Op.JUMP, Op.FLAG_JUMP)}
        labels: dict[int, str] = {}
        message = None
        count = 0
        for command in unit.commands:
            numbers = self.code_symbols.message_numbers(self.wave, command.address)
            if len(numbers) > 1:
                raise AssetError(f"the messages {numbers} are the same")
            if numbers:
                message, count = numbers[0], 0
                labels[command.address] = str(message)
            elif command.address in targets:
                count += 1
                labels[command.address] = f"{message}_{count}"
        if unit.commands[0].address not in labels or not targets <= labels.keys():
            raise AssetError("a jump leads to no command, or no message starts with the first one")
        return labels

    def text_line(self, codes: tuple[int, ...], following: Line) -> str:
        if not has_character(codes):
            return self.text(codes) or EMPTY
        continues = following.text == "[menu]" or (following.codes is not None and has_character(following.codes))
        if not continues:
            return self.text(codes)
        if codes[-1] == NEW_LINE:
            return self.text(codes[:-1])
        return self.text(codes) + (CONTINUE if codes[-1] not in ENDINGS else "")

    def text(self, codes: tuple[int, ...]) -> str:
        return "".join(
            chr(ord(FIRST_CHARACTER) + code) if code < CHARACTER_COUNT else CONTROL_NAMES[code] for code in codes
        )

    def line(self, unit: Unit, index: int) -> tuple[int, list[Line]]:
        symbols = self.code_symbols
        command = unit.commands[index]
        following = [other.words for other in unit.commands[index + 1 : index + 3]]
        match command.words:
            case (Op.LET, variable, operator, value):
                size, text = self.let(command.words, following)
                return size, [Line(text)]
            case (Op.IF, variable, operator, value):
                if operator in COMPARE_VARIABLE_NAMES:
                    right = f"{COMPARE_VARIABLE_NAMES[operator]} #{symbols.variable(value)}"
                else:
                    right = f"{COMPARE_NAMES[operator]} {signed(value, 32)}"
                match following:
                    case [(Op.JUMP, target), *_]:
                        return 2, [Line(f"if #{symbols.variable(variable)} {right} goto *{self.labels[target]}")]
            case (Op.FLAG_JUMP, flag, target):
                return 1, [Line(f"if #{FLAG_PREFIX}{flag_name(flag)} goto *{self.labels[target]}")]
            case (Op.FLAG_ON | Op.FLAG_OFF as op, flag):
                return 1, [Line(f"#{FLAG_PREFIX}{flag_name(flag)} = {'on' if op == Op.FLAG_ON else 'off'}")]
            case (Op.JUMP, target):
                return 1, [Line(f"goto *{self.labels[target]}")]
            case (Op.CALL, function):
                return 1, [Line(f"[call {symbols.name(function)}]")]
            case (Op.TEXT, text):
                return 1, [Line(codes=unit.texts[text])]
            case (Op.END,):
                return 1, [Line("end", is_end=True)]
            case (Op.MENU,):
                return self.menu(unit, index)
        raise AssetError(f"unknown command at 0x{command.address:08X}")

    def menu(self, unit: Unit, start: int) -> tuple[int, list[Line]]:
        lines = [Line("[menu]")]
        index = start + 1
        while unit.commands[index].words[0] != Op.MENU_END:
            match unit.commands[index].words, unit.commands[index + 1].words:
                case (Op.TEXT, text), (Op.JUMP, target):
                    lines.append(Line(f"[choice *{self.labels[target]}] {self.text(unit.texts[text]) or EMPTY}"))
                case _:
                    raise AssetError(f"unknown menu at 0x{unit.commands[start].address:08X}")
            index += 2
        return index + 1 - start, [*lines, Line(MENU_END)]

    def let(self, words: tuple[int, ...], following: list[tuple[int, ...]]) -> tuple[int, str]:
        symbols = self.code_symbols
        _, variable, operator, value = words
        name = symbols.variable(variable)
        match following:
            case [(Op.LET, _, other, entry), (Op.CALL, function)] if operator == SET_ADDRESS and other == COPY:
                numbers = symbols.message_numbers(symbols.wave_at(entry), value)
                if numbers and symbols.name(function) == CALL_MESSAGE:
                    return 3, f"[call *{numbers[0]}]"
        match following:
            case [(Op.CALL, function), *_] if name == "arg_1" and operator == SET:
                function_name = symbols.name(function)
                if function_name in CALL_COMMANDS:
                    return 2, f"[{CALL_COMMANDS[function_name]} {signed(value, 32)}]"
                return 2, f"[call {function_name} {signed(value, 32)}]"
        for setting, names in SETTINGS.items():
            group = [words, *following][: len(names)]
            if all(len(other) == 4 and other[0] == Op.LET and other[2] == SET for other in group) and names == tuple(
                symbols.variable(other[1]) for other in group
            ):
                values = [str(signed(other[3], 32)) for other in group]
                if setting == "face":
                    values = [FACE_NAMES.get(value, str(value))]
                return len(names), f"[{setting} {' '.join(values)}]"
        if operator not in ASSIGN_NAMES:
            raise AssetError(f"unknown operator 0x{operator:X}")
        return 1, f"#{name} {ASSIGN_NAMES[operator]} {signed(value, 32)}"
