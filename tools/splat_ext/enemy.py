from tools.assets.enemy.extract import extract_objects, write_header
from tools.splat_ext.base import ScriptSegment


class N64SegEnemy(ScriptSegment):
    FOLDER = "enemy"

    def script(self, rom_bytes: bytes) -> list[str]:
        write_header()
        return extract_objects(self.name, self.content(rom_bytes))
