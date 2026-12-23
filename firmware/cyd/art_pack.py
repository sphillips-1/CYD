"""Private LCD-2 overlay writer. No artwork is bundled."""
import struct

NAMES = ["animation", "ant_walk", "ant_attack", "cat_walk", "cat_attack"] + [
    f"room{i}" for i in range(65)]
SIZES = [0, 66*8*67*2, 156*9*76*2, 108*9*73*2, 264*9*106*2] + [115200]*65
HEADER = struct.Struct("<4sI70I")
LIMIT = 32 << 20


def validate(data):
    if not HEADER.size < len(data) <= LIMIT:
        raise ValueError("Invalid artwork size")
    magic, version, *sizes = HEADER.unpack_from(data)
    if magic != b"GVA1" or not version or sum(sizes) != len(data)-HEADER.size:
        raise ValueError("Invalid artwork header")
    for name, size, expected in zip(NAMES, sizes, SIZES):
        if expected and size and size != expected:
            raise ValueError("Invalid RGB565 size for " + name)
    return version


def pack(version: int, animation: bytes = b"", **assets: bytes) -> bytes:
    if not 0 < version <= 0xffffffff or assets.keys() - set(NAMES):
        raise ValueError("Invalid version or asset name")
    assets["animation"] = animation
    parts = [assets.get(name, b"") for name in NAMES]
    data = HEADER.pack(b"GVA1", version, *map(len, parts)) + b"".join(parts)
    validate(data)
    return data
