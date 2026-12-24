import logging
from abc import abstractmethod
from pathlib import Path

from splat.segtypes.common.segment import CommonSegment
from splat.segtypes.linker_entry import LinkerEntry
from splat.util import log

from tools.assets.errors import AssetError
from tools.assets.generated import to_bytes, write_files
from tools.assets.paths import DATA


class SplatHandler(logging.Handler):
    def emit(self, record: logging.LogRecord) -> None:
        log.write(self.format(record), status="warn")


_logger = logging.getLogger("tools.assets")
if not _logger.handlers:
    _logger.addHandler(SplatHandler(logging.WARNING))


class AssetSegment(CommonSegment):
    @abstractmethod
    def asset_paths(self) -> list[Path]:
        pass

    @abstractmethod
    def write_asset(self, rom_bytes: bytes) -> None:
        pass

    @staticmethod
    def is_data() -> bool:
        return True

    def get_section_flags(self) -> str:
        return "wa"

    def get_linker_entries(self) -> list[LinkerEntry]:
        sections = (self.get_linker_section_order(), self.get_linker_section_linksection())
        return [LinkerEntry(self, [path], path, *sections) for path in self.asset_paths()]

    def should_scan(self) -> bool:
        return False

    def should_split(self) -> bool:
        return self.extract

    def split(self, rom_bytes: bytes) -> None:
        try:
            self.write_asset(rom_bytes)
        except AssetError as error:
            log.error(f"{self.name}: {error}")

    @property
    def address(self) -> int:
        if self.vram_start is None:
            raise AssetError("the segment has no vram")
        return self.vram_start

    def content(self, rom_bytes: bytes) -> bytes:
        return rom_bytes[self.rom_start : self.rom_end]


class ScriptSegment(AssetSegment):
    FOLDER: str
    SUFFIX = ".txt"

    @abstractmethod
    def script(self, rom_bytes: bytes) -> list[str]:
        pass

    def file_name(self) -> str:
        return f"{self.name}{self.SUFFIX}"

    def asset_paths(self) -> list[Path]:
        return [DATA / self.FOLDER / self.file_name()]

    def write_asset(self, rom_bytes: bytes) -> None:
        if self.rom_start == self.rom_end:
            return
        source = to_bytes(self.script(rom_bytes))
        write_files(DATA / self.FOLDER, f"{self.FOLDER}/{self.name}", {self.file_name(): source})
