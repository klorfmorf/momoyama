"""Decode binary track data to script lines, with one line per note or command."""

from collections.abc import Iterator

from tools.shared.errors import AssetError
from tools.shared.sound.banks import SoundList
from tools.shared.text import signed
from tools.shared.track.script import (
    COMMANDS,
    DRUM_ESCAPE,
    END,
    FIRST_COMMAND,
    FIRST_DRUM,
    GATE_ONE,
    GATES,
    PERCENT_BY_GATE,
    SAME_TICKS,
    VELOCITY,
    pitch_name,
)

COMMANDS_BY_BYTE = {command.byte: command for command in COMMANDS}


class Decoder:
    def __init__(self, data: bytes, start: int = 0, *, bank: int, sounds: SoundList) -> None:
        self.data = data
        self.position = start
        self.bank = bank
        self.sounds = sounds
        # Values of the previous note
        self.ticks = 0
        self.gate = 0

    def lines(self) -> Iterator[str]:
        """Decode the track up to and including the end command."""
        line = ""
        while line != END:
            line = self.line()
            yield line

    def byte(self) -> int:
        if self.position >= len(self.data):
            raise AssetError("the track data ends before the end command")
        value = self.data[self.position]
        self.position += 1
        return value

    def line(self) -> str:
        value = self.byte()
        if value < FIRST_COMMAND:
            return self.note(value)
        command = COMMANDS_BY_BYTE.get(value)
        if command is None:
            raise AssetError(f"unknown track command 0x{value:X} at offset 0x{self.position - 1:X}")
        return " ".join([command.name, *map(self.argument, command.arguments)])

    def argument(self, kind: str) -> str:
        value = self.byte()
        match kind:
            case "note":
                return pitch_name(value)
            case "gate":
                return gate_text(value)
            case "instrument":
                return self.sounds.instrument_name(self.bank, value)
            case "bank":
                self.bank = value
                return self.sounds.bank_name(value)
        is_signed = kind.startswith("+")
        return str(signed(value, 8) if is_signed else value)

    def note(self, value: int) -> str:
        has_ticks = value < SAME_TICKS
        pitch = value if has_ticks else value - SAME_TICKS
        if pitch == DRUM_ESCAPE:
            pitch = self.byte()
        if has_ticks:
            self.ticks = self.byte()

        velocity = self.byte()
        has_gate = velocity < VELOCITY
        if has_gate:
            self.gate = velocity
            velocity = self.byte()
        else:
            velocity -= VELOCITY

        if pitch < FIRST_DRUM:
            name = pitch_name(pitch)
        else:
            name = self.sounds.drum_name(pitch - FIRST_DRUM)
        return f"{name} {self.ticks} {gate_text(self.gate)} {velocity}"


def gate_text(gate: int) -> str:
    """Format a gate as a percentage if it compiles to the same byte, or as 128ths otherwise."""
    if gate not in GATES:
        raise AssetError(f"invalid gate 0x{gate:X} (max 0x{GATES[-1]:X})")
    if gate in PERCENT_BY_GATE:
        return f"{PERCENT_BY_GATE[gate]}%"
    return f"{gate}/{GATE_ONE}"
