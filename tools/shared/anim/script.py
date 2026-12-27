"""
Parse and format .anim files, which define animations, hits (attack volumes), and sounds. The
indentation of the joints represents their hierarchy:

    animation g_goemon_wave frames 4
    joint 0 g_goemon_body_dl
        rotate y 0 10 1020 1000        one value per frame
        joint 1 copy g_goemon_arm_dl
            move 0 25 0                x, y, and z, constant across all frames

    hit g_goemon_hit frames 3          sound g_goemon_se frames 3
    sphere                             track 0 0 12
        radius 256
        move 0 10 -32

A joint's number is its index in the compiled array. Unnumbered joints follow the numbered joints.
"""

import re
from collections.abc import Iterable, Iterator, Mapping
from dataclasses import dataclass, field
from pathlib import Path

from tools.shared.errors import SourceError, located
from tools.shared.text import is_number, look_up, parse_number, plural, signed

SUFFIX = ".anim"
INDENT = 4

FRAMES = range(0x100)
VALUES = range(-0x8000, 0x10000)  # Signed or unsigned
WORD_MASK = 0xFFFF

AXES = ("x", "y", "z")
SCALE, ROTATE, MOVE, RADIUS, TRACK = "scale", "rotate", "move", "radius", "track"
JOINT_PROPERTIES = {SCALE: 256, ROTATE: 0, MOVE: 0}  # With default values
SPHERE_PROPERTIES = {MOVE: 0, RADIUS: 0}
SIGNED_PROPERTIES = {MOVE}
BILLBOARD = "billboard"  # The joint faces the camera around these axes

NO_MODEL = "none"
MARKER = "marker"
MARKERS = range(1, 16)
MODEL_FLAGS = ("lookat", "copy", "reload")
MATRICES = 16  # Size of the game's matrix stack, which limits the joint depth

FLAT = "flat"
NO_KEYS = "no_keys"
NAME = re.compile(r"[A-Za-z_]\w*", re.ASCII)

# One value per frame, or a single value if it is constant
type Track = tuple[int, ...]


@dataclass(frozen=True)
class Model:
    name: str | None = None
    flags: tuple[str, ...] = ()
    marker: int | None = None


@dataclass(eq=False)
class Joint:
    model: Model
    number: int | None = None
    line: int = 0
    tracks: dict[tuple[str, str], Track] = field(default_factory=dict)
    billboard: set[str] = field(default_factory=set)
    children: "list[Joint]" = field(default_factory=list)

    def track(self, name: str, axis: str) -> Track:
        return self.tracks.get((name, axis), (JOINT_PROPERTIES[name],))


@dataclass
class Animation:
    name: str
    frames: int
    is_flat: bool = False
    has_keys: bool = True
    roots: list[Joint] = field(default_factory=list)


@dataclass
class Sphere:
    line: int = 0
    tracks: dict[tuple[str, str], Track] = field(default_factory=dict)

    def track(self, name: str, axis: str) -> Track:
        return self.tracks.get((name, axis), (SPHERE_PROPERTIES[name],))


@dataclass
class Hit:
    name: str
    frames: int
    has_keys: bool = True
    spheres: list[Sphere] = field(default_factory=list)


@dataclass
class AnimationSound:
    name: str
    frames: int
    has_keys: bool = True
    tracks: list[Track] = field(default_factory=list)


# Animations in the same file share their keys and joints
type Content = list[Animation] | Hit | AnimationSound
type Owner = Animation | Hit | AnimationSound


def walk(roots: Iterable[Joint]) -> Iterator[Joint]:
    """Depth-first, parents before their children."""
    for joint in roots:
        yield joint
        yield from walk(joint.children)


def parse(path: Path) -> Content:
    return Parser().parse(path)


def indented_lines(path: Path) -> Iterator[tuple[int, int, list[str]]]:
    """Yield the number, depth, and words of each nonempty line."""
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        text = line.partition("//")[0].rstrip()
        if not text:
            continue
        indent = len(text) - len(text.lstrip())
        if indent % INDENT or "\t" in text:
            raise SourceError(
                f"lines must be indented by a multiple of {INDENT} spaces, without tabs",
                line=number,
            )
        yield number, indent // INDENT, text.split()


