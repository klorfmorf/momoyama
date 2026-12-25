#!/usr/bin/env python3
import argparse
import io
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

import ninja_syntax
import yaml

from tools.assets import build_rules, file_tables
from tools.assets.bgm import tables as bgm_tables
from tools.assets.build_rules import AssetRules
from tools.assets.command_line import errors_to_exit
from tools.assets.generated import recorded_files
from tools.assets.ocs import header as ocs_header
from tools.assets.paths import shown
from tools.assets.scenario import names as scenario_names
from tools.assets.se import header as se_header
from tools.assets.sound import room as sound_room
from tools.assets.sound.banks import FOLDER as SAMPLES
from tools.assets.sound.banks import sound_list
from tools.assets.texture import sizes
from tools.download_tool import load_tool
from tools.python_deps import python_deps

ROOT = Path(__file__).resolve().parent
ULTRALIB = "lib/ultralib"
TEXTURE_SIZES = str(sizes.OUTPUT.relative_to(ROOT))
SE_HEADER = str(se_header.OUTPUT.relative_to(ROOT))
OCS_HEADER = str(ocs_header.OUTPUT.relative_to(ROOT))
BGM_TABLES = [str(path.relative_to(ROOT)) for path in bgm_tables.OUTPUTS]
SOUND_ROOM = str(sound_room.OUTPUT.relative_to(ROOT))
ASSET_HEADERS = {
    "data/gfx/": [TEXTURE_SIZES],
    "data/ocs/": [OCS_HEADER],
    "data/se/": [SE_HEADER],
    "src/enemy/": [OCS_HEADER],
    "src/sys/": [SE_HEADER, *BGM_TABLES, SOUND_ROOM],
}

INCLUDES = [
    "-Iinclude",
    f"-I{ULTRALIB}/include",
    f"-I{ULTRALIB}/include/PR",
    f"-I{ULTRALIB}/include/compiler/ido",
    "-Isrc",
    "-I.",
]
DEFINES = [
    "-D_LANGUAGE_C",
    "-D_FINALROM",
    "-DF3DEX_GBI",
    "-D__sgi",
    "-DNDEBUG",
    "-DBUILD_VERSION=VERSION_I",
    '-DBUILD_VERSION_STRING="2.0I"',
    "-DUSA_0",
]
CFLAGS = [
    *("-G", "0"),
    "-non_shared",
    "-Xfullwarn",
    "-Xcpluscomm",
    *INCLUDES,
    "-Wab,-r4300_mul",
    *("-woff", "649,838,712"),
    *DEFINES,
]
MIPSISA = "-mips2"
OPTFLAGS = "-O2"
OPTFLAGS_OVERRIDES = {
    "src/sys/audiomgr.c": "-O2 -g3",
    "src/sys/bit_reader.c": "-O2 -g3",
    "src/sys/spline.c": "-O2 -g3",
    "src/sys/is_debug.c": "-O2 -g3",
    "src/sys/sd_main.c": "-O2 -g3",
    "src/sys/sd_sub1.c": "-O2 -g3",
    "src/sys/sd_sub2.c": "-O2 -g3",
    "src/showtitle/showtitle_stamp.c": "-O2 -g3",
}
ENCODING = "Shift_JIS"
ENCODING_OVERRIDES = {
    "src/actor/enemies_4.c": "EUC-JP",
    "src/actor/platforms.c": "EUC-JP",
    "src/actor/townsfolk.c": "EUC-JP",
}
CHECK_FLAGS = [
    "-m32",
    "-fno-builtin",
    "-fsyntax-only",
    "-fsigned-char",
    "-std=gnu90",
    "-Wall",
    "-Wextra",
    "-Wno-format-security",
    "-Wno-unknown-pragmas",
    "-Wno-unused-parameter",
    "-Wno-unused-variable",
    "-Wno-missing-braces",
    "-Wno-int-conversion",
    "-Wno-unterminated-string-initialization",
    "-Wno-unused-value",
    *INCLUDES,
    *DEFINES,
]
ASFLAGS = ["-EB", "-mtune=vr4300", "-march=vr4300", "-mabi=32", "-Iinclude", "-I."]

