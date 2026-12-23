from pathlib import Path

import pygame
import sys


def main():
    pack = Path(sys.argv[1])
    output = Path(__file__).with_name("include") / "camp_pet_art.h"
    lines = [
        "#pragma once", "", "#include <Arduino.h>", "",
        "// Front idle strips from the Camp KayKit pack by Kay Lousberg (CC0 1.0).",
        "// Regenerate with bake_camp_portraits.py and the released KayKit folder.",
        "constexpr uint16_t petTransparent = 0xf81f;",
    ]
    for slot in range(2):
        lines.append("#ifndef CYD_PET_CAT" if slot == 0 else "#else")
        strip = pygame.image.load(str(pack / f"{slot}-Front-Idle.png"))
        assert strip.get_size() == (56 * 6, 60)
        frames = [strip.subsurface((56 * i, 0, 56, 60)) for i in range(6)]
        bounds = [frame.get_bounding_rect(min_alpha=128) for frame in frames]
        crop = bounds[0].unionall(bounds[1:])
        lines += [
            f"constexpr int petArtWidth = {crop.width}, petArtHeight = {crop.height};",
            "const uint16_t petArt[6][petArtWidth * petArtHeight] PROGMEM = {",
        ]
        for frame in frames:
            pixels = []
            for y in range(crop.top, crop.bottom):
                for x in range(crop.left, crop.right):
                    color = frame.get_at((x, y))
                    if color.a < 128:
                        value = 0xf81f
                    else:
                        value = ((color.r >> 3) << 11) | ((color.g >> 2) << 5) | (color.b >> 3)
                        if value == 0xf81f:
                            value = 0xf81e
                    pixels.append(f"0x{value:04x}")
            lines.append("    {")
            for offset in range(0, len(pixels), 12):
                lines.append("        " + ", ".join(pixels[offset:offset + 12]) + ",")
            lines.append("    },")
        lines.append("};")
    lines.append("#endif")
    output.write_text("\n".join(lines) + "\n", encoding="ascii")


if __name__ == "__main__":
    main()
