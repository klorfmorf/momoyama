#!/usr/bin/env python3
"""
Generate build.ninja to build the game. The objects are listed in spec and
src/<directory>/files.txt.

    settings     compiler flags and files that require special flags
    rules        build commands
    objects      build edge of each object, based on its directory
    other        sound banks, libultra, ROM, and tools
"""

import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

# Checked before the other imports, which raise a syntax error in older versions
if sys.version_info < (3, 12):  # noqa: UP036
    sys.exit("configure: Python 3.12 or newer is required (see README.md)")

import ninja_syntax

from tools.compile.sound_headers import HEADER_FILES
from tools.configure.file_lists import File, load_files, write_file_lists
from tools.configure.linker_script import ENTRY_STUB, entry_stub, linker_script, objects
from tools.configure.overlays import cross_reference_checks
from tools.configure.preprocessor import preprocess
from tools.configure.spec import load_spec
from tools.configure.spec_lists import check_files, write_spec_lists
from tools.download_tool import load_tool
from tools.shared.command_line import errors_to_exit
from tools.shared.generated import write_if_changed
from tools.shared.sound.banks import Bank, sound_list
from tools.shared.texture import raw
from tools.versions import DEFAULT, VARIABLE, VERSIONS, current

ROOT = Path(__file__).resolve().parent

# The version is read from the environment at import time, both here and in tools/. Therefore,
# main() restarts the script if --version selects a different one. The generated commands set the
# same variable.
VERSION = current()

DATA = f"data/{VERSION.name}"
BUILD = f"build/{VERSION.name}"
CHECKSUMS = f"config/{VERSION.name}/mnsg.sha1"
LD_SCRIPT = f"{BUILD}/mnsg.ld"
SOUND_LIST = f"{DATA}/sound/sound.txt"
TEXTURE_SIZES = f"{BUILD}/gfx/texture_sizes.h"

ULTRALIB = "lib/ultralib"
ULTRALIB_ARCHIVE = f"{ULTRALIB}/build/{VERSION.libultra}/libultra_rom/libultra_rom.a"

VADPCM_ENC = "build/tools/vadpcm_enc"
TABLEDESIGN = "build/tools/tabledesign"

# Compiler flags

INCLUDES = [
    "-Iinclude",
    f"-I{ULTRALIB}/include",
    f"-I{ULTRALIB}/include/PR",
    f"-I{ULTRALIB}/include/compiler/ido",
    "-Isrc",
    f"-I{DATA}",
    f"-I{BUILD}",
    "-I.",
]
DEFINES = [
    "-D_LANGUAGE_C",
    "-D_FINALROM",
    "-DF3DEX_GBI",
    "-D__sgi",
    "-DNDEBUG",
    f"-DBUILD_VERSION=VERSION_{VERSION.libultra}",
    f'-DBUILD_VERSION_STRING="2.0{VERSION.libultra}"',
    f"-D{VERSION.define}",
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

# Syntax check with the host compiler (clearer diagnostics than IDO)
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
    "-Wno-pointer-sign",
    "-Wno-unterminated-string-initialization",
    "-Wno-unused-value",
    *INCLUDES,
    *DEFINES,
]

# Preprocessor for assembly
CPP_FLAGS = [
    "-E",
    "-P",
    "-undef",
    f"-D{VERSION.define}",
    "-Iinclude",
    f"-I{DATA}",
    f"-I{BUILD}",
]
ASFLAGS = ["-EB", "-mtune=vr4300", "-march=vr4300", "-mabi=32", f"-I{DATA}"]

# Files originally compiled with different flags

OPTFLAGS = "-O2"
OPTFLAGS_OVERRIDES = {
    "src/sys/bit_reader.c": "-O2 -g3",
    "src/sys/spline.c": "-O2 -g3",
}
if VERSION.name != "europe":
    OPTFLAGS_OVERRIDES |= {
        "src/sys/audiomgr.c": "-O2 -g3",
        "src/sys/is_debug.c": "-O2 -g3",
        "src/sys/sd_main.c": "-O2 -g3",
        "src/sys/sd_sub1.c": "-O2 -g3",
        "src/sys/sd_sub2.c": "-O2 -g3",
        "src/showtitle/showtitle_stamp.c": "-O2 -g3",
    }

