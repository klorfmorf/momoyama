"""
Parse data/<version>/sound/sound.txt, which lists all instruments and drums:

    [bank instruments]                             banks are numbered in file order
    flute 0 0 127 90 0 12 64                       instrument and its parameters (see LIMITS)
    flute_low -12 0 127 90 0 12 64 sample:flute    reuses another instrument's sample

    [bank voices]                                  trailing banks may omit the parameters
    shout

    [drums]                                        drums play instruments with other parameters
    snare drum_skin 0 0 127 90 0 12 64
"""

import re
from collections.abc import Mapping
from dataclasses import dataclass, field
from functools import cache, cached_property
from itertools import pairwise
from pathlib import Path
from typing import NamedTuple

from tools.shared.errors import AssetError, SourceError, located
from tools.shared.paths import DATA
from tools.shared.text import IDENTIFIER, SIGNED_BYTE, look_up, parse_number, source_lines
from tools.shared.track.script import COMMANDS, FIRST_DRUM, PITCHES

FOLDER = DATA / "sound"
PATH = FOLDER / "sound.txt"

MAX_BANKS = 16
MAX_INSTRUMENTS = 0x100
MAX_DRUMS = 0x100 - FIRST_DRUM

BLOCK = re.compile(rf"\[(?:bank ({IDENTIFIER})|drums)\]", re.ASCII)
NAME = re.compile(IDENTIFIER, re.ASCII)
SAMPLE = "sample:"
COMMAND_NAMES = frozenset(command.name for command in COMMANDS)


class Params(NamedTuple):
    transpose: int
    detune: int
    attack: int
    decay: int
    sustain: int
    release: int
    pan: int


LIMITS = {
    "transpose": SIGNED_BYTE,
    "detune": SIGNED_BYTE,
    "attack": range(0x80),
    "decay": range(0x100),
    "sustain": range(0x80),
    "release": range(0x20),
    "pan": range(0x80),
}


@dataclass(frozen=True)
class Instrument:
    name: str
    bank: str
    number: int
    line: int
    params: Params | None
    sample: str


@dataclass
class Bank:
    name: str
    number: int
    line: int
    instruments: list[Instrument] = field(default_factory=list)

    @property
    def has_params(self) -> bool:
        return any(instrument.params for instrument in self.instruments)

    @property
    def samples(self) -> list[Instrument]:
        """The instruments that own a sample, in order of first use."""
        names = dict.fromkeys(instrument.sample for instrument in self.instruments)
        by_name = {instrument.name: instrument for instrument in self.instruments}
        return [by_name[name] for name in names]


@dataclass(frozen=True)
class Drum:
    name: str
    number: int
    instrument: Instrument
    params: Params


@dataclass(frozen=True)
class SoundList:
    banks: Mapping[str, Bank]
    instruments: Mapping[str, Instrument]
    drums: Mapping[str, Drum]

    @cached_property
    def param_banks(self) -> list[Bank]:
        """The banks whose instruments have parameters, which always precede the other banks."""
        return [bank for bank in self.banks.values() if bank.has_params]

    @cached_property
    def bank_names(self) -> list[str]:
        return list(self.banks)

    @cached_property
    def drum_names(self) -> list[str]:
        return list(self.drums)

    def bank_name(self, number: int) -> str:
        if number >= len(self.bank_names):
            raise AssetError(f"bank {number} is not in {PATH.name}")
        return self.bank_names[number]

    def instrument_name(self, bank: int, number: int) -> str:
        instruments = self.banks[self.bank_name(bank)].instruments
        if number < len(instruments):
            return instruments[number].name
        return f"unknown_{number}"

    def drum_name(self, number: int) -> str:
        if number >= len(self.drum_names):
            raise AssetError(f"drum {number} is not in {PATH.name}")
        return self.drum_names[number]


