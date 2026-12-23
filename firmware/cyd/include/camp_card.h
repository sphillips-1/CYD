#pragma once
#ifdef LOCAL_CAMP
#include "art_pack.h"
#include "dungeon_party.h"
#include "anim2_attacks.h"
#include "anim5_projectiles.h"
#endif

// The poll task loads one encounter. The UI only reads the cache, never the SD bus.
// When local playback is disabled the HTTPS viewer owns scene.pixels instead.
class CardRaid {
#ifdef LOCAL_CAMP
  dungeonParty::Formation party;
  static constexpr int heroW = 62, heroH = 32, foeSize = 40;
#else
  static constexpr int heroW = 52, heroH = 24, foeSize = 40;
#endif
  static constexpr int heroFrames = 9, foeFrames = 6;
  struct Clips {
    uint8_t hero[heroFrames][heroH][heroW];
    uint8_t foe[foeFrames][foeSize][foeSize];
  };
  std::unique_ptr<Clips> clips;
  SemaphoreHandle_t lock = nullptr;
  CardView view{};
  uint32_t started = 0, lastDraw = 0;
#ifdef LOCAL_CAMP
  int corridorMs = 0;
#endif
  bool mounted = false;
  int steps = 0;

  static uint8_t color(const uint8_t *p) {
    // Reserve RGB332 magenta for the v1 pack's transparent RGB565 key.
    if (p[0] == 0xf8 && p[1] == 0x1f) return 0xe3;
    uint8_t c = (p[0] & 0xe0) | ((p[0] & 7) << 2) | ((p[1] >> 3) & 3);
    return c == 0xe3 ? 0xe2 : c;
  }

  static bool readRow(File &file, uint8_t *row, int width, int y, unsigned offset=0) {
    return !dimmed.load() && file.seek(offset + 2 * width * y) &&
           file.read(row, 2 * width) == size_t(2 * width);
  }

  bool room(const char *id, uint8_t *row, File &file, unsigned offset) {
    if (!file) file = SD.open(String("/GoblinCamp/dungeon/") + id + ".rgb565", FILE_READ);
    if (!file || (!offset && file.size() != 320 * 180 * 2)) return false;
    for (int y = 0; y < 84; ++y) {
      if (!readRow(file, row, 320, 75 + y, offset)) return false;
      for (int x = 0; x < 160; ++x) scene.pixels[y * 160 + x] = color(row + 2 * (128 + x));
    }
    return true;
  }

  bool leader(bool attack, uint8_t *row) {
    const bool cat = campSeat == 2;
    const int cell = cat ? (attack ? 264 : 108) : (attack ? 156 : 66);
    const int height = cat ? (attack ? 106 : 73) : (attack ? 76 : 67);
    steps = attack || cat ? 9 : 8;
    const int width = steps * cell;
    File file;
    uint32_t base=0, bytes=0;
#ifdef LOCAL_CAMP
    if(!artPack::open(1+2*cat+attack,file,base,bytes))
#endif
      file = SD.open(String("/GoblinCamp/tiny-rpg-roster/") + String(campSeat - 1) +
                        (attack ? "-Attack.rgb565" : "-Walking.rgb565"), FILE_READ);
    if (!file || (base ? bytes : file.size()) != size_t(2 * width * height)) return false;
#ifdef LOCAL_CAMP
    // Both sheets use 3x source pixels. Crop transparent margins, retaining
    // the weapon arc beyond the body and Cat's effects below the feet.
    const int start = attack ? (cat ? 78 : 45) : 0;
    memset(clips->hero, 0xe3, sizeof(clips->hero));
    for (int y = 0; y < heroH; ++y) {
      int sy = 11 + 3 * y;
      if (sy >= height) break;
      if (!readRow(file, row, width, sy, base)) return false;
      for (int n = 0; n < steps; ++n)
        for (int x = 0; start + 3*x < cell; ++x)
          clips->hero[n][y][x] = color(row + 2 * (n * cell + start + 3*x));
    }
#else
    const int w = min(heroW, cell * heroH / height);
    memset(clips->hero, 0xe3, sizeof(clips->hero));
    for (int y = 0; y < heroH; ++y) {
      if (!readRow(file, row, width, y * height / heroH)) return false;
      for (int n = 0; n < steps; ++n)
        for (int x = 0; x < w; ++x)
          clips->hero[n][y][(heroW - w) / 2 + x] = color(row + 2 * (n * cell + x * cell / w));
    }
#endif
    return true;
  }

