#pragma once

#include <cstdint>

namespace cyd {

constexpr uint32_t saveVersion = 2;
constexpr uint8_t levelCap = 50;
constexpr uint8_t attributeCount = 5;

enum class Activity : uint8_t { Camp, Training, Result, Encounter, Fighting, Retreat, BattleResult };
enum class Equipment : uint8_t { StarterWeapon = 1, StarterArmor, StarterAccessory };
enum class BattleOutcome : uint8_t { None, Victory, Defeat, Escaped };

struct Enemy {
  uint8_t id;
  const char *name;
  uint8_t difficulty;
  uint8_t pursuit;
};

struct BattleBand {
  uint8_t weight;
  uint16_t victoryXp;
  uint16_t defeatXp;
};

struct CombatModifiers {
  int16_t combatPower = 0;
  int16_t escapePower = 0;
  uint16_t defeatMitigation = 0;
};

struct Encounter {
  uint16_t battleSeconds;
  uint16_t victoryXp;
  uint16_t defeatXp;
  uint8_t enemyId;
  uint8_t enemyLevel;
  uint16_t difficulty;
  uint16_t pursuit;
  int32_t power;
  int32_t escapePower;
  uint8_t fightRoll;
  uint8_t escapeRoll;
  BattleOutcome outcome;
};

struct TrainingOption {
  uint32_t seconds;
  uint16_t xp;
};

}  // namespace cyd

#include "starter_content.h"

