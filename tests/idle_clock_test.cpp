#include "../firmware/cyd/include/idle_clock.h"


constexpr bool checkCharge() {
  idleClock::ChargeEstimate battery{}, full{};
  for (int i=0; i<12; ++i) {
    battery.observe(3900-i);
    full.observe(4200-i%3);
  }
  if (battery.powered || !full.powered) return false;
  for (int i=0; i<12; ++i) full.observe(4165);
  if (full.powered) return false;
  battery.observe(3925);
  if (!battery.powered) return false;
  battery.observe(3920);
  if (!battery.powered) return false;
  battery.observe(3880);
  if (battery.powered) return false;
  for (int i=0; i<5; ++i) battery.observe(3950);
  if (!battery.powered) return false;
  battery.observe(0);
  if (battery.powered) return false;
  return true;
}
static_assert(checkCharge(), "USB charge estimate");

constexpr bool checkSlowCharge() {
  idleClock::ChargeEstimate cat{}, ant{}, highBattery{};
  for (int i=0; i<7; ++i) {
    cat.observe(4050-i%4);
    ant.observe(3705+i%2);
    highBattery.observe(4050);
  }
  if (!cat.powered || !cat.provisional || ant.powered) return false;
  auto unplugged = cat;
  unplugged.observe(4035);
  if (unplugged.powered) return false;
  for (int i=0; i<80; ++i) {
    cat.observe(4048+i/4);
    highBattery.observe(4050);
  }
  return cat.powered && !cat.provisional && !highBattery.powered;
}
static_assert(checkSlowCharge(), "Idle deadline and provisional clock cutoff");