class Parser:
    def __init__(self) -> None:
        self.banks: dict[str, Bank] = {}
        self.instruments: dict[str, Instrument] = {}
        self.drums: dict[str, Drum] = {}
        self.bank: Bank | None = None
        self.in_drums = False

    def add(self, line: int, text: str) -> None:
        if match := BLOCK.fullmatch(text):
            self.start(line, match[1])
        elif self.in_drums:
            self.add_drum(text.split())
        elif self.bank:
            self.add_instrument(line, self.bank, text.split())
        else:
            raise SourceError("expected the start of a bank, such as [bank instruments]")

    def start(self, line: int, name: str | None) -> None:
        if self.in_drums:
            raise SourceError("the drums must be the last block")
        if name is None:
            self.in_drums = True
            return
        if name in self.banks:
            raise SourceError(f"duplicate bank {name}")
        if len(self.banks) == MAX_BANKS:
            raise SourceError(f"too many banks (max {MAX_BANKS})")
        bank = Bank(name, len(self.banks), line)
        self.banks[name] = bank
        self.bank = bank

    def add_instrument(self, line: int, bank: Bank, words: list[str]) -> None:
        name, *numbers = words
        self.check_name(name)
        sample = name
        if numbers and numbers[-1].startswith(SAMPLE):
            sample = numbers.pop().removeprefix(SAMPLE)
        params = parse_params(numbers) if numbers else None

        if len(bank.instruments) == MAX_INSTRUMENTS:
            raise SourceError(f"too many instruments in the bank (max {MAX_INSTRUMENTS})")
        if bank.instruments and bank.has_params != bool(numbers):
            raise SourceError(
                f"{name}: either all instruments of a bank must have parameters, or none"
            )

        instrument = Instrument(name, bank.name, len(bank.instruments), line, params, sample)
        bank.instruments.append(instrument)
        self.instruments[name] = instrument

    def add_drum(self, words: list[str]) -> None:
        if len(words) < 2:
            raise SourceError("expected a drum in the format: name instrument parameters")
        name, instrument_name, *params = words
        self.check_name(name)
        if name in PITCHES or name in COMMAND_NAMES:
            raise SourceError(f"{name} is already the name of a note or command")
        if len(self.drums) == MAX_DRUMS:
            raise SourceError(f"too many drums (max {MAX_DRUMS})")
        instrument = look_up(instrument_name, self.instruments, "instrument")
        self.drums[name] = Drum(name, len(self.drums), instrument, parse_params(params))

    def check_name(self, name: str) -> None:
        if not NAME.fullmatch(name):
            raise SourceError(f"invalid name {name!r}")
        if name in self.instruments or name in self.drums:
            raise SourceError(f"{name} is listed twice")

    def finish(self) -> SoundList:
        if not self.banks:
            raise SourceError("the file contains no banks")
        for bank in self.banks.values():
            self.check_samples(bank)
        for bank, following in pairwise(self.banks.values()):
            if following.has_params and not bank.has_params:
                raise SourceError(
                    f"bank {following.name} has parameters, so it must come before {bank.name}",
                    line=following.line,
                )
        return SoundList(self.banks, self.instruments, self.drums)

    @staticmethod
    def check_samples(bank: Bank) -> None:
        if not bank.instruments:
            raise SourceError(f"bank {bank.name} has no instruments", line=bank.line)
        owners = {instrument.name: instrument for instrument in bank.instruments}
        for instrument in bank.instruments:
            with located(line=instrument.line):
                owner = look_up(instrument.sample, owners, f"instrument in bank {bank.name}")
                if owner.sample != owner.name:
                    raise SourceError(f"{owner.name} does not have its own sample")


def parse_params(words: list[str]) -> Params:
    if len(words) != len(LIMITS):
        raise SourceError(
            f"expected {len(LIMITS)} parameters, not {len(words)}: {', '.join(LIMITS)}"
        )
    numbers = []
    for (name, limits), word in zip(LIMITS.items(), words, strict=True):
        try:
            numbers.append(parse_number(word, limits))
        except SourceError as error:
            raise SourceError(f"{name}: {error.message}") from None
    return Params(*numbers)


def parse(path: Path) -> SoundList:
    parser = Parser()
    with located(path=path):
        for line, text in source_lines(path):
            with located(line=line):
                parser.add(line, text)
        return parser.finish()


@cache
def sound_list() -> SoundList:
    return parse(PATH)
