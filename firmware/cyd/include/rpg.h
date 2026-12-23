#pragma once

#include <cstddef>
#include <cstdint>

namespace cyd {
namespace rpg {

using ItemId = uint8_t;
using ClassId = uint8_t;
using ArtifactId = uint8_t;
constexpr ClassId novice = 1;
constexpr std::size_t slotCount = 3;
constexpr std::size_t attributeCount = 5;
constexpr std::size_t maxOffers = 8;
constexpr std::size_t maxEvolutions = 5;

enum class Slot : uint8_t { Weapon, Armor, Accessory };
enum class Rarity : uint8_t { Common, Uncommon, Rare, Epic, Legendary };

struct Bonuses {
  uint16_t combat, escape, xpLossReduction, trainingXpPercent, boss, treasure, travel;
  uint16_t attributes[attributeCount];
};

struct Class {
  ClassId id;
  const char *name;
  uint8_t tier;
  bool hidden;
  uint8_t growthWeights[attributeCount];
  Bonuses passive;
};

struct Item {
  ItemId id;
  const char *name;
  Slot slot;
  Rarity rarity;
  Bonuses bonuses;
};

struct Artifact {
  ArtifactId id;
  const char *name;
};

struct Evolution {
  ClassId from, to;
  ArtifactId artifact;
  uint8_t level;
};

}  // namespace rpg
}  // namespace cyd

#include "rpg_content.h"

namespace cyd {
namespace rpg {

struct State {
  uint64_t lastRewardSerial = 0;
  uint32_t discovered = 0;
  uint32_t used = 0;
  ItemId equipped[slotCount] = {1, 2, 3};
  ItemId pending[maxOffers]{};
  ClassId history[maxEvolutions]{};
  uint8_t pendingCount = 0;
  uint8_t evolutionCount = 0;
};

struct Comparison {
  const Item *current;
  const Item *offered;
};

inline const Item *item(ItemId id) {
  for (const auto &candidate : items) {
    if (candidate.id == id) return &candidate;
  }
  return nullptr;
}

inline const Artifact *artifact(ArtifactId id) {
  for (const auto &candidate : artifacts) {
    if (candidate.id == id) return &candidate;
  }
  return nullptr;
}

inline const Class *classFor(ClassId id) {
  for (const auto &candidate : classes) {
    if (candidate.id == id) return &candidate;
  }
  return nullptr;
}

inline ClassId currentClassId(const State &state) {
  return state.evolutionCount ? state.history[state.evolutionCount - 1] : novice;
}

inline const Class &currentClass(const State &state) {
  return *classFor(currentClassId(state));
}

inline uint32_t artifactBit(ArtifactId id) {
  return id && id <= 32 ? uint32_t{1} << (id - 1) : 0;
}

inline const Evolution *evolution(ClassId from, ClassId to) {
  for (const auto &edge : evolutions) {
    if (edge.from == from && edge.to == to) return &edge;
  }
  return nullptr;
}

inline bool valid(const State &state, uint8_t level) {
  if (state.pendingCount > maxOffers || state.evolutionCount > maxEvolutions ||
      (state.pendingCount && !state.lastRewardSerial)) return false;

  for (std::size_t slot = 0; slot < slotCount; ++slot) {
    const auto *equipped = item(state.equipped[slot]);
    if (!equipped || static_cast<std::size_t>(equipped->slot) != slot) return false;
  }
  for (std::size_t i = 0; i < maxOffers; ++i) {
    if (i < state.pendingCount ? !item(state.pending[i]) : state.pending[i] != 0) return false;
  }
  ClassId previous = novice;
  uint32_t used = 0;
  uint32_t known = 0;
  for (const auto &entry : artifacts) known |= artifactBit(entry.id);
  for (std::size_t i = 0; i < maxEvolutions; ++i) {
    if (i >= state.evolutionCount) {
      if (state.history[i]) return false;
      continue;
    }
    const auto *edge = evolution(previous, state.history[i]);
    if (!edge || edge->level > level || (used & artifactBit(edge->artifact))) return false;
    used |= artifactBit(edge->artifact);
    previous = edge->to;
  }
  return state.used == used && !(state.used & ~state.discovered) && !(state.discovered & ~known);
}

// The producer delivers serials in order. Retried serials are already applied.
inline bool award(State &state, uint64_t serial, const ItemId *newItems, std::size_t itemCount,
                  const ArtifactId *newArtifacts, std::size_t artifactCount) {
  if (!serial) return false;
  if (serial <= state.lastRewardSerial) return true;
  if (itemCount > maxOffers - state.pendingCount || (itemCount && !newItems) ||
      (artifactCount && !newArtifacts) || (!itemCount && !artifactCount)) return false;

  auto next = state;
  for (std::size_t i = 0; i < itemCount; ++i) {
    if (!item(newItems[i])) return false;
    next.pending[next.pendingCount++] = newItems[i];
  }
  for (std::size_t i = 0; i < artifactCount; ++i) {
    if (!artifact(newArtifacts[i])) return false;
    next.discovered |= artifactBit(newArtifacts[i]);
  }
  next.lastRewardSerial = serial;
  state = next;
  return true;
}

inline Comparison comparison(const State &state) {
  if (!state.pendingCount) return {nullptr, nullptr};
  const auto *offered = item(state.pending[0]);
  return {item(state.equipped[static_cast<std::size_t>(offered->slot)]), offered};
}

inline bool decide(State &state, bool replace) {
  const auto offer = comparison(state);
  if (!offer.offered) return false;
  if (replace) state.equipped[static_cast<std::size_t>(offer.offered->slot)] = offer.offered->id;
  for (std::size_t i = 1; i < state.pendingCount; ++i) state.pending[i - 1] = state.pending[i];
  state.pending[--state.pendingCount] = 0;
  return true;
}

inline bool canEvolve(const State &state, uint8_t level, ClassId to) {
  if (state.pendingCount || state.evolutionCount >= maxEvolutions) return false;
  const auto *edge = evolution(currentClassId(state), to);
  return edge && level >= edge->level && (state.discovered & ~state.used & artifactBit(edge->artifact));
}

inline bool evolve(State &state, uint8_t level, ClassId to) {
  if (!canEvolve(state, level, to)) return false;
  const auto &edge = *evolution(currentClassId(state), to);
  state.used |= artifactBit(edge.artifact);
  state.history[state.evolutionCount++] = to;
  return true;
}

inline bool visibleEvolution(const State &state, const Evolution &edge) {
  return edge.from == currentClassId(state) &&
         (!classFor(edge.to)->hidden || (state.discovered & artifactBit(edge.artifact)));
}

inline Bonuses bonuses(const State &state) {
  auto result = currentClass(state).passive;
  for (auto equipment : state.equipped) {
    const auto &extra = item(equipment)->bonuses;
    result.combat += extra.combat;
    result.escape += extra.escape;
    result.xpLossReduction += extra.xpLossReduction;
    result.trainingXpPercent += extra.trainingXpPercent;
    result.boss += extra.boss;
    result.treasure += extra.treasure;
    result.travel += extra.travel;
    for (std::size_t i = 0; i < attributeCount; ++i) result.attributes[i] += extra.attributes[i];
  }
  return result;
}

}  // namespace rpg
}  // namespace cyd