VADPCM_SOURCES = ["vencode.c", "vpredictor.c", "quant.c", "util.c"]
TABLEDESIGN_SOURCES = ["tabledesign.c", "codebook.c", "estimate.c", "print.c"]
VADPCM_UNDO_SOURCE = "tools/assets/sound/vadpcm_undo.c"
SOUND_INCLUDE = "tools/assets/sound/include"
HOST_CFLAGS = ["-O2", "-w", "-ffp-contract=off"]

CROSS_PREFIXES = ("mips-linux-gnu-", "mips64-linux-gnu-", "mips64-elf-")
LD_EMULATIONS = ("elf32btsmip", "elf32ebmip")
ROM_SIZE = 0x2000000

CONFIG = Path("config/usa")
BASEROM = CONFIG / "baserom.z64"
DECOMPRESSED = CONFIG / "baserom.decompressed.z64"
CHECKSUMS = CONFIG / "mnsg.sha1"
SPLAT_YAML = CONFIG / "splat.yaml"
FILE_LISTS = ["config/files.txt", str(CONFIG / "rom_files.txt")]
UNDEFINED_SYMS = CONFIG / "reloc_addrs/undefined_syms.txt"

SPLIT = Path(".splat/usa")
FULL_SPLAT_YAML = SPLIT / "splat.yaml"
SPLIT_LD_SCRIPT = SPLIT / "split.ld"
LD_SCRIPT = SPLIT / "mnsg.ld"
AUTO_LD_SCRIPTS = [SPLIT / "undefined_syms_auto.ld", SPLIT / "undefined_funcs_auto.ld"]

BUILD = Path("build/usa")
SOUND_NAMES = SPLIT / "sound_names.txt"
SCENARIO_NAMES = SPLIT / "scenario_names.txt"
SPLIT_STAMP = BUILD / "split.stamp"
RESTORE_STAMP = BUILD / "restore.stamp"
OVERLAYS_STAMP = BUILD / "overlays.ok"
ELF = BUILD / "mnsg.elf"
MAP = BUILD / "mnsg.map"
ROM = BUILD / "mnsg.z64"
COMPRESSED_ROM = BUILD / "mnsg.compressed.z64"
ULTRALIB_ARCHIVE = f"{ULTRALIB}/build/I/libultra_rom/libultra_rom.a"
LIBULTRA = BUILD / "lib/libultra_rom.a"

WRONG_ROM = "The build needs the US version of the game, in big-endian order (.z64)."
CHANGED_ROM = "This is normal if you changed the game. You can still run the ROM."


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        usage="%(prog)s [options]",
        description="Set up the build. When it is done, run ninja to build the game.",
        add_help=False,
    )

    options = parser.add_argument_group("options")
    options.add_argument("-h", "--help", action="help", help="Show this help message.")
    options.add_argument(
        "--profiler",
        action="store_true",
        help="Show how busy the CPU and RCP are while you play.",
    )
    options.add_argument(
        "--no-check",
        action="store_true",
        help="Turn off the syntax check. Ninja will no longer notice when you change a header.",
    )

    tools = parser.add_argument_group("tools", "You only need these if the build cannot find the right tool.")
    tools.add_argument("--cross", metavar="PREFIX", help="The prefix of your MIPS binutils, such as mips-linux-gnu-.")
    tools.add_argument(
        "--host-cc",
        metavar="COMPILER",
        default=os.environ.get("HOST_CC", "gcc"),
        help="The C compiler for your own computer. This is normally gcc.",
    )
    tools.add_argument(
        "--ido",
        type=Path,
        metavar="PATH",
        help="The path to cc from your own copy of IDO 5.3. Without it, the build downloads IDO for you.",
    )
    return parser.parse_args()


def find_cross(prefix: str | None) -> str:
    candidates = CROSS_PREFIXES if prefix is None else (prefix,)
    for candidate in candidates:
        if shutil.which(f"{candidate}ld"):
            return candidate
    sys.exit(f"configure: there is no {' or '.join(f'{candidate}ld' for candidate in candidates)}; see README.md")


def find_ld_emulation(cross: str) -> str:
    supported = subprocess.run([f"{cross}ld", "-V"], capture_output=True, text=True, check=True).stdout.split()
    for emulation in LD_EMULATIONS:
        if emulation in supported:
            return emulation
    sys.exit(f"configure: {cross}ld has none of {', '.join(LD_EMULATIONS)}")


