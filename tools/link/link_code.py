"""
Join a code segment's objects into a single object, as the developers did using ld -r.

This places all of the segment's .data before its .rodata, matching the ROM. makerom would alternate
between the .data and .rodata of each object.

If the segment is linked with libultra, the library members must be placed in the order in which the
IRIX linker loaded them. GNU ld uses the library order instead, so this tool determines the original
order and passes it to GNU ld in a linker script.
"""

import argparse
import shlex
import subprocess
import sys
from collections import deque
from collections.abc import Iterable, Iterator
from pathlib import Path

from tools.link.elf import Symbol, global_symbols
from tools.link.lib_archive import archive_members
from tools.shared.command_line import errors_to_exit, make_parser
from tools.shared.errors import AssetError
from tools.shared.generated import write_if_changed

SECTIONS = (".text", ".data", ".rodata", ".bss")

# IDO replaces calls to sqrtf with an instruction. Code that calls the function uses another name
ALIASES = {"_nsqrtf": "sqrtf"}


class Library:
    def __init__(self, data: bytes) -> None:
        self.symbols: dict[str, list[Symbol]] = {}
        self.member_of: dict[str, str] = {}
        for member, start, size in archive_members(data):
            symbols = list(global_symbols(data[start : start + size]))
            self.symbols[member] = symbols
            for symbol in symbols:
                if symbol.is_defined:
                    self.member_of.setdefault(symbol.name, member)


def referenced_names(symbols: Iterable[Symbol]) -> Iterator[str]:
    """
    Yield the undefined symbols that cause the linker to search the library.

    With -g3, objects list all variables declared in their headers. The linker ignores unused
    variables, but not unused functions.
    """
    for symbol in symbols:
        if not symbol.is_defined and (symbol.has_relocation or symbol.is_function):
            yield ALIASES.get(symbol.name, symbol.name)


def library_order(arguments: list[str], library: Library) -> list[str]:
    """
    Return the members required by the arguments, in the order in which IRIX ld loads them.

    IRIX ld resolves undefined symbols in order of first use. The undefined symbols of a loaded
    member are appended to the queue.
    """
    defined: set[str] = set()
    queue: deque[str] = deque()
    for argument in arguments:
        if argument.startswith("-u "):
            name = argument.removeprefix("-u ")
            if name not in library.member_of:
                raise AssetError(f"link_code: the library does not define {name} (-u)")
            queue.append(name)
        else:
            symbols = list(global_symbols(Path(argument).read_bytes()))
            defined.update(symbol.name for symbol in symbols if symbol.is_defined)
            queue.extend(referenced_names(symbols))

    members = []
    while queue:
        name = queue.popleft()
        if name in defined or name not in library.member_of:
            continue
        member = library.member_of[name]
        symbols = library.symbols[member]
        members.append(member)
        defined.update(symbol.name for symbol in symbols if symbol.is_defined)
        queue.extend(referenced_names(symbols))
    return members


def linker_script(inputs: list[str]) -> list[str]:
    lines = ["SECTIONS", "{"]
    for section in SECTIONS:
        lines += [f"    {section} : SUBALIGN(16)", "    {"]
        lines += [f"        {name}({section})" for name in inputs]
        lines += ["    }"]
    # Discards debug information, some of which GNU ld cannot join, and library members that GNU ld
    # loads for unused variables (such as the video modes)
    lines += ["    /DISCARD/ : { *(*) }", "}"]
    return lines


def link(args: argparse.Namespace) -> None:
    arguments = args.arguments.read_text(encoding="utf-8").splitlines()
    script = args.out.with_name(f"{args.out.name}.ld")
    inputs = [argument for argument in arguments if not argument.startswith("-u ")]
    command = [*shlex.split(args.ld), "-r", "-T", str(script), "-o", str(args.out)]
    for argument in arguments:
        command += shlex.split(argument)

    if args.library:
        library = Library(args.library.read_bytes())
        members = library_order(arguments, library)
        inputs += [f"{args.library}:{member}" for member in members]
        command.append(str(args.library))

    write_if_changed(script, linker_script(inputs))
    result = subprocess.run(command, check=False)
    if result.returncode:
        sys.exit(result.returncode)


def main() -> None:
    parser = make_parser("Join a code segment's objects into a single object.")
    parser.add_argument(
        "arguments", type=Path, help="file listing objects and -u options, one per line"
    )
    parser.add_argument("out", type=Path, help="output object")
    parser.add_argument("--ld", required=True, help="MIPS linker command")
    parser.add_argument(
        "--library", type=Path, help="library that provides the undefined functions"
    )
    args = parser.parse_args()
    with errors_to_exit():
        link(args)


if __name__ == "__main__":
    main()
