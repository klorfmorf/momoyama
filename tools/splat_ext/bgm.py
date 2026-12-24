from tools.assets.bgm.extract import Entry, extract_bgm
from tools.splat_ext.base import ScriptSegment


class N64SegBgm(ScriptSegment):
    FOLDER = "bgm"

    def script(self, rom_bytes: bytes) -> list[str]:
        return extract_bgm(self.content(rom_bytes), Entry(**{name: self.yaml[name] for name in Entry._fields}))
