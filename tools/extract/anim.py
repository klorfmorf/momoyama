"""
Decompile an animation, hit, or sound to an .anim file. The format is described in
tools/shared/anim/script.py.
"""

import struct
from collections.abc import Callable, Iterator, Mapping
from typing import NamedTuple

from tools.extract.symbol_files import Symbol
from tools.extract.wave.pieces import Kind, Piece, WaveData, split
from tools.shared.anim import tracks
from tools.shared.anim.script import (
    AXES,
    JOINT_PROPERTIES,
    MARKERS,
    MODEL_FLAGS,
    MOVE,
    RADIUS,
    Animation,
    AnimationSound,
    Content,
    Hit,
    Joint,
    Model,
    Sphere,
    Track,
    content_lines,
)

JOINT = struct.Struct(">I2b9H")
SPHERE = ((RADIUS, ""), *((MOVE, axis) for axis in AXES))

# First word of a header: flag, number of roots or items, and number of frames
NOT_FLAT = 0x80000000
COUNT_SHIFT = 8
COUNT_MASK = 0x7FFF
FRAMES_MASK = 0xFF

# Model of a joint: a display list address combined with flags, or a marker without a model
NO_MODEL = 0x0FFFFF00
MARKER_SHIFT = 4
MODEL_ADDRESS = 0x0FFFFFFF
MODEL_FLAGS_SHIFT = 28


class JointRecord(NamedTuple):
    model: int
    child: int  # Relative index of the first child, or 0
    sibling: int  # Relative index of the next sibling, or 0
    track_numbers: tuple[int, ...]


def extract_animation(
    pieces: list[Piece],
    data: WaveData,
    symbols: Mapping[int, Symbol],
    model_name: Callable[[int], str],
) -> list[str]:
    reader = Reader(pieces, data, model_name)
    header = reader.headers[0]
    content: Content
    match symbols[header.start].kind:
        case "anim":
            content = reader.animations()
        case "hit":
            content = reader.hit(header)
        case _:
            content = reader.sound(header)
    return content_lines(content)


class Reader:
    def __init__(
        self, pieces: list[Piece], data: WaveData, model_name: Callable[[int], str]
    ) -> None:
        self.data = data
        self.model_name = model_name
        self.headers = [piece for piece in pieces if piece.kind is Kind.HEADER]
        self.content = {piece.kind: data.read(piece.start, piece.end) for piece in pieces}
        self.joints_start = next((piece.start for piece in pieces if piece.kind is Kind.JOINTS), 0)
        counts, _ = self.first_words(self.headers[0])
        self.frames = counts & FRAMES_MASK

    def first_words(self, header: Piece) -> tuple[int, int]:
        """The packed counts (see NOT_FLAT) and the address of the keys."""
        counts, keys = self.data.words(header.start, 2)
        return counts, keys

    def has_keys(self, header: Piece) -> bool:
        _, keys = self.first_words(header)
        return keys != 0

    def track(self, number: int) -> Track:
        return tracks.read_track(number, self.content.get(Kind.KEYS, b""), self.frames)

    # Hits and sounds

    def items(self, header: Piece, tracks_per_item: int) -> list[Track]:
        counts, _ = self.first_words(header)
        track_count = ((counts >> COUNT_SHIFT) & COUNT_MASK) * tracks_per_item
        numbers = struct.unpack_from(f">{track_count}H", self.content[Kind.ITEMS])
        return [self.track(number) for number in numbers]

    def hit(self, header: Piece) -> Hit:
        item_tracks = self.items(header, len(SPHERE))
        spheres = []
        for start in range(0, len(item_tracks), len(SPHERE)):
            sphere_tracks = item_tracks[start : start + len(SPHERE)]
            spheres.append(Sphere(tracks=dict(zip(SPHERE, sphere_tracks, strict=True))))
        return Hit(header.name, self.frames, self.has_keys(header), spheres)

    def sound(self, header: Piece) -> AnimationSound:
        return AnimationSound(
            header.name, self.frames, self.has_keys(header), self.items(header, 1)
        )

    # Animations

    def animations(self) -> list[Animation]:
        joints = self.joints()
        animations = []
        for header in self.headers:
            counts, _ = self.first_words(header)
            word_count = (header.end - header.start) // 4
            _, _, *root_addresses = self.data.words(header.start, word_count)
            root_indices = [
                (address - self.joints_start) // JOINT.size for address in root_addresses
            ]
            animations.append(
                Animation(
                    name=header.name,
                    frames=counts & FRAMES_MASK,
                    is_flat=(counts & NOT_FLAT) == 0,
                    has_keys=self.has_keys(header),
                    roots=[joints[index] for index in root_indices],
                )
            )
        return animations

    def joints(self) -> list[Joint]:
        records = []
        for chunk in split(self.content.get(Kind.JOINTS, b""), JOINT.size):
            model, child, sibling, *track_numbers = JOINT.unpack(chunk)
            records.append(JointRecord(model, child, sibling, tuple(track_numbers)))
        joints = [self.joint(index, record) for index, record in enumerate(records)]

        def with_siblings(index: int) -> Iterator[Joint]:
            yield joints[index]
            while sibling := records[index].sibling:
                index += sibling
                yield joints[index]

        for index, record in enumerate(records):
            if record.child:
                joints[index].children = list(with_siblings(index + record.child))
        return joints

    def joint(self, number: int, record: JointRecord) -> Joint:
        joint = Joint(self.model(record.model), number)
        properties = [(name, axis) for name in JOINT_PROPERTIES for axis in AXES]
        for (name, axis), track_number in zip(properties, record.track_numbers, strict=True):
            joint.tracks[name, axis] = self.track(track_number)
            if track_number & tracks.BILLBOARD:
                joint.billboard.add(axis)
        return joint

    def model(self, value: int) -> Model:
        if value == 0:
            return Model()

        marker = (value - NO_MODEL) >> MARKER_SHIFT
        if marker in MARKERS:
            return Model(marker=marker)

        flag_bits = value >> MODEL_FLAGS_SHIFT
        flags = tuple(flag for bit, flag in enumerate(MODEL_FLAGS) if (flag_bits >> bit) & 1)
        return Model(self.model_name(value & MODEL_ADDRESS), flags)
