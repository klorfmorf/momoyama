from pathlib import Path

from tools.assets.sound.banks import FOLDER, sound_list
from tools.assets.sound.extract import write_samples
from tools.splat_ext.base import AssetSegment


class N64SegBank(AssetSegment):
    def __init__(self, *args, **kwargs) -> None:
        super().__init__(*args, **kwargs)
        self.bank, _, self.half = self.name.removeprefix("sound_").rpartition("_")

    def asset_paths(self) -> list[Path]:
        return [FOLDER / f"{self.bank}.{self.half}"]

    def should_split(self) -> bool:
        return self.extract and self.half == "ctl" and self.rom_start != self.rom_end

    def write_asset(self, rom_bytes: bytes) -> None:
        write_samples(sound_list().banks[self.bank], self.content(rom_bytes), rom_bytes[self.yaml["tbl"] :])
