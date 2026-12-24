from functools import cache

from tools.assets.sound.banks import SoundList, sound_list


class Names:
    def __init__(self, sounds: SoundList) -> None:
        self.banks = {bank.rom: bank.name for bank in sounds.banks.values() if bank.rom is not None}
        self.drums = {drum.rom: name for name, drum in sounds.drums.items() if drum.rom is not None}
        self.instruments = {
            (bank.rom, instrument.rom): instrument.name
            for bank in sounds.banks.values()
            for instrument in bank.instruments
            if bank.rom is not None and instrument.rom is not None
        }

    def bank(self, number: int) -> str:
        return self.banks.get(number, f"removed_bank_{number}")

    def instrument(self, bank: int, number: int) -> str:
        return self.instruments.get((bank, number), f"removed_instrument_{bank}_{number}")

    def drum(self, number: int) -> str:
        return self.drums.get(number, f"removed_drum_{number}")

    def lines(self) -> list[str]:
        return [
            *(f"bank {number} {name}" for number, name in sorted(self.banks.items())),
            *(f"instrument {bank} {number} {name}" for (bank, number), name in sorted(self.instruments.items())),
            *(f"drum {number} {name}" for number, name in sorted(self.drums.items())),
        ]


@cache
def original_names() -> Names:
    return Names(sound_list())
