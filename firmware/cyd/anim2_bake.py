"""Bake optional /GoblinCamp/anim2_attacks.bin from Characters(100x100 split)."""
import re
import sys
from pathlib import Path
from struct import pack
from PIL import Image

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / "server/raspberry-pi/cyd_world"))
from anim2_attacks import attacks

names = re.findall(r'"([^"]+)"', (here / "include/local_catalog.inc").read_text().split("classes[]")[-1])


def bake(root):
    data = bytearray(b"ATK1")
    for i, name in enumerate(names):
        folder = next(p for p in root.iterdir() if p.name.lower() == name.lower())
        paths = attacks(folder / folder.name, name)
        assert paths and len(paths) <= 5
        for j, path in enumerate(paths[1:], 1):
            sheet = Image.open(path).convert("RGBA")
            assert sheet.height == 100 and sheet.width % 100 == 0
            cells = [sheet.crop((x, 0, x+100, 100)) for x in range(0, sheet.width, 100)]
            boxes = [c.getbbox() for c in cells if c.getbbox()]
            x, y, r, b = [fn(box[k] for box in boxes) for k, fn in enumerate((min,min,max,max))]
            data.extend(bytes((i,j,len(cells),x,y,r-x,b-y,0)))
            for c in cells:
                for red,g,blue,a in c.crop((x,y,r,b)).getdata():
                    data.extend(pack("<H", (red>>3)<<11 | (g>>2)<<5 | blue>>3 if a>=128 else 0xf81f))
            print(path.name, len(cells))
    return data


if __name__ == "__main__":
    Path(sys.argv[2]).write_bytes(bake(Path(sys.argv[1])))