ENCODING = "Shift_JIS"
ENCODING_OVERRIDES = {
    "src/enemy_tlb/enemies_4.c": "EUC-JP",
    "src/enemy_tlb/platforms.c": "EUC-JP",
    "src/enemy_tlb/townsfolk.c": "EUC-JP",
}

# The ROM

ROM_SIZE = 0x2000000
CHANGED_ROM = "This is expected if you modified the game. The ROM can still be run."

# Files stored uncompressed, in addition to all PIC files
UNCOMPRESSED = {
    "glogo_obj",
    "konami_obj",
    "goemon_motion",
    "ebisumaru_motion",
    "sasuke_motion",
    "yae_motion",
    "ocs_0",
}
if VERSION.name != "japan_0":
    UNCOMPRESSED |= {"diary_obj", "opening_obj"}
if VERSION.name in ("usa", "europe"):
    UNCOMPRESSED |= {"boss3d_obj"}
if VERSION.name == "europe":
    UNCOMPRESSED |= {"stage_douchu_33", "water_333", "objects_333", "ocs_14"}

# Directories in data/<version>/tex/ containing textures included by the C code
CODE_TEXTURES = ("main", "konami_obj", "showtitle_obj")

# Suffix and tools/compile/ module of scripts compiled to C, by directory in data/<version>/
SCRIPTS = {
    "gfx": (".anim", "anim"),
    "txt": (".sc", "scenario"),
    "objects": (".txt", "objects"),
    "se": (".txt", "se"),
}

# Additional inputs of the scripts in each directory
SCRIPT_INPUTS = {
    "txt": ["include/files.h", "include/save_flags.h", f"{DATA}/txt/*.sc"],
    "objects": ["include/stage_object_types.h"],
    "se": [SOUND_LIST],
    "bgm": [SOUND_LIST],
}

# Host tools

CROSS_PREFIXES = ("mips-linux-gnu-", "mips64-linux-gnu-", "mips64-elf-")
LD_EMULATIONS = ("elf32btsmip", "elf32ebmip")


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        usage="%(prog)s [options]",
        description="Configure the build. Run ninja afterwards to build the game.",
        add_help=False,
    )

    options = parser.add_argument_group("options")
    options.add_argument("-h", "--help", action="help", help="Show this help message and exit.")
    options.add_argument(
        "--version",
        choices=VERSIONS,
        default=DEFAULT,
        help=f"Game version: {', '.join(VERSIONS)} (default: {DEFAULT}).",
    )
    options.add_argument(
        "--profiler",
        action="store_true",
        help="Enable the in-game CPU and RCP profiler.",
    )
    options.add_argument(
        "--no-check",
        action="store_true",
        help="Disable the host syntax check and header dependency tracking.",
    )

    tools = parser.add_argument_group("tools", "Override the automatic tool detection.")
    tools.add_argument(
        "--cross",
        metavar="PREFIX",
        help="MIPS binutils prefix, such as mips-linux-gnu- (default: detected).",
    )
    tools.add_argument(
        "--host-cc",
        metavar="COMPILER",
        default=os.environ.get("HOST_CC", "gcc"),
        help="Host C compiler (default: $HOST_CC, or gcc).",
    )
    tools.add_argument(
        "--ido",
        type=Path,
        metavar="PATH",
        help="Path to the IDO 5.3 cc executable (default: downloaded by Ninja).",
    )
    return parser.parse_args()


def find_cross(prefix: str | None) -> str:
    candidates = CROSS_PREFIXES if prefix is None else (prefix,)
    for candidate in candidates:
        if shutil.which(f"{candidate}ld"):
            return candidate
    names = " or ".join(f"{candidate}ld" for candidate in candidates)
    sys.exit(f"configure: {names} not found (see README.md)")


