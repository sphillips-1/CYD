#pragma once
#include "local_tribe.h"

namespace dungeonParty {
struct Formation {
  struct Scout { uint8_t id, slot, x, feet; };
  Scout scouts[tribe::slots];
  int count = 0, width = 0;
  bool entering = false;

  void prepare(const tribe::Save &save) {
    count = 0;
    const int size = save.party() - 1;
    if (!size) return;
    // Reserve 112 screen pixels behind the leader. Pack larger tribes in ranks.
    int columns = 1;
    while (columns * columns < size) ++columns;
    const int rows = (size + columns - 1) / columns;
    const int pitch = 112 / columns;
    const int spacing = 144 / rows;
    width = pitch > 56 ? 52 : pitch - 2;
    for (int i = 0; i < tribe::slots; ++i) {
      const auto id = save.scouts[i];
      if (!id || (id & tribe::lost)) continue;
      scouts[count] = {id, uint8_t(i + 1), uint8_t(112 - (count % columns + 1) * pitch +
                       (pitch - width) / 2), uint8_t(156 - (count / columns) * spacing)};
      ++count;
    }
  }

  void draw(uint16_t *row, int y, int tick, bool battle, bool returning) const;
  void strikes(uint16_t *row, int y, uint32_t ms, int target) const;
};
void prepare(Formation &party);
}
