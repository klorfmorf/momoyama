from collections.abc import Iterator

from tools.assets.errors import AssetError
from tools.assets.sound.original import Names, original_names
from tools.assets.text import signed
from tools.assets.track.script import (
    COMMANDS,
    DRUM_ESCAPE,
    END,
    FIRST_COMMAND,
    FIRST_DRUM,
    PERCENT_BY_GATE,
    SAME_TICKS,
    VELOCITY,
    pitch_name,
)

COMMANDS_BY_BYTE = {command.byte: command for command in COMMANDS}


class Decoder:
    def __init__(self, data: bytes, start: int = 0, *, bank: int, names: Names | None = None) -> None:
        self.data = data
        self.position = start
        self.bank = bank
        self.names = names or original_names()
        self.ticks: int | None = None
        self.gate: int | None = None

    def lines(self) -> Iterator[str]:
        line = ""
        while line != END:
            line = self.line()
            yield line

    def byte(self) -> int:
        if self.position >= len(self.data):
            raise AssetError("a track has no end")
        self.position += 1
        return self.data[self.position - 1]

    def line(self) -> str:
        value = self.byte()
        if value < FIRST_COMMAND:
            return self.note(value)
        if command := COMMANDS_BY_BYTE.get(value):
            return " ".join([command.name, *(self.argument(kind) for kind in command.arguments)])
        raise AssetError(f"no command 0x{value:02X}")

    def argument(self, kind: str) -> str:
        value = self.byte()
        if kind == "note":
            return pitch_name(value)
        if kind == "gate":
            return gate_text(value)
        if kind == "instrument":
            return self.names.instrument(self.bank, value)
        if kind == "bank":
            self.bank = value
            return self.names.bank(value)
        return str(signed(value, 8) if kind.startswith("+") else value)

    def note(self, value: int) -> str:
        has_ticks = value < SAME_TICKS
        number = value if has_ticks else value - SAME_TICKS
        if number == DRUM_ESCAPE:
            number = self.byte()
        if has_ticks:
            self.ticks = self.byte()
        velocity = self.byte()
        if velocity < VELOCITY:
            self.gate = velocity
            velocity = self.byte()
        else:
            velocity -= VELOCITY
        if self.ticks is None or self.gate is None:
            raise AssetError("the first note of a track has no ticks or no gate")
        name = pitch_name(number) if number < FIRST_DRUM else self.names.drum(number - FIRST_DRUM)
        return f"{name} {self.ticks} {gate_text(self.gate)} {velocity}"


def gate_text(gate: int) -> str:
    if gate not in PERCENT_BY_GATE:
        raise AssetError(f"the gate {gate} is no whole percentage")
    return f"{PERCENT_BY_GATE[gate]}%"


def decode_track(data: bytes, bank: int, names: Names | None = None) -> list[str]:
    decoder = Decoder(data, bank=bank, names=names)
    lines = list(decoder.lines())
    if decoder.position != len(data):
        raise AssetError("there is something behind the end of a track")
    return lines