def find_ld_emulation(cross: str) -> str:
    command = [f"{cross}ld", "-V"]
    result = subprocess.run(command, capture_output=True, text=True, check=True)
    supported = result.stdout.split()
    for emulation in LD_EMULATIONS:
        if emulation in supported:
            return emulation
    sys.exit(f"configure: {cross}ld supports none of these emulations: {', '.join(LD_EMULATIONS)}")


# Code segments


def code_folder(name: str) -> str:
    """Return the source directory of a joined object (src/douchu for douchu_obj.o)."""
    if name == "codesegment.o":
        return "src/sys"
    return f"src/{name.removesuffix('_obj.o')}"


def load_link_arguments(host_cc: list[str], folder: str) -> list[str]:
    """
    Return the lines of files.txt, with objects as paths in the build directory.

    Objects without a directory belong to the directory of files.txt.
    """
    arguments = []
    for line in preprocess(host_cc, ROOT / folder / "files.txt", "-P").splitlines():
        if not line:
            continue
        if line.startswith("-u "):
            arguments.append(line)
        elif "/" in line:
            arguments.append(f"{BUILD}/{line}")
        else:
            arguments.append(f"{BUILD}/{folder}/{line}")
    return arguments


# The linker script


def write_ld_script(host_cc: list[str], files: list[File]) -> list[str]:
    """
    Generate the linker script and entry stub from the spec file.

    Return the objects linked by the script.
    """
    write_spec_lists(host_cc, files)
    spec = load_spec(host_cc)
    check_files(spec, files)

    stub_source = Path(BUILD, ENTRY_STUB).with_suffix(".S")
    write_if_changed(stub_source, entry_stub(spec).encode())

    names = list(objects(spec))
    overlays = {file.name for file in files if file.kind in ("CODE", "TLB")}
    checks = cross_reference_checks(spec, overlays)
    write_if_changed(Path(LD_SCRIPT), [*linker_script(spec), *checks, f"INPUT({' '.join(names)})"])
    return names


# build.ninja


def files_in(folder: str, pattern: str) -> list[str]:
    return [str(path) for path in sorted(Path(folder).glob(pattern)) if path.is_file()]


