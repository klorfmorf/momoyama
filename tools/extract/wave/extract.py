"""Extract a wave into data/<version>/gfx/<wave>/."""

from tools.extract.anim import extract_animation
from tools.extract.symbol_files import load_wave
from tools.extract.wave.layout import Unit, WaveLayout
from tools.extract.wave.pieces import PUBLIC_KINDS, Kind
from tools.extract.wave.source import UnitSource
from tools.shared.errors import AssetError
from tools.shared.generated import header_lines


def extract_wave(layout: WaveLayout, refs: list[WaveLayout]) -> dict[str, list[str]]:
    wave = layout.wave
    files = {unit.file: unit_lines(unit, layout, refs) for unit in layout.units}
    files[f"{wave}.h"] = wave_header(layout)
    if layout.units:
        files[f"{wave}.ld"] = [f"gfx/{wave}/{unit.name}.o(.data)" for unit in layout.units]
    if buffers := load_wave(wave).buffers:
        files["textures.h"] = [f"TEXTURE_BUFFER({buffer.name}, {buffer.pic})" for buffer in buffers]
    return files


def unit_lines(unit: Unit, layout: WaveLayout, refs: list[WaveLayout]) -> list[str]:
    if not unit.is_animation:
        return UnitSource(unit, layout, refs).lines()

    def model_name(address: int) -> str:
        for other in (layout, *refs):
            if piece := other.piece_at(address):
                return piece.name
        raise AssetError(f"{layout.wave}: no symbol for the joint model at 0x{address:08X}")

    return extract_animation(unit.pieces, layout.data, layout.symbols, model_name)


def wave_header(layout: WaveLayout) -> list[str]:
    declared = [
        (layout.symbols[piece.start].ctype, piece.name)
        for piece in layout.pieces
        if piece.kind in PUBLIC_KINDS
    ]
    lines = ['#include "data/wave.h"']
    if declared:
        width = max(len(ctype) for ctype, _ in declared)
        lines += ["", *(f"extern {ctype:{width}} {name}[];" for ctype, name in declared)]
    if keys := key_arrays(layout):
        lines += ["", "// Compressed keys of each .anim file, named after its first animation"]
        lines += [f"extern unsigned char {name}[];" for name in keys]
    if load_wave(layout.wave).buffers:
        lines += ["", f'#include "gfx/{layout.wave}/textures.h"']
    return header_lines(layout.wave, lines)


def key_arrays(layout: WaveLayout) -> list[str]:
    """
    Return the names of the compressed key arrays of all animation files.

    PL_ACT in src/douchu/pl_change.h references these arrays to load the player motions.
    """
    names = []
    for unit in layout.units:
        header = next((piece for piece in unit.pieces if piece.kind is Kind.HEADER), None)
        has_keys = any(piece.kind is Kind.KEYS for piece in unit.pieces)
        if header and has_keys and layout.symbols[header.start].kind == "anim":
            names.append(f"{header.name}_keys")
    return names
