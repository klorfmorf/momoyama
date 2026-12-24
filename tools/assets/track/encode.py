import re

from tools.assets.errors import SourceError
from tools.assets.sound.banks import Bank, SoundList
from tools.assets.text import SIGNED_BYTE, check_arguments, look_up, parse_number
from tools.assets.track.script import (
    COMMANDS,
    DRUM_ESCAPE,
    END,
    FIRST_DRUM,
    JOINS,
    PERCENTS,
    PITCHES,
    SAME_TICKS,
    VELOCITY,
    gate_byte,
)

TRACK = re.compile(r"\[track (\d+)( unused)?\]")
GATE = re.compile(r"(\d+)%")
BYTE = range(0x100)
VELOCITIES = range(0x80)
COMMANDS_BY_NAME = {command.name: command for command in COMMANDS}
NOTES = {name: pitch for name, pitch in PITCHES.items() if pitch < FIRST_DRUM}


class Encoder:
    def __init__(self, sounds: SoundList, bank: Bank) -> None:
        self.sounds = sounds
        self.bank = bank
        self.data = bytearray()
        self.ended = False
        self.ticks: int | None = None
        self.gate: int | None = None

    def add(self, text: str) -> None:
        name, *arguments = text.split()
        if name in NOTES:
            self.add_note(NOTES[name], arguments)
            return
        if drum := self.sounds.drums.get(name):
            self.check_bank(drum.instrument.bank, name)
            self.add_note(FIRST_DRUM + drum.number, arguments)
            return
        command = look_up(name, COMMANDS_BY_NAME, "command or note")
        check_arguments(name, [kind.removeprefix("+") for kind in command.arguments], arguments)
        self.data += bytes([command.byte, *map(self.argument, command.arguments, arguments)])
        if name in JOINS:
            self.ticks = self.gate = None
        self.ended = name == END

    def argument(self, kind: str, text: str) -> int:
        if kind == "note":
            return look_up(text, PITCHES, "note")
        if kind == "gate":
            return parse_gate(text)
        if kind == "bank":
            self.bank = look_up(text, self.sounds.banks, "bank")
            return self.bank.number
        if kind == "instrument":
            instrument = look_up(text, self.sounds.instruments, "instrument")
            self.check_bank(instrument.bank, text)
            return instrument.number
        return parse_number(text, SIGNED_BYTE if kind.startswith("+") else BYTE) & 0xFF

    def check_bank(self, bank: str, name: str) -> None:
        if bank != self.bank.name:
            raise SourceError(f"{name} is in the bank {bank}, but here {self.bank.name} is set")

    def add_note(self, number: int, arguments: list[str]) -> None:
        if len(arguments) != 3:
            raise SourceError("a note is: name ticks gate velocity, like C4 24 90% 100")
        ticks = parse_number(arguments[0], BYTE)
        gate = parse_gate(arguments[1])
        velocity = parse_number(arguments[2], VELOCITIES)

        start = min(number, DRUM_ESCAPE)
        self.data.append(start + SAME_TICKS if ticks == self.ticks else start)
        if start == DRUM_ESCAPE:
            self.data.append(number)
        if ticks != self.ticks:
            self.data.append(ticks)
        if gate == self.gate:
            self.data.append(velocity + VELOCITY)
        else:
            self.data += bytes([gate, velocity])
        self.ticks, self.gate = ticks, gate


class Tracks:
    def __init__(self, sounds: SoundList, bank: Bank, *, can_be_unused: bool = False) -> None:
        self.sounds = sounds
        self.can_be_unused = can_be_unused
        self.played = 0
        self.bank = bank
        self.encoders: list[Encoder] = []

    def add(self, text: str) -> None:
        if match := TRACK.fullmatch(text):
            self.check_end("the track in front of this")
            if int(match[1]) != len(self.encoders):
                raise SourceError(f"this has to be track {len(self.encoders)}")
            self.count(is_unused=bool(match[2]))
            self.encoders.append(Encoder(self.sounds, self.bank))
        elif not self.encoders or self.encoders[-1].ended:
            raise SourceError("a track has to start first, like [track 0]")
        else:
            self.encoders[-1].add(text)

    def count(self, *, is_unused: bool) -> None:
        if is_unused and not self.can_be_unused:
            raise SourceError("a track of a sound cannot be unused")
        if is_unused:
            return
        if self.played < len(self.encoders):
            raise SourceError("the track in front of this is unused, but only the last ones can be")
        self.played += 1

    def check_end(self, track: str) -> None:
        if self.encoders and not self.encoders[-1].ended:
            raise SourceError(f"{track} has no {END}")

    def finish(self) -> list[bytes]:
        self.check_end("the last track")
        return [bytes(encoder.data) for encoder in self.encoders]


def track_line(number: int, *, is_unused: bool = False) -> str:
    return f"[track {number}{' unused' if is_unused else ''}]"


def parse_gate(text: str) -> int:
    match = GATE.fullmatch(text)
    if match is None or int(match[1]) not in PERCENTS:
        raise SourceError(f"{text!r} is no gate, which is how much of its ticks a note sounds: 0% to 100%")
    return gate_byte(int(match[1]))
