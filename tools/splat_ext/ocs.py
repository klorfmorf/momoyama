from tools.assets.ocs.extract import extract_ocs
from tools.splat_ext.base import ScriptSegment


class N64SegOcs(ScriptSegment):
    FOLDER = "ocs"
    SUFFIX = ".c"

    def script(self, rom_bytes: bytes) -> list[str]:
        return extract_ocs(self.name, self.content(rom_bytes))
