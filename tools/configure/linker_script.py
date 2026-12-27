"""Generate a GNU linker script and the entry stub from the segments in the spec file."""

from collections.abc import Iterator
from itertools import combinations

from tools.configure.spec import Segment, Spec
from tools.link.link_code import ALIASES
from tools.shared.errors import AssetError

ENTRY_STUB_SIZE = 0x50
MAX_BOOT_SIZE = 0x100000  # Amount of ROM data loaded by the console at boot

DIRECTLY_MAPPED = 0x80000000

HEADER = "src/sys/header.o"
ENTRY_STUB = "spec/entry.o"

# The instructions of makerom's stub, in the order produced by the IRIX assembler. The size is
# loaded using two symbols because %hi assumes sign extension, which ori does not perform
ENTRY_STUB_SOURCE = """\
/* Clears the bss of the segment {name} and starts the game */

    .set noreorder
    .set noat

    .section .text

    .globl entry
    .type entry, @function
entry:
    lui     $t0, %hi(_{name}SegmentBssStart)
    lui     $t1, %lo(entry_clear_size_upper)
    addiu   $t0, $t0, %lo(_{name}SegmentBssStart)
    ori     $t1, $t1, %lo(entry_clear_size)
clear:
    addi    $t1, $t1, -8
    sw      $zero, 0($t0)
    sw      $zero, 4($t0)
    bnez    $t1, clear
     addi   $t0, $t0, 8
    lui     $t2, %hi({entry})
    lui     $sp, %hi({stack})
    addiu   $t2, $t2, %lo({entry})
    jr      $t2
     addiu  $sp, $sp, %lo({stack})
    .org {size}
"""


def linker_script(spec: Spec) -> list[str]:
    """
    Return the linker script. The symbol __rom is the next free ROM address.

    Each segment receives the same symbols as in makerom, such as _<name>SegmentRomStart.
    """
    lines = [f"{alias} = {name};" for alias, name in ALIASES.items()]
    lines += [
        "SECTIONS",
        "{",
        "    __rom = 0;",
        f"    .header 0 : AT(0) {{ {HEADER}(.data) }}",
        "    __rom += SIZEOF(.header);",
    ]
    for segment in spec.segments:
        if "BOOT" in segment.flags:
            lines += entry_section(segment)
        lines += raw_section(segment) if "RAW" in segment.flags else object_sections(segment)
    lines += overlap_checks(spec)
    lines += [
        "    /* Catches all objects and sections not included in any segment */",
        "    .unlisted 0 : AT(0) { *(.text .data .rodata .bss COMMON) }",
        '    ASSERT(SIZEOF(.unlisted) == 0, "sections missing in spec (.unlisted in mnsg.map)")',
        "    /DISCARD/ : { *(*) }",
        "}",
    ]
    return lines


def objects(spec: Spec) -> Iterator[str]:
    """Yield the objects linked by the script."""
    yield HEADER
    yield ENTRY_STUB
    for segment in spec.segments:
        for file in segment.files:
            yield raw_object(file) if "RAW" in segment.flags else file


def raw_object(file: str) -> str:
    """Return the object containing a RAW file, since GNU ld can only place objects."""
    return f"{file}.o"


def entry_stub(spec: Spec) -> str:
    """Return the entry stub's assembly code."""
    boot = spec.segments[0]
    if boot.entry is None or boot.stack is None:
        raise AssetError(f"spec: BOOT segment {boot.name!r} needs 'entry' and 'stack'")

    symbol, offset = boot.stack
    stack = f"{symbol} + 0x{offset:X}" if symbol else f"0x{offset:X}"
    return ENTRY_STUB_SOURCE.format(
        name=boot.name, entry=boot.entry, stack=stack, size=ENTRY_STUB_SIZE
    )


def entry_section(segment: Segment) -> list[str]:
    symbol = f"_{segment.name}Segment"
    return [
        f"    .entry 0x{segment.address:X} : AT(__rom) {{ {ENTRY_STUB}(.text) }}",
        "    __rom += SIZEOF(.entry);",
        f"    entry_clear_size = {symbol}BssEnd - {symbol}BssStart;",
        "    entry_clear_size_upper = entry_clear_size >> 16;",
    ]


