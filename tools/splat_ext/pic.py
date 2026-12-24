from pathlib import Path

from tools.assets.texture.extract import texture_paths, write_textures
from tools.splat_ext.base import AssetSegment


class N64SegPic(AssetSegment):
    def asset_paths(self) -> list[Path]:
        return texture_paths(self.name)

    def write_asset(self, rom_bytes: bytes) -> None:
        write_textures(self.name, self.content(rom_bytes))
