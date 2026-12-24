from pathlib import Path

from tools.assets.symbol_files import load_wave
from tools.assets.wave.extract import write_wave
from tools.assets.wave.headers import FOLDER
from tools.assets.wave.layout import WaveLayout
from tools.splat_ext import wave_layouts
from tools.splat_ext.base import AssetSegment


class N64SegWave(AssetSegment):
    def __init__(self, *args, **kwargs) -> None:
        super().__init__(*args, **kwargs)
        self.wave = self.name.rpartition("/")[2]
        self.refs: list[str] = self.yaml.get("refs", []) if isinstance(self.yaml, dict) else []
        self.layout: WaveLayout | None = None
        wave_layouts.register(self.wave, self.load_layout)

    def asset_paths(self) -> list[Path]:
        units = self.layout.units if self.layout else []
        return [FOLDER / self.wave / file for file in (*(unit.file for unit in units), *load_wave(self.wave).new_files)]

    def write_asset(self, rom_bytes: bytes) -> None:
        write_wave(self.load_layout(rom_bytes), [wave_layouts.load(ref, rom_bytes) for ref in self.refs])

    def load_layout(self, rom_bytes: bytes) -> WaveLayout:
        if self.layout is None:
            self.layout = WaveLayout(self.wave, self.address, self.content(rom_bytes), load_wave(self.wave).original)
        return self.layout