class Parser:
    def __init__(self) -> None:
        self.content: Content | None = None
        # The current animation, hit, or sound
        self.owner: Owner | None = None
        # The ancestors of the current line, with one joint per depth
        self.joints: list[Joint] = []
        # The joint or sphere that owns the current properties
        self.part: Joint | Sphere | None = None
        self.part_depth = 0

    def parse(self, path: Path) -> Content:
        with located(path=path):
            for line, depth, words in indented_lines(path):
                with located(line=line):
                    self.line(line, depth, words)
            if self.content is None:
                raise SourceError("the file contains no animation, hit, or sound")
            self.check_numbers()
        return self.content

    def line(self, line: int, depth: int, words: list[str]) -> None:
        word, *arguments = words
        if depth == 0 and word in ("animation", "hit", "sound"):
            self.header(word, arguments)
        elif self.owner is None:
            raise SourceError(
                "expected an animation, hit, or sound first, such as animation g_name frames 20"
            )
        elif word == "joint" and isinstance(self.owner, Animation):
            self.joint(self.owner, line, depth, arguments)
        elif word == "sphere" and isinstance(self.owner, Hit) and depth == 0 and not arguments:
            self.sphere(self.owner, line, depth)
        elif word == TRACK and isinstance(self.owner, AnimationSound) and depth == 0:
            self.owner.tracks.append(self.track(self.owner, arguments))
        else:
            self.property(self.owner, depth, word, arguments)

    def header(self, word: str, arguments: list[str]) -> None:
        if len(arguments) < 3 or arguments[1] != "frames" or not NAME.fullmatch(arguments[0]):
            raise SourceError(f"expected: {word} g_name frames 20")
        name, _, frame_count, *options = arguments
        frames = parse_number(frame_count, FRAMES)

        valid_options = [FLAT, NO_KEYS] if word == "animation" else [NO_KEYS]
        for option in options:
            look_up(option, dict.fromkeys(valid_options), "option")
        has_keys = NO_KEYS not in options

        self.part = None
        self.joints = []
        if word == "animation":
            self.add_animation(Animation(name, frames, FLAT in options, has_keys))
            return

        if self.content is not None:
            raise SourceError("only animations can share a file")
        if word == "hit":
            hit = Hit(name, frames, has_keys)
            self.content = hit
            self.owner = hit
        else:
            sound = AnimationSound(name, frames, has_keys)
            self.content = sound
            self.owner = sound

    def add_animation(self, animation: Animation) -> None:
        if self.content is None:
            self.content = []
        if not isinstance(self.content, list):
            raise SourceError("only animations can share a file")
        if any(other.name == animation.name for other in self.content):
            raise SourceError(f"duplicate animation {animation.name}")
        self.content.append(animation)
        self.owner = animation

    def joint(self, animation: Animation, line: int, depth: int, arguments: list[str]) -> None:
        if depth > len(self.joints):
            raise SourceError("the joint is indented too far to be a child of the previous joint")

        number = None
        if arguments and is_number(arguments[0]):
            number = int(arguments[0])
            arguments = arguments[1:]
        joint = Joint(parse_model(arguments), number, line)

        del self.joints[depth:]
        siblings = self.joints[-1].children if self.joints else animation.roots
        siblings.append(joint)
        self.joints.append(joint)

        self.part = joint
        self.part_depth = depth
        self.check_depth(depth + 1)

    def sphere(self, hit: Hit, line: int, depth: int) -> None:
        sphere = Sphere(line)
        hit.spheres.append(sphere)
        self.part = sphere
        self.part_depth = depth

    def property(self, owner: Owner, depth: int, word: str, arguments: list[str]) -> None:
        part = self.part
        if part is None or depth != self.part_depth + 1:
            raise SourceError(
                f"unexpected {word!r} (unknown, or not indented {INDENT} spaces below its owner)"
            )

        if word == BILLBOARD and isinstance(part, Joint):
            self.billboard(part, depth, arguments)
            return

        properties = JOINT_PROPERTIES if isinstance(part, Joint) else SPHERE_PROPERTIES
        look_up(word, properties, "property")

        for axis, track in self.property_tracks(owner, word, arguments).items():
            if (word, axis) in part.tracks:
                raise SourceError(f"duplicate property {word} {axis}".rstrip())
            part.tracks[word, axis] = track

    def property_tracks(self, owner: Owner, word: str, arguments: list[str]) -> dict[str, Track]:
        """Return the track of each axis set by a property line. A radius has no axis."""
        if word == RADIUS:
            return {"": self.track(owner, arguments)}
        if arguments and arguments[0] in AXES:
            axis, *values = arguments
            return {axis: self.track(owner, values)}
        if len(arguments) == len(AXES):
            return {
                axis: parse_values([value]) for axis, value in zip(AXES, arguments, strict=True)
            }
        raise SourceError(
            f"{word} requires x, y, and z, or an axis followed by one value per frame"
        )

    def billboard(self, joint: Joint, depth: int, axes: list[str]) -> None:
        if not axes or not set(axes) <= set(AXES):
            raise SourceError("billboard requires one or more of x, y, and z")
        joint.billboard |= set(axes)
        self.check_depth(depth + 1)

    @staticmethod
    def track(owner: Owner, arguments: list[str]) -> Track:
        # Some of the game's animations have 0 frames, but tracks always contain a value
        if not arguments or len(arguments) not in (1, owner.frames):
            raise SourceError(
                f"got {plural(len(arguments), 'value')} for {plural(owner.frames, 'frame')} "
                "(expected one per frame, or a single constant)"
            )
        return parse_values(arguments)

    def check_depth(self, matrices: int) -> None:
        if not isinstance(self.owner, Animation) or self.owner.is_flat:
            return
        if matrices > MATRICES:
            raise SourceError(
                f"joints are nested too deeply (the game's matrix stack has {MATRICES} entries)"
            )

    def check_numbers(self) -> None:
        if not isinstance(self.content, list):
            return
        numbers: set[int] = set()
        for joint in walk(root for animation in self.content for root in animation.roots):
            if joint.number is None:
                continue
            if joint.number in numbers:
                raise SourceError(f"duplicate joint number {joint.number}", line=joint.line)
            numbers.add(joint.number)


