"""Constants and helpers shared by the binary formats."""

FILE_ADDRESS = 0x08000000  # Virtual address at which the game maps a loaded file
FILE_ALIGN = 16  # Alignment of ROM files and of the object files linked into them


def align_up(value: int, align: int) -> int:
    """Round up to the next multiple of align."""
    return (value + align - 1) // align * align


def pad_to(data: bytes | bytearray, align: int) -> bytes:
    """Pad with zeros until the length is a multiple of align."""
    return bytes(data).ljust(align_up(len(data), align), b"\0")