namespace cyd {

struct LegacyAdventurer {
  uint32_t version;
  uint64_t revision;
  uint64_t startedAt;
  uint32_t duration;
  uint32_t growthSeed;
  uint32_t id[4];
  uint16_t xp;
  uint16_t reward;
  uint8_t level;
  uint8_t attributes[attributeCount];
  uint8_t appearance;
  uint8_t personality;
  uint8_t namePrefix;
  uint8_t nameSuffix;
  Activity activity;
  Equipment weapon;
  Equipment armor;
  Equipment accessory;
};

struct Adventurer : LegacyAdventurer {
  Encounter encounter;
};

constexpr const char *prefixes[] = {"Ash", "Bram", "El", "Fen", "Iri", "Pip", "Rowan", "Tarn"};
constexpr const char *suffixes[] = {"briar", "brook", "fern", "flint", "mere", "song", "vale", "wick"};
constexpr const char *personalities[] = {
    "Brave", "Cowardly", "Curious", "Lazy", "Cheerful", "Grumpy", "Reckless", "Stoic"};

constexpr uint16_t xpRequired(uint8_t level) {
  return level >= levelCap ? 0 : firstLevelXp + (level - 1) * xpIncreasePerLevel;
}

template <typename Random>
uint32_t drawBelow(Random &random, uint32_t bound) {
  const uint32_t threshold = (0u - bound) % bound;
  uint32_t value;
  do {
    value = random();
  } while (value < threshold);
  return value % bound;
}

template <typename Random>
Adventurer create(Random random) {
  Adventurer hero{};
  hero.version = saveVersion;
  hero.revision = 1;
  for (auto &word : hero.id) word = random();
  hero.level = 1;
  for (auto &attribute : hero.attributes) attribute = 5;
  hero.namePrefix = drawBelow(random, 8);
  hero.nameSuffix = drawBelow(random, 8);
  hero.appearance = drawBelow(random, 8);
  hero.personality = drawBelow(random, 8);
  hero.activity = Activity::Camp;
  hero.weapon = Equipment::StarterWeapon;
  hero.armor = Equipment::StarterArmor;
  hero.accessory = Equipment::StarterAccessory;
  return hero;
}

inline bool validIdentity(const LegacyAdventurer &hero) {
  if (!hero.revision || hero.level < 1 ||
      hero.level > levelCap || hero.appearance >= 8 || hero.personality >= 8 ||
      hero.namePrefix >= 8 || hero.nameSuffix >= 8 ||
      hero.weapon != Equipment::StarterWeapon || hero.armor != Equipment::StarterArmor ||
      hero.accessory != Equipment::StarterAccessory) return false;
  if (hero.level == levelCap && hero.xp != 0) return false;
  unsigned total = 0;
  for (auto value : hero.attributes) {
    if (value < 5) return false;
    total += value;
  }
  return total == 25u + 3u * (hero.level - 1);
}

inline bool validTrainingActivity(const LegacyAdventurer &hero) {
  switch (hero.activity) {
    case Activity::Camp: return !hero.startedAt && !hero.duration && !hero.reward && !hero.growthSeed;
    case Activity::Training: return hero.startedAt && hero.duration && hero.reward;
    case Activity::Result: return hero.startedAt && hero.duration;
    default: return false;
  }
}

inline bool valid(const Adventurer &hero) {
  if (hero.version != saveVersion || !validIdentity(hero)) return false;
  if (hero.activity <= Activity::Result) return validTrainingActivity(hero) && !hero.encounter.enemyId;

  const auto &encounter = hero.encounter;
  if (!encounter.enemyId || !encounter.enemyLevel || encounter.enemyLevel > levelCap ||
      !encounter.difficulty || !encounter.pursuit || !encounter.battleSeconds ||
      encounter.fightRoll < 1 || encounter.fightRoll > 20 ||
      encounter.escapeRoll < 1 || encounter.escapeRoll > 20) return false;
  switch (hero.activity) {
    case Activity::Encounter:
      return !hero.startedAt && !hero.duration && !hero.reward && encounter.outcome == BattleOutcome::None;
    case Activity::Fighting:
      return hero.startedAt && hero.duration == encounter.battleSeconds && !hero.reward &&
             (encounter.outcome == BattleOutcome::Victory || encounter.outcome == BattleOutcome::Defeat);
    case Activity::Retreat:
      return hero.startedAt && hero.duration && !hero.reward && encounter.outcome == BattleOutcome::Escaped;
    case Activity::BattleResult:
      return hero.startedAt && hero.duration && encounter.outcome >= BattleOutcome::Victory &&
             encounter.outcome <= BattleOutcome::Escaped;
    default: return false;
  }
}

inline bool upgradeLegacy(const LegacyAdventurer &legacy, Adventurer &hero) {
  if (legacy.version != 1 || !validIdentity(legacy) || !validTrainingActivity(legacy)) return false;
  hero = {};
  static_cast<LegacyAdventurer &>(hero) = legacy;
  hero.version = saveVersion;
  return true;
}

inline bool startTraining(Adventurer &hero, uint64_t now, TrainingOption option, uint32_t seed) {
  if (hero.activity != Activity::Camp || !now || !option.seconds || !option.xp) return false;
  ++hero.revision;
  hero.activity = Activity::Training;
  hero.startedAt = now;
  hero.duration = option.seconds;
  hero.growthSeed = seed;
  hero.reward = option.xp;
  return true;
}

inline uint16_t grantXp(Adventurer &hero, uint16_t reward, const uint8_t (&weights)[attributeCount]) {
  uint32_t seed = hero.growthSeed;
  auto random = [&seed]() {
    seed += 0x9E3779B9u;
    uint32_t mixed = seed;
    mixed = (mixed ^ (mixed >> 16)) * 0x85EBCA6Bu;
    mixed = (mixed ^ (mixed >> 13)) * 0xC2B2AE35u;
    return mixed ^ (mixed >> 16);
  };
  unsigned xp = hero.xp + reward;
  while (hero.level < levelCap && xp >= xpRequired(hero.level)) {
    xp -= xpRequired(hero.level);
    ++hero.level;
    for (unsigned point = 0; point < 3; ++point) {
      unsigned roll = drawBelow(random, 100);
      for (unsigned attribute = 0; attribute < attributeCount; ++attribute) {
        if (roll < weights[attribute]) {
          ++hero.attributes[attribute];
          break;
        }
        roll -= weights[attribute];
      }
    }
  }
  hero.xp = hero.level == levelCap ? 0 : xp;
  return hero.level != levelCap ? reward : xp < reward ? reward - xp : 0;
}

inline bool elapsed(const Adventurer &hero, uint64_t now) {
  return now >= hero.startedAt && now - hero.startedAt >= hero.duration;
}

inline bool finishTraining(Adventurer &hero, uint64_t now,
                           const uint8_t (&weights)[attributeCount]) {
  if (hero.activity != Activity::Training || !elapsed(hero, now)) return false;
  hero.reward = grantXp(hero, hero.reward, weights);
  ++hero.revision;
  hero.activity = Activity::Result;
  return true;
}

inline bool acknowledge(Adventurer &hero) {
  if (hero.activity != Activity::Result && hero.activity != Activity::BattleResult) return false;
  ++hero.revision;
  hero.activity = Activity::Camp;
  hero.startedAt = 0;
  hero.duration = 0;
  hero.growthSeed = 0;
  hero.reward = 0;
  hero.encounter = {};
  return true;
}

}  // namespace cyd
