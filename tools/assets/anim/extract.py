import struct
from collections.abc import Callable, Mapping

from tools.assets.anim.compile import (
    Keys,
    joint_array,
    joint_links,
    joint_tracks,
)
from tools.assets.anim.keys import decompress
from tools.assets.anim.script import (
    AXES,
    JOINT_PROPERTIES,
    MARKERS,
    MODEL_FLAGS,
    MOVE,
    RADIUS,
    WORD_MASK,
    Animation,
    Content,
    Hit,
    Joint,
    Model,
    Sound,
    Sphere,
    Track,
    content_lines,
)
from tools.assets.errors import AssetError
from tools.assets.wave.kinds import TRACK_BILLBOARD, TRACK_CONST_BIAS, TRACK_CONST_MIN, TRACK_FIXED, Kind, chunks
from tools.assets.wave.scan import HIT_TRACKS, Header, WaveData

ADDRESS_MASK = 0x0FFFFFFF
FLAGS_SHIFT = 28
NO_MODEL = 0x0FFFFF00
MARKER_SHIFT = 4
KEYS_ALIGN = 4
FRAMES_MASK = 0xFF

type Names = Callable[[int], str | None]


class AnimationExtractor:
    def __init__(
        self, data: WaveData, headers: Mapping[int, tuple[str, Header]], items: int, model_name: Names
    ) -> None:
        self.data = data
        self.headers = headers
        self.model_name = model_name
        self.name, first = next(iter(headers.values()))
        if len({header.keys for _, header in headers.values()} - {0}) > 1:
            raise AssetError(f"{self.name}: the animations of the file have different keys")
        self.keys_start = first.keys
        self.items = items
        self.keys = data.read(first.keys, items) if first.keys else b""
        self.frames = data.read_words(next(iter(headers)), 1)[0] & FRAMES_MASK

    def lines(self) -> list[str]:
        address, (name, header) = next(iter(self.headers.items()))
        if any(header.is_anim for _, header in self.headers.values()):
            return content_lines(self.animations())
        if len(self.headers) > 1:
            raise AssetError(f"{name}: a hit or a sound shares its file")
        return content_lines(self.hit(address, name, header))

    def track(self, value: int) -> Track:
        value &= ~TRACK_BILLBOARD
        if value > TRACK_CONST_MIN:
            return (value - TRACK_CONST_BIAS & WORD_MASK,)
        is_fixed = bool(value & TRACK_FIXED)
        try:
            values, _ = decompress(self.keys, value & ~TRACK_FIXED, 1 if is_fixed else self.frames)
        except IndexError:
            raise AssetError(f"{self.name}: the keys at 0x{value:X} are cut off") from None
        return tuple(values)

    def check_keys(self, keys: Keys) -> None:
        data = bytes(keys.data) or (b"\0" if self.keys_start else b"")
        if data.ljust(len(data) + -len(data) % KEYS_ALIGN, b"\0") != self.keys:
            raise AssetError(f"{self.name}: its keys cannot be made again")

    def hit(self, address: int, name: str, header: Header) -> Hit | Sound:
        count = self.data.read_words(address, 1)[0] >> 8
        halves = struct.unpack(f">{(address - header.items) // 2}H", self.data.read(header.items, address))
        is_hit = len(halves) >= count * HIT_TRACKS
        raw = halves[: count * HIT_TRACKS if is_hit else count]
        tracks = [self.track(value) for value in raw]
        keys = Keys()
        if tuple(map(keys.add, tracks)) != raw:
            raise AssetError(f"{name}: its tracks cannot be made again")
        self.check_keys(keys)
        if not is_hit:
            return Sound(name, self.frames, bool(header.keys), tracks)
        names = [(RADIUS, ""), *((MOVE, axis) for axis in AXES)]
        spheres = [
            Sphere(tracks=dict(zip(names, tracks[start : start + HIT_TRACKS], strict=True)))
            for start in range(0, len(tracks), HIT_TRACKS)
        ]
        return Hit(name, self.frames, bool(header.keys), spheres)

    def animations(self) -> Content:
        array = self.data.read(self.items, next(iter(self.headers)))
        raw = [struct.unpack(">I2b9H", chunk) for chunk in chunks(array, Kind.JOINTS.size)]
        joints = [self.joint(number, *values) for number, values in enumerate(raw)]
        linked: set[int] = set()

        def follow(place: int) -> list[Joint]:
            siblings = []
            while True:
                if place in linked or not 0 <= place < len(joints):
                    raise AssetError(f"{self.name}: its joints are no tree")
                linked.add(place)
                _, child, sibling, *_ = raw[place]
                siblings.append(joints[place])
                if child:
                    joints[place].children = follow(place + child)
                if not sibling:
                    return siblings
                place += sibling

        animations = []
        for address, (name, header) in self.headers.items():
            tops = [follow((root - self.items) // Kind.JOINTS.size) for root in header.roots]
            frames = self.data.read_words(address, 1)[0] & FRAMES_MASK
            animation = Animation(
                name, frames, not header.is_local, bool(header.keys), [root for siblings in tops for root in siblings]
            )
            animations.append(animation)
        self.check_joints(animations, raw)
        return animations

    def joint(self, number: int, model: int, _child: int, _sibling: int, *tracks: int) -> Joint:
        joint = Joint(self.model(model), number)
        keys = [(name, axis) for name in JOINT_PROPERTIES for axis in AXES]
        joint.tracks = {key: self.track(value) for key, value in zip(keys, tracks, strict=True)}
        joint.billboard = {axis for (_, axis), value in zip(keys, tracks, strict=True) if value & TRACK_BILLBOARD}
        return joint

    def model(self, value: int) -> Model:
        if not value:
            return Model()
        marker = (value - NO_MODEL) >> MARKER_SHIFT
        if marker in MARKERS and value == NO_MODEL + (marker << MARKER_SHIFT):
            return Model(marker=marker)
        flags = tuple(flag for bit, flag in enumerate(MODEL_FLAGS) if value >> FLAGS_SHIFT + bit & 1)
        name = self.model_name(value & ADDRESS_MASK)
        if name is None or value >> 31:
            raise AssetError(f"{self.name}: there is no display list at 0x{value:08X}")
        return Model(name, flags)

    def check_joints(self, animations: list[Animation], raw: list[tuple[int, ...]]) -> None:
        array = joint_array(animations)
        links = joint_links(animations, {id(joint): place for place, joint in enumerate(array)})
        keys = Keys()
        made = [(*links[place], *joint_tracks(joint, keys)) for place, joint in enumerate(array)]
        if made != [values[1:] for values in raw]:
            raise AssetError(f"{self.name}: its joints cannot be made again")
        self.check_keys(keys)
