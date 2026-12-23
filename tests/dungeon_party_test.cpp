#include <assert.h>
#include <stdio.h>
#include "dungeon_party.h"
#include "animation_fixture.h"
int main(){
  loadAnimation();
  tribe::Save save;
  dungeonParty::Formation party;
  for (int n = 0; n <= tribe::slots; ++n) {
    if (n) save.scouts[n-1] = 40 + (n-1) % 18;
    party.prepare(save);
    assert(party.count == n);
    for (int i = 0; i < n; ++i) {
      auto s = party.scouts[i];
      assert(s.slot == i+1 && s.id == save.scouts[i]);
      assert(s.x + party.width <= 112 && s.feet <= 156);
    }
    for (int tick = 0; tick < 20; ++tick) {
      bool seen[tribe::slots] = {};
      for (int y = 0; y < 160; ++y) {
        uint16_t row[320], back[320];
        for (int x = 0; x < 320; ++x) row[x] = back[x] = petTransparent;
        party.draw(row, y, tick, tick >= 8, false);
        party.draw(back, y, tick, tick >= 8, true);
        for (int x = 0; x < 320; ++x) assert(row[x] == back[319-x]);
        for (int i = 0; i < n; ++i) {
          auto s = party.scouts[i];
          if (y >= s.feet || y < s.feet - party.width) continue;
          for (int x = s.x; x < s.x + party.width; ++x)
            seen[i] |= row[x] != petTransparent;
        }
      }
      for (int i = 0; i < n; ++i) assert(seen[i]);
    }
  }
  save.scouts[0] |= tribe::lost;
  save.scouts[2] = 0;
  party.prepare(save);
  assert(party.count == 63 && party.scouts[0].slot == 2 && party.scouts[1].slot == 4);
  for (int id = 40; id < 58; ++id) {
    tribe::Save single;
    single.scouts[0] = id;
    party.prepare(single);
    unsigned poses[12] = {};
    for (int tick = 0; tick < 12; ++tick) {
      for (int y = 0; y < 168; ++y) {
        uint16_t row[320] = {};
        party.draw(row, y, tick, true, false);
        for (auto p : row) poses[tick] = poses[tick]*31u + p;
      }
      assert(poses[tick]);
    }
    int changes = 0;
    for (int i = 1; i < 12; ++i) changes += poses[i] != poses[i-1];
    assert(changes >= 4);
  }
  uint16_t impact[320] = {};
  party.strikes(impact, 125, 800, 244);
  assert(impact[244] == 0xffff);
  puts("All 18 classes animate through combat and hit the foe");
  puts("Dungeon formations, visible sprites, return mirroring and slot gaps passed");
}
