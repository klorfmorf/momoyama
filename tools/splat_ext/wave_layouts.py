from collections.abc import Callable

from tools.assets.file_list import files
from tools.assets.symbol_files import load_wave
from tools.assets.wave.layout import WaveLayout

_loaders: dict[str, Callable[[bytes], WaveLayout]] = {}


def register(wave: str, loader: Callable[[bytes], WaveLayout]) -> None:
    _loaders[wave] = loader


def has_layout(wave: str) -> bool:
    return wave in _loaders


def load(wave: str, rom_bytes: bytes) -> WaveLayout:
    if has_layout(wave):
        return _loaders[wave](rom_bytes)
    segment = next(file.segment for file in files() if file.name == wave)
    return WaveLayout(wave, segment << 24, b"", load_wave(wave).original)
