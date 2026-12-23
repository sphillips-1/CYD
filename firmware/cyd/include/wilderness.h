#pragma once
#include <stdint.h>

namespace wild {
struct Event {
  const char *title, *left, *right, *first, *second, *pass;
};
constexpr Event events[] = {
  {"Traveling merchant offers a map", "Trade lint", "Haggle",
   "Rare pocket wool! Map acquired.", "He pays you to stop singing.", "He sells the map to a goose."},
  {"Stranded goblin in a bucket", "Pull out", "Roll uphill",
   "Your new guide keeps the hat.", "Bucket taxi! First ride free.", "The bucket sprouts legs."},
  {"A glowing beast hums off key", "Harmonize", "Offer soup",
   "A secret door begs for silence.", "It burps a glowing trail.", "It joins a frog choir."},
  {"Tripwire across the path", "Snip wire", "Tug wire",
   "Free shoelace and a side path!", "Catapult express! Mind the boots.", "A passing snail gets launched."}
};
constexpr const char *names[] = {"Forest","Caves","Swamp","Ruins"};
constexpr const char *secrets[] = {"Hollow oak","Crystal seam","Sunken bell","Loose brick"};
constexpr const char *finds[] = {"A squirrel lends you its tunnel!", "A crystal lights a hidden stair!",
  "A ferry frog answers the bell!", "Behind it: a tiny royal highway!"};

inline uint32_t mix(uint32_t n) {
  n ^= n >> 16;
  n *= 0x7feb352du;
  n ^= n >> 15;
  return n * 0x846ca68bu;
}
struct Trail {
  uint32_t seed = 0;
  int choice = 0;
  bool found = false;
  void begin(uint32_t revision, int seat, int target) {
    seed = mix(revision ^ (uint32_t(seat)<<24) ^ (uint32_t(target)<<16));
    choice = 0;
    found = false;
  }
  int biome() const { return (seed >> 8) % 4; }
  const Event &event() const { return events[(seed >> 12) % 4]; }
  int start() const { return 23 + (seed >> 16)%12; }
  bool cache(int p) const { return !found && p >= start()-19 && p < start()-5; }
  bool meeting(int p) const { return !choice && p >= start() && p < start()+25; }
  int bonus() const {
    return (found ? 2 : 0) + (choice == 1 ? 2 : choice == 2 ? (seed & 1 ? 3 : 1) : 0);
  }
  bool act(int p, int option) {
    if (cache(p) && option == 1) found = true;
    else if (meeting(p) && (option == 2 || option == 3)) choice = option-1;
    else return false;
    return true;
  }
  const char *story(int p) const {
    if (cache(p)) return secrets[biome()];
    if (p < start()) return found ? finds[biome()] : "Watch for hidden paths...";
    if (meeting(p)) return event().title;
    return choice == 1 ? event().first : choice == 2 ? event().second : event().pass;
  }
};
}
