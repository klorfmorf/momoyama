"""Disassemble display lists to gbi.h macros using libgfxd."""

from collections.abc import Callable

import pygfxd
from pygfxd import GfxdArgType, GfxdCap, GfxdEndian

COMMAND_SIZE = 8
MAX_MACRO_LENGTH = 512
WORD_SIZE = 4

POINTERS = {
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


def disassemble(data: bytes, pointer: Callable[[int], str]) -> list[str]:
    """Return the macros of a display list, using pointer() to format addresses."""

    def print_argument(index: int) -> None:
        if pygfxd.gfxd_arg_type(index) in POINTERS:
            _, address, _ = pygfxd.gfxd_arg_value(index)
            pygfxd.gfxd_puts(pointer(address))
        else:
            pygfxd.gfxd_arg_dflt(index)

    def print_macro() -> int:
        pygfxd.gfxd_macro_dflt()
        pygfxd.gfxd_puts("\n")
        return 0

    pygfxd.gfxd_target(pygfxd.gfxd_f3dex)
    pygfxd.gfxd_endian(GfxdEndian.big, WORD_SIZE)
    pygfxd.gfxd_disable(GfxdCap.stop_on_end)
    pygfxd.gfxd_input_buffer(data)
    command_count = len(data) // COMMAND_SIZE
    output = pygfxd.gfxd_output_buffer(bytes(command_count * MAX_MACRO_LENGTH))
    pygfxd.gfxd_macro_fn(print_macro)
    pygfxd.gfxd_arg_fn(print_argument)
    pygfxd.gfxd_execute()
    return list(pygfxd.gfxd_buffer_to_string(output).splitlines())
