"""
Parse the spec file, which defines the ROM segments using the makerom format.

The grammar and validation match makerom from SDK version 2.0F.
"""

import os
import re
from collections.abc import Iterator
from dataclasses import dataclass, field
from pathlib import Path
from typing import NamedTuple

from tools.configure.preprocessor import preprocess
from tools.shared.errors import SourceError
from tools.shared.paths import ROOT, VERSION, shown

SPEC = ROOT / "spec"
GENERATED = ROOT / "build" / VERSION.name  # Contains the files included by spec

BOOT_ADDRESS = 0x80000400
SEGMENT_COUNT = 16
FLAGS = ("BOOT", "OBJECT", "RAW")
STATEMENTS = (
    *("name", "flags", "include", "address", "number", "after"),
    *("align", "maxsize", "entry", "stack"),
)
# Reserved words, which must be quoted to be used as names
KEYWORDS = (*STATEMENTS, *FLAGS, "beginseg", "endseg", "beginwave", "endwave", "max", "min")

TOKEN_RE = re.compile(
    r"""
    (?P<space>[ \t]+)
    | (?P<newline>\n)
    | \#[ ](?P<marker_line>\d+)[ ]"(?P<marker_path>[^"]*)"[^\n]*\n
    | "(?P<string>[\w$()./]*)"
    | (?P<word>[\w$()./]+)
    | (?P<punctuation>[+\[\],])
    """,
    re.VERBOSE | re.ASCII,
)
NUMBER_RE = re.compile(r"0x[0-9a-fA-F]+|\d+", re.ASCII)
ENVIRONMENT_RE = re.compile(r"\$\(([^)]*)\)")


class Token(NamedTuple):
    text: str
    path: Path
    line: int
    is_quoted: bool = False

    def error(self, message: str) -> SourceError:
        return SourceError(message, path=self.path, line=self.line)


class After(NamedTuple):
    """The preceding segment, or two segments combined with "max" or "min"."""

    segments: list[str]
    function: str | None = None


class Stack(NamedTuple):
    symbol: str | None
    offset: int


@dataclass
class Segment:
    name: str = ""
    flags: set[str] = field(default_factory=set)
    files: list[str] = field(default_factory=list)
    address: int | None = None
    after: After | None = None
    align: int | None = None
    max_size: int | None = None
    entry: str | None = None
    stack: Stack | None = None


@dataclass
class Wave:
    name: str = ""
    segments: list[str] = field(default_factory=list)


class Spec(NamedTuple):
    segments: list[Segment]
    waves: list[Wave]


def tokenize(text: str) -> Iterator[Token]:
    path = Path()
    line = 1
    position = 0
    while position < len(text):
        match = TOKEN_RE.match(text, position)
        if match is None:
            raise SourceError(f"illegal character {text[position]!r}", path=path, line=line)
        position = match.end()

        if match["newline"]:
            line += 1
        elif match["marker_line"]:
            path = Path(match["marker_path"])
            line = int(match["marker_line"])
        elif match["string"] is not None:
            yield Token(match["string"], path, line, is_quoted=True)
        elif not match["space"]:
            yield Token(match[0], path, line)
    yield Token("", path, line)


