from collections.abc import Iterable, Iterator
from dataclasses import dataclass, field
from itertools import zip_longest
from pathlib import Path

from tools.assets.anim.keys import compress
from tools.assets.anim.script import (
    AXES,
    JOINT_PROPERTIES,
    MOVE,
    RADIUS,
    Animation,
    Content,
    Hit,
    Joint,
    Model,
    Sound,
    Track,
    keys_name,
    parse,
    walk,
)
from tools.assets.command_line import compile_file
from tools.assets.errors import SourceError
from tools.assets.generated import to_text
from tools.assets.text import SIGNED_BYTE, signed
from tools.assets.wave.kinds import TRACK_BILLBOARD, TRACK_CONST_BIAS, TRACK_FIXED

BYTES_PER_LINE = 16
ITEMS_PER_LINE = 8

CONSTANTS = range(-0xFFF, 0x1000)
OFFSETS = range(0x4000)
FIXED_OFFSETS = range(0x2001)


@dataclass
class Keys:
    data: bytearray = field(default_factory=bytearray)
    offsets: dict[bytes, int] = field(default_factory=dict)

    def add(self, track: Track) -> int:
        if len(track) == 1 and (value := signed(track[0], 16)) in CONSTANTS:
            return TRACK_CONST_BIAS + value
        keys = compress(track)
        if keys not in self.offsets:
            self.offsets[keys] = len(self.data)
            self.data += keys
        offset = self.offsets[keys]
        if offset not in (FIXED_OFFSETS if len(track) == 1 else OFFSETS):
            raise SourceError("the keys of the file are too large; divide it, or let less move")
        return offset | (TRACK_FIXED if len(track) == 1 else 0)


def joint_array(animations: Iterable[Animation]) -> list[Joint]:
    joints = list(walk(root for animation in animations for root in animation.roots))
    numbered = [joint for joint in joints if joint.number is not None]
    return [*sorted(numbered, key=lambda joint: joint.number or 0), *(j for j in joints if j.number is None)]


def joint_tracks(joint: Joint, keys: Keys) -> list[int]:
    return [
        keys.add(joint.track(name, axis)) | (TRACK_BILLBOARD if name == "rotate" and axis in joint.billboard else 0)
        for name in JOINT_PROPERTIES
        for axis in AXES
    ]


def joint_links(animations: Iterable[Animation], places: dict[int, int]) -> dict[int, tuple[int, int]]:
    def distance(joint: Joint, other: Joint | None) -> int:
        links = places[id(other)] - places[id(joint)] if other else 0
        if links not in SIGNED_BYTE:
            raise SourceError("the joint is too far from its child or sibling in the array", line=joint.line)
        return links

    links = {}

    def link(siblings: list[Joint], *, are_roots: bool) -> None:
        for joint, following in zip_longest(siblings, siblings[1:]):
            child = joint.children[0] if joint.children else None
            links[places[id(joint)]] = (distance(joint, child), distance(joint, None if are_roots else following))
            link(joint.children, are_roots=False)

    for animation in animations:
        link(animation.roots, are_roots=True)
    return links


def rows(values: list[str], per_line: int) -> Iterator[str]:
    for start in range(0, len(values), per_line):
        yield f"    {', '.join(values[start : start + per_line])},"


def key_lines(name: str, keys: Keys) -> list[str]:
    values = [f"0x{byte:02X}" for byte in keys.data or b"\0"]
    return [f"unsigned char {name}[] = {{", *rows(values, BYTES_PER_LINE), "};", ""]


def model_value(model: Model) -> str:
    if model.marker is not None:
        return f"ANIME_NO_MODEL | {model.marker << 4:#x}"
    if model.name is None:
        return "0"
    return " + ".join([f"(unsigned int){model.name}", *(f"ANIME_GLIST_{flag.upper()}" for flag in model.flags)])


def pointer_to_keys(name: str, keys: Keys, *, has_keys: bool) -> str:
    if not has_keys and keys.data:
        raise SourceError("no_keys is only for what does not move")
    return f"    (unsigned int){name}," if has_keys else "    0,"


def animation_lines(animations: list[Animation]) -> list[str]:
    keys = Keys()
    array = joint_array(animations)
    places = {id(joint): place for place, joint in enumerate(array)}
    links = joint_links(animations, places)
    joints = []
    for place, joint in enumerate(array):
        child, sibling = links[place]
        tracks = ", ".join(f"0x{track:04X}" for track in joint_tracks(joint, keys))
        joints.append(f"    {{ {model_value(joint.model)}, {child}, {sibling}, {tracks} }},")

    name = keys_name(animations[0].name)
    lines = [f"extern Gfx {model}[];" for model in dict.fromkeys(j.model.name for j in array) if model]
    lines += [""] if lines else []
    if any(animation.has_keys for animation in animations):
        lines += key_lines(name, keys)
    if joints:
        lines += ["static AnimeJoint joints[] = {", *joints, "};", ""]
    for animation in animations:
        macro = "FLAT_ANIM_HEADER" if animation.is_flat else "ANIME_HEADER"
        lines += [
            f"unsigned int {animation.name}[] = {{",
            f"    {macro}({len(animation.roots)}, {animation.frames}),",
            pointer_to_keys(name, keys, has_keys=animation.has_keys),
            *(f"    (unsigned int)&joints[{places[id(root)]}]," for root in animation.roots),
            "};",
            "",
        ]
    return lines


def hit_lines(content: Hit | Sound) -> list[str]:
    keys = Keys()
    if isinstance(content, Hit):
        count = len(content.spheres)
        tracks = [
            track
            for sphere in content.spheres
            for track in (sphere.track(RADIUS, ""), *(sphere.track(MOVE, axis) for axis in AXES))
        ]
    else:
        count = len(content.tracks)
        tracks = content.tracks
    if not tracks:
        raise SourceError(f"{content.name} has nothing in it")
    name = keys_name(content.name)
    items = [f"0x{keys.add(track):04X}" for track in tracks]
    return [
        *(key_lines(name, keys) if content.has_keys else []),
        "static unsigned short items[] = {",
        *rows(items, ITEMS_PER_LINE),
        "};",
        "",
        f"unsigned int {content.name}[] = {{",
        f"    HIT_HEADER({count}, {content.frames}),",
        pointer_to_keys(name, keys, has_keys=content.has_keys),
        "    (unsigned int)items,",
        "};",
        "",
    ]


def to_c(content: Content) -> str:
    lines = animation_lines(content) if isinstance(content, list) else hit_lines(content)
    return to_text(['#include "data/wave.h"', "", *lines[:-1]])


def compile_animation(path: Path) -> str:
    try:
        return to_c(parse(path))
    except SourceError as error:
        error.path = path
        raise


if __name__ == "__main__":
    compile_file("Compile an animation, hit or sound (.anim) to C.", compile_animation)
