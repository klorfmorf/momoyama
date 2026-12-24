import re
from collections.abc import Iterable, Iterator
from dataclasses import dataclass, field
from pathlib import Path

from tools.assets.errors import SourceError, located
from tools.assets.text import look_up, parse_number, signed

SUFFIX = ".anim"
INDENT = 4

FRAMES = range(0x100)
VALUES = range(-0x8000, 0x10000)
WORD_MASK = 0xFFFF

AXES = ("x", "y", "z")
SCALE, ROTATE, MOVE, RADIUS, TRACK = "scale", "rotate", "move", "radius", "track"
JOINT_PROPERTIES = {SCALE: 256, ROTATE: 0, MOVE: 0}
SIGNED_PROPERTIES = {MOVE}
BILLBOARD = "billboard"

NO_MODEL = "none"
MARKER = "marker"
MARKERS = range(1, 16)
MODEL_FLAGS = ("lookat", "copy", "reload")
MATRICES = 16

FLAT = "flat"
NO_KEYS = "no_keys"
NAME = re.compile(r"[A-Za-z_]\w*")

type Track = tuple[int, ...]


@dataclass(frozen=True)
class Model:
    name: str | None = None
    flags: tuple[str, ...] = ()
    marker: int | None = None


@dataclass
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
        return self.tracks.get((name, axis), (0,))


@dataclass
class Hit:
    name: str
    frames: int
    has_keys: bool = True
    spheres: list[Sphere] = field(default_factory=list)


@dataclass
class Sound:
    name: str
    frames: int
    has_keys: bool = True
    tracks: list[Track] = field(default_factory=list)


type Content = list[Animation] | Hit | Sound


def keys_name(animation: str) -> str:
    return f"{animation}_keys"


def walk(roots: Iterable[Joint]) -> Iterator[Joint]:
    for joint in roots:
        yield joint
        yield from walk(joint.children)


def indented_lines(path: Path) -> Iterator[tuple[int, int, list[str]]]:
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        text = line.partition("//")[0].rstrip()
        if not text:
            continue
        indent = len(text) - len(text.lstrip())
        if indent % INDENT or "\t" in text:
            raise SourceError(f"a line starts with a multiple of {INDENT} spaces", line=number)
        yield number, indent // INDENT, text.split()


class Parser:
    def __init__(self) -> None:
        self.content: Content | None = None
        self.owner: Animation | Hit | Sound | None = None
        self.joints: list[Joint] = []
        self.part: Joint | Sphere | None = None
        self.part_depth = 0

    def parse(self, path: Path) -> Content:
        with located(path=path):
            for line, depth, words in indented_lines(path):
                with located(line=line):
                    self.line(line, depth, words)
            if self.content is None:
                raise SourceError("there is no animation, hit or sound")
            self.check_numbers()
        return self.content

    def line(self, line: int, depth: int, words: list[str]) -> None:
        word, *arguments = words
        if depth == 0 and word in ("animation", "hit", "sound"):
            self.header(word, arguments)
        elif self.owner is None:
            raise SourceError("the file starts with an animation, a hit or a sound: animation g_name frames 20")
        elif word == "joint" and isinstance(self.owner, Animation):
            self.joint(self.owner, line, depth, arguments)
        elif word == "sphere" and isinstance(self.owner, Hit) and depth == 0 and not arguments:
            self.part = Sphere(line)
            self.part_depth = depth
            self.owner.spheres.append(self.part)
        elif word == TRACK and isinstance(self.owner, Sound) and depth == 0:
            self.owner.tracks.append(self.track(arguments))
        else:
            self.property(depth, word, arguments)

    def header(self, word: str, arguments: list[str]) -> None:
        if len(arguments) < 3 or arguments[1] != "frames" or not NAME.fullmatch(arguments[0]):
            raise SourceError(f"write it like this: {word} g_name frames 20")
        name, _, count, *options = arguments
        frames = parse_number(count, FRAMES)
        for option in options:
            look_up(option, dict.fromkeys((FLAT, NO_KEYS) if word == "animation" else (NO_KEYS,)), "option")
        has_keys = NO_KEYS not in options
        self.part = None
        self.joints = []
        if word == "animation" and (self.content is None or isinstance(self.content, list)):
            self.owner = Animation(name, frames, FLAT in options, has_keys)
            self.content = [*(self.content or ()), self.owner]
            if any(other.name == name for other in self.content[:-1]):
                raise SourceError(f"{name} is there twice")
        elif self.content is None:
            self.content = self.owner = (Hit if word == "hit" else Sound)(name, frames, has_keys)
        else:
            raise SourceError("only animations can share a file")

    def joint(self, animation: Animation, line: int, depth: int, arguments: list[str]) -> None:
        if depth > len(self.joints):
            raise SourceError("the joint is too far to the right to be the child of the one before")
        number = None
        if arguments and arguments[0].isdigit():
            number = int(arguments.pop(0))
        joint = Joint(parse_model(arguments), number, line)
        del self.joints[depth:]
        siblings = self.joints[-1].children if self.joints else animation.roots
        siblings.append(joint)
        self.joints.append(joint)
        self.part = joint
        self.part_depth = depth
        self.check_depth(depth + 1)

    def property(self, depth: int, word: str, arguments: list[str]) -> None:
        if self.part is None or depth != self.part_depth + 1:
            raise SourceError(f"{word!r} is unknown here, or not {INDENT} spaces further right than what it belongs to")
        if isinstance(self.part, Joint):
            if word == BILLBOARD:
                if not arguments or not set(arguments) <= set(AXES):
                    raise SourceError("billboard needs x, y or z")
                self.part.billboard |= set(arguments)
                self.check_depth(depth + 1)
                return
            names = set(JOINT_PROPERTIES)
        else:
            names = {RADIUS, MOVE}
        look_up(word, dict.fromkeys(sorted(names)), "property")

        if word == RADIUS:
            values = {"": self.track(arguments)}
        elif arguments and arguments[0] in AXES:
            values = {arguments[0]: self.track(arguments[1:])}
        elif len(arguments) == len(AXES):
            values = {axis: parse_values([value]) for axis, value in zip(AXES, arguments, strict=True)}
        else:
            raise SourceError(f"{word} needs x, y and z, or an axis and the value of each frame")
        for axis, track in values.items():
            if (word, axis) in self.part.tracks:
                raise SourceError(f"{word} {axis}".rstrip() + " is there twice")
            self.part.tracks[word, axis] = track

    def track(self, arguments: list[str]) -> Track:
        assert self.owner is not None
        if len(arguments) not in (1, self.owner.frames):
            raise SourceError(f"there are {len(arguments)} values for {self.owner.frames} frames; one is enough")
        return parse_values(arguments)

    def check_depth(self, matrices: int) -> None:
        if isinstance(self.owner, Animation) and not self.owner.is_flat and matrices > MATRICES:
            raise SourceError(f"there are too many joints inside each other; the game has {MATRICES} matrices for them")

    def check_numbers(self) -> None:
        if not isinstance(self.content, list):
            return
        numbers: set[int] = set()
        for joint in walk(root for animation in self.content for root in animation.roots):
            if joint.number in numbers:
                raise SourceError(f"there is a joint {joint.number} already", line=joint.line)
            if joint.number is not None:
                numbers.add(joint.number)