def parse_values(arguments: list[str]) -> Track:
    values = tuple(parse_number(value, VALUES) & WORD_MASK for value in arguments)
    is_constant = len(set(values)) == 1
    return values[:1] if is_constant else values


def parse_model(arguments: list[str]) -> Model:
    match arguments:
        case ["none"]:
            return Model()
        case ["marker", number]:
            return Model(marker=parse_number(number, MARKERS))
        case [*flags, name] if NAME.fullmatch(name) and set(flags) <= set(MODEL_FLAGS):
            return Model(name, tuple(flags))
    raise SourceError("a joint requires a display list name, marker <number>, or none")


def content_lines(content: Content) -> list[str]:
    """Format the content as the lines of an .anim file."""
    if isinstance(content, Hit):
        return hit_lines(content)
    if isinstance(content, AnimationSound):
        tracks = [f"{TRACK} {values_text(TRACK, track)}" for track in content.tracks]
        return [header_line("sound", content), *tracks]

    lines = []
    for animation in content:
        lines += ["", header_line("animation", animation)]
        for root in animation.roots:
            lines += joint_lines(root)
    return lines[1:]


def header_line(word: str, content: Owner) -> str:
    line = f"{word} {content.name} frames {content.frames}"
    if isinstance(content, Animation) and content.is_flat:
        line += f" {FLAT}"
    if not content.has_keys:
        line += f" {NO_KEYS}"
    return line


def joint_lines(joint: Joint, depth: int = 0) -> Iterator[str]:
    indent = " " * INDENT * depth
    number = "" if joint.number is None else f"{joint.number} "
    yield f"{indent}joint {number}{model_text(joint.model)}"

    property_indent = indent + " " * INDENT
    for name, default in JOINT_PROPERTIES.items():
        tracks = {axis: joint.track(name, axis) for axis in AXES}
        for line in property_lines(name, tracks, default):
            yield property_indent + line
    if joint.billboard:
        yield f"{property_indent}{BILLBOARD} {' '.join(sorted(joint.billboard))}"

    for child in joint.children:
        yield from joint_lines(child, depth + 1)


def hit_lines(hit: Hit) -> list[str]:
    indent = " " * INDENT
    lines = [header_line("hit", hit)]
    for sphere in hit.spheres:
        radius = values_text(RADIUS, sphere.track(RADIUS, ""))
        positions = {axis: sphere.track(MOVE, axis) for axis in AXES}
        move = property_lines(MOVE, positions, SPHERE_PROPERTIES[MOVE])
        lines += [
            "sphere",
            f"{indent}{RADIUS} {radius}",
            *(f"{indent}{line}" for line in move),
        ]
    return lines


def property_lines(name: str, tracks: Mapping[str, Track], default: int) -> list[str]:
    """Return one line if all axes are constant, or one line per non-default axis otherwise."""
    changed = {axis: track for axis, track in tracks.items() if track != (default,)}
    if not changed:
        return []
    if all(len(track) == 1 for track in tracks.values()):
        constants = " ".join(values_text(name, track) for track in tracks.values())
        return [f"{name} {constants}"]
    return [f"{name} {axis} {values_text(name, track)}" for axis, track in changed.items()]


def values_text(name: str, track: Track) -> str:
    if name in SIGNED_PROPERTIES:
        return " ".join(str(signed(value, 16)) for value in track)
    return " ".join(map(str, track))


def model_text(model: Model) -> str:
    if model.marker is not None:
        return f"{MARKER} {model.marker}"
    return " ".join((*model.flags, model.name or NO_MODEL))
