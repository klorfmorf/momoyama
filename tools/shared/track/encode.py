"""
Compile track lines to binary data. The format is described in tools/shared/track/script.py.
"""

import re

from tools.shared.errors import SourceError
from tools.shared.sound.banks import Bank, SoundList
from tools.shared.text import SIGNED_BYTE, check_arguments, look_up, parse_number
from tools.shared.track.script import (
    COMMANDS,
    DRUM_ESCAPE,
    END,
    FIRST_DRUM,
    GATE_ONE,
    GATES,
    JOINS,
    PERCENTS,
    PITCHES,
    SAME_TICKS,
    VELOCITY,
    gate_byte,
)

TRACK = re.compile(r"\[track (\d+)( unused)?\]", re.ASCII)
PERCENT_GATE = re.compile(r"(\d+)%", re.ASCII)
EXACT_GATE = re.compile(rf"(\d+)/{GATE_ONE}", re.ASCII)
BYTE = range(0x100)
VELOCITIES = range(0x80)
COMMANDS_BY_NAME = {command.name: command for command in COMMANDS}
NOTES = {name: pitch for name, pitch in PITCHES.items() if pitch < FIRST_DRUM}


class Encoder:
    """Encodes a single track."""

    def __init__(self, sounds: SoundList, bank: Bank) -> None:
        self.sounds = sounds
        self.bank = bank
        self.data = bytearray()
        self.ended = False
        # Values of the previous note, or None if the next note must store its own
        self.ticks: int | None = None
        self.gate: int | None = None

    def add(self, text: str) -> None:
        name, *arguments = text.split()
        if name in NOTES:
            self.add_note(NOTES[name], arguments)
        elif drum := self.sounds.drums.get(name):
            self.check_bank(drum.instrument.bank, name)
            self.add_note(FIRST_DRUM + drum.number, arguments)
        else:
            self.add_command(name, arguments)

    def add_command(self, name: str, arguments: list[str]) -> None:
        command = look_up(name, COMMANDS_BY_NAME, "command or note")
        argument_names = [kind.removeprefix("+") for kind in command.arguments]
        check_arguments(name, argument_names, arguments)

        self.data.append(command.byte)
        for kind, text in zip(command.arguments, arguments, strict=True):
            self.data.append(self.argument(kind, text))

        if name in JOINS:
            self.ticks = None
            self.gate = None
        self.ended = name == END

    def argument(self, kind: str, text: str) -> int:
        match kind:
            case "note":
                return look_up(text, PITCHES, "note")
            case "gate":
                return parse_gate(text)
            case "bank":
                self.bank = look_up(text, self.sounds.banks, "bank")
                return self.bank.number
            case "instrument":
                instrument = look_up(text, self.sounds.instruments, "instrument")
                self.check_bank(instrument.bank, text)
                return instrument.number
        limits = SIGNED_BYTE if kind.startswith("+") else BYTE
        return parse_number(text, limits) & 0xFF

    def check_bank(self, bank: str, name: str) -> None:
        if bank != self.bank.name:
            raise SourceError(f"{name} is in bank {bank}, but the current bank is {self.bank.name}")

    def add_note(self, pitch: int, arguments: list[str]) -> None:
        if len(arguments) != 3:
            raise SourceError(
                "expected a note in the format: name ticks gate velocity (C4 24 90% 100)"
            )
        ticks = parse_number(arguments[0], BYTE)
        gate = parse_gate(arguments[1])
        velocity = parse_number(arguments[2], VELOCITIES)

        has_ticks = ticks != self.ticks
        has_gate = gate != self.gate

        pitch_byte = min(pitch, DRUM_ESCAPE)
        self.data.append(pitch_byte if has_ticks else pitch_byte + SAME_TICKS)
        if pitch_byte == DRUM_ESCAPE:
            self.data.append(pitch)
        if has_ticks:
            self.data.append(ticks)

        if has_gate:
            self.data += bytes([gate, velocity])
        else:
            self.data.append(velocity + VELOCITY)

        self.ticks = ticks
        self.gate = gate


class Tracks:
    """Encodes all tracks of a sound effect or BGM. Each track starts with a title ([track 0])."""

    def __init__(self, sounds: SoundList, bank: Bank, *, can_be_unused: bool = False) -> None:
        self.sounds = sounds
        self.can_be_unused = can_be_unused
        self.played = 0
        self.bank = bank
        self.encoders: list[Encoder] = []

    def add(self, text: str) -> None:
        if match := TRACK.fullmatch(text):
            self.start(int(match[1]), is_unused=bool(match[2]))
        elif not self.encoders or self.encoders[-1].ended:
            raise SourceError("expected the start of a track, such as [track 0]")
        else:
            self.encoders[-1].add(text)

    def start(self, number: int, *, is_unused: bool) -> None:
        self.check_end("the previous track")
        if number != len(self.encoders):
            raise SourceError(f"expected track {len(self.encoders)}")
        self.count(is_unused=is_unused)
        self.encoders.append(Encoder(self.sounds, self.bank))

    def count(self, *, is_unused: bool) -> None:
        if is_unused and not self.can_be_unused:
            raise SourceError("tracks of a sound effect cannot be unused")
        if is_unused:
            return
        if self.played < len(self.encoders):
            raise SourceError(
                "only trailing tracks can be unused, but the previous track is unused"
            )
        self.played += 1

    def check_end(self, track: str) -> None:
        if self.encoders and not self.encoders[-1].ended:
            raise SourceError(f"{track} is missing its {END} command")

    def finish(self) -> list[bytes]:
        self.check_end("the last track")
        return [bytes(encoder.data) for encoder in self.encoders]


def track_line(number: int, *, is_unused: bool = False) -> str:
    return f"[track {number} unused]" if is_unused else f"[track {number}]"


def parse_gate(text: str) -> int:
    percent = PERCENT_GATE.fullmatch(text)
    if percent and int(percent[1]) in PERCENTS:
        return gate_byte(int(percent[1]))
    exact = EXACT_GATE.fullmatch(text)
    if exact and int(exact[1]) in GATES:
        return int(exact[1])
    raise SourceError(
        f"invalid gate {text!r} (expected a percentage of the note's ticks, 0% to 100%, "
        f"or 0/{GATE_ONE} to {GATES[-1]}/{GATE_ONE})"
    )
