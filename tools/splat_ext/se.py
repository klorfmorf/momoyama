from tools.assets.se.extract import extract_sounds
from tools.splat_ext.base import ScriptSegment


class N64SegSe(ScriptSegment):
    FOLDER = "se"

    def script(self, rom_bytes: bytes) -> list[str]:
        return extract_sounds(self.name, self.content(rom_bytes), self.address)
