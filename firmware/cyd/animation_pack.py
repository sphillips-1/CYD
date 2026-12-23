"""Build private LCD-2 animation data from the released, baked strips."""
from pathlib import Path
import argparse
import re
import struct
import zlib

ROOT = Path(__file__).resolve().parent


def arrays(name):
    source = (ROOT / "include" / name).read_text()
    return source, {key: [int(x, 0) for x in re.findall(r"0x[\da-fA-F]+|\d+", data)]
                    for key, data in re.findall(r"(\w+)\[[^;]*?PROGMEM = \{(.*?)\n\};", source, re.S)
                    }


def words(values):
    return struct.pack(f"<{len(values)}H", *values)


def stills():
    result = bytearray()
    leaders = (ROOT / "include/camp_tiny_rpg_art.h").read_text().split("#else")
    fallback = ["#pragma once", "constexpr uint16_t petTransparent=0xf81f;", "#ifndef CYD_PET_CAT"]
    for source, size in zip(leaders, (37*29, 62*48)):
        pixels = [int(v, 16) for v in re.findall(r"0x[\da-fA-F]+", source.split("PROGMEM = {")[1])]
        assert len(pixels) == 15*size
        result.extend(words(pixels))
        fallback.extend([source[source.index("constexpr int petArtWidth"):source.index("const uint16_t petArt")],
                         "const uint16_t still[]={" + ",".join(map(str, pixels[:size])) + "};", "#else"])
    fallback[-1] = "#endif"
    fallback.append("static const uint16_t *petArt[15];")
    _, walks = arrays("camp_walkers.h")
    fallback.append("const uint16_t stillScout[1][1368]={{" +
                    ",".join(map(str, walks["walk0"][:1368])) + "}};")
    output = ROOT / ".pio/animation_stills.h"
    output.parent.mkdir(exist_ok=True)
    text = "\n".join(fallback)
    if not output.exists() or output.read_text() != text:
        output.write_text(text)
    return result, walks



def bake(legacy=None):
    leaders, walks = stills()
    result = bytearray(b"ANI1") + leaders

    def record(frames, feet, top, height, pixels):
        result.extend(struct.pack("<4BI", frames, feet, top, height, len(pixels)))
        result.extend(pixels)

    for i in range(18):
        data = walks[f"walk{i}"]
        record(len(data)//1368, 0, 0, 38, words(data))
    anchors = []
    for name in ("scout_attacks.inc", "anim1_hurt.inc"):
        source, data = arrays(name)
        rows = re.findall(r"\{offsets(\d+), pixels\d+, (\d+), (\d+)\}(?:, (\d+), (\d+))?", source)
        assert len(rows) == 18
        for i, frames, feet, top, height in rows:
            anchors.append(int(feet))
            record(int(frames), int(feet), int(top or 0), int(height or 100),
                   words(data["offsets"+i] + data["pixels"+i]))
    source, data = arrays("anim4_data.inc")
    specials = re.findall(r"\{(\w+)Rows, \w+Pixels, \w+Palette, (\d+), (\d+), (\d+)", source)
    assert [s[0] for s in specials] == [
        "Block44", "Block50", "Block51", "Block55", "Block57", "Summon44",
        "Summon47", "Summon52", "Summon53", "Summon56", "Heal45"]
    for key, top, height, frames in specials:
        offsets, pixels = [], []
        raw = data[key+"Pixels"]
        for pos in data[key+"Rows"]:
            left, right = raw[pos:pos+2]
            offsets.append(len(pixels))
            pixels.append(left*256+right)
            pixels.extend(data[key+"Palette"][v] for v in raw[pos+2:pos+2+right-left])
        record(int(frames), anchors[int(key[-2:])-40], int(top), int(height), words(offsets+pixels))
    if legacy:
        result.extend(legacy.read_bytes())
    else:
        codes = (ROOT / ".pio/anim2_private.inc").read_text().split("{")[1]
        result.extend(zlib.decompress(bytes(map(int, re.findall(r"\d+", codes)))))
    return bytes(result)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("version", type=int)
    parser.add_argument("output", type=Path)
    parser.add_argument("--atk1", type=Path)
    args = parser.parse_args()
    from art_pack import pack
    args.output.write_bytes(pack(args.version, animation=bake(args.atk1)))

