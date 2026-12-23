"""Compare the baked LCD rows with every pixel of the private browser clips."""
from base64 import b85decode
from pathlib import Path
import re
import runpy
import unittest
import zlib

ROOT = Path(__file__).resolve().parents[1]
DATA = runpy.run_path(str(ROOT / "server/raspberry-pi/cyd_world/anim4_data.py"))["DATA"]


class EmbeddedClips(unittest.TestCase):
    def test_scanlines(self):
        source = (ROOT / "firmware/cyd/include/anim4_data.inc").read_text()
        arrays = {key: list(map(int, data.strip().rstrip(",").split(",")))
                  for key, data in re.findall(r"(\w+)\[\] PROGMEM = \{([^}]+)", source)}
        self.assertEqual(len(arrays), 33)
        for (ident, action), (count, _, _, encoded) in DATA.items():
            key = action + str(ident)
            rows, pixels, palette = (arrays[key+s] for s in ("Rows", "Pixels", "Palette"))
            top, height, frames = map(int, re.search(key + r"Palette, (\d+), (\d+), (\d+)", source).groups())
            self.assertEqual((frames, len(rows)), (count, count*height))
            original = zlib.decompress(b85decode(encoded))
            for f in range(frames):
                for y in range(100):
                    actual = [0xf81f]*100
                    if top <= y < top+height:
                        start = rows[f*height + y-top]
                        left, right = pixels[start:start+2]
                        actual[left:right] = [palette[p] for p in pixels[start+2:start+2+right-left]]
                    offset = 400*(y*frames+f)
                    rgba = iter(original[offset:offset+400])
                    expected = [(r>>3)<<11 | (g>>2)<<5 | b>>3 if a >= 128 else 0xf81f
                                for r,g,b,a in zip(rgba, rgba, rgba, rgba)]
                    self.assertEqual(actual, expected, (key, f, y))


if __name__ == "__main__":
    unittest.main()
