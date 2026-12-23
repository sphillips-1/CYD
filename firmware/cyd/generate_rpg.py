"""Validate the RPG catalog and create the firmware lookup tables."""

import argparse
import json
from pathlib import Path


if "Import" in globals():
    Import("env")
    ROOT = Path(env.subst("$PROJECT_DIR")).parents[1]
else:
    ROOT = Path(__file__).resolve().parents[2]
SHARED = ROOT / "shared"
BONUS_KEYS = (
    "combat", "escape", "xp_loss_reduction", "training_xp_percent", "boss", "treasure", "travel"
)


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def validate(catalog):
    from jsonschema import Draft202012Validator

    schema = read_json(SHARED / "schemas" / "rpg-v1.schema.json")
    Draft202012Validator.check_schema(schema)
    Draft202012Validator(schema).validate(catalog)
    classes = {entry["id"]: entry for entry in catalog["classes"]}
    items = {entry["id"]: entry for entry in catalog["items"]}
    artifacts = {entry["id"] for entry in catalog["artifacts"]}
    if any(len(index) != len(catalog[key]) for key, index in (
        ("classes", classes), ("items", items), ("artifacts", artifacts)
    )):
        raise ValueError("RPG catalog IDs must be unique within each type")
    if 1 not in classes or classes[1]["tier"] != 0 or classes[1]["hidden"]:
        raise ValueError("Class 1 must be a visible tier-zero starter")
    if any(sum(entry["growth"]) != 100 for entry in classes.values()):
        raise ValueError("Class growth weights must total 100")
    if any(not any(entry["bonuses"].get(key, 0) for key in BONUS_KEYS) and
           not any(entry["bonuses"].get("attributes", [])) for key, entry in classes.items() if key != 1):
        raise ValueError("Each evolved class needs a passive bonus")
    for identifier, slot in enumerate(("weapon", "armor", "accessory"), 1):
        if items.get(identifier, {}).get("slot") != slot:
            raise ValueError(f"Starter item {identifier} must belong to slot {slot}")
    observed = set()
    for edge in catalog["evolutions"]:
        source, target = edge["from"], edge["to"]
        if source not in classes or target not in classes or edge["artifact"] not in artifacts:
            raise ValueError("Evolution references an unknown class or artifact")
        if classes[target]["tier"] != classes[source]["tier"] + 1 or (source, target) in observed:
            raise ValueError("Each evolution must be unique and advance the class by one tier")
        observed.add((source, target))
    reachable = {1}
    for tier in range(1, 6):
        reachable.update(target for source, target in observed
                         if source in reachable and classes[target]["tier"] == tier)
    if reachable != classes.keys():
        raise ValueError("Each class needs an evolution path from the starter")


def initializer(values):
    return "{" + ", ".join(str(value) for value in values) + "}"


def format_bonuses(bonuses):
    values = [bonuses.get(key, 0) for key in BONUS_KEYS]
    return initializer([*values, initializer(bonuses.get("attributes", [0] * 5))])


def write_header(output):
    catalog = read_json(SHARED / "content" / "rpg.json")
    validate(catalog)
    tables = {
        "Class classes": [
            (entry["id"], json.dumps(entry["name"]), entry["tier"], str(entry["hidden"]).lower(),
             initializer(entry["growth"]), format_bonuses(entry["bonuses"]))
            for entry in catalog["classes"]
        ],
        "Item items": [
            (entry["id"], json.dumps(entry["name"]), "Slot::" + entry["slot"].title(),
             "Rarity::" + entry["rarity"].title(), format_bonuses(entry["bonuses"]))
            for entry in catalog["items"]
        ],
        "Artifact artifacts": [(entry["id"], json.dumps(entry["name"])) for entry in catalog["artifacts"]],
        "Evolution evolutions": [
            tuple(entry[key] for key in ("from", "to", "artifact", "level"))
            for entry in catalog["evolutions"]
        ],
    }
    lines = ["#pragma once", "", "namespace cyd {", "namespace rpg {"]
    for table, entries in tables.items():
        lines.extend([f"constexpr {table}[] = {{", *("    " + initializer(row) + "," for row in entries), "};"])
    contents = "\n".join([*lines, "}  // namespace rpg", "}  // namespace cyd", ""])
    output.parent.mkdir(parents=True, exist_ok=True)
    if not output.exists() or output.read_text(encoding="utf-8") != contents:
        output.write_text(contents, encoding="utf-8")


if "Import" in globals():
    generated = Path(env.subst("$BUILD_DIR")) / "generated"
    write_header(generated / "rpg_content.h")
    env.AppendUnique(CPPPATH=[str(generated)])
elif __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    write_header(parser.parse_args().output)
