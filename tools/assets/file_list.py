import re
from dataclasses import dataclass
from functools import cache
from pathlib import Path
from typing import Any

from tools.assets.errors import AssetError, SourceError, located
from tools.assets.paths import ROOT
from tools.assets.text import source_lines

PATH = ROOT / "config/files.txt"

KINDS = ("code", "wave", "buffers", "pic", "tex", "scenario", "enemy", "ocs", "demo_keys", "binary", "memory")


@dataclass(frozen=True)
class File:
    number: int
    name: str
    kind: str
    group: int
    segment: int
    source: str | None = None
    raw: bool = False
    area: tuple[int, int] | None = None
    uses: tuple[str, ...] = ()

    @property
    def enum(self) -> str:
        name = self.name.upper()
        return name if name.startswith("FILE_") else f"FILE_{name}"

    @property
    def in_rom(self) -> bool:
        return self.kind not in ("buffers", "memory")

    @property
    def is_compressed(self) -> bool:
        return self.in_rom and self.kind != "pic" and not self.raw


def parse(path: Path) -> list[File]:
    files: list[File] = []
    names: set[str] = set()
    group = 0
    segment = None
    with located(path=path):
        for line, text in source_lines(path):
            with located(line=line):
                words = text.split()
                if match := re.fullmatch(r"\[(0x[0-9A-F]{2})\]", words[0]):
                    group += 1
                    segment = int(match[1], 16)
                    continue
                if segment is None:
                    raise SourceError("a file in front of the first segment")
                file = parse_file(words, len(files) + 1, group, segment)
                if file.name.lower() in names:
                    raise SourceError(f"{file.name} is listed twice")
                names.add(file.name.lower())
                files.append(file)
    for file in files:
        for name in file.uses:
            if name.lower() not in names:
                raise AssetError(f"{path}: {file.name}: there is no file {name}")
    return files


def parse_file(words: list[str], number: int, group: int, segment: int) -> File:
    name, kind, *options = words if len(words) > 1 else (*words, "")
    if not re.fullmatch(r"[A-Za-z]\w*", name):
        raise SourceError(f"{name!r} cannot be a name")
    if kind not in KINDS:
        raise SourceError(f"{name}: the kind has to be one of {', '.join(KINDS)}")

    values: dict[str, Any] = {}
    for option in options:
        key, _, value = option.partition(":")
        if option == "raw":
            values["raw"] = True
        elif key == "source" and kind in ("scenario", "code") and value:
            values["source"] = value
        elif key == "uses" and kind == "code" and value:
            values["uses"] = tuple(value.split(","))
        elif key == "area" and kind == "memory" and (area := re.fullmatch(r"(0x\w+)-(0x\w+)", value)):
            values["area"] = (int(area[1], 16), int(area[2], 16))
        else:
            raise SourceError(f"{name}: {option!r} is no option of a {kind} file")
    if kind == "memory" and "area" not in values:
        raise SourceError(f"{name}: no area")
    return File(number, name, kind, group, segment, **values)


@cache
def files() -> list[File]:
    return parse(PATH)


@cache
def numbers() -> dict[str, int]:
    return {file.name: file.number for file in files()}