def parse_values(arguments: list[str]) -> Track:
    values = tuple(parse_number(value, VALUES) & WORD_MASK for value in arguments)
    return values[:1] if len(set(values)) == 1 else values


def parse_model(arguments: list[str]) -> Model:
    match arguments:
        case ["none"]:
            return Model()
        case ["marker", number]:
            return Model(marker=parse_number(number, MARKERS))
        case [*flags, name] if NAME.fullmatch(name) and set(flags) <= set(MODEL_FLAGS):
            return Model(name, tuple(flags))
    raise SourceError("a joint needs a display list, marker with a number, or none")


def parse(path: Path) -> Content:
    return Parser().parse(path)


def model_text(model: Model) -> str:
    if model.marker is not None:
        return f"{MARKER} {model.marker}"
    return " ".join((*model.flags, model.name or NO_MODEL))


def values_text(name: str, track: Track) -> str:
    return " ".join(str(signed(value, 16) if name in SIGNED_PROPERTIES else value) for value in track)


def property_lines(name: str, tracks: dict[str, Track], default: int) -> list[str]:
    if all(track == (default,) for track in tracks.values()):
        return []
    if all(len(track) == 1 for track in tracks.values()):
        return [f"{name} {' '.join(values_text(name, track) for track in tracks.values())}"]
    return [f"{name} {axis} {values_text(name, track)}" for axis, track in tracks.items() if track != (default,)]


def joint_lines(joint: Joint, depth: int = 0) -> Iterator[str]:
    number = "" if joint.number is None else f"{joint.number} "
    indent = " " * INDENT * depth
    yield f"{indent}joint {number}{model_text(joint.model)}"
    indent += " " * INDENT
    for name, default in JOINT_PROPERTIES.items():
        for line in property_lines(name, {axis: joint.track(name, axis) for axis in AXES}, default):
            yield indent + line
    if joint.billboard:
        yield f"{indent}{BILLBOARD} {' '.join(sorted(joint.billboard))}"
    for child in joint.children:
        yield from joint_lines(child, depth + 1)


def content_lines(content: Content) -> list[str]:
    lines: list[str] = []
    if isinstance(content, list):
        for animation in content:
            options = [*([FLAT] if animation.is_flat else []), *([] if animation.has_keys else [NO_KEYS])]
            lines += ["", " ".join(["animation", animation.name, "frames", str(animation.frames), *options])]
            for root in animation.roots:
                lines += joint_lines(root)
        return lines[1:]
    is_hit = isinstance(content, Hit)
    options = [] if content.has_keys else [NO_KEYS]
    lines.append(" ".join(["hit" if is_hit else "sound", content.name, "frames", str(content.frames), *options]))
    if isinstance(content, Sound):
        return [*lines, *(f"{TRACK} {values_text(TRACK, track)}" for track in content.tracks)]
    for sphere in content.spheres:
        lines.append("sphere")
        lines.append(f"    {RADIUS} {values_text(RADIUS, sphere.track(RADIUS, ''))}")
        lines += [f"    {line}" for line in property_lines(MOVE, {axis: sphere.track(MOVE, axis) for axis in AXES}, 0)]
    return lines
