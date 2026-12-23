#pragma once

namespace idleClock {
// LCD-2 exposes VBAT through 200k and 100k resistors on GPIO5, with no VBUS
// input. Estimate charging from sustained rise or a near-full plateau.
struct ChargeEstimate {
  int low = 0, peak = 0;
  bool powered = false;
  bool allowPlateau = true;
  bool provisional = false;
  unsigned samples = 0;

#if __cplusplus >= 201402L
  constexpr
#endif
  void observe(int mv) {
    if (mv < 3000 || mv > 4350) {
      *this = ChargeEstimate{};
      return;
    }
    if (!low || mv < low) low = mv;
    if (mv > peak) peak = mv;
    ++samples;
    if (powered && peak - mv >= (provisional ? 12 : 30)) {
      powered = false;
      provisional = false;
      allowPlateau = false;
      low = peak = mv;
      samples = 0;
    } else if ((!powered || provisional) && samples >= 4 &&
               (mv - low >= 15 || (allowPlateau && mv >= 4160 && peak - mv < 10))) {
      powered = true;
      provisional = false;
      peak = mv;
    } else if (allowPlateau && !powered && samples == 6 &&
               low >= 4000 && peak - low < 10) {
      // Six 8-second averages fit before the 60-second idle deadline.
      powered = provisional = true;
    } else if (provisional && samples >= 75) {
      // Stop after ten minutes without confirmation. Don't retry on wake.
      powered = provisional = allowPlateau = false;
    }
  }
};

#ifdef ARDUINO
int displayed = -1, batteryMv = 0;
void digit(int x, int n) {
  static const uint8_t masks[] = {63,6,91,79,102,109,125,7,127,111};
  const uint8_t bits = masks[n];
  const uint16_t ink = 0xff18;
  for (int i=0; i<3; ++i)
    if (bits & (1 << (i==0 ? 0 : i==1 ? 6 : 3)))
      screen.fillRoundRect(x+5, 10+i*100, 56, 20, 7, ink);
  for (int i=0; i<2; ++i) {
    if (bits & (2 << i)) screen.fillRoundRect(x+46, 26+i*100, 20, 88, 7, ink);
    if (bits & (32 >> i)) screen.fillRoundRect(x, 26+i*100, 20, 88, 7, ink);
  }
}

bool update(uint32_t now, bool sleeping) {
  static ChargeEstimate charge;
  static uint32_t sampled, sum;
  static unsigned count;
  if (now - sampled >= 250) {
    sampled = now;
    sum += analogReadMilliVolts(5);
    if (++count == 32) {
      batteryMv = sum * 3 / 32; // average and undo 3:1 divider
      charge.observe(batteryMv);
      count = sum = 0;
    }
  }
  const time_t utc = time(nullptr);
  tm local{};
  const bool idle = dimmed.load();
  if (sleeping) {
    displayed = -1;
    setBacklight(idle, charge.powered);
    return false;
  }
  if (!idle || !charge.powered || utc <= 1700000000 || !localtime_r(&utc, &local)) {
    if (displayed >= 0) {
      displayed = -1;
      setBacklight(idle);
      screen.fillScreen(panel);
      raidFooterValid = false;
      redraw = true;
    }
    return false;
  }
  int minute = local.tm_hour * 60 + local.tm_min;
  if (minute != displayed) {
    screen.fillScreen(TFT_BLACK);
    digit(6, local.tm_hour / 10);
    digit(80, local.tm_hour % 10);
    digit(174, local.tm_min / 10);
    digit(248, local.tm_min % 10);
    screen.fillCircle(160, 80, 8, 0xff18);
    screen.fillCircle(160, 160, 8, 0xff18);
    if (displayed < 0) setBacklight(true, true);
    displayed = minute;
  }
  return true;
}
#endif
}



