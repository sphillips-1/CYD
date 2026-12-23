"""Bake the selected Tiny RPG sprites for Camp and its handheld portraits."""

import argparse
from pathlib import Path
import pygame


ROSTER = (
    (0, "Archer"),
    (1, "Greatsword Skeleton"),
    (2, "Elite Orc"),
    (3, "Priest"),
)
PRIEST_HAIR = {
    "#a24736": "#992459", "#ca7759": "#e64f98", "#da957c": "#ff8dbd",
}


def load_frames(root, name, clip):
    strip = pygame.image.load(str(root / name / name / f"{name}_{clip}.png"))
    width, height = strip.get_size()
    if height != 100 or width % 100:
        raise ValueError(f"Expected 100-pixel cells for {name} {clip}")
    frames = [strip.subsurface((x, 0, 100, 100)).copy() for x in range(0, width, 100)]
    if name == "Priest":
        for frame in frames:
            with pygame.PixelArray(frame) as pixels:
                for source, pink in PRIEST_HAIR.items():
                    pixels.replace(pygame.Color(source), pygame.Color(pink))
    return frames


def bake_frames(clips, top_padding, *, center_x=None):
    bounds = [f.get_bounding_rect(min_alpha=128) for frames in clips.values() for f in frames]
    crop = bounds[0].unionall(bounds[1:])
    if center_x is not None:
        half_width = max(center_x - crop.left, crop.right - center_x)
        crop = pygame.Rect(center_x - half_width, crop.top, half_width * 2, crop.height)
    scale = 3
    size = (crop.width * scale, crop.height * scale)
    cooked = {}
    for clip, frames in clips.items():
        cooked[clip] = []
        for frame in frames:
            for y in range(crop.top, crop.bottom):
                for x in range(crop.left, crop.right):
                    if frame.get_at((x, y)).a < 128:
                        frame.set_at((x, y), (0, 0, 0, 0))
            sprite = pygame.transform.scale(frame.subsurface(crop), size)
            if top_padding:
                padded = pygame.Surface((size[0], size[1] + top_padding), pygame.SRCALPHA)
                padded.blit(sprite, (0, top_padding))
                sprite = padded
            cooked[clip].append(sprite)
    return cooked


def save_strip(frames, path):
    width, height = frames[0].get_size()
    strip = pygame.Surface((width * len(frames), height), pygame.SRCALPHA)
    for index, frame in enumerate(frames):
        strip.blit(frame, (index * width, 0))
    pygame.image.save(strip, str(path))


def encode_portrait(lines, frames, delays):
    frames = [
        pygame.transform.scale(frame, (round(frame.get_width() / 3), round(frame.get_height() / 3)))
        for frame in frames
    ]
    width, height = frames[0].get_size()
    # Keep the sword within the display while centering the portrait vertically.
    height = max(height, (width * 184 + 239) // 240)
    top = (height - frames[0].get_height()) // 2
    idle_bounds = frames[0].get_bounding_rect(min_alpha=128)
    lines.extend([
        f"constexpr int petArtWidth = {width}, petArtHeight = {height};",
        f"constexpr int petIdleHeight = {idle_bounds.height}, petIdleFeet = {top + idle_bounds.bottom};",
        f"constexpr int petIdleCenterX = {idle_bounds.centerx};",
        "constexpr uint32_t idleFrameMs[] = {" + ", ".join(map(str, delays)) + "};",
        f"const uint16_t petArt[{len(frames)}][petArtWidth * petArtHeight] PROGMEM = {{",
    ])
    for frame in frames:
        pixels = []
        for y in range(height):
            for x in range(width):
                sprite_y = y - top
                r, g, b, a = frame.get_at((x, sprite_y)) if 0 <= sprite_y < frame.get_height() else (0, 0, 0, 0)
                value = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)
                if a < 128:
                    value = 0xf81f
                elif value == 0xf81f:
                    value = 0xf81e
                pixels.append(f"0x{value:04x}")
        lines.append("    {")
        for offset in range(0, len(pixels), 12):
            lines.append("        " + ", ".join(pixels[offset:offset + 12]) + ",")
        lines.append("    },")
    lines.append("};")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="Goblin Edition Characters(100x100 split) folder")
    parser.add_argument("browser_art", type=Path)
    parser.add_argument("--browser-only", action="store_true")
    args = parser.parse_args()
    args.browser_art.mkdir(parents=True, exist_ok=True)
    lines = [
        "#pragma once", "", "#include <Arduino.h>", "",
        "// Generated for the Camp CYDs by bake_tiny_rpg_roster.py.",
        "constexpr uint16_t petTransparent = 0xf81f;",
    ]
    for slot, character in ROSTER:
        clips = {clip: load_frames(args.source, character, clip) for clip in ("Idle", "Walk")}
        # Keep the existing scale and foot position for Ant and Cat.
        top_padding = 10 if slot < 2 else 0
        browser = bake_frames(clips, top_padding)
        save_strip(browser["Idle"], args.browser_art / f"{slot}-Idle.png")
        save_strip(browser["Walk"], args.browser_art / f"{slot}-Walking.png")
        attack_clip = "Attack" if character == "Priest" else "Attack01"
        attack_frames = load_frames(args.source, character, attack_clip)
        standing_bounds = [frame.get_bounding_rect(min_alpha=128)
                           for frames in clips.values() for frame in frames]
        center_x = standing_bounds[0].unionall(standing_bounds[1:]).centerx
        attack = bake_frames({"Attack": attack_frames}, top_padding, center_x=center_x)
        save_strip(attack["Attack"], args.browser_art / f"{slot}-Attack.png")
        if slot < 2 and not args.browser_only:
            lines.append("#ifndef CYD_PET_CAT" if slot == 0 else "#else")
            portrait_source = {
                "Idle": clips["Idle"],
                "Attack01": attack_frames,
            }
            # Keep a brief weapon action in the idle loop, with a longer pause at rest.
            portrait = bake_frames(portrait_source, top_padding)
            idle, attack = portrait["Idle"], portrait["Attack01"]
            encode_portrait(lines, idle + attack, [180] * (len(idle) - 1) + [2500] + [95] * len(attack))
    if not args.browser_only:
        lines.append("#endif")
        (Path(__file__).with_name("include") / "camp_tiny_rpg_art.h").write_text(
            "\n".join(lines) + "\n", encoding="ascii"
        )
        king = ["#pragma once", "", "#include <Arduino.h>", "",
                "// Generated by bake_tiny_rpg_roster.py.",
                "constexpr uint16_t petTransparent = 0xf81f;"]
        clips = {"Idle": load_frames(args.source, "Elite Orc", "Idle")}
        frames = bake_frames(clips, 0)["Idle"]
        encode_portrait(king, frames, [180] * len(frames))
        (Path(__file__).with_name("include") / "camp_king_art.h").write_text(
            "\n".join(king) + "\n", encoding="ascii"
        )


if __name__ == "__main__":
    main()
