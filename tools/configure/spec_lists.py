"""
Generate the segment definitions that the spec file includes from build/<version>/spec/.

    sound, sound_wave    sound banks and music
    assets, assets_wave  entries in include/waves.h after the last CODE file

The _wave lists add the segments to the wave.
"""

import re
from collections.abc import Iterable, Iterator

from tools.configure.file_lists import BUILD, File
from tools.configure.preprocessor import preprocess
from tools.configure.spec import Segment, Spec
from tools.shared.errors import AssetError
from tools.shared.generated import write_if_changed
from tools.shared.paths import DATA, INCLUDE
from tools.shared.sound.banks import sound_list

BGM_FILES_H = INCLUDE / "bgm_files.h"
BGM_RE = re.compile(r"^BGM\((\w+)\)", re.MULTILINE | re.ASCII)

TLB_SEGMENT = 8
# Group of files that are not assigned to an RSP segment
NO_SEGMENT = 0x11

# File kinds with a single object, and the object's directory
FOLDERS = {
    "PIC": "tex",
    "TEX": "tex",
    "OBJECTS": "objects",
    "OCS": "ocs",
    "DEMO_KEYS": "demo_keys",
}


def write_spec_lists(host_cc: list[str], files: list[File]) -> None:
    write_segments("sound", sound_segments(host_cc))

    kinds = [file.kind for file in files]
    last_code_file = max(index for index, kind in enumerate(kinds) if kind == "CODE")
    assets = files[last_code_file + 1 :]
    write_segments("assets", (asset_segment(file) for file in assets))


def sound_segments(host_cc: list[str]) -> Iterator[Segment]:
    for extension in ("ctl", "tbl"):
        for bank in sound_list().banks:
            yield Segment(
                name=f"sound_{bank}_{extension}",
                flags={"RAW"},
                files=[f"sound/{bank}.{extension}"],
            )

    bgm_files = preprocess(host_cc, BGM_FILES_H, "-P", "-DBGM(name)=BGM(name)")
    for name in BGM_RE.findall(bgm_files):
        yield Segment(name=name, flags={"RAW"}, files=[f"bgm/{name}.bin"])


def asset_segment(file: File) -> Segment:
    number = TLB_SEGMENT if file.kind == "TLB" else file.segment
    return Segment(name=file.name, flags={"OBJECT"}, files=objects_of(file), address=number << 24)


def objects_of(file: File) -> list[str]:
    textures = f"gfx/{file.name}/textures.o"
    match file.kind:
        case "MODEL":
            return model_objects(file.name)
        case "TEX_MODEL":
            return [*model_objects(file.name), textures]
        case "TEX_BSS_MODEL":
            return [textures]
        case "SCENARIO" | "TEMP_SCENARIO":
            return [f"txt/{file.source}.o"]
        case "TLB":
            return [f"src/{file.source}.o"]
        case kind if kind in FOLDERS:
            return [f"{FOLDERS[kind]}/{file.name}.o"]
        case kind:
            raise AssetError(f"include/waves.h: {kind}({file.name}) is after the last CODE")


def model_objects(name: str) -> list[str]:
    """Return the objects in a model's .ld file, which has lines such as gfx/tree/pine_1.o(.data)."""
    lines = (DATA / f"gfx/{name}/{name}.ld").read_text(encoding="utf-8").split()
    return [line.removesuffix("(.data)") for line in lines]


def write_segments(name: str, segments: Iterable[Segment]) -> None:
    lines = []
    wave_lines = []
    for segment in segments:
        lines += segment_lines(segment)
        wave_lines.append(f'    include "{segment.name}"')
    write_if_changed(BUILD / "spec" / name, lines)
    write_if_changed(BUILD / "spec" / f"{name}_wave", wave_lines)


def segment_lines(segment: Segment) -> list[str]:
    lines = [
        "beginseg",
        f'    name    "{segment.name}"',
        f"    flags   {' '.join(segment.flags)}",
    ]
    if segment.address is not None:
        lines.append(f"    number  {segment.address >> 24}")
    lines += [f'    include "{file}"' for file in segment.files]
    return [*lines, "endseg", ""]


def check_files(spec: Spec, files: list[File]) -> None:
    """Compare the segments with include/waves.h, whose order determines the file numbers."""
    file_names = {file.name for file in files}
    segments = [segment for segment in spec.segments if segment.name in file_names]
    segment_names = {segment.name for segment in segments}
    for file in files:
        if file.name not in segment_names:
            raise AssetError(f"spec: segment {file.name!r} is missing (see include/waves.h)")

    for segment, file in zip(segments, files, strict=True):
        if segment.name != file.name:
            message = f"expected segment {file.name!r}, but found {segment.name!r}"
            raise AssetError(f"spec: {message} (see include/waves.h)")
        if file.segment != NO_SEGMENT and segment.address != file.segment << 24:
            message = f"segment {file.name!r} must have the number {file.segment}"
            raise AssetError(f"spec: {message} (see include/waves.h)")
