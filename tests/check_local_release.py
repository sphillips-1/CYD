"""Check a staged GoblinCamp v1 card and both standalone OTA images."""
import json
from pathlib import Path
import struct
import sys

root = Path(__file__).resolve().parents[1]
card = Path(sys.argv[1])
assert json.loads((card / "manifest.json").read_text())["version"] == 1
rows = [json.loads("[" + line.strip()[1:-2] + "]")
        for line in (root / "firmware/cyd/include/local_catalog.inc").read_text().splitlines()
        if line.startswith("  {")]
assert len(rows) == 65
for room in {r[2] for r in rows} | {f"floor-{r[4]}" for r in rows}:
    assert (card / "dungeon" / (room + ".rgb565")).stat().st_size == 320*180*2
for enemy in {r[3] for r in rows} | {"Hellbat", "Hellhound", "Lava Slime"}:
    size = (card / "tiny-rpg-enemies" / (enemy + "-attack.rgb565")).stat().st_size
    assert size in range(20000, 320001, 20000), enemy
for name, size in {"0-Attack": 156*76*9, "0-Walking": 66*67*8,
                   "1-Attack": 264*106*9, "1-Walking": 108*73*9}.items():
    assert (card / "tiny-rpg-roster" / (name + ".rgb565")).stat().st_size == size*2
print("Card assets match all 65 encounters")
camp = (root / "firmware/cyd/goblin_camp.bin").read_bytes()
assert camp
for pet in ("ant", "cat"):
    build = root / "firmware/cyd/.pio/build" / ("camp-s3-" + pet)
    image = (build / "firmware.bin").read_bytes()
    assert camp in image, f"{pet} is missing the offline MutterPixel camp"
    table = (build / "partitions.bin").read_bytes()
    entries = {}
    for off in range(0, len(table)-31, 32):
        magic, kind, subtype, start, size = struct.unpack_from("<HBBII", table, off)
        if magic != 0x50AA:
            break
        entries[kind, subtype] = (start, size)
    assert entries[1, 0] == (0xe000, 0x2000)
    assert entries[1, 2] == (0x9000, 0x5000)
    for sub, base in [(16, 0x10000), (17, 0x1f0000)]:
        assert entries[0, sub] == (base, 0x1e0000)
        assert len(image) <= entries[0, sub][1]
    elf = (build / "firmware.elf").read_bytes()
    for symbol in (b"11setPasswordEPKc", b"5beginEv", b"6handleEv", b"10_runUpdateEv"):
        assert b"_ZN15ArduinoOTAClass" + symbol + b"\0" in elf
    assert b"CYD OTA provisioning ready" in image and b"CYD-OTA " in image
    assert b"tribe-" + pet.encode() in image
    assert b"Goblin-LCD-admin-v1" in image and b"/GVUpdates/" in image
    assert b"goblin.shelfgoblin.dev" not in image
    print(pet, len(image), "bytes, both OTA slots fit")
