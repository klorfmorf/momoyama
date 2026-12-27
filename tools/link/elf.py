"""Read the global symbols of ELF objects using ultralib's ELF library."""

import sys
from collections.abc import Iterator
from typing import NamedTuple

from tools.shared.paths import ROOT

# libelf.py imports mdebug.py from the same directory, which must therefore be in the path
sys.path.append(str(ROOT / "lib/ultralib/tools"))

from libelf import SB_LOCAL, SHN_UND, ST_FUNC, ElfFile


class Symbol(NamedTuple):
    name: str
    is_defined: bool
    is_function: bool
    has_relocation: bool


def global_symbols(data: bytes) -> Iterator[Symbol]:
    """Yield an object's global symbols in symbol table order."""
    elf_file = ElfFile(data)
    if elf_file.symtab is None:
        return

    relocated: set[int] = set()
    for section in elf_file.sections:
        if section.is_rel():
            relocated.update(relocation.sym_index for relocation in section.relocations)

    for index, symbol in enumerate(elf_file.symtab.symbol_entries):
        if symbol.bind == SB_LOCAL:
            continue
        yield Symbol(
            name=symbol.name,
            is_defined=symbol.st_shndx != SHN_UND,
            is_function=symbol.type == ST_FUNC,
            has_relocation=index in relocated,
        )