  bool opponent(const char *id, uint8_t *row, File &file, unsigned offset) {
    if (!file) file = SD.open(String("/GoblinCamp/tiny-rpg-enemies/") + id + "-attack.rgb565", FILE_READ);
    if (!file || file.size()<=offset || (file.size()-offset)%20000 || file.size()-offset>320000) return false;
    const int count = (file.size()-offset) / 20000;
    for (int y = 0; y < foeSize; ++y) {
      if (!readRow(file, row, count * 100, 14 + y * 64 / foeSize, offset)) return false;
      for (int n = 0; n < foeFrames; ++n) {
        int base = n * (count - 1) / (foeFrames - 1) * 100;
        for (int x = 0; x < foeSize; ++x)
          clips->foe[n][y][x] = color(row + 2 * (base + 87 - x * 64 / foeSize));
      }
    }
    return true;
  }

  bool load(const CardView &next) {
    bool sameRoom = clips && !strcmp(view.room, next.room);
#ifdef LOCAL_CAMP
    sameRoom = sameRoom && view.encounter==next.encounter;
#endif
    if (sameRoom && !strcmp(view.enemy, next.enemy) && view.returning == next.returning) return true;
    if (!clips) clips.reset(new (std::nothrow) Clips);
    // Largest strip is Cat's 2376-pixel attack sheet. Avoid putting it on the task stack.
    std::unique_ptr<uint8_t[]> row(new (std::nothrow) uint8_t[4752]);
    File overlay;
    unsigned background=0, attack=0;
#ifdef LOCAL_CAMP
    overlay=packs::open(int(next.encounter)-1);
    if(overlay && packs::validSize(overlay.size())){
      background=packs::label;
      attack=packs::frames;
    }else overlay.close();
#endif
    if (!clips || !row) return false;
    if (!sameRoom) {
#ifdef LOCAL_CAMP
      File custom;
      uint32_t start=0, length=0;
      if(!background && next.encounter>0 && next.encounter<=tribe::slots &&
         artPack::open(artPack::Room+next.encounter-1,custom,start,length)){
        if(!room(next.room,row.get(),custom,start))return false;
      }else
#endif
      if(!room(next.room,row.get(),overlay,background))return false;
    }
    if(!background) overlay.close();
    if(!leader(*next.enemy, row.get()) || (*next.enemy && !opponent(next.enemy, row.get(),overlay,attack))) return false;
    started = millis();
#ifdef LOCAL_CAMP
    party.entering = !sameRoom || view.returning != next.returning;
    if (party.entering) corridorMs = 0;
    lastDraw = started;
#endif
    Serial.printf("SD raid: %s / %s, free heap %u\n", next.room, next.enemy, ESP.getFreeHeap());
    return true;
  }

 public:
  void begin() {
    lock = xSemaphoreCreateMutex();
#ifdef LOCAL_CAMP
    mounted = lock && SD.begin(41, screen.getSPIinstance(), 10000000);
#else
    SPI.begin(18, 19, 23, 5);
    mounted = lock && (SD.begin(5, SPI, 10000000) || SD.begin(5, SPI, 4000000));
#endif
    if (mounted) {
      File manifest = SD.open("/GoblinCamp/manifest.json", FILE_READ);
      JsonDocument filter, doc;
      filter["version"] = true;
      mounted = manifest && !deserializeJson(doc, manifest, DeserializationOption::Filter(filter)) &&
                doc["version"].as<int>() == 1;
    }
#ifdef LOCAL_CAMP
    if(mounted){packs::begin(); artPack::begin(); anim2::begin();}
#endif
    Serial.println(mounted ? "SD: GoblinCamp v1 ready" : "SD: no compatible pack");
  }

  bool update(const CardView &next) {
#ifdef LOCAL_CAMP
    dungeonParty::prepare(party);
#endif
    if (!mounted) return false;
    xSemaphoreTake(lock, portMAX_DELAY);
    bool local = *next.room && !dimmed.load() && !scene.ready.load() && load(next);
    if (local) view = next;
    else {
      if (*next.room && !dimmed.load()) Serial.println("SD: scene unavailable");
      clips.reset();
    }
    xSemaphoreGive(lock);
    return local;
  }

  void draw(uint32_t now) {
    if (!mounted || now - lastDraw < 66 || !xSemaphoreTake(lock, 0)) return;
    if (clips) {
#ifdef LOCAL_CAMP
      // Keep the same position through combat and skip time spent loading SD clips.
      if (!*view.enemy && !view.rescue) {
        int elapsed = min(150u, unsigned(now - lastDraw));
        corridorMs = (corridorMs + 12800 + (view.returning ? -elapsed : elapsed)) % 12800;
      }
#endif
      lastDraw = now;
      render(millis() - started);
    }
    xSemaphoreGive(lock);
  }

