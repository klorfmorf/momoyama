from collections.abc import Callable
from typing import NamedTuple

import pygfxd
from pygfxd import GfxdArgType, GfxdCap, GfxdEndian, GfxdMacroId

from tools.assets.wave.kinds import COMMAND_SIZE

MAX_MACRO_LENGTH = 512

POINTER_ARGS = {
    GfxdArgType.Cimg,
    GfxdArgType.Dl,
    GfxdArgType.Lightptr,
    GfxdArgType.Lightsn,
    GfxdArgType.Lookatptr,
    GfxdArgType.Mtxptr,
    GfxdArgType.Timg,
    GfxdArgType.Tlut,
    GfxdArgType.Vpptr,
    GfxdArgType.Vtxptr,
    GfxdArgType.Zimg,
}


class Macro(NamedTuple):
    text: str
    size: int


def for_each_macro(data: bytes, visit: Callable[[], None]) -> None:
    def on_macro() -> int:
        visit()
        return 0

    pygfxd.gfxd_target(pygfxd.gfxd_f3dex)
    pygfxd.gfxd_endian(GfxdEndian.big, 4)
    pygfxd.gfxd_input_buffer(data)
    pygfxd.gfxd_macro_fn(on_macro)

    stops = (GfxdCap.stop_on_invalid, GfxdCap.stop_on_end)
    for stop in stops:
        pygfxd.gfxd_disable(stop)
    pygfxd.gfxd_execute()
    for stop in stops:
        pygfxd.gfxd_enable(stop)


def valid_commands(data: bytes) -> set[int]:
    offsets: set[int] = set()

    def visit() -> None:
        if pygfxd.gfxd_macro_id() != GfxdMacroId.Invalid:
            start = pygfxd.gfxd_macro_offset()
            size = pygfxd.gfxd_macro_packets() * COMMAND_SIZE
            offsets.update(range(start, start + size, COMMAND_SIZE))

    for_each_macro(data, visit)
    return offsets


def disassemble(data: bytes, format_pointer: Callable[[int], str]) -> dict[int, Macro]:
    offsets: list[int] = []
    sizes: list[int] = []

    def print_arg(index: int) -> None:
        if pygfxd.gfxd_arg_type(index) in POINTER_ARGS:
            _, addr, _ = pygfxd.gfxd_arg_value(index)
            pygfxd.gfxd_puts(format_pointer(addr))
        else:
            pygfxd.gfxd_arg_dflt(index)

    def visit() -> None:
        offsets.append(pygfxd.gfxd_macro_offset())
        sizes.append(pygfxd.gfxd_macro_packets() * COMMAND_SIZE)
        pygfxd.gfxd_macro_dflt()
        pygfxd.gfxd_puts("\n")

    output = pygfxd.gfxd_output_buffer(bytes(len(data) // COMMAND_SIZE * MAX_MACRO_LENGTH))
    pygfxd.gfxd_arg_fn(print_arg)
    for_each_macro(data, visit)
    pygfxd.gfxd_arg_fn(None)

    texts = pygfxd.gfxd_buffer_to_string(output).splitlines()
    return dict(zip(offsets, map(Macro, texts, sizes), strict=True))
