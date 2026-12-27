"""
Compile an .anim file to C. Joints and headers use the following format:

    static AnimeJoint joints[] = {
        { model, offset of the first child, offset of the next sibling, nine tracks },
    unsigned int g_name[] = {
        ANIME_HEADER(roots, frames), keys, root, root, ...
"""

from collections.abc import Iterator
from itertools import pairwise
from pathlib import Path

from tools.shared.anim import tracks
from tools.shared.anim.script import (
    AXES,
    JOINT_PROPERTIES,
    MOVE,
    RADIUS,
    ROTATE,
    Animation,
    AnimationSound,
    Hit,
    Joint,
    Model,
    Track,
    parse,
    walk,
)
from tools.shared.anim.tracks import Keys
from tools.shared.command_line import compile_file
from tools.shared.errors import SourceError, located
from tools.shared.generated import to_text
from tools.shared.text import SIGNED_BYTE

BYTES_PER_LINE = 16
ITEMS_PER_LINE = 8


def compile_animation(path: Path) -> str:
    content = parse(path)
    with located(path=path):
        lines = animation_lines(content) if isinstance(content, list) else hit_lines(content)
    return to_text(['#include "data/wave.h"', *lines])


# Animations


def animation_lines(animations: list[Animation]) -> list[str]:
    keys = Keys()
    joints = joint_array(animations)
    indices = {joint: index for index, joint in enumerate(joints)}
    rows = joint_rows(joints, indices, keys)
    keys_name = f"{animations[0].name}_keys"

    lines = []
    if models := dict.fromkeys(joint.model.name for joint in joints if joint.model.name):
        lines += ["", *(f"extern Gfx {model}[];" for model in models)]
    if any(animation.has_keys for animation in animations):
        lines += key_lines(keys_name, keys)
    if rows:
        lines += ["", "static AnimeJoint joints[] = {", *rows, "};"]

    for animation in animations:
        macro = "FLAT_ANIM_HEADER" if animation.is_flat else "ANIME_HEADER"
        lines += [
            "",
            f"unsigned int {animation.name}[] = {{",
            f"    {macro}({len(animation.roots)}, {animation.frames}),",
            f"    {pointer_to_keys(keys_name, keys, has_keys=animation.has_keys)},",
            *(f"    (unsigned int)&joints[{indices[root]}]," for root in animation.roots),
            "};",
        ]
    return lines


def joint_array(animations: list[Animation]) -> list[Joint]:
    """Sort numbered joints by number, then append unnumbered joints in tree order."""
    joints = list(walk(root for animation in animations for root in animation.roots))
    numbered = [(joint.number, joint) for joint in joints if joint.number is not None]
    numbered.sort(key=lambda item: item[0])
    unnumbered = [joint for joint in joints if joint.number is None]
    return [joint for _, joint in numbered] + unnumbered


def joint_rows(joints: list[Joint], indices: dict[Joint, int], keys: Keys) -> list[str]:
    next_siblings: dict[Joint, Joint] = {}
    for joint in joints:
        next_siblings.update(pairwise(joint.children))

    rows = []
    for joint in joints:
        first_child = joint.children[0] if joint.children else None
        child = relative_index(joint, first_child, indices)
        sibling = relative_index(joint, next_siblings.get(joint), indices)
        numbers = ", ".join(f"0x{number:04X}" for number in track_numbers(joint, keys))
        rows.append(f"    {{ {model_text(joint.model)}, {child}, {sibling}, {numbers} }},")
    return rows


def relative_index(joint: Joint, other: Joint | None, indices: dict[Joint, int]) -> int:
    """Return the distance to another joint in the array, or 0 if there is none."""
    if other is None:
        return 0
    distance = indices[other] - indices[joint]
    if distance not in SIGNED_BYTE:
        raise SourceError(
            "the joint is too far from its child or sibling in the joint array", line=joint.line
        )
    return distance


def track_numbers(joint: Joint, keys: Keys) -> Iterator[int]:
    for name in JOINT_PROPERTIES:
        for axis in AXES:
            number = keys.add(joint.track(name, axis))
            if name == ROTATE and axis in joint.billboard:
                number |= tracks.BILLBOARD
            yield number


def model_text(model: Model) -> str:
    if model.marker is not None:
        return f"ANIME_NO_MODEL | {model.marker << 4:#x}"
    if model.name is None:
        return "0"
    flags = [f"ANIME_GLIST_{flag.upper()}" for flag in model.flags]
    return " + ".join([f"(unsigned int){model.name}", *flags])


# Hits and sounds


def hit_lines(content: Hit | AnimationSound) -> list[str]:
    if isinstance(content, Hit):
        count = len(content.spheres)
        item_tracks = sphere_tracks(content)
    else:
        count = len(content.tracks)
        item_tracks = content.tracks
    if not item_tracks:
        raise SourceError(f"{content.name} is empty")

    keys = Keys()
    keys_name = f"{content.name}_keys"
    items = [f"0x{keys.add(track):04X}" for track in item_tracks]
    return [
        *(key_lines(keys_name, keys) if content.has_keys else []),
        "",
        "static unsigned short items[] = {",
        *rows_of(items, ITEMS_PER_LINE),
        "};",
        "",
        f"unsigned int {content.name}[] = {{",
        f"    HIT_HEADER({count}, {content.frames}),",
        f"    {pointer_to_keys(keys_name, keys, has_keys=content.has_keys)},",
        "    (unsigned int)items,",
        "};",
    ]


def sphere_tracks(hit: Hit) -> list[Track]:
    result = []
    for sphere in hit.spheres:
        result.append(sphere.track(RADIUS, ""))
        result += [sphere.track(MOVE, axis) for axis in AXES]
    return result


# Keys


def key_lines(name: str, keys: Keys) -> list[str]:
    values = [f"0x{byte:02X}" for byte in keys.data or b"\0"]
    return ["", f"unsigned char {name}[] = {{", *rows_of(values, BYTES_PER_LINE), "};"]


def pointer_to_keys(name: str, keys: Keys, *, has_keys: bool) -> str:
    if has_keys:
        return f"(unsigned int){name}"
    if keys.data:
        raise SourceError(
            "no_keys requires all tracks to be constants that fit into the track number"
        )
    return "0"


def rows_of(values: list[str], per_line: int) -> Iterator[str]:
    for start in range(0, len(values), per_line):
        yield f"    {', '.join(values[start : start + per_line])},"


if __name__ == "__main__":
    compile_file("Compile an animation, hit or sound (.anim) to C.", compile_animation)
