#pragma once
#include <stdint.h>
#include <stddef.h>

namespace tribe {
struct Boss {
  const char *id, *name, *room, *enemy;
  uint8_t artFloor, required, classCount;
};
#include "local_catalog.inc"
constexpr int slots = sizeof(bosses) / sizeof(Boss);
static_assert(slots == 65, "Review save mapping before adding bosses");
enum Phase : uint8_t { Home, Journey, Battle, Return };
constexpr uint8_t lost = 128;
// A base goblin has its own save value and shares the Orc artwork.
constexpr uint8_t baseGoblin = 58, roleSave = 3;
enum Role : uint8_t { Warrior, Ranger, Mage, Rogue };
constexpr uint8_t roleClasses[] = {42, 40, 48, 43};
constexpr const char *roleNames[] = {"Warrior", "Ranger", "Mage", "Rogue"};
inline int artClass(uint8_t id) { return id == baseGoblin ? 41 : id; }
inline bool validRole(uint8_t role) { return role <= Rogue; }
inline bool roleClass(int id) {
  for (auto c : roleClasses) if (c == id) return true;
  return false;
}

// Fixed-width little-endian NVS record. Slots follow the original catalog,
// including absent scouts whose class must survive a subsequent rescue.
struct Save {
  uint32_t revision = 0;
  uint8_t format = 1, catalog = 1, leader = 0;
  Phase phase = Home;
  uint8_t target = 0;
  uint8_t scouts[slots] = {};
  uint16_t gold = 0; // Zeroed reserved bytes in v1
  uint32_t checksum = 0;

  int party() const {
    int size = 1;
    for (auto scout : scouts) if (scout && !(scout & lost)) ++size;
    return size;
  }
  int next() const {
    int best = -1;
    const int size = party();
    for (int i = 0; i < slots; ++i) {
      if (scouts[i] && !(scouts[i] & lost)) continue;
      if (bosses[i].required <= size &&
          (best < 0 || bosses[i].required >= bosses[best].required)) best = i;
    }
    return best;
  }
  uint32_t duration() const {
    if (phase == Journey) {
      const int extra = party() - 1;
      return 90000u + 10000u * extra;
    }
    return phase == Battle ? 24000 : phase == Return ? 15000 : 0;
  }
  bool depart(uint32_t roll) {
    const int i = next();
    if (phase != Home || i < 0) return false;
    target = i;
    if (!scouts[i]) scouts[i] = lost | (format >= roleSave ? baseGoblin : (40 + roll % bosses[i].classCount));
    phase = Journey;
    return true;
  }
  bool advance(bool retreat = false, uint32_t roll = 0) {
    if (phase == Home || (phase == Return && retreat)) return false;
    if (retreat || (phase == Battle && party() < bosses[target].required)) {
      for (int i = slots - 1; i >= 0; --i) {
        if (!scouts[i] || (scouts[i] & lost)) continue;
        scouts[i] |= lost;
        break;
      }
      phase = Home;
    } else if (phase == Journey) phase = Battle;
    else if (phase == Battle) {
      unsigned total = gold + 15 + roll % 11;
      gold = total > UINT16_MAX ? UINT16_MAX : total;
      if (format < 2) format = 2;
      scouts[target] &= ~lost;
      phase = Return;
    } else phase = Home;
    return true;
  }
  uint32_t digest() const {
    uint32_t hash = 2166136261u;
    auto data = reinterpret_cast<const uint8_t *>(this);
    for (size_t i = 0; i < offsetof(Save, checksum); ++i) hash = (hash ^ data[i]) * 16777619u;
    return hash;
  }
  bool valid(uint8_t seat) const {
    if ((format != 1 && format != 2 && format != roleSave) || (format == 1 && gold) || catalog != 1 || leader != seat || target >= slots ||
        phase > Return || checksum != digest()) return false;
    for (int i = 0; i < slots; ++i) {
      int id = scouts[i] & ~lost;
      if (scouts[i] && !(format == roleSave && (id == baseGoblin || roleClass(id))) &&
          (id < 40 || id >= 40 + bosses[i].classCount)) return false;
    }
    if (phase == Home) return true;
    return scouts[target] && bool(scouts[target] & lost) == (phase != Return);
  }
};
static_assert(sizeof(Save) == 80, "Save layout changed");

// One-time migration. Keep the first 15 home scouts in stable slot order.
// Missing scouts retain their slots. Later rescues may grow the tribe normally.
inline bool migrateRoles(Save &save) {
  if (save.format >= roleSave || save.phase != Home) return false;
  int home = 0;
  for (auto &scout : save.scouts) {
    if (!scout) continue;
    bool absent = scout & lost;
    if (!absent && ++home > 15) scout = 0;
    else scout = baseGoblin | (absent ? lost : 0);
  }
  save.format = roleSave;
  return true;
}
inline bool train(Save &save, int slot, uint8_t role) {
  if (save.format != roleSave || save.phase != Home || slot < 0 || slot >= slots ||
      !validRole(role) || save.scouts[slot] != baseGoblin) return false;
  save.scouts[slot] = roleClasses[role];
  return true;
}

struct Merchant {
  static constexpr int price = 100, stock = 3;
  uint32_t visit = UINT32_MAX;
  int left = 0;
  bool open = false, present = false;

  void observe(uint32_t now, bool arriving) {
    if (open) return;
    present = arriving;
    if (arriving && visit != now / 30000) {
      visit = now / 30000;
      left = stock;
    }
  }
  int offer(const Save &game) const {
    // Paid recruits can bypass a dungeon, but never replace a missing scout.
    for (int i = 0; i < slots; ++i)
      if (!game.scouts[i]) return i;
    return -1;
  }
  bool buy(Save &game, uint32_t roll) {
    if (!open || !present || !left || game.phase != Home || game.gold < price) return false;
    int i = offer(game);
    if (i < 0) return false;
    game.scouts[i] = 40 + roll % bosses[i].classCount;
    game.gold -= price;
    --left;
    return true;
  }
};

inline int newest(const Save &a, const Save &b, int seat) {
  if (!a.valid(seat)) return b.valid(seat) ? 1 : -1;
  return b.valid(seat) && int32_t(b.revision - a.revision) > 0 ? 1 : 0;
}
} // namespace tribe
