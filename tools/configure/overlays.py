"""
Generate the linker script statements that restrict references between overlays.

The linker silently resolves references to overlays that may not be loaded, since every overlay
has a fixed address. NOCROSSREFS_TO reports them as errors instead.
"""

from collections.abc import Collection, Mapping

from tools.configure.linker_script import start_address
from tools.configure.spec import Spec
from tools.shared.errors import AssetError

# Overlays share memory. The spec file places each overlay at one of these addresses
PLAYER_ADDRESS = "_mainSegmentEnd"
ENEMY_ADDRESS = "_douchu_objSegmentEnd"
TLB_ADDRESS = "0x8000000"

PLAYER = "douchu_obj"
ENEMY = "enemy_obj"

# Permitted references from code that only starts a task of an overlay loaded later
STARTS = {
    "enemy_obj": "diary_obj",
    "monoshiri_house_demo_tlb": "comeback_demo_tlb",
    "ushiwaka_tlb": "fish_tlb",
    "kihachi_demo_tlb": "pickups_tlb",
}


def is_loaded_with(target: str, file: str, addresses: Mapping[str, str]) -> bool:
    """
    Return whether the target overlay is loaded while the file overlay's code runs.

    Only the following overlays are known to be loaded together:

        any overlay                    itself
        TLB overlays, at TLB_ADDRESS   the player and enemy overlays
        the player and enemy overlays  each other, and the TLB overlays
        overlays at the enemy address  the player overlay
    """
    if target == file:
        return True
    if addresses[file] == TLB_ADDRESS:
        return target in (PLAYER, ENEMY)
    if file in (PLAYER, ENEMY):
        return target in (PLAYER, ENEMY) or addresses[target] == TLB_ADDRESS
    return addresses[file] == ENEMY_ADDRESS and target == PLAYER


def overlay_addresses(spec: Spec, names: Collection[str]) -> dict[str, str]:
    """Return the address of each overlay that contains code."""
    addresses = {}
    for segment in spec.segments:
        if segment.name not in names:
            continue
        address = start_address(segment)
        if address == "0x0":  # Contains no executable code, such as rail_data
            continue
        if address not in (PLAYER_ADDRESS, ENEMY_ADDRESS, TLB_ADDRESS):
            raise AssetError(f"spec: overlay {segment.name} has an unknown address ({address})")
        addresses[segment.name] = address
    if missing := {PLAYER, ENEMY} - addresses.keys():
        raise AssetError(f"spec: overlay {', '.join(sorted(missing))} not found")
    return addresses


def cross_reference_checks(spec: Spec, names: Collection[str]) -> list[str]:
    """Return the statements that prohibit references to overlays that may not be loaded."""
    addresses = overlay_addresses(spec, names)
    statements = []
    for target in addresses:
        sources = " ".join(
            f".{file}"
            for file in addresses
            if not is_loaded_with(target, file, addresses) and STARTS.get(file) != target
        )
        statements += [
            f"NOCROSSREFS_TO(.{section} {sources})" for section in (target, f"{target}_bss")
        ]
    return statements