def linked_objects() -> dict[str, str]:
    pattern = rf"\b({re.escape(str(BUILD))}/([^\s:]+?)\.o)\("
    objects = dict(re.findall(pattern, LD_SCRIPT.read_text(encoding="utf-8")))
    if not objects:
        sys.exit(f"configure: {LD_SCRIPT} has no objects")
    return objects


def split_deps() -> list[str]:
    options = yaml.safe_load(SPLAT_YAML.read_text(encoding="utf-8"))["options"]
    extensions = Path(options["extensions_path"])
    modules = [".".join(path.with_suffix("").parts) for path in sorted(extensions.glob("*.py"))]
    return [
        *options["symbol_addrs_path"],
        *options["reloc_addrs_path"],
        *python_deps(*modules),
        *name_files(),
        str(CONFIG / "ocs.txt"),
        "config/objects.txt",
        str(SCENARIO_NAMES),
    ]


def name_files() -> list[str]:
    return [str(path) for folder in ("wave", "tex") for path in sorted((CONFIG / folder).glob("*.txt"))]


def tool_scripts() -> list[str]:
    patterns = ("*.py", "assets/**/*.py", "build/*.py", "splat_ext/*.py")
    return [str(path) for pattern in patterns for path in sorted(Path("tools").glob(pattern))]


