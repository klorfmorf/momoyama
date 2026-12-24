import logging
from collections.abc import Mapping

from tools.assets.generated import to_bytes, write_files
from tools.assets.symbol_files import Symbol, load_wave
from tools.assets.texture.sizes import size_macro
from tools.assets.wave.headers import FOLDER, includes, write_wave_headers
from tools.assets.wave.layout import WaveLayout
from tools.assets.wave.source import UnitSource

logger = logging.getLogger(__name__)

BUFFER_SOURCE = "textures.c"


def write_wave(layout: WaveLayout, refs: list[WaveLayout]) -> None:
    wave = layout.wave
    for item, address, target in layout.stray_pointers(refs):
        logger.warning(
            "%s: %s + 0x%X points to %s, but is written as a number, so it does not move with it",
            wave,
            item.name,
            address - item.start,
            target.name,
        )
    write_wave_headers(wave, layout.unnamed_symbols())
    sources = {unit.file: to_bytes(UnitSource(unit, layout, refs).lines()) for unit in layout.units}
    write_files(FOLDER / wave, f"wave/{wave}", sources)


def write_buffers(wave: str, unnamed: Mapping[int, Symbol]) -> None:
    lines = ['#include "data/files/texture_sizes.h"', *includes(wave), ""]
    for buffer in load_wave(wave).buffers:
        assert buffer.pic is not None
        lines.append(f"unsigned char {buffer.name}[{size_macro(buffer.pic)}];")
    write_wave_headers(wave, unnamed)
    write_files(FOLDER / wave, f"wave/{wave}_textures", {BUFFER_SOURCE: to_bytes(lines)})
