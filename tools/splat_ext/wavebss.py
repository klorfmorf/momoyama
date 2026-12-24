from pathlib import Path

from splat.segtypes.common.bss import CommonSegBss
from splat.util import log

from tools.assets.errors import AssetError
from tools.assets.wave.extract import BUFFER_SOURCE, write_buffers
from tools.assets.wave.headers import FOLDER
from tools.splat_ext import wave_layouts


class N64SegWavebss(CommonSegBss):
    def __init__(self, *args, **kwargs) -> None:
        super().__init__(*args, **kwargs)
        self.wave = self.name.rpartition("/")[2]

    def out_path(self) -> Path:
        return FOLDER / self.wave / BUFFER_SOURCE

    def should_scan(self) -> bool:
        return False

    def should_split(self) -> bool:
        return self.extract

    def split(self, rom_bytes: bytes) -> None:
        try:
            has_layout = wave_layouts.has_layout(self.wave)
            unnamed = wave_layouts.load(self.wave, rom_bytes).unnamed_symbols() if has_layout else {}
            write_buffers(self.wave, unnamed)
        except AssetError as error:
            log.error(f"{self.name}: {error}")
