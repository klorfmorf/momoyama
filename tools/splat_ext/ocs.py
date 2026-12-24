from tools.assets.ocs.extract import extract_ocs, write_header
from tools.splat_ext.base import ScriptSegment


class N64SegOcs(ScriptSegment):
    FOLDER = "ocs"
    SUFFIX = ".c"

    def script(self, rom_bytes: bytes) -> list[str]:
        write_header()
        return extract_ocs(self.name, self.content(rom_bytes))
