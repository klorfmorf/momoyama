import re
from dataclasses import dataclass
from pathlib import Path

import ninja_syntax

from tools.assets.anim.script import SUFFIX as ANIMATION_SUFFIX
from tools.assets.errors import AssetError
from tools.assets.paths import ROOT
from tools.assets.sound.banks import FOLDER, Bank, sound_list
from tools.assets.sound.codebook import record_path
from tools.assets.symbol_files import load_textures
from tools.python_deps import python_deps

VADPCM_ENC = "build/tools/vadpcm_enc"
TABLEDESIGN = "build/tools/tabledesign"
VADPCM_UNDO = "build/tools/vadpcm_undo"

SOUND_LIST = "config/usa/sound.txt"
SOUND_COMPILER = "tools.assets.sound.compile"
CODEBOOK_MAKER = "tools.assets.sound.codebook"
TEXTURE_COMPILER = "tools.assets.texture.compile"


@dataclass(frozen=True)
class Script:
    rule: str
    config: tuple[str, ...] = ()
    has_depfile: bool = False
    makes_c: bool = True

    @property
    def module(self) -> str:
        return f"tools.assets.{self.rule}.compile"


SCRIPTS = {
    "data/txt": Script("scenario", config=("config/files.txt",), has_depfile=True),
    "data/enemy": Script("enemy", config=("config/objects.txt",)),
    "data/bgm": Script("bgm", config=(SOUND_LIST,), makes_c=False),
    "data/se": Script("se", config=(SOUND_LIST,)),
}
SCRIPTS_BY_SUFFIX = {ANIMATION_SUFFIX: Script("anim")}


def find_script(src: str) -> Script | None:
    path = Path(src)
    return SCRIPTS_BY_SUFFIX.get(path.suffix) or SCRIPTS.get(str(path.parent))


class AssetRules:
    def __init__(self, ninja: ninja_syntax.Writer, build_dir: str) -> None:
        self.ninja = ninja
        self.build_dir = build_dir

    def write_rules(self, *, ld_cmd: str, objcopy_cmd: str) -> None:
        for script in (*SCRIPTS.values(), *SCRIPTS_BY_SUFFIX.values()):
            self.ninja.rule(
                script.rule,
                f"$python -m {script.module} $in $out",
                description=f"{script.rule.replace('_', ' ').upper()} $in",
                depfile="$out.d" if script.has_depfile else None,
                deps="gcc" if script.has_depfile else None,
            )
        self.ninja.rule("pic", f"$python -m {TEXTURE_COMPILER} $in $out $flags", description="PIC $in")
        self.ninja.rule(
            "tex",
            f"{ld_cmd} -r -b binary -o $out $in"
            f" && {objcopy_cmd} --redefine-sym _binary_${{symbol}}_start=$name"
            " --strip-symbol _binary_${symbol}_end --strip-symbol _binary_${symbol}_size $out",
            description="TEX $in",
        )
        self.ninja.rule("adpcm", f"{VADPCM_ENC} -c $table $in $out", description="ADPCM $in")
        self.ninja.rule(
            "codebook",
            f"$python -m {CODEBOOK_MAKER} $in $out {TABLEDESIGN}",
            description="CODEBOOK $in",
            restat=True,
        )
        self.ninja.rule("bank", f"$python -m {SOUND_COMPILER} $bank $folder $out", description="BANK $bank")

    def script_to_c(self, src: str) -> str | None:
        script = find_script(src)
        if script is None or not script.makes_c:
            return None
        source = f"{self.build_dir}/{src}.c"
        self.ninja.build(source, script.rule, src, implicit=self.script_deps(script))
        return source

    def emit(self, obj: str, src: str) -> bool:
        path = Path(src)
        if script := find_script(src):
            data = f"{self.build_dir}/{path.with_suffix('.bin')}"
            self.ninja.build(data, script.rule, src, implicit=self.script_deps(script))
            self.ninja.build(obj, "bin", data)
        elif path.is_relative_to("data/tex"):
            self.emit_texture(obj, path)
        elif path.is_relative_to("data/sound"):
            self.ninja.build(obj, "bin", f"{self.build_dir}/{src}")
            if path.suffix == ".ctl":
                self.emit_bank(sound_list().banks[path.stem])
        else:
            return False
        return True

    @staticmethod
    def script_deps(script: Script) -> list[str]:
        return [*python_deps(script.module), *script.config]

    def emit_texture(self, obj: str, path: Path) -> None:
        texture = next(texture for texture in load_textures(path.parent.name) if texture.file == path.name)
        data = f"{self.build_dir}/{path.parent}/{texture.built_file}"
        self.ninja.build(
            data,
            "pic",
            str(path),
            implicit=python_deps(TEXTURE_COMPILER),
            variables={"flags": f"--flaw {texture.flaw}" if texture.flaw else ""},
        )
        self.ninja.build(obj, "tex", data, variables={"name": texture.name, "symbol": re.sub(r"\W", "_", data)})

    def emit_bank(self, bank: Bank) -> None:
        folder = (FOLDER / bank.name).relative_to(ROOT)
        record = record_path(bank.name)
        codebook_deps = [TABLEDESIGN, *python_deps(CODEBOOK_MAKER)]
        samples = []
        for instrument in bank.samples:
            aiff = folder / f"{instrument.name}.aiff"
            if instrument.rom is None and not (ROOT / aiff).exists():
                raise AssetError(f"{SOUND_LIST}:{instrument.line}: error: {instrument.name} has no sample {aiff}")
            aifc = f"{self.build_dir}/{aiff.with_suffix('.aifc')}"
            table = f"{self.build_dir}/{aiff.with_suffix('.table')}"
            own_table = aiff.with_suffix(".table")
            self.ninja.build(
                table,
                "codebook",
                str(aiff),
                implicit=[
                    *([str(own_table)] if (ROOT / own_table).exists() else []),
                    *([str(record.relative_to(ROOT))] if record.exists() else []),
                    *codebook_deps,
                ],
            )
            self.ninja.build(aifc, "adpcm", str(aiff), implicit=[table, VADPCM_ENC], variables={"table": table})
            samples.append(aifc)
        self.ninja.build(
            [f"{self.build_dir}/{folder}.{half}" for half in ("ctl", "tbl")],
            "bank",
            implicit=[*python_deps(SOUND_COMPILER), SOUND_LIST, *samples],
            variables={"bank": bank.name, "folder": f"{self.build_dir}/{folder}"},
        )
