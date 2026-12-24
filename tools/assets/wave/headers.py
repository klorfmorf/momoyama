import re
from collections.abc import Mapping
from functools import cache
from itertools import groupby

from tools.assets.anim.script import keys_name
from tools.assets.file_list import files
from tools.assets.generated import header, write_files
from tools.assets.paths import DATA
from tools.assets.symbol_files import Symbol, load_wave

FOLDER = DATA / "gfx"
INCLUDE_PATH = "data/gfx"


def include(wave: str) -> str:
    return f'#include "{INCLUDE_PATH}/{wave}/{wave}.h"'


def includes(*waves: str) -> list[str]:
    return ['#include "data/wave.h"', *(include(wave) for wave in waves)]


def write_wave_headers(wave: str, unnamed: Mapping[int, Symbol]) -> None:
    write_files(FOLDER / wave, f"wave/{wave}_header", {f"{wave}.h": wave_header(wave, unnamed)})
    write_lists()


def wave_header(wave: str, unnamed: Mapping[int, Symbol]) -> bytes:
    lines = ['#include "common.h"', '#include "sys/vram.h"']
    names = load_wave(wave)
    unnamed_names = {symbol.name for symbol in unnamed.values()}
    symbols = [symbol for _, symbol in sorted({**unnamed, **names.original}.items())]
    symbols += names.new
    for _, group in groupby(symbols, key=lambda symbol: symbol.kind == "tex"):
        block = list(group)
        width = max(len(symbol.ctype) for symbol in block)
        lines += ["", *(f"extern {symbol.ctype:{width}} {symbol.name}[];" for symbol in block)]
    if animations := [symbol.name for symbol in symbols if symbol.kind == "anim" and symbol.name not in unnamed_names]:
        lines += ["", "// The start of the data of an animation, if it is the first of its file"]
        lines += [f"extern unsigned char {keys_name(name)}[];" for name in animations]
    return header(wave, lines)


@cache
def write_lists() -> None:
    names = [file.name for file in files() if file.kind == "wave" or load_wave(file.name).buffers]
    waves = sorted(names, key=natural_key)
    stages = [include(wave) for wave in waves if wave.startswith("stage_")]
    others = [include(wave) for wave in waves if not wave.startswith("stage_")]
    contents = {
        "stages.h": header("stages", ["// Every stage wave", *stages]),
        "waves.h": header("waves", ["// Every wave", f'#include "{INCLUDE_PATH}/stages.h"', *others]),
    }
    write_files(FOLDER, "wave/lists", contents)


def natural_key(name: str) -> list[str | int]:
    return [int(part) if part.isdigit() else part for part in re.split(r"(\d+)", name)]