class Parser:
    def __init__(self, text: str) -> None:
        self.tokens = list(tokenize(text))
        self.position = 0
        self.files: set[str] = set()
        self.segments: dict[str, Segment] = {}
        self.waves: list[Wave] = []

    # Tokens

    @property
    def token(self) -> Token:
        return self.tokens[self.position]

    def is_next(self, *keywords: str) -> bool:
        return self.token.text in keywords and not self.token.is_quoted

    def advance(self) -> Token:
        token = self.token
        self.position += 1
        return token

    def unexpected(self, expected: str) -> SourceError:
        found = repr(self.token.text) if self.token.text else "the end of the file"
        return self.token.error(f"expected {expected}, not {found}")

    def expect(self, keyword: str) -> None:
        if not self.is_next(keyword):
            raise self.unexpected(repr(keyword))
        self.advance()

    def is_number(self) -> bool:
        return NUMBER_RE.fullmatch(self.token.text) is not None and not self.token.is_quoted

    def number(self) -> int:
        if not self.is_number():
            raise self.unexpected("a number")
        text = self.advance().text
        return int(text, 16) if text.startswith("0x") else int(text)

    def name(self) -> str:
        is_reserved = self.is_next(*KEYWORDS, "+", "[", "]", ",")
        if not self.token.text or is_reserved or self.is_number():
            raise self.unexpected("a name")
        return self.advance().text

    # Grammar

    def parse(self) -> Spec:
        while not self.is_next("beginwave"):
            self.segment()
        while self.token.text:
            self.wave()
        self.check_waves()
        return Spec(list(self.segments.values()), self.waves)

    def segment(self) -> None:
        begin = self.token
        self.expect("beginseg")
        segment = Segment()
        statements: set[str] = set()
        while not self.is_next("endseg"):
            if not self.is_next(*STATEMENTS):
                raise self.unexpected("a segment statement or 'endseg'")
            statement = self.advance()
            if statement.text in statements and statement.text != "include":
                raise statement.error(f"duplicate statement {statement.text!r}")
            statements.add(statement.text)
            self.segment_statement(statement, segment)
        self.check_segment(segment, begin)
        self.advance()
        self.segments[segment.name] = segment

    def segment_statement(self, statement: Token, segment: Segment) -> None:
        has_address = segment.address is not None or segment.after is not None
        if statement.text in ("address", "number", "after") and has_address:
            raise statement.error("only one of 'address', 'number' and 'after' is allowed")

        match statement.text:
            case "name":
                segment.name = self.name()
                if segment.name in self.segments:
                    raise statement.error(f"segment {segment.name!r} is defined twice")
            case "flags":
                segment.flags = self.flags()
            case "include":
                file = expand_path(self.name())
                if file in self.files:
                    raise statement.error(f"{file!r} is included twice")
                self.files.add(file)
                segment.files.append(file)
            case "address":
                segment.address = self.number()
                check_address(segment.address, statement)
            case "number":
                number = self.number()
                if number >= SEGMENT_COUNT:
                    raise statement.error(f"segment number {number} is not between 0 and 15")
                segment.address = number << 24
            case "after":
                segment.after = self.after()
            case "align":
                segment.align = self.number()
                is_power_of_two = segment.align.bit_count() == 1
                if segment.align < 16 or not is_power_of_two:
                    raise statement.error("the alignment must be a power of 2 and at least 16")
            case "maxsize":
                segment.max_size = self.number()
                if segment.max_size % 16:
                    raise statement.error("the maximum size must be a multiple of 16")
            case "entry":
                segment.entry = self.name()
            case "stack":
                segment.stack = self.stack()

    def flags(self) -> set[str]:
        flags: set[str] = set()
        while self.is_next(*FLAGS):
            flags.add(self.advance().text)
        if not flags:
            raise self.unexpected("BOOT, OBJECT or RAW")
        return flags

    def after(self) -> After:
        if not self.is_next("max", "min"):
            return After([self.known_segment()])

        function = self.advance().text
        self.expect("[")
        first = self.known_segment()
        self.expect(",")
        second = self.known_segment()
        self.expect("]")
        return After([first, second], function)

    def known_segment(self) -> str:
        token = self.token
        name = self.name()
        if name not in self.segments:
            raise token.error(f"segment {name!r} is not defined above")
        return name

    def stack(self) -> Stack:
        if self.is_number():
            return Stack(None, self.number())
        symbol = self.name()
        if not self.is_next("+"):
            return Stack(symbol, 0)
        self.advance()
        return Stack(symbol, self.number())

    def wave(self) -> None:
        begin = self.token
        self.expect("beginwave")
        wave = Wave()
        while not self.is_next("endwave"):
            if self.is_next("name"):
                self.advance()
                wave.name = self.name()
            elif self.is_next("include"):
                self.advance()
                wave.segments.append(self.known_segment())
            else:
                raise self.unexpected("'name', 'include' or 'endwave'")
        self.advance()
        if not wave.name:
            raise begin.error("the wave requires a name")
        self.waves.append(wave)

    # Checks

    def check_segment(self, segment: Segment, begin: Token) -> None:
        if not segment.name:
            raise begin.error("the segment requires a name")
        name = segment.name
        if not segment.files:
            raise begin.error(f"segment {name!r} includes no files")

        if not segment.flags:
            segment.flags = {"OBJECT"}
        if "RAW" in segment.flags and len(segment.flags) > 1:
            raise begin.error(f"segment {name!r} cannot combine RAW with BOOT or OBJECT")

        is_boot = "BOOT" in segment.flags
        if is_boot and segment.after is None and segment.address is None:
            segment.address = BOOT_ADDRESS
        if not is_boot and not self.segments:
            raise begin.error("the first segment must be the BOOT segment")
        if not is_boot and (segment.entry or segment.stack):
            raise begin.error(
                f"'entry' and 'stack' require a BOOT segment, but {name!r} is not one"
            )

        has_address = segment.address is not None or segment.after is not None
        if "RAW" in segment.flags and has_address:
            raise begin.error(f"RAW segment {name!r} cannot have an address")
        if "OBJECT" in segment.flags and not has_address:
            raise begin.error(f"segment {name!r} needs 'address', 'number' or 'after'")
        if segment.align is not None and segment.after is None:
            raise begin.error(f"segment {name!r} uses 'align' without 'after'")

    def check_waves(self) -> None:
        end = self.token
        if not self.waves:
            raise end.error("the spec file defines no wave")
        in_waves = {name for wave in self.waves for name in wave.segments}
        for name in self.segments:
            if name not in in_waves:
                raise end.error(f"segment {name!r} is not included in any wave")


def check_address(address: int, statement: Token) -> None:
    if address % 16:
        raise statement.error("the address must be a multiple of 16")

    # The exception handlers occupy the start of memory
    is_direct_mapped = 0x80000000 <= address < 0xC0000000
    physical_address = address & 0x1FFFFFFF
    if is_direct_mapped and physical_address < 0x400:
        raise statement.error("the address must be at least 0x80000400 (or 0xA0000400)")


def expand_path(path: str) -> str:
    """Expand $(NAME) to the environment variable, or to an empty string if it is not set."""
    return ENVIRONMENT_RE.sub(lambda match: os.environ.get(match[1], ""), path)


def load_spec(host_cc: list[str]) -> Spec:
    return Parser(preprocess(host_cc, SPEC, "-D_LANGUAGE_MAKEROM", f"-I{shown(GENERATED)}")).parse()