class Build:
    def __init__(self, args: argparse.Namespace, ninja: ninja_syntax.Writer) -> None:
        self.args = args
        self.ninja = ninja
        self.host_cc = shlex.split(args.host_cc)
        self.files = load_files(self.host_cc)

        self.cross = find_cross(args.cross)
        self.ld = shlex.join([f"{self.cross}ld", "-m", find_ld_emulation(self.cross)])
        if args.ido:
            self.ido = args.ido.expanduser().absolute()
            self.downloaded_ido = []
        else:
            self.ido = load_tool("ido").path
            self.downloaded_ido = [str(self.ido)]

    def write(self) -> None:
        write_file_lists(self.files)
        objects = write_ld_script(self.host_cc, self.files)

        self.ninja.comment("Written by configure.py")
        self.ninja.variable("ninja_required_version", "1.10")
        python = shlex.join(["env", f"{VARIABLE}={VERSION.name}", sys.executable])
        self.ninja.variable("python", python)

        self.ninja.output.write(self.rules())

        for name in objects:
            self.object(name)
        self.code_textures()
        self.texture_sizes()
        self.sound()
        self.libultra()
        self.rom([f"{BUILD}/{name}" for name in objects])
        self.tools()
        self.configure()
        print(f"configure: {VERSION.name}, {len(objects)} objects")

    def rules(self) -> str:
        """Return the Ninja rules. Each build edge defines the variables other than $in and $out."""
        profiler = ["-DPROFILER"] if self.args.profiler else []
        cc_wrapper = ["tools/compile/cc.py", "--ido", str(self.ido)]
        if not self.args.no_check:
            cc_wrapper += ["--check", shlex.join([*self.host_cc, *CHECK_FLAGS, *profiler])]
        cc = shlex.join(cc_wrapper)
        ido_folder = shlex.quote(str(self.ido.parent.absolute()))
        return f"""
# Code

rule cc
  command = $python {cc} --encoding $encoding $flags $in $out $
      -- {shlex.join([*CFLAGS, *profiler])} $optflags {MIPSISA}
  description = CC $in
  depfile = $out.d
  deps = gcc

rule as
  command = {shlex.join([*self.host_cc, *CPP_FLAGS])} $defines -x assembler-with-cpp $
      -MD -MT $out -MF $out.d -o $out.s $in $
      && {self.cross}as {shlex.join(ASFLAGS)} $includes -o $out $out.s
  description = AS $out
  depfile = $out.d
  deps = gcc

rule link_code
  command = $python -m tools.link.link_code $in $out --ld {shlex.quote(self.ld)} $options
  description = LD $out

rule ultralib
  command = ln -sfn {ido_folder} {ULTRALIB}/tools/ido $
      && make -C {ULTRALIB} VERSION={VERSION.libultra} TARGET=libultra_rom COMPARE=0 $
      CROSS={self.cross} -j{os.cpu_count() or 1} > /dev/null
  description = MAKE ultralib
  restat = 1

rule lib_archive
  command = $python tools/link/lib_archive.py $in $out --objcopy {self.cross}objcopy
  description = AR $out

# Assets

rule compile
  command = $python -m tools.compile.$tool $in $out
  description = COMPILE $in
  restat = 1

rule bin
  command = {self.ld} -r -b binary -o $out $in
  description = BIN $in

rule texture_array
  command = $python -m tools.compile.texture_array $in $out
  description = TEXTURE $in
  restat = 1

rule texture_sizes
  command = $python -m tools.compile.texture_sizes {DATA}/tex $out
  description = TEXTURE SIZES
  restat = 1

rule codebook
  command = {TABLEDESIGN} $in > $out
  description = CODEBOOK $in

rule adpcm
  command = {VADPCM_ENC} -c $table $in $out
  description = ADPCM $in

rule bank
  command = $python -m tools.compile.sound $bank $folder $out
  description = BANK $bank
  restat = 1

rule headers
  command = $python -m tools.compile.sound_headers {BUILD}/files $in
  description = HEADERS
  restat = 1

# ROM Artifact

rule ld
  command = cd {BUILD} && {self.ld} -T mnsg.ld -Map mnsg.map $
      --no-check-sections -o mnsg.elf
  description = LD $out

rule objcopy
  command = {self.cross}objcopy -O binary --pad-to=0x{ROM_SIZE:X} --gap-fill=0 $in $out $
      && $python tools/shared/checksum.py $out $out
  description = OBJCOPY $out

rule compress
  command = $python -m tools.shared.rom compress $in $out --raw $raw
  description = COMPRESS $out

rule sha1check
  command = $python tools/shared/sha1check.py $in {CHECKSUMS} $out --hint {shlex.quote(CHANGED_ROM)}
  description = SHA1 $in

# Tools

rule configure
  command = $python {shlex.join(["configure.py", *sys.argv[1:]])}
  description = CONFIGURE
  generator = 1

rule download
  command = $python -m tools.download_tool $name
  description = DOWNLOAD $name
  generator = 1

rule host_cc
  command = {shlex.join(self.host_cc)} -O2 -w -ffp-contract=off $includes -o $out $sources -lm
  description = HOST CC $out

# Files

"""

    # Objects

    def object(self, name: str) -> None:
        if "/" not in name:
            self.code_segment(name)
            return

        out = f"{BUILD}/{name}"
        source = name.removesuffix(".o")
        folder, _, rest = source.partition("/")
        match folder:
            case "src":
                self.code(out, source)
            case "spec":
                self.ninja.build(out, "as", f"{BUILD}/{source}.S")
            case "tex":
                self.textures(out, rest)
            case "sound":
                self.ninja.build(out, "bin", f"{BUILD}/{source}")
            case "gfx" if name.endswith("/textures.o"):
                self.texture_buffers(out, source)
            case "bgm":
                script = f"{DATA}/{source.removesuffix('.bin')}.txt"
                self.compile(f"{BUILD}/{source}", script, "bgm", SCRIPT_INPUTS["bgm"])
                self.ninja.build(out, "bin", f"{BUILD}/{source}")
            case _:
                self.data(out, source, folder)

    def code_segment(self, name: str) -> None:
        """Join a segment's objects. Only the main segment is linked with libultra."""
        arguments = load_link_arguments(self.host_cc, code_folder(name))
        objects = [argument for argument in arguments if not argument.startswith("-u ")]
        for path in objects:
            self.object(path.removeprefix(f"{BUILD}/"))

        inputs = ["tool_scripts", *objects]
        options = ""
        if name == "codesegment.o":
            library = f"{BUILD}/libultra_rom.a"
            inputs.append(library)
            options = f"--library {library}"

        out = f"{BUILD}/{name}"
        write_if_changed(Path(f"{out}.txt"), arguments)
        self.ninja.build(out, "link_code", f"{out}.txt", implicit=inputs, variables={"options": options})

    def code(self, out: str, source: str) -> None:
        if Path(f"{source}.S").exists():
            self.ninja.build(out, "as", f"{source}.S")
        else:
            self.cc(out, f"{source}.c")

    def data(self, out: str, source: str, folder: str) -> None:
        """Compile a C file from data/<version>/, or a script after converting it to C."""
        c_file = f"{DATA}/{source}.c"
        if not Path(c_file).exists() and folder in SCRIPTS:
            suffix, tool = SCRIPTS[folder]
            c_file = f"{BUILD}/{source}.c"
            self.compile(c_file, f"{DATA}/{source}{suffix}", tool, SCRIPT_INPUTS.get(folder, []))
        self.cc(out, c_file, flags="--generated")

    def textures(self, out: str, name: str) -> None:
        """Combine a file's textures into one object using data/tex.S."""
        folder = f"{DATA}/tex/{name}"
        texture_list = Path(folder, "textures.h").read_text(encoding="utf-8")
        compiled = []
        for texture in re.findall(r"^TEXTURE\((\w+)\)", texture_list, re.MULTILINE):
            source = f"{folder}/{texture}{raw.SUFFIX}"
            if not Path(source).exists():
                source = f"{folder}/{texture}.png"
            data = f"{BUILD}/tex/{name}/{texture}.bin"
            self.compile(data, source, "texture")
            compiled.append(data)

        is_pic = any(file.name == name and file.kind == "PIC" for file in self.files)
        header = shlex.quote(f'-DTEXTURES="tex/{name}/textures.h"')
        self.ninja.build(
            out,
            "as",
            "data/tex.S",
            implicit=compiled,
            variables={
                "defines": f"-DTEXTURE_ALIGN={16 if is_pic else 8} {header}",
                "includes": f"-I{BUILD}/tex/{name}",
            },
        )

    def texture_buffers(self, out: str, source: str) -> None:
        """Reserve memory for a wave's textures using data/texture_buffers.S."""
        header = shlex.quote(f'-DTEXTURES="{source}.h"')
        self.ninja.build(
            out,
            "as",
            "data/texture_buffers.S",
            implicit=TEXTURE_SIZES,
            variables={"defines": header},
        )

    def texture_sizes(self) -> None:
        pngs = files_in(f"{DATA}/tex", "*/*.png")
        # Ninja does not detect renamed or deleted textures because the timestamp is still the same.
        # List changes do trigger rebuilds.
        texture_list = f"{TEXTURE_SIZES}.txt"
        write_if_changed(Path(texture_list), pngs)
        self.ninja.build(TEXTURE_SIZES, "texture_sizes", implicit=["tool_scripts", texture_list, *pngs])

    def code_textures(self) -> None:
        arrays = []
        for folder in CODE_TEXTURES:
            sources = f"{DATA}/tex/{folder}"
            if not Path(sources).exists():
                sys.exit(f"configure: {sources} not found (run extract.py --version {VERSION.name})")

            for source in files_in(sources, f"*{raw.SUFFIX}"):
                name = Path(source).name.removesuffix(raw.SUFFIX)
                array = f"{BUILD}/tex/{folder}/{name}.inc.c"
                self.ninja.build(array, "texture_array", source, implicit="tool_scripts")
                arrays.append(array)
        self.ninja.build("code_textures", "phony", arrays)

    def cc(self, out: str, source: str, *, flags: str = "") -> None:
        self.ninja.build(
            out,
            "cc",
            source,
            implicit="tools/compile/cc.py",
            order_only=[*self.downloaded_ido, "headers", "code_textures"],
            variables={
                "optflags": OPTFLAGS_OVERRIDES.get(source, OPTFLAGS),
                "encoding": ENCODING_OVERRIDES.get(source, ENCODING),
                "flags": flags,
            },
        )

    def compile(self, out: str, source: str, tool: str, inputs: list[str] | None = None) -> None:
        """Run tools/compile/<tool>.py. The inputs are glob patterns for additional dependencies."""
        if not Path(source).exists():
            sys.exit(f"configure: {source} not found, but spec requires it")
        files = [path for pattern in inputs or [] for path in files_in(".", pattern)]
        self.ninja.build(
            out,
            "compile",
            source,
            implicit=["tool_scripts", *files],
            variables={"tool": tool},
        )

    # Sound

    def sound(self) -> None:
        banks = sound_list().banks.values()
        for bank in banks:
            self.sound_bank(bank)

        # Generated headers and tables for the C code. Each file is declared individually, allowing
        # Ninja to determine which C files to recompile within the same run
        headers = [f"{BUILD}/files/{name}" for name in HEADER_FILES]
        scripts = [
            *files_in(f"{DATA}/bgm", "*.txt"),
            *files_in(f"{DATA}/se", "*.txt"),
            SOUND_LIST,
        ]
        ctl_files = [f"{BUILD}/sound/{bank.name}.ctl" for bank in banks]
        self.ninja.build(headers, "headers", ctl_files, implicit=["tool_scripts", *scripts])
        self.ninja.build("headers", "phony", headers)

    def sound_bank(self, bank: Bank) -> None:
        sources = f"{DATA}/sound/{bank.name}"
        folder = f"{BUILD}/sound/{bank.name}"
        samples = []
        for sample in bank.samples:
            aiff = f"{sources}/{sample.name}.aiff"
            if not Path(aiff).exists():
                sys.exit(f"{SOUND_LIST}:{sample.line}: error: sample {aiff} not found")

            # New samples have no codebook, so generate one
            table = f"{sources}/{sample.name}.table"
            if not Path(table).exists():
                table = f"{folder}/{sample.name}.table"
                self.ninja.build(table, "codebook", aiff, implicit=TABLEDESIGN)

            aifc = f"{folder}/{sample.name}.aifc"
            self.ninja.build(
                aifc,
                "adpcm",
                aiff,
                implicit=[table, VADPCM_ENC],
                variables={"table": table},
            )
            samples.append(aifc)

        self.ninja.build(
            [f"{folder}.ctl", f"{folder}.tbl"],
            "bank",
            implicit=["tool_scripts", SOUND_LIST, *samples],
            variables={"bank": bank.name, "folder": folder},
        )

    # libultra

    def libultra(self) -> None:
        sources = [*files_in(f"{ULTRALIB}/src", "**/*"), *files_in(f"{ULTRALIB}/include", "**/*")]
        if not sources:
            sys.exit(f"configure: {ULTRALIB} is empty (run git submodule update --init)")
        self.ninja.build(ULTRALIB_ARCHIVE, "ultralib", sources, order_only=self.downloaded_ido)
        self.ninja.build(
            f"{BUILD}/libultra_rom.a",
            "lib_archive",
            ULTRALIB_ARCHIVE,
            implicit="tools/link/lib_archive.py",
        )

    # ROM Artifact

    def rom(self, objects: list[str]) -> None:
        elf = f"{BUILD}/mnsg.elf"
        rom = f"{BUILD}/mnsg.z64"
        compressed = f"{BUILD}/mnsg.compressed.z64"

        self.ninja.build(
            elf,
            "ld",
            implicit=[LD_SCRIPT, *objects],
            implicit_outputs=f"{BUILD}/mnsg.map",
        )
        self.ninja.build(rom, "objcopy", elf, implicit="tools/shared/checksum.py")

        raw = [
            str(number)
            for number, file in enumerate(self.files, start=1)
            if file.kind == "PIC" or file.name in UNCOMPRESSED
        ]
        self.ninja.build(
            compressed,
            "compress",
            rom,
            implicit="tool_scripts",
            variables={"raw": " ".join(raw)},
        )

        self.ninja.default([self.checked(compressed)])

    def checked(self, rom: str) -> str:
        """Verify the ROM checksum if a match is expected. Return the final target."""
        if self.args.profiler or not Path(CHECKSUMS).exists():
            return rom
        stamp = f"{rom.removesuffix('.z64')}.ok"
        self.ninja.build(
            stamp,
            "sha1check",
            rom,
            implicit=[CHECKSUMS, "tools/shared/sha1check.py"],
        )
        return stamp

    # Tools

    def tools(self) -> None:
        for name in ("ido", "sdk-tools", "asm-differ"):
            self.ninja.build(
                str(load_tool(name).path),
                "download",
                implicit=["tools/tools.toml", "tools/download_tool.py"],
                variables={"name": name},
            )
        self.ninja.build("asm-differ", "phony", str(load_tool("asm-differ").path))

        sdk = load_tool("sdk-tools").folder
        encoder_sources = ["vadpcm_enc", "vencode", "vpredictor", "quant", "util"]
        self.sdk_tool(VADPCM_ENC, sdk / "adpcm", encoder_sources)
        tabledesign_sources = ["tabledesign", "codebook", "estimate", "print"]
        self.sdk_tool(TABLEDESIGN, sdk / "tabledesign", tabledesign_sources)

    def sdk_tool(self, out: str, folder: Path, names: list[str]) -> None:
        self.ninja.build(
            out,
            "host_cc",
            implicit=str(load_tool("sdk-tools").path),
            variables={
                "sources": " ".join(f"{folder}/{name}.c" for name in names),
                "includes": f"-I{folder} -Itools/compile/include",
            },
        )

    def configure(self) -> None:
        """Regenerate build.ninja when one of its inputs changes."""
        scripts = files_in("tools", "**/*.py")
        inputs = [
            "spec",
            "include/files.h",
            "include/bgm_files.h",
            *files_in("src", "*/files.txt"),
            *files_in(f"{DATA}/gfx", "*/*.ld"),
            *files_in(f"{DATA}/tex", "*/textures.h"),
            SOUND_LIST,
            # Directories are listed intentionally. Their timestamps change when a file is added or
            # removed (such as a sample's .table file, which determines how sound_bank() encodes it)
            *(f"{DATA}/sound/{bank}" for bank in sound_list().banks),
            *(f"{DATA}/tex/{folder}" for folder in CODE_TEXTURES),
        ]
        # The timestamp of the "tools" directory does not change when a script is edited
        self.ninja.build("tool_scripts", "phony", scripts)
        self.ninja.build(
            "build.ninja",
            "configure",
            implicit=["configure.py", "tool_scripts", *inputs],
        )
        # Targets without inputs prevent Ninja from failing if one of the files was deleted
        self.ninja.build([*scripts, *inputs], "phony")


def main() -> None:
    args = parse_args()
    os.chdir(ROOT)
    if args.version != VERSION.name:
        os.environ[VARIABLE] = args.version
        os.execv(sys.executable, [sys.executable, "configure.py", *sys.argv[1:]])
    if not Path(DATA).exists():
        sys.exit(f"configure: {DATA} not found (run extract.py --version {VERSION.name} first)")

    new = Path("build.ninja.new")
    with errors_to_exit(), new.open("w", encoding="utf-8") as file:
        Build(args, ninja_syntax.Writer(file, width=120)).write()
    new.replace("build.ninja")


if __name__ == "__main__":
    main()