class Build:
    def __init__(self, args: argparse.Namespace) -> None:
        self.args = args
        self.cross = find_cross(args.cross)
        self.text = io.StringIO()
        self.ninja = ninja_syntax.Writer(self.text, width=120)
        if args.ido:
            self.ido = args.ido.expanduser().absolute()
            self.ido_deps = []
        else:
            self.ido = load_tool("ido").path
            self.ido_deps = [str(self.ido)]

    def write(self) -> None:
        self.ninja.comment("Written by configure.py")
        self.ninja.variable("ninja_required_version", "1.10")
        self.ninja.variable("python", sys.executable)
        self.write_downloads()
        self.write_split()
        self.write_configure()
        if LD_SCRIPT.exists():
            objects = linked_objects()
            self.write_objects(objects)
            self.write_ultralib()
            self.write_elf(list(objects))
            self.write_roms()
            message = f"wrote build.ninja with {len(objects)} objects"
        else:
            self.ninja.default("build.ninja")
            message = "wrote build.ninja; ninja splits the ROM first"
        Path("build.ninja").write_text(self.text.getvalue(), encoding="utf-8")
        print(f"configure: {message}")

    def write_downloads(self) -> None:
        self.ninja.rule(
            "download", "$python -m tools.download_tool $name", description="DOWNLOAD $name", generator=True
        )
        names = ["sdk-tools", "asm-differ"] if self.args.ido else ["ido", "sdk-tools", "asm-differ"]
        for name in names:
            self.ninja.build(
                str(load_tool(name).path),
                "download",
                implicit=["tools/tools.toml", *python_deps("tools.download_tool")],
                variables={"name": name},
            )
        self.ninja.build("asm-differ", "phony", str(load_tool("asm-differ").path))

        main = load_tool("sdk-tools").path
        sources = [str(main.parent / name) for name in VADPCM_SOURCES]
        design = main.parents[1] / "tabledesign"
        host_cc = shlex.join([*shlex.split(self.args.host_cc), *HOST_CFLAGS])
        self.ninja.rule(
            "host_cc", f"{host_cc} $includes -o $out $sources -lm", description="HOST CC $out", generator=True
        )
        for tool, tool_sources, folders, deps in (
            (build_rules.VADPCM_ENC, [str(main), *sources], [main.parent], []),
            (build_rules.VADPCM_UNDO, [VADPCM_UNDO_SOURCE, *sources], [main.parent], [VADPCM_UNDO_SOURCE]),
            (
                build_rules.TABLEDESIGN,
                [str(design / name) for name in TABLEDESIGN_SOURCES],
                [design, SOUND_INCLUDE],
                [f"{SOUND_INCLUDE}/audiofile.h"],
            ),
        ):
            self.ninja.build(
                tool,
                "host_cc",
                implicit=[str(main), *deps],
                variables={
                    "sources": shlex.join(tool_sources),
                    "includes": shlex.join(f"-I{folder}" for folder in folders),
                },
            )

    def write_split(self) -> None:
        self.ninja.rule(
            "sha1check", "$python tools/build/sha1check.py $in $out $flags", description="SHA1 $in", generator=True
        )
        checked = f"{BUILD}/baserom.ok"
        self.ninja.build(
            checked,
            "sha1check",
            [str(BASEROM), str(CHECKSUMS)],
            implicit="tools/build/sha1check.py",
            variables={"flags": f"--hint {shlex.quote(WRONG_ROM)}"},
        )
        self.ninja.rule("decompress", "$python -m tools.build.rom decompress $in $out", generator=True)
        self.ninja.build(
            str(DECOMPRESSED), "decompress", str(BASEROM), implicit=[checked, *python_deps("tools.build.rom")]
        )

        names = [str(CONFIG / folder) for folder in ("wave", "tex")] + name_files()
        for path in [*name_files(), str(CONFIG / "ocs.txt"), *tool_scripts()]:
            self.ninja.build(path, "phony")

        tables = [str((file_tables.FOLDER / name).relative_to(ROOT)) for name in file_tables.TABLES]
        self.ninja.rule(
            "file_tables", "$python -m tools.assets.file_tables", description="FILE TABLES", generator=True, restat=True
        )
        self.ninja.build(
            tables,
            "file_tables",
            implicit=[*python_deps("tools.assets.file_tables"), "config/files.txt", build_rules.SOUND_LIST, *names],
        )
        self.ninja.rule(
            "splat_config",
            "$python -m tools.build.splat_config $in $out $sound_names",
            generator=True,
            restat=True,
        )
        self.ninja.build(
            str(FULL_SPLAT_YAML),
            "splat_config",
            [str(SPLAT_YAML), str(DECOMPRESSED)],
            implicit=[*python_deps("tools.build.splat_config"), *FILE_LISTS, build_rules.SOUND_LIST, *names],
            implicit_outputs=str(SOUND_NAMES),
            variables={"sound_names": str(SOUND_NAMES)},
        )

        self.ninja.rule(
            "scenario_names",
            "$python -m tools.assets.scenario.names $out",
            description="SCENARIO NAMES",
            generator=True,
            restat=True,
        )
        self.ninja.build(
            str(SCENARIO_NAMES),
            "scenario_names",
            implicit=[
                *python_deps("tools.assets.scenario.names"),
                *(str(path.relative_to(ROOT)) for path in scenario_names.headers()),
            ],
        )

        self.ninja.rule(
            "split",
            "$python -m splat split $in && touch $out",
            description="SPLIT $in",
            generator=True,
            restat=True,
            pool="console",
        )
        self.ninja.build(
            str(SPLIT_STAMP),
            "split",
            str(FULL_SPLAT_YAML),
            implicit=[*split_deps(), str(DECOMPRESSED), str(SOUND_NAMES), build_rules.VADPCM_UNDO],
            order_only=tables,
            implicit_outputs=[str(SPLIT_LD_SCRIPT), *map(str, AUTO_LD_SCRIPTS)],
        )
        recorded = [str(shown(path)) for path in recorded_files()]
        for path in recorded:
            self.ninja.build(path, "phony")
        self.ninja.rule(
            "restore",
            "$python -m tools.build.restore $in $out",
            description="CHECK data",
            generator=True,
            pool="console",
        )
        self.ninja.build(
            str(RESTORE_STAMP),
            "restore",
            str(FULL_SPLAT_YAML),
            implicit=[str(SPLIT_STAMP), *python_deps("tools.build.restore"), *recorded],
        )
        self.ninja.rule(
            "link_script",
            "$python -m tools.build.link_script $in $out",
            description="LINK SCRIPT",
            generator=True,
            restat=True,
        )
        self.ninja.build(
            str(LD_SCRIPT),
            "link_script",
            str(SPLIT_LD_SCRIPT),
            implicit=[*python_deps("tools.build.link_script"), *FILE_LISTS],
        )

    def write_configure(self) -> None:
        folders = [str((SAMPLES / bank).relative_to(ROOT)) for bank in sound_list().banks if (SAMPLES / bank).is_dir()]
        for folder in folders:
            self.ninja.build(folder, "phony")
        command = shlex.join(["configure.py", *sys.argv[1:]])
        self.ninja.rule("configure", f"$python {command}", description="CONFIGURE", generator=True)
        self.ninja.build(
            "build.ninja",
            "configure",
            implicit=[
                "tools/tools.toml",
                build_rules.SOUND_LIST,
                "configure.py",
                *tool_scripts(),
                *folders,
                str(SPLIT_STAMP),
                str(LD_SCRIPT),
            ],
            order_only=str(RESTORE_STAMP),
        )

    def write_objects(self, objects: dict[str, str]) -> None:
        ld = shlex.join(self.ld_command())
        self.write_cc_rule()
        self.ninja.rule(
            "as",
            f"{shlex.join([f'{self.cross}as', *ASFLAGS])} --MD $out.d -o $out $in",
            description="AS $in",
            depfile="$out.d",
            deps="gcc",
        )
        self.ninja.rule("bin", f"{ld} -r -b binary -o $out $in", description="BIN $in")
        assets = AssetRules(self.ninja, str(BUILD))
        assets.write_rules(ld_cmd=ld, objcopy_cmd=f"{self.cross}objcopy")

        self.ninja.rule(
            "texture_sizes", "$python -m tools.assets.texture.sizes", description="TEXTURE SIZES", restat=True
        )
        self.ninja.build(
            TEXTURE_SIZES,
            "texture_sizes",
            [str(path.relative_to(ROOT)) for path in sizes.texture_pngs().values()],
            implicit=[*python_deps("tools.assets.texture.sizes"), "config/files.txt"],
        )

        self.ninja.rule(
            "se_header", "$python -m tools.assets.se.header $in", description="SOUND EFFECT NUMBERS", restat=True
        )
        self.ninja.build(
            SE_HEADER,
            "se_header",
            [src for src in objects.values() if src.startswith("data/se/")],
            implicit=[*python_deps("tools.assets.se.header"), build_rules.SOUND_LIST],
        )
        self.ninja.rule("ocs_header", "$python -m tools.assets.ocs.header $in", description="OCS HEADER", restat=True)
        self.ninja.build(
            OCS_HEADER,
            "ocs_header",
            [src for src in objects.values() if src.startswith("data/ocs/")],
            implicit=python_deps("tools.assets.ocs.header"),
        )
        self.ninja.rule("bgm_tables", "$python -m tools.assets.bgm.tables $in", description="BGM TABLES", restat=True)
        self.ninja.build(
            BGM_TABLES,
            "bgm_tables",
            [src for src in objects.values() if src.startswith("data/bgm/")],
            implicit=[*python_deps("tools.assets.bgm.tables"), build_rules.SOUND_LIST],
        )
        self.ninja.rule("sound_room", "$python -m tools.assets.sound.room $in", description="SOUND ROOM", restat=True)
        self.ninja.build(
            SOUND_ROOM,
            "sound_room",
            [f"{BUILD}/{src}" for src in objects.values() if src.startswith("data/sound/") and src.endswith(".ctl")],
            implicit=python_deps("tools.assets.sound.room"),
        )

        for obj, src in objects.items():
            if src.endswith(".c"):
                self.compile_c(obj, src)
            elif src.endswith(".s"):
                self.ninja.build(obj, "as", src)
            elif src.endswith(".bin"):
                self.ninja.build(obj, "bin", src)
            elif source := assets.script_to_c(src):
                self.compile_c(obj, source)
            elif not assets.emit(obj, src):
                sys.exit(f"configure: there is no rule for {src}, which {LD_SCRIPT} has")

    def ld_command(self) -> list[str]:
        return [f"{self.cross}ld", "-m", find_ld_emulation(self.cross)]

    def write_cc_rule(self) -> None:
        profiler = ["-DPROFILER"] if self.args.profiler else []
        command = ["tools/build/cc.py", "--ido", str(self.ido)]
        if not self.args.no_check:
            check = [*shlex.split(self.args.host_cc), *CHECK_FLAGS, *profiler]
            command += ["--check", shlex.join(check)]
        self.ninja.rule(
            "cc",
            f"$python {shlex.join(command)} --encoding $encoding $flags $in $out"
            f" -- {shlex.join([*CFLAGS, *profiler])} $optflags {MIPSISA}",
            description="CC $in",
            depfile="$out.d",
            deps="gcc",
        )

    def compile_c(self, obj: str, source: str) -> None:
        folder = f"{Path(source.removeprefix(f'{BUILD}/')).parent}/"
        headers = [header for start, some in ASSET_HEADERS.items() if folder.startswith(start) for header in some]
        self.ninja.build(
            obj,
            "cc",
            source,
            implicit="tools/build/cc.py",
            order_only=[*self.ido_deps, *headers],
            variables={
                "optflags": OPTFLAGS_OVERRIDES.get(source, OPTFLAGS),
                "encoding": ENCODING_OVERRIDES.get(source, ENCODING),
                "flags": "" if source.startswith("src/") else "--generated",
            },
        )

    def write_ultralib(self) -> None:
        sources = [
            str(path)
            for folder in ("src", "include")
            for path in sorted(Path(ULTRALIB, folder).rglob("*"))
            if path.is_file()
        ]
        if not sources:
            sys.exit(f"configure: {ULTRALIB} is empty; run git submodule update --init")
        self.ninja.rule(
            "ultralib",
            f"ln -sfn {shlex.quote(str(self.ido.parent.absolute()))} {ULTRALIB}/tools/ido"
            f" && make -C {ULTRALIB} VERSION=I TARGET=libultra_rom COMPARE=0"
            f" CROSS={shlex.quote(self.cross)} -j{os.cpu_count()} > /dev/null",
            description="MAKE ultralib",
            restat=True,
        )
        self.ninja.build(ULTRALIB_ARCHIVE, "ultralib", sources, order_only=self.ido_deps)
        self.ninja.rule(
            "lib_archive",
            f"$python tools/build/lib_archive.py $in $out --ld-script {LD_SCRIPT}"
            f" --ar {shlex.quote(f'{self.cross}ar')} --objcopy {shlex.quote(f'{self.cross}objcopy')}",
            description="AR $out",
        )
        self.ninja.build(
            str(LIBULTRA), "lib_archive", ULTRALIB_ARCHIVE, implicit=["tools/build/lib_archive.py", str(LD_SCRIPT)]
        )

    def write_elf(self, objects: list[str]) -> None:
        scripts = [str(path) for path in (LD_SCRIPT, *AUTO_LD_SCRIPTS, UNDEFINED_SYMS)]
        flags = [flag for script in scripts for flag in ("-T", script)]
        self.ninja.rule(
            "ld",
            f"{shlex.join([*self.ld_command(), *flags])} -Map {MAP} --no-check-sections --emit-relocs -o $out"
            f" @$out.rsp --whole-archive {LIBULTRA} --no-whole-archive",
            description="LD $out",
            rspfile="$out.rsp",
            rspfile_content="$in",
        )
        self.ninja.build(str(ELF), "ld", objects, implicit=[*scripts, str(LIBULTRA)], implicit_outputs=str(MAP))
        self.ninja.rule(
            "overlay_check", "$python -m tools.build.overlay_check $in $out", description="CHECK the overlays"
        )
        self.ninja.build(
            str(OVERLAYS_STAMP),
            "overlay_check",
            str(ELF),
            implicit=[*python_deps("tools.build.overlay_check"), "config/files.txt"],
        )
        self.ninja.build("overlaycheck", "phony", str(OVERLAYS_STAMP))

    def write_roms(self) -> None:
        self.ninja.rule(
            "objcopy",
            f"{self.cross}objcopy -O binary --pad-to=0x{ROM_SIZE:X} --gap-fill=0 $in $out"
            " && $python tools/build/checksum.py $out $out",
            description="OBJCOPY $out",
        )
        self.ninja.build(str(ROM), "objcopy", str(ELF), implicit="tools/build/checksum.py")
        self.ninja.rule("compress", "$python -m tools.build.rom compress $in $out", description="COMPRESS $out")
        self.ninja.build(
            str(COMPRESSED_ROM), "compress", str(ROM), implicit=[*python_deps("tools.build.rom"), "config/files.txt"]
        )
        self.ninja.build("compressed", "phony", self.check_rom(COMPRESSED_ROM))
        verified = self.check_rom(ROM)
        self.ninja.default([str(ROM) if self.args.profiler else verified, str(OVERLAYS_STAMP)])

    def check_rom(self, rom: Path) -> str:
        stamp = str(rom.with_suffix(".ok"))
        self.ninja.build(
            stamp,
            "sha1check",
            [str(rom), str(CHECKSUMS)],
            implicit="tools/build/sha1check.py",
            order_only=str(OVERLAYS_STAMP),
            variables={"flags": f"--hint {shlex.quote(CHANGED_ROM)}"},
        )
        return stamp


def main() -> None:
    args = parse_args()
    os.chdir(ROOT)
    with errors_to_exit():
        Build(args).write()


if __name__ == "__main__":
    main()
