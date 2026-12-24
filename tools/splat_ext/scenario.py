from tools.assets.rom_files import rom_files
from tools.assets.scenario.extract import Script
from tools.assets.scenario.script import script_name
from tools.splat_ext.base import ScriptSegment
from tools.splat_ext.scenario_symbols import load_code_symbols


class N64SegScenario(ScriptSegment):
    FOLDER = "txt"

    def file_name(self) -> str:
        return script_name(self.name)

    def script(self, rom_bytes: bytes) -> list[str]:
        return Script(
            name=self.name,
            wave=rom_files()[self.get_most_parent().name].number,
            vram=self.address,
            data=self.content(rom_bytes),
            code_symbols=load_code_symbols(rom_bytes),
        ).lines()
