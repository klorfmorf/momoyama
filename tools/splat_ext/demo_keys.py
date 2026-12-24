from tools.assets.demo_keys.extract import extract_demo_keys, write_header
from tools.splat_ext.base import ScriptSegment


class N64SegDemo_keys(ScriptSegment):
    FOLDER = "demo_keys"
    SUFFIX = ".c"

    def script(self, rom_bytes: bytes) -> list[str]:
        write_header()
        return extract_demo_keys(self.name, self.content(rom_bytes))