  void render(uint32_t ms) {
    const bool battle = *view.enemy;
    const int tick = ms / 100;
    const int beat = tick % 16;
    const int hero = battle ? min(beat, steps - 1) : tick % steps;
    const int foe = constrain(beat - 8, 0, foeFrames - 1);
#ifdef LOCAL_CAMP
    const auto *alt = battle ? anim2::pick(campSeat == 2 ? 12 : 0, tick/16) : nullptr;
    const int half = campSeat == 2 ? 18 : 11;
    const int anchor = party.count ? 76 : 60;
    const int left = view.returning ? 160 - anchor + half - heroW :
                     anchor - half + (battle ? max(0, 6 - abs(beat - 5) * 2) : 0);
    const int top = 50 - (battle && campSeat == 1 ? 3 : 0);
#else
    const int top = 51;
    const int left = (view.returning ? 100 : 60) - heroW / 2 + (battle ? max(0, 9 - abs(beat - 5) * 3) : 0);
#endif
    int right = 102 - max(0, 8 - abs(beat - 11) * 3);
#ifdef LOCAL_CAMP
    if(view.rescue)right-=12;
#endif
    int scale=1;
#ifdef LOCAL_CAMP
    if(view.rescue)scale=2;
#endif
    const int foeLeft=right-(scale-1)*foeSize/2;
    const int foeTop=42-(scale-1)*27;
    uint16_t row[320];
    uint8_t column[160];
    for (int x = 0; x < 160; ++x) {
#ifdef LOCAL_CAMP
      // Mirror the second tile so the two edges of the room join seamlessly.
      int pos = (x + corridorMs / 40) % 320;
      column[x] = pos < 160 ? pos : 319 - pos;
#else
      column[x] = x;
#endif
    }
    screen.startWrite();
    for (int y = 0; y < 84; ++y) {
      for (int x = 0; x < 160; ++x) {
        unsigned p = scene.pixels[y * 160 + column[x]];
        if (battle && y >= foeTop && y < foeTop + scale*foeSize &&
            x >= foeLeft && x < foeLeft + scale*foeSize) {
          auto c = clips->foe[foe][(y-foeTop)/scale][(x-foeLeft)/scale];
          if (c != 0xe3) p = c;
        }
#ifdef LOCAL_CAMP
        if (alt) {
          int sx = 50 + (view.returning ? left+heroW-1-x : x-left) - half;
          const auto *line = alt->line(beat, 12, 57+y-70);
          if (line && sx>=alt->left && sx<alt->left+alt->w) {
            auto pixel = line[sx-alt->left];
            if (pixel!=0xf81f && y!=81) {
              row[2*x] = row[2*x+1] = pixel;
              continue;
            }
          }
        } else
#endif
        if (y >= top && y < top + heroH && x >= left && x < left + heroW) {
          auto c = clips->hero[hero][y - top][view.returning ? heroW - 1 - (x - left) : x - left];
          if (c != 0xe3) p = c;
        }
        if (y == 81 && x >= 5 && x < 155) p = (x - 5) * 100 < view.progress * 150 ? 0x9e : 0x25;
        row[2*x] = row[2*x+1] = (((p >> 5) * 31 / 7) << 11) | ((((p >> 2) & 7) * 9) << 5) | ((p & 3) * 31 / 3);
      }
#ifdef LOCAL_CAMP
      uint16_t second[320];
      memcpy(second, row, sizeof(row));
      party.draw(row, y*2, tick, battle, view.returning);
      party.draw(second, y*2+1, tick, battle, view.returning);
      if (battle) {
        party.strikes(row, y*2, ms, 2*right + foeSize);
        party.strikes(second, y*2+1, ms, 2*right + foeSize);
        if (campSeat == 1) {
          int age = int(ms % 1600) - anim5::release(40, alt != nullptr);
          for (int line = 0; line < 2; ++line)
            anim5::draw(line ? second : row, y*2+line, age, anchor*2+34,
                        124, 2*right+foeSize, 124, 40, alt != nullptr);
        }
      }
      if(view.rescue){
        drawCaptives(row,y*2,tick,view.freeStep);
        drawCaptives(second,y*2+1,tick,view.freeStep);
      }
      screen.pushImage(0, 28 + y * 2, 320, 1, row);
      screen.pushImage(0, 29 + y * 2, 320, 1, second);
#else
      screen.pushImage(0, 28 + y * 2, 320, 1, row);
      screen.pushImage(0, 29 + y * 2, 320, 1, row);
#endif
    }
    screen.endWrite();
  }
} cardRaid;
