#pragma once

#include <type_traits>

#include "battle.h"
#include "rpg.h"

namespace cyd {

struct CharacterSaveV3 {
  uint32_t version = 3;
  Adventurer hero{};
  rpg::State progression{};
};

enum class AdventureState : uint8_t { Camp, Starting, Away, Returned, Acknowledging, Joining };

struct AdventureSave {
  uint64_t requestSerial = 0;
  uint64_t rewardSerial = 0;
  char expeditionId[65]{};
  uint32_t eligibleArtifacts = 0;
  uint16_t combatPower = 0;
  uint16_t xp = 0;
  uint8_t level = 0;
  bool victory = false;
  AdventureState state = AdventureState::Camp;
};

struct CharacterSave {
  uint32_t version = 5;
  Adventurer hero{};
  rpg::State progression{};
  AdventureSave adventure{};
};

constexpr char characterSaveKey[] = "state-v5";

static_assert(std::is_trivially_copyable<CharacterSave>::value, "NVS requires a byte-copyable save");

inline bool valid(const CharacterSave &state) {
  if (state.version != 5 || !valid(state.hero) || !rpg::valid(state.progression, state.hero.level) ||
      (state.progression.pendingCount && state.hero.activity != Activity::Camp)) return false;
  const auto &adventure = state.adventure;
  if (adventure.expeditionId[64] != '\0') return false;
  if (adventure.state == AdventureState::Camp) {
    return !adventure.requestSerial && !adventure.rewardSerial && !adventure.expeditionId[0];
  }
  if (state.hero.activity != Activity::Camp || !adventure.requestSerial ||
      adventure.requestSerial > state.hero.revision || !adventure.level ||
      adventure.level > levelCap || !adventure.combatPower) return false;
  switch (adventure.state) {
    case AdventureState::Starting:
      return !adventure.expeditionId[0] && !adventure.rewardSerial && !state.progression.pendingCount;
    case AdventureState::Joining:
    case AdventureState::Away:
      return adventure.expeditionId[0] && !adventure.rewardSerial && !state.progression.pendingCount;
    case AdventureState::Returned:
      return adventure.expeditionId[0] && adventure.rewardSerial &&
             adventure.rewardSerial == state.progression.lastRewardSerial;
    case AdventureState::Acknowledging:
      return adventure.expeditionId[0] && adventure.rewardSerial &&
             adventure.rewardSerial == state.progression.lastRewardSerial &&
             !state.progression.pendingCount;
    default:
      return false;
  }
}

// Version 5 keeps the binary layout and all existing adventure state values.
inline bool migrateV4(CharacterSave &state) {
  if (state.version != 4 || state.adventure.state > AdventureState::Acknowledging) return false;
  auto upgraded = state;
  upgraded.version = 5;
  if (!valid(upgraded)) return false;
  state = upgraded;
  return true;
}

inline bool migrate(const CharacterSaveV3 &old, CharacterSave &state) {
  if (old.version != 3) return false;
  CharacterSave migrated{};
  migrated.hero = old.hero;
  migrated.progression = old.progression;
  if (!valid(migrated)) return false;
  state = migrated;
  return true;
}

inline bool migrate(const Adventurer &old, CharacterSave &state) {
  if (!valid(old)) return false;
  state = {};
  state.hero = old;
  return true;
}

inline bool migrate(const LegacyAdventurer &old, CharacterSave &state) {
  Adventurer upgraded{};
  return upgradeLegacy(old, upgraded) && migrate(upgraded, state);
}

inline bool acceptRewards(CharacterSave &state, uint64_t serial, const rpg::ItemId *items,
                          size_t itemCount, const rpg::ArtifactId *artifacts, size_t artifactCount) {
  if (state.hero.activity != Activity::Camp || serial <= state.progression.lastRewardSerial) {
    return false;
  }
  if (!rpg::award(state.progression, serial, items, itemCount, artifacts, artifactCount)) return false;
  ++state.hero.revision;
  return true;
}

inline CombatModifiers combatModifiers(const CharacterSave &state) {
  const auto bonuses = rpg::bonuses(state.progression);
  const int base = state.hero.attributes[0] + state.hero.attributes[1];
  const int effective = base + bonuses.attributes[0] + bonuses.attributes[1];
  CombatModifiers modifiers;
  modifiers.combatPower = bonuses.combat + effective / 2 - base / 2;
  modifiers.escapePower = bonuses.escape + bonuses.attributes[1];
  modifiers.defeatMitigation = bonuses.xpLossReduction;
  return modifiers;
}

inline TrainingOption trainingWithBonuses(const CharacterSave &state, TrainingOption option) {
  const auto bonuses = rpg::bonuses(state.progression);
  const uint32_t adjusted = uint32_t(option.xp) + uint32_t(option.xp) * bonuses.trainingXpPercent / 100;
  option.xp = adjusted > UINT16_MAX ? UINT16_MAX : adjusted;
  return option;
}

}  // namespace cyd
