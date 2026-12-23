#pragma once

#include "character_save.h"

#include <cstring>

namespace cyd {

constexpr char starterDestination[] = "whispering_woods";

enum class AdventurePhase : uint8_t { Journey, Encounter, Boss, Return, Complete };

struct AdventureSnapshot {
  char id[65]{};
  AdventurePhase phase = AdventurePhase::Journey;
  uint8_t progressPercent = 0;
  uint32_t remainingSeconds = 0;
  uint32_t partySize = 1;
  bool joinable = false;
  bool victory = false;
};

struct AdventureReward {
  uint64_t serial = 0;
  uint16_t xp = 0;
  rpg::ItemId items[rpg::maxOffers]{};
  rpg::ArtifactId artifacts[32]{};
  uint8_t itemCount = 0;
  uint8_t artifactCount = 0;
};

inline unsigned adventureCombatPower(const CharacterSave &save) {
  const auto modifiers = combatModifiers(save);
  const auto bonuses = rpg::bonuses(save.progression);
  const auto &attributes = save.hero.attributes;
  return 3 * save.hero.level + (attributes[0] + attributes[1]) / 2 +
         modifiers.combatPower + bonuses.boss;
}

inline bool prepareAdventure(CharacterSave &save, AdventureState operation) {
  if (save.hero.activity != Activity::Camp || save.progression.pendingCount ||
      save.adventure.state != AdventureState::Camp || save.hero.revision == UINT64_MAX) return false;
  save.adventure.state = operation;
  save.adventure.requestSerial = ++save.hero.revision;
  save.adventure.level = save.hero.level;
  save.adventure.combatPower = adventureCombatPower(save);
  for (const auto &edge : rpg::evolutions) {
    if (edge.from == rpg::currentClassId(save.progression)) {
      save.adventure.eligibleArtifacts |= rpg::artifactBit(edge.artifact);
    }
  }
  save.adventure.eligibleArtifacts &= ~save.progression.discovered;
  return true;
}

inline bool startAdventure(CharacterSave &save) {
  return prepareAdventure(save, AdventureState::Starting);
}

inline bool joinAdventure(CharacterSave &save, const AdventureSnapshot &target) {
  if (!target.joinable || target.phase >= AdventurePhase::Return ||
      !target.id[0] || target.id[64] || !prepareAdventure(save, AdventureState::Joining)) return false;
  std::memcpy(save.adventure.expeditionId, target.id, sizeof(target.id));
  return true;
}

inline bool pendingDeparture(AdventureState state) {
  return state == AdventureState::Starting || state == AdventureState::Joining;
}

inline bool rejectAdventure(CharacterSave &save, uint64_t requestSerial) {
  if (!pendingDeparture(save.adventure.state) ||
      save.adventure.requestSerial != requestSerial) return false;
  save.adventure = {};
  ++save.hero.revision;
  return true;
}

inline bool acceptAdventure(CharacterSave &save, uint64_t requestSerial, const char (&id)[65]) {
  if (!pendingDeparture(save.adventure.state) ||
      save.adventure.requestSerial != requestSerial || !id[0] || id[64] ||
      (save.adventure.state == AdventureState::Joining &&
       std::strcmp(save.adventure.expeditionId, id) != 0)) return false;
  std::memcpy(save.adventure.expeditionId, id, sizeof(id));
  save.adventure.state = AdventureState::Away;
  ++save.hero.revision;
  return true;
}

inline bool finishAdventure(CharacterSave &save, const AdventureSnapshot &result,
                            const AdventureReward &reward) {
  if (save.adventure.state != AdventureState::Away || result.phase != AdventurePhase::Complete ||
      result.id[64] || std::strcmp(save.adventure.expeditionId, result.id) != 0 ||
      reward.itemCount == 0 || reward.itemCount > rpg::maxOffers || reward.artifactCount > 32) return false;
  if (!acceptRewards(save, reward.serial, reward.items, reward.itemCount,
                     reward.artifacts, reward.artifactCount)) return false;
  uint32_t seed = 2166136261u;
  for (const char *cursor = result.id; *cursor; ++cursor) {
    seed = (seed ^ static_cast<uint8_t>(*cursor)) * 16777619u;
  }
  save.hero.growthSeed = seed;
  const auto &weights = rpg::currentClass(save.progression).growthWeights;
  save.adventure.xp = grantXp(save.hero, reward.xp, weights);
  save.hero.growthSeed = 0;
  save.adventure.rewardSerial = reward.serial;
  save.adventure.victory = result.victory;
  save.adventure.state = AdventureState::Returned;
  return true;
}

inline bool acknowledgeAdventure(CharacterSave &save) {
  if (save.adventure.state != AdventureState::Returned || save.progression.pendingCount) return false;
  save.adventure.state = AdventureState::Acknowledging;
  ++save.hero.revision;
  return true;
}

inline bool finishAdventureAcknowledgment(CharacterSave &save, uint64_t requestSerial) {
  if (save.adventure.state != AdventureState::Acknowledging ||
      save.adventure.requestSerial != requestSerial) return false;
  save.adventure = {};
  ++save.hero.revision;
  return true;
}

}  // namespace cyd
