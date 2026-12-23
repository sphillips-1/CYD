"""Verify each firmware scanline against the private source without exporting images."""
from pathlib import Path
import re
import sys
from PIL import Image

include = Path(__file__).resolve().parents[1] / "firmware/cyd/include"
source = (include / "anim1_hurt.inc").read_text()
names = re.findall(r'"([^"]+)"', (include / "local_catalog.inc").read_text().split("classes[]")[-1])
root = Path(sys.argv[1]) / "Characters(100x100 split)"
clips = re.findall(r'\{\{offsets(\d+), pixels\d+, (\d+), (\d+)\}, (\d+), (\d+)\}', source)
assert len(clips) == len(names) == 18
total = 0
for entry in clips:
    index, count, feet, top, height = map(int, entry)
    name = names[index]
    image = Image.open(root / name / name / f"{name}_Hurt.png").convert("RGBA")
    assert image.size == (100 * count, 100)
    def array(prefix):
        body = source.split(f"{prefix}{index}[] PROGMEM = {{")[1].split("};")[0]
        return list(map(int, re.findall(r"\d+", body)))
    offsets, pixels = array("offsets"), array("pixels")
    assert len(offsets) == count * height
    for frame in range(count):
        total += 1
        for y in range(100):
            row = [0xf81f] * 100
            if top <= y < top + height:
                pos = offsets[height * frame + y - top]
                left, right = divmod(pixels[pos], 256)
                assert left <= right <= 100
                row[left:right] = pixels[pos+1:pos+1+right-left]
            for x in range(100):
                r,g,b,a = image.getpixel((100*frame+x, y))
                expected = (r>>3)<<11 | (g>>2)<<5 | b>>3 if a >= 128 else 0xf81f
                assert row[x] == expected, (name, frame, x, y)
print(total, "Hurt frames match the pack in RGB565")
