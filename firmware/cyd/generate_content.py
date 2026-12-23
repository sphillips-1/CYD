"""Bundle validated starter content into the firmware build directory."""

import json
import os
import sys
from pathlib import Path
from jsonschema import Draft202012Validator



root = Path(__file__).resolve().parent.parents[1]
sys.path.insert(0, str(root))
from shared.validate_content import read_json, validate_content

catalog = read_json(root / "shared" / "content" / "starter.json")
validate_content(catalog)
battles = read_json(root / "shared" / "content" / "battles.json")
battle_schema = read_json(root / "shared" / "schemas" / "battles-v1.schema.json")
Draft202012Validator.check_schema(battle_schema)
Draft202012Validator(battle_schema).validate(battles)
output = Path(sys.argv[1])
output.mkdir(parents=True, exist_ok=True)

weights = catalog["classes"]["novice"]["growth_weights"]
attribute_order = ("strength", "dexterity", "intelligence", "endurance", "luck")
weights_literal = ", ".join(str(weights[name]) for name in attribute_order)
training_literal = ",\n".join(
    f'    {{{option["duration_seconds"]}, {option["base_xp"]}}}'
    for option in catalog["training"]
)
enemies_literal = ",\n".join(
    f'    {{{enemy_id}, {json.dumps(enemy["name"])}, {enemy["difficulty"]}, {enemy["pursuit"]}}}'
    for enemy_id, enemy in battles["enemies"].items()
)
bands = battles["relative_levels"]
if sum(band["weight"] for band in bands) != 100:
    raise ValueError("Battle level weights must total 100")
bands_literal = ",\n".join(
    f'    {{{band["weight"]}, {band["victory_xp"]}, {band["defeat_xp"]}}}' for band in bands
)
progression = catalog["progression"]
ntp_host = os.environ.get("CYD_NTP_SERVER", "cyd-world.local")
if not ntp_host or not ntp_host.isascii() or not all(c.isalnum() or c in ".-:" for c in ntp_host):
    raise ValueError("CYD_NTP_SERVER must be a LAN hostname or IP address")
header = (
    "#pragma once\n"
    "namespace cyd {\n"
    f"constexpr uint16_t firstLevelXp = {progression['first_level_xp']};\n"
    f"constexpr uint16_t xpIncreasePerLevel = {progression['xp_increase_per_level']};\n"
    f"constexpr char defaultClockHost[] = {json.dumps(ntp_host)};\n"
    f"constexpr uint8_t noviceWeights[] = {{{weights_literal}}};\n"
    f"constexpr TrainingOption trainingOptions[] = {{\n{training_literal}\n}};\n"
    f"constexpr Enemy enemies[] = {{\n{enemies_literal}\n}};\n"
    f"constexpr BattleBand battleBands[] = {{\n{bands_literal}\n}};\n"
    "}\n"
)
path = output / "starter_content.h"
if not path.exists() or path.read_text(encoding="utf-8") != header:
    path.write_text(header, encoding="utf-8")


art = read_json(root / "server" / "raspberry-pi" / "cyd_world" / "goblin-v1.json")
layers = {"body": art["base"], **art["heads"],
          **{f"class_{key}": value for key, value in art["classes"].items() if value}}
lines = ["#pragma once", "namespace cyd {",
         "struct GoblinRect { uint8_t x, y, width, height; uint32_t color; };",
         "struct GoblinLayer { const GoblinRect *rects; uint8_t count; };",
         "constexpr uint32_t goblinCloth = 65536, goblinTrim = 65537;"]
for layer, rects in layers.items():
    lines.append(f"constexpr GoblinRect goblin_{layer}[] = {{")
    for x, y, width, height, color in rects:
        if not (0 <= x < x + width <= art["width"] and 0 <= y < y + height <= art["height"]):
            raise ValueError(f"Goblin pixel rectangle outside its frame in {layer}")
        if color == -1:
            color = "goblinCloth"
        elif color == -2:
            color = "goblinTrim"
        else:
            rgb = int(color[1:], 16)
            color = hex(((rgb >> 19) << 11) | (((rgb >> 10) & 63) << 5) | ((rgb >> 3) & 31))
        lines.append(f"  {{{x}, {y}, {width}, {height}, {color}}},")
    lines.append("};")
lines.append("constexpr GoblinLayer goblinClasses[] = {")
for index in range(max(map(int, art["classes"])) + 1):
    size = len(art["classes"].get(str(index), []))
    lines.append(f"  {{goblin_class_{index}, {size}}}," if size else "  {nullptr, 0},")
lines.extend(["};", "}  // namespace cyd", ""])
goblin_header = output / "goblin_art.h"
goblin_content = "\n".join(lines)
if not goblin_header.exists() or goblin_header.read_text(encoding="utf-8") != goblin_content:
    goblin_header.write_text(goblin_content, encoding="utf-8")
