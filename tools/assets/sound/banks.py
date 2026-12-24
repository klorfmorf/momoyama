import re
from collections.abc import Iterable, Mapping, Sequence
from dataclasses import dataclass, field
from functools import cache, cached_property
from itertools import pairwise
from pathlib import Path
from typing import NamedTuple

from tools.assets.errors import SourceError, located
from tools.assets.paths import CONFIG, DATA
from tools.assets.text import SIGNED_BYTE, look_up, parse_number, source_lines
from tools.assets.track.script import COMMANDS, FIRST_DRUM, PITCHES

PATH = CONFIG / "sound.txt"
FOLDER = DATA / "sound"

MAX_BANKS = 16
MAX_INSTRUMENTS = 0x100
MAX_DRUMS = 0x100 - FIRST_DRUM

BLOCK = re.compile(r"\[(?:bank ([A-Za-z]\w*)|(drums))\](.*)")
NAME = re.compile(r"[A-Za-z]\w*")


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
    rom: int | None


@dataclass
class Bank:
    name: str
    number: int
    line: int
    rom: int | None
    instruments: list[Instrument] = field(default_factory=list)

    @property
    def has_params(self) -> bool:
        return any(instrument.params for instrument in self.instruments)

    @property
    def samples(self) -> list[Instrument]:
        names = dict.fromkeys(instrument.sample for instrument in self.instruments)
        by_name = {instrument.name: instrument for instrument in self.instruments}
        return [by_name[name] for name in names]


@dataclass(frozen=True)
class Drum:
    name: str
    number: int
    instrument: Instrument
    params: Params
    rom: int | None


@dataclass(frozen=True)
class SoundList:
    banks: Mapping[str, Bank]
    instruments: Mapping[str, Instrument]
    drums: Mapping[str, Drum]

    @cached_property
    def param_banks(self) -> list[Bank]:
        return [bank for bank in self.banks.values() if bank.has_params]


class Parser:
    def __init__(self) -> None:
        self.banks: dict[str, Bank] = {}
        self.instruments: dict[str, Instrument] = {}
        self.drums: dict[str, Drum] = {}
        self.bank: Bank | None = None
        self.in_drums = False

    def add(self, line: int, text: str) -> None:
        if match := BLOCK.fullmatch(text):
            self.start(line, match[1], match[3].split())
        elif self.in_drums:
            self.add_drum(text.split())
        elif self.bank:
            self.add_instrument(line, self.bank, text.split())
        else:
            raise SourceError("a bank has to start first, like [bank instruments]")

    def start(self, line: int, name: str | None, options: list[str]) -> None:
        if self.in_drums:
            raise SourceError("the drums have to be the last block")
        if name is None:
            if options:
                raise SourceError("[drums] has no options")
            self.in_drums = True
            return
        if name in self.banks:
            raise SourceError(f"there is another bank {name}")
        if len(self.banks) == MAX_BANKS:
            raise SourceError(f"there can only be {MAX_BANKS} banks")
        rom = parse_rom(parse_options(options, ("rom",)).get("rom"))
        check_rom(rom, self.banks.values(), "bank")
        self.bank = self.banks[name] = Bank(name, len(self.banks), line, rom)

    def add_instrument(self, line: int, bank: Bank, words: list[str]) -> None:
        name, params, options = split_words(words)
        self.check_name(name)
        if len(bank.instruments) == MAX_INSTRUMENTS:
            raise SourceError(f"a bank can only have {MAX_INSTRUMENTS} instruments")
        if bank.instruments and bank.has_params != bool(params):
            raise SourceError(f"{name}: a bank has the {len(LIMITS)} numbers for all of its instruments or for none")
        values = parse_options(options, ("sample", "rom"))
        sample = values.get("sample", name)
        rom = parse_rom(values.get("rom"))
        if "sample" in values and rom is not None:
            raise SourceError(f"{name}: rom: is where its own sample is, so it cannot have sample: too")
        check_rom(rom, bank.instruments, "instrument of the bank")
        instrument = Instrument(
            name, bank.name, len(bank.instruments), line, parse_params(params) if params else None, sample, rom
        )
        bank.instruments.append(instrument)
        self.instruments[name] = instrument

    def add_drum(self, words: list[str]) -> None:
        if len(words) < 2:
            raise SourceError("a drum needs an instrument")
        name, params, options = split_words([words[0], *words[2:]])
        self.check_name(name)
        if name in PITCHES or name in {command.name for command in COMMANDS}:
            raise SourceError(f"{name} is a note or a command already")
        if len(self.drums) == MAX_DRUMS:
            raise SourceError(f"there can only be {MAX_DRUMS} drums")
        instrument = look_up(words[1], self.instruments, "instrument")
        rom = parse_rom(parse_options(options, ("rom",)).get("rom"))
        check_rom(rom, self.drums.values(), "drum")
        self.drums[name] = Drum(name, len(self.drums), instrument, parse_params(params), rom)

    def check_name(self, name: str) -> None:
        if not NAME.fullmatch(name):
            raise SourceError(f"{name!r} cannot be a name")
        if name in self.instruments or name in self.drums:
            raise SourceError(f"{name} is listed twice")

    def finish(self) -> SoundList:
        if not self.banks:
            raise SourceError("there is no bank")
        for bank in self.banks.values():
            with located(line=bank.line):
                if not bank.instruments:
                    raise SourceError(f"the bank {bank.name} has no instrument")
            owners = {instrument.name: instrument for instrument in bank.instruments}
            for instrument in bank.instruments:
                with located(line=instrument.line):
                    owner = look_up(instrument.sample, owners, f"instrument in the bank {bank.name}")
                    if owner.sample != owner.name:
                        raise SourceError(f"{owner.name} has no sample of its own")
        for bank, following in pairwise(self.banks.values()):
            if following.has_params and not bank.has_params:
                message = f"the bank {following.name} has numbers, so it has to be in front of {bank.name}"
                raise SourceError(message, line=following.line)
        return SoundList(self.banks, self.instruments, self.drums)


def split_words(words: Sequence[str]) -> tuple[str, list[str], list[str]]:
    name, *rest = words
    return name, [word for word in rest if ":" not in word], [word for word in rest if ":" in word]


def parse_params(words: list[str]) -> Params:
    if len(words) != len(LIMITS):
        raise SourceError(f"there have to be {len(LIMITS)} numbers, not {len(words)}: {', '.join(LIMITS)}")
    numbers = []
    for (name, limits), word in zip(LIMITS.items(), words, strict=True):
        try:
            numbers.append(parse_number(word, limits))
        except SourceError as error:
            raise SourceError(f"{name}: {error.message}") from None
    return Params(*numbers)


def parse_options(options: list[str], known: tuple[str, ...]) -> dict[str, str]:
    values: dict[str, str] = {}
    for option in options:
        key, _, value = option.partition(":")
        if key not in known or not value:
            raise SourceError(f"{option!r} is no option here; there is {' and '.join(f'{name}:' for name in known)}")
        values[key] = value
    return values


def parse_rom(text: str | None) -> int | None:
    return None if text is None else parse_number(text, range(MAX_INSTRUMENTS))


def check_rom(rom: int | None, others: Iterable[Bank | Instrument | Drum], what: str) -> None:
    if other := next((other for other in others if rom is not None and other.rom == rom), None):
        raise SourceError(f"another {what} is rom:{rom} already: {other.name}")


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
