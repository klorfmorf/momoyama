from tools.assets.errors import AssetError

BUTTONS = {
    "A_BUTTON": 0x8000,
    "B_BUTTON": 0x4000,
    "Z_TRIG": 0x2000,
    "START_BUTTON": 0x1000,
    "U_JPAD": 0x0800,
    "D_JPAD": 0x0400,
    "L_JPAD": 0x0200,
    "R_JPAD": 0x0100,
    "L_TRIG": 0x0020,
    "R_TRIG": 0x0010,
    "U_CBUTTONS": 0x0008,
    "D_CBUTTONS": 0x0004,
    "L_CBUTTONS": 0x0002,
    "R_CBUTTONS": 0x0001,
}


def buttons_c(held: int) -> str:
    if unknown := held & ~sum(BUTTONS.values()):
        raise AssetError(f"no button is 0x{unknown:X}")
    return " | ".join(macro for macro, button in BUTTONS.items() if held & button) or "0"