def start_address(segment: Segment) -> str:
    if segment.after is None:
        assert segment.address is not None
        # The entry stub precedes the BOOT segment
        is_boot = "BOOT" in segment.flags
        address = segment.address + ENTRY_STUB_SIZE if is_boot else segment.address
        return f"0x{address:X}"

    ends = [f"_{name}SegmentEnd" for name in segment.after.segments]
    end = ends[0]
    if segment.after.function:
        end = f"{segment.after.function.upper()}({', '.join(ends)})"
    # Every segment is padded to a multiple of 16 bytes
    return f"ALIGN({end}, {segment.align})" if segment.align else end


def raw_section(segment: Segment) -> list[str]:
    lines = [f"    .{segment.name} 0 : AT(__rom) SUBALIGN(16)", "    {"]
    lines += [f"        {raw_object(file)}(.data)" for file in segment.files]
    return [*lines, "    }", *rom_symbols(segment)]


def object_sections(segment: Segment) -> list[str]:
    name = segment.name
    symbol = f"_{name}Segment"
    lines = [
        f"    .{name} {start_address(segment)} : AT(__rom) SUBALIGN(16)",
        "    {",
        "        FILL(0)",
        f"        {symbol}Start = .;",
        f"        {symbol}TextStart = .;",
    ]
    lines += [f"        {file}(.text)" for file in segment.files]
    lines += [
        "        . = ALIGN(16);",
        f"        {symbol}TextEnd = .;",
        f"        {symbol}DataStart = .;",
    ]
    for file in segment.files:
        lines += [f"        {file}(.data)", f"        {file}(.rodata)"]
    lines += [
        "        . = ALIGN(16);",
        f"        {symbol}DataEnd = .;",
        "    }",
        # Requires an explicit address, because GNU ld discards the section above if it is empty
        f"    .{name}_bss {symbol}DataEnd (NOLOAD) : AT(__rom) SUBALIGN(16)",
        "    {",
        f"        {symbol}BssStart = .;",
    ]
    lines += [f"        {file}(.bss COMMON)" for file in segment.files]
    lines += [
        "        . = ALIGN(16);",
        f"        {symbol}BssEnd = .;",
        f"        {symbol}End = .;",
        "    }",
        *rom_symbols(segment),
    ]
    if "BOOT" in segment.flags:
        condition = f"SIZEOF(.{name}) <= 0x{MAX_BOOT_SIZE:X}"
        lines.append(f'    ASSERT({condition}, "BOOT segment {name} is too large to be loaded")')
    if segment.max_size is not None:
        condition = f"{symbol}End - {symbol}Start <= 0x{segment.max_size:X}"
        lines.append(f'    ASSERT({condition}, "segment {name} is larger than its maxsize")')
    return lines


def overlap_checks(spec: Spec) -> list[str]:
    """
    Return assertions that prevent segments in directly mapped memory from overlapping.

    Segments placed with "after" may overlap, since overlays replace each other.
    """
    in_memory = [
        segment
        for segment in spec.segments
        if segment.after or (segment.address and segment.address >= DIRECTLY_MAPPED)
    ]
    lines = []
    for first, second in combinations(in_memory, 2):
        if first.after and second.after:
            continue
        is_before = f"_{first.name}SegmentEnd <= _{second.name}SegmentStart"
        is_behind = f"_{first.name}SegmentStart >= _{second.name}SegmentEnd"
        message = f"segments {first.name} and {second.name} overlap"
        lines.append(f'    ASSERT({is_before} || {is_behind}, "{message}")')
    return lines


def rom_symbols(segment: Segment) -> list[str]:
    symbol = f"_{segment.name}Segment"
    return [
        f"    {symbol}RomStart = __rom;",
        f"    __rom = ALIGN(__rom + SIZEOF(.{segment.name}), 16);",
        f"    {symbol}RomEnd = __rom;",
    ]
