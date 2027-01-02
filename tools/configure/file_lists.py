"""
Generate headers that list all files of a kind, based on include/waves.h and data/<version>/.

Some of them consist of macro invocations, like include/waves.h itself. The C code defines the
macros it requires, then includes the list.
"""

import re
from collections import Counter
from pathlib import Path
from typing import NamedTuple

from tools.configure.preprocessor import preprocess
from tools.shared.errors import AssetError
from tools.shared.generated import write_if_changed
from tools.shared.paths import DATA, INCLUDE, ROOT, VERSION, shown
from tools.shared.sound.banks import sound_list

BUILD = ROOT / "build" / VERSION.name
WAVES_H = INCLUDE / "waves.h"
# The start of a macro definition with parameters, and of a macro invocation that defines a file
MACRO_RE = re.compile(r"^#define (\w+)\(([^)]*)\)", re.MULTILINE | re.ASCII)
FILE_RE = re.compile(r"(\w+)\((\w+), (WAVE_\w+)(?:, ([\w./]+))?\)", re.ASCII)
SEGMENT_RE = re.compile(r"SEGMENT\((\w+)\)", re.ASCII)


class File(NamedTuple):
    """An entry of include/waves.h, such as MODEL(tree, WAVE_TREE), and its group's RSP segment."""

    kind: str
    name: str
    id: str
    source: str | None
    segment: int


def preprocess_waves_h(host_cc: list[str]) -> str:
    """
    Evaluate the conditionals in include/waves.h for the current version.

    The header defines empty defaults for its macros. Defining each macro as itself first preserves
    the invocations.
    """
    text = WAVES_H.read_text(encoding="utf-8")
    definitions = [
        f"-D{name}({parameters})={name}({parameters})"
        for name, parameters in MACRO_RE.findall(text)
    ]
    return preprocess(host_cc, WAVES_H, "-P", *definitions)


def load_files(host_cc: list[str]) -> list[File]:
    """Return the current version's files in ROM order."""
    files = []
    segment = 0
    for line in preprocess_waves_h(host_cc).splitlines():
        if match := SEGMENT_RE.match(line):
            segment = int(match[1], 0)
        elif match := FILE_RE.match(line):
            kind, name, id, source = match.groups()
            files.append(File(kind, name, id, source, segment))
    if not files:
        raise AssetError(f"{shown(WAVES_H)}: no files found")

    counts = Counter(file.name for file in files)
    if repeated := [name for name, count in counts.items() if count > 1]:
        raise AssetError(f"{shown(WAVES_H)}: listed more than once: {', '.join(repeated)}")
    return files


def write_file_lists(files: list[File]) -> None:
    write_model_headers(files)
    write_texture_buffers(files)
    write_pic_textures(files)
    write_sound_banks()


def write_model_headers(files: list[File]) -> None:
    model_kinds = ("MODEL", "TEX_MODEL", "TEX_BSS_MODEL")
    models = [file.name for file in files if file.kind in model_kinds]
    stages = [name for name in models if name.startswith("stage_")]
    for header, names in (("models.h", models), ("stages.h", stages)):
        lines = [f'#include "gfx/{name}/{name}.h"' for name in names]
        write_if_changed(BUILD / "gfx" / header, lines)


def write_texture_buffers(files: list[File]) -> None:
    lines = []
    for file in files:
        if (DATA / f"gfx/{file.name}/textures.h").exists():
            lines += [
                f"WAVE_TEXTURES({file.name})",
                f'#include "gfx/{file.name}/textures.h"',
                f"WAVE_TEXTURES_END({file.name})",
            ]
    macros = ["WAVE_TEXTURES(name)", "TEXTURE_BUFFER(buffer, texture)", "WAVE_TEXTURES_END(name)"]
    write_macro_list(BUILD / "gfx/textures.h", macros, lines)


def write_pic_textures(files: list[File]) -> None:
    lines = []
    for file in files:
        if file.kind == "PIC":
            lines += [
                f"PIC_TEXTURES({file.name}, {file.id})",
                f'#include "tex/{file.name}/textures.h"',
            ]
    macros = ["PIC_TEXTURES(name, id)", "TEXTURE(name)"]
    write_macro_list(BUILD / "tex/textures.h", macros, lines)


def write_sound_banks() -> None:
    lines = [f"SOUND_BANK({name})" for name in sound_list().banks]
    write_macro_list(BUILD / "files/sound_banks.h", ["SOUND_BANK(name)"], lines)


def write_macro_list(path: Path, macros: list[str], lines: list[str]) -> None:
    """
    Generate a header consisting of macro invocations.

    Macros not defined by the including file receive an empty default (#ifndef). All macros are
    undefined (#undef) at the end.
    """
    names = [macro.partition("(")[0] for macro in macros]
    defaults = []
    for name, macro in zip(names, macros, strict=True):
        defaults += [f"#ifndef {name}", f"#define {macro}", "#endif"]
    removals = [f"#undef {name}" for name in names]
    write_if_changed(path, [*defaults, *lines, *removals])
