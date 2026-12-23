#pragma once

#include "adventurer.h"

namespace cyd {

constexpr int battleBandCount = sizeof(battleBands) / sizeof(battleBands[0]);
constexpr int enemyCount = sizeof(enemies) / sizeof(enemies[0]);
constexpr uint16_t retreatSeconds = 5;

inline const char *enemyName(uint8_t id) {
  for (const auto &enemy : enemies) {
    if (enemy.id == id) return enemy.name;
  }
  return "Wandering enemy";
}

template <typename Random>
int selectBattleBand(uint8_t level, Random &random) {
  const int low = level < 3 ? 3 - level : 0;
  const int high = level > levelCap - 2 ? levelCap - level + 2 : battleBandCount - 1;
  uint32_t total = 0;
  for (int band = low; band <= high; ++band) total += battleBands[band].weight;
  int roll = drawBelow(random, total);
  for (int band = low; band < high; ++band) {
    roll -= battleBands[band].weight;
    if (roll < 0) return band;
  }
  return high;
}

inline bool succeeds(int power, int roll, int difficulty) {
  return power + roll >= difficulty;
}

inline unsigned victoryChance(const Encounter &encounter) {
  const int required = static_cast<int>(encounter.difficulty) - encounter.power;
  if (required <= 1) return 100;
  if (required > 20) return 0;
  return static_cast<unsigned>((21 - required) * 5);
}

template <typename Random>
bool beginEncounter(Adventurer &hero, Random random, CombatModifiers modifiers = {}) {
  if (hero.activity != Activity::Camp) return false;
  const int bandIndex = selectBattleBand(hero.level, random);
  const auto &band = battleBands[bandIndex];
  const auto &enemy = enemies[drawBelow(random, enemyCount)];
  const int enemyLevel = hero.level + bandIndex - 2;
  const int power = 3 * hero.level + (hero.attributes[0] + hero.attributes[1]) / 2 +
                    modifiers.combatPower;
  const int escapePower = hero.attributes[1] + modifiers.escapePower;
  Encounter &encounter = hero.encounter;
  encounter.enemyId = enemy.id;
  encounter.enemyLevel = enemyLevel;
  encounter.difficulty = enemy.difficulty + 3 * enemyLevel;
  encounter.pursuit = enemy.pursuit + (3 * enemyLevel) / 5;
  encounter.power = power;
  encounter.escapePower = escapePower;
  encounter.battleSeconds = (5 + drawBelow(random, 11)) * 60;
  encounter.victoryXp = band.victoryXp;
  encounter.defeatXp = band.defeatXp > modifiers.defeatMitigation ?
      band.defeatXp - modifiers.defeatMitigation : 0;
  encounter.fightRoll = 1 + drawBelow(random, 20);
  encounter.escapeRoll = 1 + drawBelow(random, 20);
  encounter.outcome = BattleOutcome::None;
  hero.growthSeed = random();
  hero.activity = Activity::Encounter;
  ++hero.revision;
  return true;
}

inline bool resolveEncounter(Adventurer &hero, uint64_t now, bool escape) {
  if (!now || hero.activity != Activity::Encounter) return false;
  auto &encounter = hero.encounter;
  if (escape && succeeds(encounter.escapePower, encounter.escapeRoll, encounter.pursuit)) {
    hero.activity = Activity::Retreat;
    encounter.outcome = BattleOutcome::Escaped;
    hero.duration = retreatSeconds;
  } else {
    hero.activity = Activity::Fighting;
    encounter.outcome = succeeds(encounter.power, encounter.fightRoll, encounter.difficulty) ?
        BattleOutcome::Victory : BattleOutcome::Defeat;
    hero.duration = encounter.battleSeconds;
  }
  hero.startedAt = now;
  ++hero.revision;
  return true;
}

inline bool finishBattle(Adventurer &hero, uint64_t now,
                         const uint8_t (&weights)[attributeCount]) {
  if ((hero.activity != Activity::Fighting && hero.activity != Activity::Retreat) ||
      !elapsed(hero, now)) return false;
  switch (hero.encounter.outcome) {
    case BattleOutcome::Victory:
      hero.reward = grantXp(hero, hero.encounter.victoryXp, weights);
      break;
    case BattleOutcome::Defeat:
      hero.reward = hero.xp < hero.encounter.defeatXp ? hero.xp : hero.encounter.defeatXp;
      hero.xp -= hero.reward;
      break;
    case BattleOutcome::Escaped:
      break;
    default: return false;
  }
  hero.activity = Activity::BattleResult;
  ++hero.revision;
  return true;
}

inline bool isTimed(Activity activity) {
  return activity == Activity::Training || activity == Activity::Fighting ||
         activity == Activity::Retreat;
}

}  // namespace cyd
