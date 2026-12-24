import logging

from tools.assets.anim.extract import AnimationExtractor
from tools.assets.texture.image import format_of
from tools.assets.wave import c
from tools.assets.wave.headers import includes
from tools.assets.wave.kinds import AMBIENT_SIZE, Kind
from tools.assets.wave.layout import PUBLIC_KINDS, Item, Unit, WaveLayout

logger = logging.getLogger(__name__)

SEGMENT_SHIFT = 24
ADDRESS_MASK = 0x0FFFFFFF
MAX_TEXTURE_SIZE = 0x1000


class UnitSource:
    def __init__(self, unit: Unit, layout: WaveLayout, refs: list[WaveLayout]) -> None:
        self.unit = unit
        self.layout = layout
        self.refs = refs
        self.defined: set[str] = set()
        self.segments = {layout.data.start >> SEGMENT_SHIFT for layout in (layout, *refs)}
        self.externs: dict[str, None] = {}

    def lines(self) -> list[str]:
        if self.unit.is_animation:
            return self.animation_lines()
        definitions = []
        for item in self.unit.items:
            self.defined.add(item.name)
            definitions += ["", *self.definition(item)]
        lines = includes(self.layout.wave, *(ref.wave for ref in self.refs))
        if self.externs:
            lines += ["", *self.externs]
        return lines + definitions

    def animation_lines(self) -> list[str]:
        headers = {
            item.start: (item.name, self.layout.headers[item.start])
            for item in self.unit.items
            if item.kind is Kind.HEADER
        }
        items = min(self.layout.joints.get(address, header.items) for address, (_, header) in headers.items())
        return AnimationExtractor(self.layout.data, headers, items, self.model_name).lines()

    def model_name(self, addr: int) -> str | None:
        for layout in (self.layout, *self.refs):
            item = layout.find_item(addr)
            if item and item.start == addr and item.kind is Kind.DISPLAY_LIST:
                return item.name
        return None

    def definition(self, item: Item) -> list[str]:
        data = self.layout.data.read(item.start, item.end)
        lines = c.initializer(item.kind, data, self.pointer)
        if not item.is_array:
            return [f"{item.declaration} = {lines[0].removesuffix(',')};"]
        return [f"{item.declaration} = {{", *(f"    {line}" for line in lines), "};"]

    def pointer(self, value: int) -> str:
        addr = value & ADDRESS_MASK
        flags = value & ~ADDRESS_MASK
        name = self.own_item(addr) or self.symbol(addr) or self.ref_item(addr)
        if name is None:
            if addr >> SEGMENT_SHIFT in self.segments:
                logger.warning(
                    "%s/%s: it uses 0x%08X, which has no name. If you removed a texture, change the model too",
                    self.layout.wave,
                    self.unit.file,
                    addr,
                )
            return f"0x{value:08X}"
        return f"(unsigned int){name} + 0x{flags:X}" if flags else name

    def own_item(self, addr: int) -> str | None:
        item = self.layout.find_item(addr)
        if item is None:
            return None
        if item.name not in self.defined and item.start not in self.layout.symbols:
            self.declare(item)

        offset = addr - item.start
        index, rest = divmod(offset, item.kind.size)
        element = f"{item.name}[{index}]" if item.is_array else item.name
        if item.kind is Kind.LIGHTS and rest in (0, AMBIENT_SIZE):
            return f"&{element}.{'l[0]' if rest else 'a'}"
        if rest:
            return f"(unsigned char *){item.name} + 0x{offset:X}"
        return f"&{element}" if index else item.name

    def symbol(self, addr: int) -> str | None:
        for layout in (self.layout, *self.refs):
            start = max((start for start in layout.symbols if start <= addr), default=None)
            if start is None:
                continue
            symbol = layout.symbols[start]
            offset = addr - start
            if offset == 0:
                return symbol.name
            if symbol.pic and offset < MAX_TEXTURE_SIZE and has_palette(symbol.pic):
                return f"{symbol.name} + 0x{offset:X}"
        return None

    def ref_item(self, addr: int) -> str | None:
        for ref in self.refs:
            item = ref.find_item(addr)
            if item and item.start == addr:
                self.declare(item)
                return item.name if item.is_array else f"&{item.name}"
        return None

    def declare(self, item: Item) -> None:
        if item.kind in PUBLIC_KINDS:
            return
        self.externs[f"extern {item.declaration};"] = None


def has_palette(texture: str) -> bool:
    expected = format_of(texture)
    return expected is not None and expected.has_palette
