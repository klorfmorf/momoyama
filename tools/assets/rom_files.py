import re
from dataclasses import dataclass
from functools import cache
from pathlib import Path

from tools.assets.errors import SourceError, located
from tools.assets.paths import CONFIG
from tools.assets.text import source_lines

PATH = CONFIG / "rom_files.txt"
LINE_RE = re.compile(r"([A-Za-z]\w*)(?: refs:([\w,]+))?")


@dataclass(frozen=True)
class RomFile:
    number: int
    name: str
    refs: tuple[str, ...] = ()


def parse(path: Path) -> dict[str, RomFile]:
    files: dict[str, RomFile] = {}
    with located(path=path):
        for line, text in source_lines(path):
            with located(line=line):
                match = LINE_RE.fullmatch(text)
                if match is None:
                    raise SourceError(f"cannot parse {text!r}")
                name, refs = match.groups()
                if name in files:
                    raise SourceError(f"{name} is listed twice")
                files[name] = RomFile(len(files) + 1, name, tuple(refs.split(",")) if refs else ())
        for file in files.values():
            if unknown := set(file.refs) - files.keys():
                raise SourceError(f"{file.name}: there is no file {', '.join(sorted(unknown))}")
    return files


@cache
def rom_files() -> dict[str, RomFile]:
    return parse(PATH)
