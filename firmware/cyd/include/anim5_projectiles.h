#pragma once

// Times are relative to the nine primary or twelve alternate ticks per volley.
// Round up to the first displayed tick containing the release pose.
namespace anim5 {
inline int release(int id, bool alternate) {
  switch (id) {
    case 40: return alternate ? 900 : 600; // frame 9/12 or 6/9 (zero based)
    case 47: return 600;
    case 45: return 400;
    case 48: return alternate ? 500 : 600;
    case 56: return alternate ? 700 : 500;
    default: return -1;
  }
}

inline void draw(uint16_t *row, int y, int age, int from, int feet,
                 int target, int end, int id, bool alternate) {
  const int flight = alternate && id == 40 ? 160 : alternate && id == 56 ? 240 : 320;
  if (age < 0 || age >= flight + 180) return;
  const bool arrow = id == 40 || id == 47;
  const uint16_t color = id == 45 ? 0xfd93 : id == 56 ? 0x9f6e :
                         id == 48 ? (alternate ? 0xfe48 : 0x755f) :
                         id == 47 ? 0xbdf7 : 0xfdaa;
  auto put = [&](int x, uint16_t c) {
    if (x >= 0 && x < 320) row[x] = c;
  };
  if (age >= flight) {
    int d = (y>end ? y-end : end-y), radius = 3 + (age-flight)/24;
    if (d > radius) return;
    int span = radius-d;
    put(target-span, color);
    put(target+span, color);
    if (!d) for (int i=-radius; i<=radius; ++i) put(target+i, 0xffff);
    else put(target, 0xffff);
    return;
  }
  int x = from + (target-from)*age/flight;
  int h = feet + (end-feet)*age/flight - (arrow ? age*(flight-age)/3200 : 0);
  int d = (y>h ? y-h : h-y);
  if (d > 3) return;
  if (arrow) {
    if (!d) for (int i=-14; i<0; ++i) put(x+i, color);
    put(x-d, 0xffff);
    put(x-1-d, 0xc638);
    put(x-11-d, color);
    put(x-12-d, 0x4208);
  } else {
    int r = 4-d;
    for (int i=-3*r; i<=r; ++i)
      put(x+i, (i<0 ? -i : i)+d < 3 ? 0xffff : color);
    put(x-14+(age/40)%4, color);
  }
}
}


