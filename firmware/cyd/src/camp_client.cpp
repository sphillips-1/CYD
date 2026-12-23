#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <TFT_eSPI.h>
#include <WiFiClientSecure.h>
#include <WiFiManager.h>
#include <atomic>

#ifdef CYD_CAMP_KING
#include <Wire.h>
#include "camp_king_art.h"
#ifdef KING_146
#include "king146.h"
#include <WiFiUdp.h>
#include <mbedtls/md.h>
extern "C" {
#include <mbedtls/constant_time.h>
}
#endif
#else
#include <SD.h>
#include <memory>
#ifdef LOCAL_CAMP
#include "../.pio/animation_stills.h"
#else
#include "camp_tiny_rpg_art.h"
#endif
#include "touch_input.h"
#endif
#ifdef LOCAL_CAMP
#include <esp_now.h>
#include <mbedtls/md.h>
#include <mbedtls/sha256.h>
extern "C" {
#include <mbedtls/constant_time.h>
}

#include "local_tribe.h"
#else
#include "camp_roots.h"
#endif
#include "ota.h"

namespace {

constexpr char endpoint[] = "https://goblin.shelfgoblin.dev/api/v1/camp?dungeon=true";
constexpr char configNamespace[] = "cyd-camp";
#ifdef CYD_CAMP_KING
constexpr char setupNetwork[] = "Shelf-King-Setup";
constexpr char petLabel[] = "King";
constexpr unsigned campSeat = 3;
#ifdef KING_146
constexpr int bootPin = 0;
#else
constexpr int bootPin = 9;
#endif
#elif defined(CYD_PET_CAT)
constexpr char setupNetwork[] = "Shelf-Cat-Setup";
constexpr char petLabel[] = "Cat";
constexpr unsigned campSeat = 2;
#else
constexpr char setupNetwork[] = "Shelf-Ant-Setup";
constexpr char petLabel[] = "Ant";
constexpr unsigned campSeat = 1;
#endif
// Fits Back, 52 dungeon artifact choices, and the five legacy artifacts.
constexpr int maxOptions = 58, actionCapacity = 65;
#if defined(KING_146)
constexpr int visibleOptions = 2;
constexpr int buttonLeft = 41, buttonWidth = 76, buttonPitch = 82, buttonHeight = 30;
constexpr int actionTop = 177, navTop = 199, infoTop = navTop;
constexpr int textColumns = 27, statusBottom = 65;
constexpr int displayWidth = 240, displayHeight = 240, petTop = 67;
constexpr int kingFeet = 158;
static_assert(buttonLeft + buttonWidth < buttonLeft + buttonPitch, "Separate action hit boxes");
#elif defined(CYD_CAMP_KING)
constexpr int visibleOptions = 1;
constexpr int buttonLeft = 32, buttonWidth = 144, buttonPitch = 120, buttonHeight = 34;
constexpr int actionTop = 174, navTop = 134, infoTop = navTop;
constexpr int textColumns = 30, statusBottom = 130;
constexpr int displayWidth = 240, displayHeight = 240, petTop = 38;
#else
constexpr int bootPin = 0;
constexpr int visibleOptions = 2;
#ifdef LOCAL_CAMP
constexpr int buttonLeft = 4, buttonWidth = 152, buttonPitch = 160, buttonHeight = 40;
constexpr int actionTop = 196, navTop = 152, infoTop = 152;
constexpr int textColumns = 48, statusBottom = 150;
constexpr int displayWidth = 320, displayHeight = 240, petTop = 0;
#else
constexpr int buttonLeft = 4, buttonWidth = 112, buttonPitch = 120, buttonHeight = 40;
constexpr int actionTop = 276, navTop = 232, infoTop = 188;
constexpr int textColumns = 37, statusBottom = infoTop - 2;
constexpr int displayWidth = 240, displayHeight = 320;
constexpr int petTop = 52;
#endif
#endif
constexpr int previousTarget = 3, infoTarget = 4, nextTarget = 5, noActionTarget = 6;
constexpr int backdropWidth = 120;
constexpr uint32_t actionStatusDelayMs = 750;
static_assert(sizeof(idleFrameMs) / sizeof(idleFrameMs[0]) == sizeof(petArt) / sizeof(petArt[0]));
constexpr uint16_t panel = 0x0842;
constexpr uint8_t backlightChannel = 0;
extern const uint8_t campBackdrop[] asm("_binary_camp_backdrop_rgb565_start");
// Portrait crop of the KayKit corridor in cyd_world/art/dungeon/floor-2.png.
extern const uint8_t dungeonBackdrop[] asm("_binary_dungeon_backdrop_rgb565_start");
enum class Status { Wifi, Setup, Clock, Offline, SignIn, Online };

struct Option { char action[actionCapacity]; char label[80]; };
#ifndef CYD_CAMP_KING
struct ActivityClock {
  uint32_t travel, full, sync, remaining;
  char bossRoom[32], bossEnemy[32];
};
struct CardView {
  char room[32], enemy[32];
  bool returning;
  uint8_t progress, party;
#ifdef LOCAL_CAMP
  uint8_t encounter, freeStep;
  bool rescue;
#endif
};
#endif
struct Player {
#ifndef CYD_CAMP_KING
  CardView card;
  ActivityClock clock;
#endif
  char name[33];
  char lines[4096];
  uint64_t revision;
  unsigned count;
  bool onExpedition;
  Option options[maxOptions];
};
struct Snapshot { Status status; uint32_t completed; Player player; };
struct Command { unsigned seat; uint64_t revision; char action[actionCapacity]; };
struct BacklightSettings { uint16_t idleSeconds = 60; uint8_t bright = 50, dim = 0; };

#ifdef KING_146
auto &screen = king146::canvas;
bool readRoundTouch(int &x, int &y) { return king146::touch(x,y); }
#else
TFT_eSPI screen;
#ifdef CYD_CAMP_KING
constexpr int touchInterrupt = 0, touchReset = 1;
constexpr uint8_t touchAddress = 0x15;
volatile bool touchReady = false;

void ARDUINO_ISR_ATTR signalTouch() {
  touchReady = true;
}

bool readRoundTouch(int &x, int &y) {
  static int lastX, lastY;
  static uint32_t contactAt;
  static bool contact = false;
  if (touchReady) {
    touchReady = false;
    Wire.beginTransmission(touchAddress);
    Wire.write(0x02);
    if (Wire.endTransmission(false) == 0 && Wire.requestFrom(touchAddress, uint8_t{5}) == 5) {
      const int fingers = Wire.read() & 0x0f;
      const int xHigh = Wire.read();
      const int xLow = Wire.read();
      const int yHigh = Wire.read();
      const int yLow = Wire.read();
      if (fingers == 1 && (xHigh >> 6) != 1) {
        lastX = ((xHigh & 0x0f) << 8) | xLow;
        lastY = ((yHigh & 0x0f) << 8) | yLow;
        contact = lastX < displayWidth && lastY < displayHeight;
        contactAt = millis();
      }
    }
  }
  if (!contact || millis() - contactAt >= 90) return false;
  // Match the GC9A01's 180-degree rotation.
  x = displayWidth - 1 - lastX;
  y = displayHeight - 1 - lastY;
  return true;
}
#else
cyd::TouchInput touch;
#endif
#endif
WiFiManager wifi;
QueueHandle_t updates, commands;
Snapshot snapshot{};
int page = 0, infoPage = 0, infoPages = 1;
bool pending = false, redraw = true;
bool showActionStatus = false;
uint32_t actionStartedAt = 0;
BacklightSettings backlight;
std::atomic<bool> dimmed{false};
bool backlightPwm = false;
uint32_t lastInteraction;
uint32_t lastIdleFrame;
unsigned idleStep = 0;
int portraitHeight = 0;

void setBacklight(bool idle, bool clockVisible = false) {
  dimmed.store(idle);
  const unsigned brightness = idle && !clockVisible ? backlight.dim : backlight.bright;
  if (backlightPwm) {
    const unsigned duty = brightness * 255u / 100u;
    ledcWrite(backlightChannel, TFT_BACKLIGHT_ON == HIGH ? duty : 255 - duty);
  } else {
    digitalWrite(TFT_BL, brightness ? TFT_BACKLIGHT_ON : !TFT_BACKLIGHT_ON);
  }
}

void wakeBacklight() {
  lastInteraction = millis();
  if (dimmed.load()) {
    setBacklight(false);
    redraw = true;
    const Command refresh{};
    xQueueSend(commands, &refresh, 0);
  }
}

#ifndef LOCAL_CAMP
String credential() {
  Preferences prefs;
  if (!prefs.begin(configNamespace, true)) return "";
  return prefs.getString("basic", "");
}

String displayText(const char *value) {
  String text(value);
  text.replace("·", "-");
  text.replace("–", "-");
  text.replace("→", ">");
  return text;
}

template <typename Body> bool decodeSnapshot(Body &body, Snapshot &result) {
  JsonDocument filter;
  filter["protocol_version"] = true;
  JsonObject fields = filter["players"][0].to<JsonObject>();
  fields["name"] = true;
  fields["revision"] = true;
  fields["kind"] = true;
#ifndef CYD_CAMP_KING
  fields["card_scene"] = true;
  filter["personal"] = true;
#endif
  fields["lines"] = true;
  fields["options"] = true;
  JsonDocument document;
  if (deserializeJson(document, body, DeserializationOption::Filter(filter)) ||
      document["protocol_version"].as<int>() != 1) return false;
  auto players = document["players"].as<JsonArrayConst>();
  JsonVariantConst source = players[campSeat - 1];
#ifndef CYD_CAMP_KING
  if (document["personal"].is<JsonObject>()) {
    source = document["personal"].as<JsonVariantConst>();
    if (source["seat"].as<unsigned>() != campSeat) return false;
  }
#endif
  auto &player = result.player;
  if (!source["name"].is<const char *>() || !source["revision"].is<uint64_t>()) return false;
  strlcpy(player.name, source["name"] | "", sizeof(player.name));
  player.revision = source["revision"].as<uint64_t>();
  player.onExpedition = strcmp(source["kind"] | "", "expedition") == 0;
#ifndef CYD_CAMP_KING
  const auto card = source["card_scene"];
  if (player.onExpedition && card["version"].as<int>() == 1) {
    auto &view = player.card;
    const char *phase = card["phase"] | "";
    const char *enemy = card["enemy"] | "";
    const char *room = card["room"] | "";
    const char *allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -";
    view.returning = !strcmp(phase, "return");
    if ((view.returning || !strcmp(phase, "journey") || (!strcmp(phase, "boss") && *enemy)) &&
        strlen(room) < sizeof(view.room) && strlen(enemy) < sizeof(view.enemy) &&
        !room[strspn(room, allowed)] && !enemy[strspn(enemy, allowed)]) {
      strcpy(view.room, room);
      strcpy(view.enemy, enemy);
      view.progress = card["progress"] | 0;
      view.party = card["party"] | 1;
      auto &clock = player.clock;
      const auto plan = card["timeline"];
      const char *boss = plan["boss_enemy"] | "";
      const char *arena = plan["boss_room"] | "";
      clock.travel = plan["travel_ms"] | 0U;
      clock.full = plan["full_ms"] | 0U;
      clock.remaining = plan["remaining_ms"] | 0U;
      const uint32_t sync = plan["sync_ms"] | 0U;
      if (plan["version"] == 1 && sync > clock.travel && sync <= clock.remaining &&
          clock.remaining <= 86400000 && clock.full && clock.travel <= clock.full &&
          *boss && *arena && strlen(boss) < sizeof(clock.bossEnemy) &&
          strlen(arena) < sizeof(clock.bossRoom) && !boss[strspn(boss, allowed)] &&
          !arena[strspn(arena, allowed)]) {
        strcpy(clock.bossRoom, arena);
        strcpy(clock.bossEnemy, boss);
        clock.sync = sync;
      }
    }
  }
#endif
  const auto lines = source["lines"].as<JsonArrayConst>();
  size_t used = 0;
  for (JsonVariantConst line : lines) {
    const String text = displayText(line | "");
    if (!text.length() || (used == 0 && text == "At camp")) continue;
    if (used + text.length() + 1 >= sizeof(player.lines)) return false;
    memcpy(player.lines + used, text.c_str(), text.length());
    used += text.length();
    player.lines[used++] = '\n';
  }
  const auto options = source["options"].as<JsonArrayConst>();
  if (options.size() > maxOptions) return false;
  player.count = 0;
  for (JsonVariantConst option : options) {
    const char *action = option[0] | "";
    const char *label = option[1] | "";
#ifndef CYD_CAMP_KING
    // Keep Expedition and Challenge King on one page for Ant and Cat.
    if (!strcmp(action, "details") && !strcmp(label, "Tribe")) continue;
#endif
    const unsigned n = player.count++;
    if (!*action || strlen(action) >= sizeof(player.options[n].action)) return false;
    strlcpy(player.options[n].action, action, sizeof(player.options[n].action));
    strlcpy(player.options[n].label, displayText(label).c_str(), sizeof(player.options[n].label));
  }
  return true;
}

Status request(Snapshot &result, const Command *command) {
  if (WiFi.status() != WL_CONNECTED) return Status::Wifi;
  const String basic = credential();
  const int split = basic.indexOf(':');
  if (split <= 0) return Status::Setup;
  if (time(nullptr) < 1700000000) return Status::Clock;

  WiFiClientSecure client;
  client.setCACert(campRoots);
  HTTPClient http;
  http.setConnectTimeout(4000);
  http.setTimeout(4000);
  http.useHTTP10(true);
  if (!http.begin(client, endpoint)) return Status::Offline;
  http.setAuthorization(basic.substring(0, split).c_str(), basic.substring(split + 1).c_str());
#ifndef CYD_CAMP_KING
  http.addHeader("X-Camp-View", "personal-v1");
#endif
  int code;
  if (command) {
    JsonDocument body;
    body["seat"] = command->seat;
    body["revision"] = command->revision;
    body["action"] = command->action;
    String payload;
    serializeJson(body, payload);
    http.addHeader("Content-Type", "application/json");
    code = http.POST(payload);
  } else {
    code = http.GET();
  }
  if (code == 401 || code == 403 || (code >= 300 && code < 400)) return Status::SignIn;
  if (code != 200 || !decodeSnapshot(http.getStream(), result)) return Status::Offline;
  return Status::Online;
}

#endif

#if !defined(CYD_CAMP_KING) || defined(KING_146)
// The HTTP worker owns the buffer until it publishes a complete RGB332 strip.
class SceneBuffer : public Stream {
 public:
  uint8_t pixels[240 * 63];  // Also fits the 160 x 84 landscape frame.
  size_t used = 0;
  std::atomic<bool> ready{false};
  int available() override { return 0; }
  int read() override { return -1; }
  int peek() override { return -1; }
  void flush() override {}
  size_t write(uint8_t byte) override { return write(&byte, 1); }
  size_t write(const uint8_t *data, size_t count) override {
    if (count > sizeof(pixels) - used) return 0;
    memcpy(reinterpret_cast<uint8_t *>(pixels) + used, data, count);
    used += count;
    return count;
  }
} scene;

#ifndef CYD_CAMP_KING
#ifdef LOCAL_CAMP
#include "encounter_packs.h"
#endif
#ifdef LOCAL_CAMP
void drawCaptives(uint16_t *row,int y,int tick,int step);
#endif
#include "camp_card.h"
#endif

#ifndef LOCAL_CAMP
bool watchRaid(Command &command, Snapshot &result) {
  const String basic = credential();
  const int split = basic.indexOf(':');
  WiFiClientSecure client;
  client.setCACert(campRoots);
  HTTPClient http;
  http.setReuse(true);
  http.setTimeout(2000);
  http.setConnectTimeout(3000);
  if (split <= 0 || !http.begin(client, "https://goblin.shelfgoblin.dev/api/v1/camp/scene?view=landscape-v1"))
    return xQueueReceive(commands, &command, pdMS_TO_TICKS(2500)) == pdTRUE;
  http.setAuthorization(basic.substring(0, split).c_str(), basic.substring(split + 1).c_str());
  // Avoid waiting for the AP's power-save delivery interval during animation.
  struct ActiveRadio {
    bool restore = WiFi.getSleep();
    ActiveRadio() { if (restore) WiFi.setSleep(false); }
    ~ActiveRadio() { if (restore) WiFi.setSleep(true); }
  } radio;
  uint32_t refreshed = millis();
  unsigned frames = 0;
  while (!dimmed.load()) {
    if (scene.ready.load()) {
      if (xQueueReceive(commands, &command, pdMS_TO_TICKS(5)) == pdTRUE) return true;
      continue;
    }
    const uint32_t tick = millis();
    if (tick - refreshed >= 5000) {
      Serial.printf("Raid: %u frames in %lu ms\n", frames, (unsigned long)(tick - refreshed));
      frames = 0;
      refreshed = tick;
      // Refresh controls on the same TLS connection. Consume the entire HTTP
      // body, including chunk framing, before switching back to scene requests.
      http.setURL("/api/v1/camp?dungeon=true");
      if (http.GET() != 200) return false;
      String body = http.getString();
      result.player = {};
      if (!decodeSnapshot(body, result)) return false;
      xQueueOverwrite(updates, &result);
      if (!result.player.onExpedition)
        return xQueueReceive(commands, &command, pdMS_TO_TICKS(2500)) == pdTRUE;
      http.setURL("/api/v1/camp/scene?view=landscape-v1");
      if (xQueueReceive(commands, &command, 0) == pdTRUE) return true;
      continue;
    }
    scene.used = 0;
    const int code = http.GET();
    if (code == 204) return false;
    const int bytes = code == 200 ? http.writeToStream(&scene) : -1;
    if (bytes != 160 * 84 && bytes != sizeof(scene.pixels)) {
      Serial.printf("Raid frame failed: HTTP %d, bytes %d\n", code, bytes);
      return xQueueReceive(commands, &command, pdMS_TO_TICKS(code == 200 || code < 0 ? 250 : 2500)) == pdTRUE;
    }
    scene.ready.store(true);
    ++frames;
    const uint32_t elapsed = millis() - tick;
    if (xQueueReceive(commands, &command, pdMS_TO_TICKS(elapsed < 100 ? 100 - elapsed : 0)) == pdTRUE)
      return true;
  }
  return false;
}

#endif
bool landscapeRaid = false;
#ifndef CYD_CAMP_KING
String raidFooter, raidAction;
bool raidWaiting = false, raidFooterValid = false;
#endif

void paintRaid() {
  // Double the native crop without smoothing. Older servers send a wider strip.
  const bool native = scene.used == 160 * 84;
  const int width = native ? 160 : 240;
#ifdef KING_146
  // Fit the full encounter inside the round bezel above the highest action row.
  constexpr int outWidth = 184;
  const int height = native ? 97 : 48;
  const int top = petTop + (97 - height) / 2;
  static_assert(petTop + 97 <= navTop - buttonHeight - 3);
#else
  constexpr int outWidth = 320;
  const int height = native ? 168 : 84;
  const int top = 28 + (168 - height) / 2;
#endif
  uint16_t row[outWidth];
#ifndef KING_146
  screen.startWrite();
#endif
  for (int y = 0; y < height; ++y) {
    const auto *line = scene.pixels + (y * (native ? 84 : 63) / height) * width;
    for (int x = 0; x < outWidth; ++x) {
      const unsigned p = line[x * width / outWidth];
      row[x] = (((p >> 5) * 31 / 7) << 11) | ((((p >> 2) & 7) * 9) << 5) | ((p & 3) * 31 / 3);
    }
    screen.pushImage((outWidth == 320 ? 0 : (displayWidth - outWidth) / 2), top + y, outWidth, 1, row);
  }
#ifndef KING_146
  screen.endWrite();
#else
  king146::present();
#endif
  scene.ready.store(false);
}
#endif

#ifdef LOCAL_CAMP
#include "nearby.h"
#include "nearby_radio.h"
#include "nearby_view.h"
#include "local_camp.h"
#include "clearing.h"

void dungeonParty::prepare(Formation &party) {
  party.prepare(rescue::formation(localCamp::game,localCamp::event,localCamp::remaining));
}

#include "dungeon_scouts.h"
#include "rescue_scene.h"
void drawCaptives(uint16_t *row,int y,int tick,int step){
  rescue::paint(row,y,tick,step,localCamp::event,localCamp::game);
}
#include "camp_scene.h"
#include "care_lcd.h"
#include "idle_clock.h"
#include "lcd_maintenance.h"
#include "camp_interlude.h"
#include "anim3_solo.h"
#include "anim6_clips.h"
#include "danger_scene.h"
#include "bedtime.h"
#else
#ifndef CYD_CAMP_KING
// Run the SD scene from a monotonic clock. Reconcile party changes periodically
// and stop at the first decision that needs a shared outcome.
bool playActivity(Snapshot &result, Command &command) {
  const auto &clock = result.player.clock;
  const uint32_t start = millis();
  uint32_t check = 15000;
  uint32_t lastSeconds = UINT32_MAX;
  auto &card = result.player.card;
  auto &lines = result.player.lines;
  const char *end = strchr(lines, '\n');
  const String details(end ? end : "");
  while (!dimmed.load()) {
    uint32_t elapsed = millis() - start;
    if (elapsed >= clock.sync) break;
    if (elapsed >= check) {
      static Snapshot refreshed;
      memset(&refreshed, 0, sizeof(refreshed));
      refreshed.status = request(refreshed, nullptr);
      if (refreshed.status != Status::Wifi && refreshed.status != Status::Offline) {
        refreshed.completed = result.completed;
        result = refreshed;
        return true;
      }
      check = millis() - start + 15000;
      continue;
    }
    const bool journey = elapsed < clock.travel;
    if (journey) {
      const unsigned progress = 100 - ((clock.travel - elapsed) * 100ULL + clock.full - 1) / clock.full;
      card.progress = max(progress, unsigned(card.progress));
      const unsigned p = card.progress;
      strcpy(card.enemy, p >= 18 && p < 29 ? "Hellbat" : p >= 46 && p < 57 ? "Hellhound" :
                         p >= 74 && p < 85 ? "Lava Slime" : "");
    } else if (!card.returning) {
      card.progress = 100;
      strcpy(card.room, clock.bossRoom);
      strcpy(card.enemy, clock.bossEnemy);
    }
    if (!cardRaid.update(card)) break;
    const unsigned seconds = (clock.remaining - elapsed + 999) / 1000;
    if (seconds != lastSeconds) {
      snprintf(lines, sizeof(lines), "%s - %u:%02u%s", journey ? "Journey" :
               card.returning ? "Return" : "Boss", seconds / 60, seconds % 60, details.c_str());
      lastSeconds = seconds;
      xQueueOverwrite(updates, &result);
    }
    if (xQueueReceive(commands, &command, pdMS_TO_TICKS(200)) == pdTRUE) return false;
  }
  command.action[0] = 0;
  return false;
}
#endif

void poll(void *) {
  Command command{};
  bool sent = false;
  uint32_t completed = 0;
  for (;;) {
    static Snapshot result;
    memset(&result, 0, sizeof(result));
    result.status = request(result, sent ? &command : nullptr);
    if (sent) ++completed;
    result.completed = completed;
    xQueueOverwrite(updates, &result);
#ifndef CYD_CAMP_KING
    bool refresh = false;
    while (result.status == Status::Online && result.player.clock.sync && cardRaid.update(result.player.card)) {
      if (!playActivity(result, command)) {
        sent = command.action[0];
        refresh = true;
        break;
      }
      xQueueOverwrite(updates, &result);
    }
    if (refresh) continue;
    if (cardRaid.update(result.player.card)) {
      sent = xQueueReceive(commands, &command, pdMS_TO_TICKS(2000)) == pdTRUE && command.action[0];
      continue;
    }
#endif
#if !defined(CYD_CAMP_KING) || defined(KING_146)
    if (result.status == Status::Online && result.player.onExpedition && !dimmed.load()) {
      sent = watchRaid(command, result) && command.action[0];
      continue;
    }
#endif
    sent = xQueueReceive(commands, &command, pdMS_TO_TICKS(dimmed.load() ? 60000 :
#ifdef CYD_CAMP_KING
        2500
#else
        result.status == Status::Online ? 15000 : 2500
#endif
        )) == pdTRUE &&
           command.action[0];
  }
}

#endif

#ifdef KING_146
int fiveHourLeft = -1, weeklyLeft = -1;
uint32_t usageReceived = 0;

// Advertise the current DHCP lease to the M920. KCU2 still authenticates each update.
void pollUsage() {
  static WiFiUDP udp;
  static WiFiUDP announcer;
  static uint32_t announced;
  static IPAddress bound;
  static uint8_t key[32], challenge[16];
  static uint32_t issued;
  static bool waiting = false;
  const auto *sha = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
  if (!WiFi.isConnected()) {
    if (bound) udp.stop();
    bound = IPAddress();
    return;
  }
  if (bound != WiFi.localIP()) {
    udp.stop();
    bound = IPAddress();
    Preferences prefs;
    if (!prefs.begin("cyd-ota", true)) return;
    String secret = prefs.getString("key");
    const char domain[] = "Rowanvale usage v2";
    if (!cydOta::validOtaKey(secret) ||
        mbedtls_md_hmac(sha, (const uint8_t*)secret.c_str(), secret.length(),
                        (const uint8_t*)domain, sizeof(domain)-1, key) ||
        !udp.begin(42146)) return;
    bound = WiFi.localIP();
    announced = millis() - 15000;
    waiting = false;
  }
  if (millis() - announced >= 15000) {
    announced = millis();
    uint8_t beacon[52] = {'K','C','B','1'};
    for (int i = 0; i < 4; ++i) beacon[4+i] = bound[i];
    esp_fill_random(beacon+8, 12);
    if (!mbedtls_md_hmac(sha, key, 32, beacon, 20, beacon+20) &&
        announcer.beginPacket(IPAddress(192,168,4,27), 42146)) {
      announcer.write(beacon, sizeof(beacon));
      announcer.endPacket();
    }
    announcer.stop();
  }
  int len = udp.parsePacket();
  if (!len) return;
  uint8_t buf[70], tag[32];
  int n = udp.read(buf, sizeof(buf));
  udp.flush();
  if (len != n || n < 4 || memcmp(buf, "KCU2", 4)) return;
  if (n == 20) {
    esp_fill_random(challenge, sizeof(challenge));
    memcpy(buf + 20, challenge, 16);
    if (mbedtls_md_hmac(sha, key, 32, buf, 36, buf+36)) return;
    issued = millis();
    waiting = true;
    n = 68;
  } else if (n == 54 && waiting && millis()-issued < 5000 &&
             !memcmp(buf+4, challenge, 16) && buf[20] <= 101 && buf[21] <= 101 &&
             !mbedtls_md_hmac(sha, key, 32, buf, 22, tag) &&
             !mbedtls_ct_memcmp(tag, buf+22, 32)) {
    waiting = false;
    int a = buf[20]-1, b = buf[21]-1;
    if (a != fiveHourLeft || b != weeklyLeft) redraw = true;
    fiveHourLeft = a;
    weeklyLeft = b;
    usageReceived = millis();
    buf[0] = 'A';
    if (mbedtls_md_hmac(sha, key, 32, buf, 22, buf+22)) return;
  } else return;
  if (udp.beginPacket(udp.remoteIP(), udp.remotePort())) {
    udp.write(buf, n);
    udp.endPacket();
  }
}
#endif

void provision() {
  static String input;
  static bool overflow = false;
  while (Serial.available()) {
    const char ch = Serial.read();
    if (ch == '\r') continue;
    if (ch != '\n') {
      if (input.length() < 240) input += ch;
      else overflow = true;
      continue;
    }
#ifdef KING_146
    int a, b;
    char tail;
    if (!overflow && sscanf(input.c_str(), "CODEX1 %3d %3d%c", &a, &b, &tail) == 2 &&
        a >= -1 && a <= 100 && b >= -1 && b <= 100) {
      if (fiveHourLeft != a || weeklyLeft != b) redraw = true;
      fiveHourLeft = a;
      weeklyLeft = b;
      usageReceived = millis();
      Serial.printf("CODEX1 %d %d\n", a, b);
    } else
#else
    if (!overflow && input.startsWith("CAMP-AUTH ")) {
      const String value = input.substring(10);
      const int split = value.indexOf(':');
      Preferences prefs;
      if (split > 0 && split < static_cast<int>(value.length()) - 1 &&
          prefs.begin(configNamespace) && prefs.putString("basic", value) == value.length()) {
        Serial.println("Camp credential saved");
      } else {
        Serial.println("Camp credential could not be saved");
      }
    } else
#endif
    if (!overflow && input.startsWith("CAMP-POWER ")) {
      unsigned bright, dim, seconds;
      char extra;
      Preferences prefs;
      if (sscanf(input.c_str() + 11, "%u %u %u %c", &bright, &dim, &seconds, &extra) == 3 &&
          bright >= 1 && bright <= 100 && dim <= bright && seconds <= 3600 &&
          prefs.begin(configNamespace)) {
        BacklightSettings settings;
        settings.idleSeconds = seconds;
        settings.bright = bright;
        settings.dim = dim;
        if (prefs.putBytes("backlight-v1", &settings, sizeof(settings)) == sizeof(settings)) {
          backlight = settings;
          wakeBacklight();
          setBacklight(false);
          Serial.println("Camp power settings saved");
        } else {
          Serial.println("Camp power settings could not be saved");
        }
      } else {
        Serial.println("Use CAMP-POWER <active %> <idle %, 0 for off> <idle seconds, 0 to disable>");
      }
    } else if (!overflow && input == "CAMP-POWER") {
      Serial.printf("Camp power: active %u%%, dim %u%% after %u seconds, PWM %s\n",
                    backlight.bright, backlight.dim, backlight.idleSeconds, backlightPwm ? "on" : "unavailable");
    } else if (!overflow && input == "CAMP-STATUS") {
#ifdef WAVESHARE_LCD_2
      Wire.beginTransmission(0x15);
      Serial.printf("LCD-2 %s seat %u, touch ACK %d, PSRAM %u, portal %d, Wi-Fi %d\n",
                    petLabel, campSeat, Wire.endTransmission() == 0, ESP.getPsramSize(),
                    wifi.getConfigPortalActive(), WiFi.status() == WL_CONNECTED);
#endif
#ifdef KING_146
      Serial.printf("King SYS_EN=%d PWR=%d\n", digitalRead(king146::systemEnable), digitalRead(king146::powerKey));
      Serial.println("King rotation fixed at 180 degrees with 3 degrees CCW trim");
      Serial.printf("King IP %s, OTA %s\n", WiFi.localIP().toString().c_str(),
                    cydOta::otaActive ? "active" : (cydOta::otaProvisioned ? "inactive" : "unconfigured"));
      Wire.beginTransmission(0x53);
      Serial.printf("King 1.46 QSPI initialized, SPD2010 touch %s, Wi-Fi %s, portal %s\n",
                    Wire.endTransmission() == 0 ? "detected" : "missing",
                    WiFi.status() == WL_CONNECTED ? "connected" : "offline",
                    wifi.getConfigPortalActive() ? "active" : "inactive");
#endif
#ifdef LOCAL_CAMP
      Serial.printf("Local tribe %d, save %s, IP %s, OTA %s\n", localCamp::game.party(),
                    localCamp::blocked ? "blocked" : "ready", WiFi.localIP().toString().c_str(),
                    cydOta::otaActive ? "active" : (cydOta::otaProvisioned ? "inactive" : "unconfigured"));
#elif defined(KING_146)
      Serial.printf("Rowanvale Codex 5h %d weekly %d, admin disabled\n", fiveHourLeft, weeklyLeft);
#else
      if (snapshot.status == Status::Online) {
        Serial.printf("Camp online: %s, seat %u, %u actions\n", snapshot.player.name,
                      campSeat, snapshot.player.count);
      } else {
        Serial.printf("Camp not connected: state %u\n", static_cast<unsigned>(snapshot.status));
      }
#endif
    }
    input = "";
    overflow = false;
  }
}

int wrapAt(const String &text, int columns) {
  if (text.length() <= columns) return text.length();
  const int space = text.lastIndexOf(' ', columns);
  return space > 0 ? space : columns;
}

struct ButtonPosition {
  int x, y;
  int width;
  constexpr ButtonPosition(int x, int y, int width = buttonWidth) : x(x), y(y), width(width) {}

  int height() const {
#ifdef KING_146
    if (y == navTop) return 23;
#endif
    return buttonHeight;
  }

  bool contains(int touchX, int touchY) const {
    return touchX >= x && touchX < x + width &&
           touchY >= y && touchY < y + height();
  }
};

constexpr int centeredButtonLeft = (displayWidth - buttonWidth) / 2;
#if defined(KING_146)
constexpr ButtonPosition previousButton{61, navTop, 35};
constexpr ButtonPosition infoButton{99, infoTop, 42};
constexpr ButtonPosition nextButton{144, navTop, 35};
#elif defined(CYD_CAMP_KING)
constexpr ButtonPosition previousButton{buttonLeft, navTop, 55};
constexpr ButtonPosition infoButton{91, infoTop, 58};
constexpr ButtonPosition nextButton{153, navTop, 55};
#else
constexpr ButtonPosition previousButton{buttonLeft, navTop};
constexpr ButtonPosition nextButton{buttonLeft + buttonPitch, navTop};
constexpr ButtonPosition infoButton{centeredButtonLeft, infoTop};
#endif

int actionsOnPage(const Player &player) {
#ifdef LOCAL_CAMP
  if (player.count==3 && !strcmp(player.options[1].action,"shop")) return 3;
#endif
  return min(visibleOptions, static_cast<int>(player.count) - page * visibleOptions);
}

bool hasNextPage(const Player &player) {
#ifdef LOCAL_CAMP
  if (actionsOnPage(player)==3) return false;
#endif
  return (page + 1) * visibleOptions < player.count;
}

ButtonPosition actionPosition(int column, int count) {
  int top = actionTop;
#ifdef LOCAL_CAMP
  if(count==3) return {4+column*106,top,100};
#endif
#ifdef KING_146
  // Reserve the lower arc only when navigation is visible.
  if (page || hasNextPage(snapshot.player) || infoPages > 1) top = navTop - buttonHeight - 3;
#endif
  return {count == 1 ? centeredButtonLeft : buttonLeft + column * buttonPitch, top};
}


void button(ButtonPosition position, const char *label) {
  const int x = position.x, y = position.y;
  const int width = position.width;
  const int height = position.height();
  screen.fillRoundRect(x, y, width, height, 5, 0x2149);
  screen.drawRoundRect(x, y, width, height, 5, 0x6B6D);
  screen.setTextColor(TFT_WHITE, 0x2149);
  constexpr int lineHeight = 8;
  const int columns = (width - 8) / 6;
  constexpr int maxRows = (buttonHeight - 8) / lineHeight;
  String rows[maxRows];
  String remaining(label);
  int count = 0;
  while (remaining.length() && count < maxRows) {
    const int split = wrapAt(remaining, columns);
    if (count == maxRows - 1 && split < remaining.length()) {
      rows[count++] = remaining.substring(0, columns - 3) + "...";
      break;
    }
    rows[count++] = remaining.substring(0, split);
    remaining.remove(0, split);
    remaining.trim();
  }
  const int top = y + (height - count * lineHeight) / 2;
  for (int row = 0; row < count; ++row) {
    screen.drawCentreString(rows[row], x + width / 2, top + row * lineHeight, 1);
  }
}

int statusTextPage(const char *lines, int top, int page, int bottom = statusBottom, int columns = textColumns) {
  const int rows = (bottom - top) / 11;
  int row = 0;
  while (*lines) {
    const char *end = strchr(lines, '\n');
    if (!end) break;
    String text(lines, end - lines);
    lines = end + 1;
    while (text.length()) {
      const int split = wrapAt(text, columns);
      if (row / rows == page) {
        const int textLeft = displayHeight == 240 ? (displayWidth - textColumns * 6) / 2 : 8;
        screen.drawString(text.substring(0, split), textLeft, top + (row % rows) * 11, 1);
      }
      ++row;
      text.remove(0, split);
      text.trim();
    }
  }
  return max(1, (row + rows - 1) / rows);
}

void drawScene(int availableHeight, bool fullScene) {
  // Use the resting silhouette as the scale reference. Weapon swings can have much wider bounds.
  // Use Cat's original sword clearance to set the reference size for both portraits.
  constexpr int maxIdleHeight = (displayWidth / 2) * 19 / (62 - 17);
  const int baseIdleHeight = min(availableHeight * 19 / 48, maxIdleHeight);
#if defined(LOCAL_CAMP)
  const int idleHeight = clearing::leaderHeight;
#elif defined(KING_146)
  const int idleHeight = (5 * baseIdleHeight + 2) / 4;
#elif defined(CYD_CAMP_KING)
  const int idleHeight = baseIdleHeight;
#else
  const int idleHeight = (3 * baseIdleHeight + 1) / 2;
#endif
  const int width = petArtWidth * idleHeight / petIdleHeight;
#ifdef LOCAL_CAMP
  bool attack=localCamp::fighting() && !localCamp::blocked;
  int elapsed=attack?int(millis()-localCamp::phaseAt):0;
  clearing::prepare(millis(),attack || care::holdScouts());
  clearing::live = clearing::live && !localCamp::roster && snapshot.status == Status::Online;
  if (attack) clearing::live=false;
  if (clearing::live) care::prepare(millis());
  interlude::prepare(millis(), clearing::live && !nearby::visible && !care::down &&
    !care::menu && !care::motion.fall && !care::motion.side && !care::walks[0].duration &&
    !care::holdScouts() && !wifi.getConfigPortalActive(), care::cx, care::cy);
  anim3::prepare(clearing::live && interlude::scene==interlude::Quiet && !nearby::visible &&
    !care::down && !care::menu && !care::motion.side && !care::holdScouts() &&
    !life::event && life::focus<0 && !wifi.getConfigPortalActive());
  if(clearing::live) clearing::walk(care::cx,care::cy,
    care::dragging?care::selected:-1,care::motion.fall!=0);
  const int drift = clearing::live ? care::cx-160 : 0;
#else
  const int drift = 0;
#endif
  int height = petArtHeight * idleHeight / petIdleHeight;
  // Use the same ground line for both models in each portrait layout.
#ifndef LOCAL_CAMP
  constexpr int groundY = 204;
  const int groundInset = (11 * baseIdleHeight + 18) / 19 + 1;
  const int groundLine = min(groundY, petTop + availableHeight - groundInset);
#endif
#if defined(KING_146)
  // The backdrop transitions to grass below the tents. Anchor every frame there.
  const int top = kingFeet - (petIdleFeet * height + petArtHeight - 1) / petArtHeight;
#elif defined(CYD_CAMP_KING)
  const int top = groundLine - petIdleFeet * idleHeight / petIdleHeight;
#else
#ifdef LOCAL_CAMP
  const int feetY = clearing::live ? care::cy : petTop + availableHeight - 9;
#else
  constexpr int portraitDrop = 8;
  const int feetY = groundLine + portraitDrop;
#endif
  // Align the last resting pixel row after nearest-neighbor scaling rounds the frame height.
  const int top = feetY - (petIdleFeet * height + petArtHeight - 1) / petArtHeight;
#endif
#ifdef CYD_PET_CAT
  constexpr int portraitAnchorX = 24;  // Torso center in Cat's source frame.
#else
  constexpr int portraitAnchorX = petIdleCenterX;
#endif
  const int left = max(0, displayWidth / 2 + drift - portraitAnchorX * idleHeight / petIdleHeight);
#ifdef LOCAL_CAMP
  const int startX = 0, endX = displayWidth;
#else
  const int startX = fullScene ? 0 : max(0, left);
  const int endX = fullScene ? displayWidth : min(displayWidth, left + width);
#endif
  const int portraitStartY = max(top, petTop);
  const int portraitEndY = min(top + height, petTop + availableHeight);
#ifdef LOCAL_CAMP
  // Always repaint on entry. During animation keep static scenery off the SPI bus.
  static auto *previous = static_cast<uint16_t *>(ps_calloc(displayWidth * actionTop, sizeof(uint16_t)));
  const int startY = (clearing::live || fullScene) ? 0 : petTop;
  const int endY = fullScene ? displayHeight : petTop + availableHeight;
#else
  const int startY = fullScene ? 0 : portraitStartY;
  const int endY = fullScene ? displayHeight : portraitEndY;
#endif
  const auto *art = petArt[idleStep];
  const auto *background = snapshot.player.onExpedition ? dungeonBackdrop : campBackdrop;
  uint16_t row[displayWidth];
#ifndef KING_146
  screen.startWrite();
#endif
  for (int y = startY; y < endY; ++y) {
#ifdef LOCAL_CAMP
    if (y >= actionTop) continue;
    life::landscape(row,y);
    if(attack) defense::paint(row,y,elapsed);
    else {
#else
    const int bgY = y * 160 / displayHeight;
    const auto *backdrop = background + bgY * backdropWidth * 2;
#endif
    const bool onPortraitRow = y >= portraitStartY && y < portraitEndY;
    for (int x = startX; x < endX; ++x) {
#ifndef LOCAL_CAMP
      const int backdropOffset = x & ~1;
      uint16_t pixel = backdrop[backdropOffset] |
                       (static_cast<uint16_t>(backdrop[backdropOffset + 1]) << 8);
#else
      uint16_t pixel = row[x];
      const int dy = y - feetY;
      if (abs(dy) <= 2 && abs(x - displayWidth / 2 - drift) < 14 - dy * dy * 2)
        pixel = (pixel & 0xf7de) >> 1;
#endif
      int sx=x, sy=y;
#ifdef LOCAL_CAMP
      if (clearing::live && care::motion.fall>=24 && (!care::dragging || care::selected)) {
        int pivot=feetY-21;
        sx-=care::cx; sy-=pivot;
        care::rotate(sx,sy,care::motion.fall);
        sx+=care::cx; sy+=pivot;
      }
      if (sy>=top && sy<top+height && sx>=left && sx<left+width) {
#else
      if (onPortraitRow && x >= left && x < left + width) {
#endif
        const int sourceRow = (sy - top) * petArtHeight / height;
        const int sourceColumn = (sx - left) * petArtWidth / width;
        const uint16_t spritePixel = pgm_read_word(art + sourceRow * petArtWidth + sourceColumn);
        if (spritePixel != petTransparent) pixel = spritePixel;
      }
      row[x - startX] = pixel;
    }
#ifdef LOCAL_CAMP
    clearing::paint(row,y,anim6::scout);
    if(interlude::scene==interlude::Quiet) life::effects(row,y);
    else interlude::paint(row,y);
    care::overlay(row,y);
    }
    if (previous) {
      auto *last = previous + y * displayWidth;
      int first = 0, end = displayWidth;
      if (!fullScene) {
        while (first < end && row[first] == last[first]) ++first;
        while (end > first && row[end-1] == last[end-1]) --end;
      }
      if (first < end) {
        memcpy(last + first, row + first, (end - first) * sizeof(uint16_t));
        screen.pushImage(first, y, end - first, 1, row + first);
      }
      continue;
    }
#endif
    screen.pushImage(startX, y, endX - startX, 1, row);
  }
#ifndef KING_146
  screen.endWrite();
#endif
}

#ifdef KING_146
void drawAllowance(int y, const char *title, int left, uint16_t accent) {
  char label[24];
  if (left < 0) snprintf(label, sizeof(label), "%s   --", title);
  else snprintf(label, sizeof(label), "%s   %d%% left", title, left);
  screen.setTextColor(0x1061);
  screen.drawCentreString(label, 121, y + 1, 2);
  screen.setTextColor(0xffda);
  screen.drawCentreString(label, 120, y, 2);
  screen.fillRoundRect(59, y + 17, 122, 7, 3, panel);
  if (left > 0) screen.fillRect(60, y + 18, (120 * left + 50) / 100, 5, left <= 10 ? 0xfb48 : accent);
}

void drawWoodSign(String name) {
  if (name.length() > 16) name = name.substring(0, 13) + "...";
  constexpr uint16_t edge = 0x20c2, grain = 0x51c3, wood = 0x82e5, gold = 0xe54a;
  // Stepped corners, a sunlit bevel and a dark lower lip.
  screen.fillRect(62, 15, 116, 22, edge);
  screen.fillRect(59, 18, 122, 16, edge);
  screen.fillRect(64, 17, 112, 17, wood);
  screen.fillRect(61, 20, 118, 12, wood);
  screen.fillRect(64, 17, 112, 2, gold);
  screen.fillRect(64, 32, 112, 2, grain);
  screen.fillRect(71, 20, 23, 1, grain);
  screen.fillRect(138, 30, 19, 1, grain);
  screen.fillRect(98, 30, 8, 1, grain);
  for (int x : {64, 172}) {
    screen.fillRect(x, 24, 4, 5, edge);
    screen.fillRect(x, 24, 3, 3, gold);
    screen.drawPixel(x, 24, 0xffda);
  }
  screen.setTextColor(edge);
  screen.drawCentreString(name, 121, 23, 1);
  screen.setTextColor(0xffda);
  screen.drawCentreString(name, 120, 22, 1);
  screen.setTextColor(TFT_WHITE, panel);
}
#endif

void render() {
  screen.setTextColor(TFT_WHITE, panel);
  if (wifi.getConfigPortalActive()) {
    portraitHeight = 0;
    screen.fillScreen(panel);
    screen.drawCentreString(String("Join ") + setupNetwork, 120, 70, 2);
    screen.drawCentreString("Open 192.168.4.1 for Wi-Fi", 120, 100, 2);
    return;
  }
  constexpr const char *statusText[] = {
    "Connecting to Wi-Fi", "Set up Camp over USB", "Synchronizing clock",
    "Reconnecting to Camp", "Authentik sign-in required", "Camp online"
  };
  const auto &player = snapshot.player;
  const bool online = snapshot.status == Status::Online;
#ifdef CYD_CAMP_KING
#ifdef KING_146
  portraitHeight = kingFeet - petTop;
  drawScene(portraitHeight, true);
  drawWoodSign("Rowanvale");
  drawAllowance(163, "5-hour", fiveHourLeft, 0x77d0);
  drawAllowance(192, "Weekly", weeklyLeft, 0x5e9f);
  return;
#else
  constexpr int statusY = 104, statusWidth = 186;
  portraitHeight = 64;

  if (portraitHeight) drawScene(portraitHeight, true);

  screen.fillRoundRect(48, 21, 144, 18, 6, panel);
  String title = *player.name ? String(player.name) : String(petLabel);
  if (title.length() > 22) title = title.substring(0, 19) + "...";
  screen.drawCentreString(title, 120, 26, 1);

  if (!online || showActionStatus) {
    screen.fillRoundRect((displayWidth - statusWidth) / 2, statusY, statusWidth, 26, 6, panel);
    screen.drawCentreString(online ? "Waiting for Camp..." : statusText[static_cast<int>(snapshot.status)],
                            120, statusY + 9, 1);
    if (!online) return;
  } else if (*player.lines) {
    screen.fillRoundRect((displayWidth - statusWidth) / 2, statusY, statusWidth, 26, 6, panel);
    screen.setTextColor(TFT_WHITE, panel);
    infoPages = statusTextPage(player.lines, statusY + 2, infoPage);
    if (infoPage >= infoPages) {
      infoPage = 0;
      statusTextPage(player.lines, statusY + 2, infoPage);
    }
  } else {
    infoPages = 1;
    infoPage = 0;
  }
#endif
#else
  if (landscapeRaid) {
    portraitHeight = 0;
#ifdef LOCAL_CAMP
    clearing::live = false;
#endif
    screen.fillRect(0, 0, 320, 28, panel);
    if (!online) {
      screen.fillRect(0, 196, 320, 44, panel);
      raidFooterValid = false;
      screen.drawCentreString(statusText[static_cast<int>(snapshot.status)], 160, 6, 2);
      return;
    }
#ifdef LOCAL_CAMP
    const bool playingCard = cardRaid.update(player.card);
    if (!playingCard) {
      screen.fillRect(0, 28, 320, 168, panel);
      dungeonParty::Formation party;
      dungeonParty::prepare(party);
      const bool back = player.card.returning;
      const int center = back ? 104 : 216;
      uint16_t line[320];
      const int tick = millis()/100;
      for (int y = 0; y < 156; ++y) {
        std::fill_n(line, 320, panel);
        party.draw(line, y, tick, *player.card.enemy, back);
        if (y < petArtHeight*2) {
          for (int x = 0; x < petArtWidth*2; ++x) {
            auto c = petArt[idleStep][y/2*petArtWidth + (back ? petArtWidth-1-x/2 : x/2)];
            if (c != petTransparent) line[center-petArtWidth+x] = c;
          }
        }
        if(player.card.rescue){
          if(*player.card.enemy && y>=74 && y<143){
            for(int x=174;x<244;x++)line[x]=(y>=91 && y<97 && x<207)?0xff80:0x6906;
          }
          drawCaptives(line,y,tick,player.card.freeStep);
        }
        screen.pushImage(0, 28+y, 320, 1, line);
      }
      screen.drawCentreString(String(player.lines).substring(0, strchr(player.lines, '\n') - player.lines), center, 126, 2);
      screen.drawCentreString(String("Party of ") + player.card.party, center, 145, 2);
      screen.drawRect(center-81, 170, 162, 8, TFT_WHITE);
      screen.fillRect(center-80, 171, 160 * player.card.progress / 100, 6, TFT_GREEN);
    }
#endif
    // Camp sends "Phase - m:ss" followed by "Floor N - Boss".
    const String lines(player.lines);
    const int end = lines.indexOf('\n');
    const String phase = lines.substring(0, end);
    const String encounter = lines.substring(end + 1, lines.indexOf('\n', end + 1));
    const int split = encounter.indexOf(" - ");
    String header = phase;
    if (split > 0 && encounter.startsWith("Floor ")) {
      const String timer = phase.substring(phase.lastIndexOf(' ') + 1);
      header = encounter.substring(split + 3) + " - " + timer + " - " + encounter.substring(0, split);
    }
    const int font = screen.textWidth(header, 2) <= 312 ? 2 : 1;
    screen.drawCentreString(header, 160, font == 2 ? 6 : 10, font);
    // Keep the party count outside the animated rows (28 through 195).
    String footer = petLabel;
#ifdef LOCAL_CAMP
    if(localCamp::event.phase==danger::Rescue){
      footer=player.card.returning ? String("All safe - Party of ")+player.card.party :
        String("Party of ")+player.card.party+"   /   Scouts to rescue: "+localCamp::event.count;
    }else if (player.card.returning && localCamp::winnings)
      footer=String("Scout rescued!  +")+localCamp::winnings+" gold";
    else if (playingCard) footer += String(" - Party ") + player.card.party;
#endif
    // Timer ticks only change the header. Leave unchanged TFT pixels intact.
    const String action = player.count ? player.options[0].label : "";
    if (raidFooterValid && footer == raidFooter && action == raidAction &&
        showActionStatus == raidWaiting) return;
    raidFooter = footer;
    raidAction = action;
    raidWaiting = showActionStatus;
    raidFooterValid = true;
    screen.fillRect(0, 196, 320, 44, panel);
    screen.drawCentreString(footer, player.count?71:160, 210, 2);
    if (showActionStatus) screen.drawCentreString("Waiting for Camp...", 229, 214, 1);
    else if (player.count) button({142, 198, 174}, player.options[0].label);
    return;
  }
#ifdef LOCAL_CAMP
  if (online && !localCamp::blocked && !localCamp::roster && localCamp::game.phase == tribe::Home &&
      (!localCamp::occupied() || localCamp::fighting())) {
    infoPages = 1;
    infoPage = 0;
    if (localCamp::merchant.open) {
      portraitHeight = 0;
      clearing::live = false;
      const auto &shop = localCamp::merchant;
      const auto &save = localCamp::game;
      bool available = shop.left && shop.offer(save)>=0;
      bool canBuy = available && save.gold>=shop.price;
      screen.fillScreen(panel);
      screen.fillTriangle(124,66,160,4,196,66,0x8007);
      screen.fillCircle(160,48,19,TFT_BLACK);
      screen.fillTriangle(145,42,156,47,154,51,TFT_RED);
      screen.fillTriangle(175,42,164,47,166,51,TFT_RED);
      screen.setTextColor(0xff45,panel);
      screen.drawCentreString("GRIMTOOTH THE SLAVER",160,71,2);
      screen.setTextColor(TFT_WHITE,panel);
      screen.drawCentreString(available ? "Pay up or they stay in chains." :
          !shop.left ? "Sold out. Now scram." : "No room for another recruit.",160,96,2);
      screen.drawCentreString(String("Gold  ")+save.gold+"     |     Goblins left  "+shop.left,160,126,2);
      screen.drawCentreString(canBuy ? "One goblin joins your tribe." :
          available ? "You need 100 gold." : "",160,153,2);
      if (canBuy) button(actionPosition(0,2),player.options[0].label);
      button(actionPosition(1,2),"Leave");
      return;
    }
    screen.fillRect(0,actionTop,displayWidth,displayHeight-actionTop,panel);
    portraitHeight = actionTop - petTop;
    drawScene(portraitHeight, true);
    if(localCamp::fighting()){
      screen.setTextColor(TFT_WHITE,panel);
      screen.drawCentreString("Defend the camp!",160,207,2);
      return;
    }
    const int count = actionsOnPage(player);
    for (int i = 0; i < count; ++i){
      auto pos=actionPosition(i,count);
      if(!strcmp(player.options[i].action,"danger")){
        screen.fillRoundRect(pos.x,pos.y,pos.width,buttonHeight,6,0xb882);
        screen.drawRoundRect(pos.x,pos.y,pos.width,buttonHeight,6,0xfeb0);
        screen.setTextColor(TFT_WHITE,0xb882);
        screen.drawCentreString("DANGER",pos.x+pos.width/2,pos.y+12,2);
      }else button(pos,player.options[i].label);
    }
    return;
  }
#endif
#ifdef LOCAL_CAMP
  portraitHeight = 0;
  clearing::live = false;
  screen.fillScreen(panel);
  if (!online) {
    screen.drawCentreString(statusText[static_cast<int>(snapshot.status)],160,100,2);
    return;
  }
  infoPages = statusTextPage(player.lines, 10, infoPage);
  if (infoPage >= infoPages) {
    infoPage = 0;
    statusTextPage(player.lines, 10, 0);
  }
#else
  const char *firstBreak = strchr(player.lines, '\n');
  const bool expandedStatus = firstBreak && (firstBreak[1] || firstBreak - player.lines > textColumns);
  const int height = online ? (expandedStatus ? 84 : (*player.lines ? 116 : 176)) : 164;
  portraitHeight = height;
  drawScene(height, true);
  screen.fillRoundRect(4, 5, 232, 44, 6, panel);
  String title = String(petLabel) + " Clan";
  if (*player.name) title = String(player.name) + " - " + title;
  const int titleFont = screen.textWidth(title, 2) <= 224 ? 2 : 1;
  const int titleY = showActionStatus ? 12 : 19;
  screen.drawCentreString(title, 120, titleY + (titleFont == 1 ? 4 : 0), titleFont);
  if (showActionStatus) {
    screen.drawCentreString("Waiting for Camp...", 120, 33, 2);
  }
  if (!online) {
    screen.fillRoundRect(4, 220, 232, 30, 6, panel);
    screen.drawCentreString(statusText[static_cast<int>(snapshot.status)],
                            120, 228, 2);
    return;
  }

  infoPages = 1;
  if (*player.lines) {
    screen.fillRoundRect(4, 54 + height, 232, statusBottom - (54 + height), 6, panel);
    infoPages = statusTextPage(player.lines, 58 + height, infoPage);
  }
  if (*player.lines && infoPage >= infoPages) {
    infoPage = 0;
    statusTextPage(player.lines, 58 + height, infoPage);
  }
#endif
#endif
  const int count = actionsOnPage(player);
  for (int i = 0; i < count; ++i) {
    button(actionPosition(i, count), player.options[page * visibleOptions + i].label);
  }
#ifdef KING_146
  if (page > 0) button(previousButton, "Prev");
  if (infoPages > 1) button(infoButton, "Info");
#else
  if (page > 0) button(previousButton, "Previous");
  if (infoPages > 1) {
    const String label = String("Info ") + (infoPage + 1) + "/" + infoPages;
    button(infoButton, label.c_str());
  }
#endif
  if (hasNextPage(player)) button(nextButton, "More");
}

int touchTarget() {
#ifdef CYD_CAMP_KING
  int portraitX, portraitY;
  if (!readRoundTouch(portraitX, portraitY)) return -1;
#else
  int x, y;
#ifdef CYD_PET_CAT
  if (!touch.readUncalibrated(screen, x, y)) return -1;
#else
  if (!touch.read(screen, x, y)) return -1;
#endif
  if (landscapeRaid) {
    if (snapshot.player.count && ButtonPosition{142, 198, 174}.contains(x, y)) return 0;
    return noActionTarget;
  }
#ifdef LOCAL_CAMP
  if (bedtimeScreen::active) return noActionTarget;
  interlude::touched=millis();
  const int portraitX = x, portraitY = y;
  if (clearing::live && !dimmed.load() && !wifi.getConfigPortalActive()) {
    if(localCamp::merchant.present && !care::menu && x>=208 && x<292 && y>=56 && y<124)
      for(int i=0;i<snapshot.player.count;++i)
        if(!strcmp(snapshot.player.options[i].action,"shop")) return i;
    int hit=care::contact(x,y,millis());
    if(hit>=0)return hit;
  }
#else
  const int portraitX = y;
  const int portraitY = cyd::TouchInput::landscapeWidth - 1 - x;
#endif
#endif
  const auto &player = snapshot.player;
  const int count = actionsOnPage(player);
  for (int i = 0; i < count; ++i) {
    if (actionPosition(i, count).contains(portraitX, portraitY)) return i;
  }
  if (page > 0 && previousButton.contains(portraitX, portraitY)) return previousTarget;
  if (hasNextPage(player) && nextButton.contains(portraitX, portraitY)) return nextTarget;
  if (infoPages > 1 && infoButton.contains(portraitX, portraitY)) return infoTarget;
#ifdef LOCAL_CAMP
  if (clearing::live && portraitY>=0 && portraitY<actionTop) {
    int object = life::hit(portraitX,portraitY);
    if (object>=0) return 10+object;
  }
#endif
  return noActionTarget;
}

void touchAction(int target) {
  if (snapshot.status != Status::Online || pending) return;
  const auto &player = snapshot.player;
  if (target == previousTarget && page > 0) --page;
  if (target == nextTarget && hasNextPage(player)) ++page;
  if (target == infoTarget) infoPage = (infoPage + 1) % infoPages;
  const unsigned option = page * visibleOptions + target;
  int limit = visibleOptions;
#ifdef LOCAL_CAMP
  if (landscapeRaid || actionsOnPage(player)==3) limit = 3;
#endif
  if (target < limit && option < player.count) {
    Command command{};
    command.seat = campSeat;
    command.revision = player.revision;
    strlcpy(command.action, player.options[option].action, sizeof(command.action));
    // A player action takes priority over any queued wake-up refresh.
    pending = xQueueOverwrite(commands, &command) == pdTRUE;
    if (pending) actionStartedAt = millis();
    return;
  }
  redraw = true;
}

}  // namespace

void setup() {
#ifdef KING_146
  king146::beginPower();
#endif
  Serial.begin(115200);
#ifdef LOCAL_CAMP
  Serial.printf("Standalone Camp %s\n", petLabel);
#elif defined(KING_146)
  Serial.println("Rowanvale Codex monitor");
#else
  Serial.printf("M920 Camp pet: %s, seat %u\n", petLabel, campSeat);
#endif
  // USB provisioning can start Wi-Fi before the normal connection path.
#if defined(KING_146)
  WiFi.setHostname("Goblin-King");
#elif defined(WAVESHARE_LCD_2) && defined(CYD_PET_CAT)
  WiFi.setHostname("Goblin-Cat");
#elif defined(WAVESHARE_LCD_2)
  WiFi.setHostname("Goblin-Ant");
#endif
  cydOta::configureOta(true);
#ifdef KING_146
  king146::begin();
#else
#ifdef WAVESHARE_LCD_2
  pinMode(41, OUTPUT);
  digitalWrite(41, HIGH); // Deselect TF on the shared display bus.
#endif
  screen.init();
#ifdef LOCAL_CAMP
  screen.setRotation(1);
#else
  screen.setRotation(2);
#endif
#endif
  screen.setSwapBytes(true);
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, TFT_BACKLIGHT_ON);
  {
    Preferences prefs;
    BacklightSettings saved;
    if (prefs.begin(configNamespace, true) &&
        prefs.getBytes("backlight-v1", &saved, sizeof(saved)) == sizeof(saved) &&
        saved.bright >= 1 && saved.bright <= 100 && saved.dim <= saved.bright &&
        saved.idleSeconds <= 3600) {
      backlight = saved;
    }
  }
  backlightPwm = ledcSetup(backlightChannel, 5000, 8) > 0;
  if (backlightPwm) ledcAttachPin(TFT_BL, backlightChannel);
  setBacklight(false);
  lastInteraction = millis();
  pinMode(bootPin, INPUT_PULLUP);
#if defined(KING_146)
  // Display and touch share the reset expander.
#elif defined(CYD_CAMP_KING)
  Wire.begin(4, 5);
  pinMode(touchReset, OUTPUT);
  digitalWrite(touchReset, LOW);
  delay(10);
  digitalWrite(touchReset, HIGH);
  delay(50);
  pinMode(touchInterrupt, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(touchInterrupt), signalTouch, FALLING);
#else
  touch.begin();
#if !defined(WAVESHARE_LCD_2) || defined(LOCAL_CAMP)
  cardRaid.begin();
#ifdef LOCAL_CAMP
  dungeonParty::bindAnimation();
#endif
#endif
#endif
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin();
#ifdef LOCAL_CAMP
  configTzTime("EST5EDT,M3.2.0/2,M11.1.0/2","time.cloudflare.com","pool.ntp.org");
#else
  configTime(0, 0, "time.cloudflare.com", "pool.ntp.org");
#endif
  wifi.setConfigPortalBlocking(false);
  wifi.setConfigPortalTimeout(120);
  wifi.setDebugOutput(false);
#if defined(KING_146) || (defined(WAVESHARE_LCD_2) && !defined(LOCAL_CAMP))
#ifndef KING_146
  if (!wifi.getWiFiIsSaved()) wifi.startConfigPortal(setupNetwork);
#endif
#endif
  updates = xQueueCreate(1, sizeof(Snapshot));
  commands = xQueueCreate(1, sizeof(Command));
#ifdef LOCAL_CAMP
  localCamp::blocked = !localCamp::begin();
  if(!localCamp::blocked) localCamp::blocked=!localCamp::loadEvent();
  if(!localCamp::blocked) care::begin();
  if (!updates || !commands) {
#elif defined(KING_146)
  backlight.idleSeconds = 0;
  if (!updates || !commands) {
#else
  if (!updates || !commands || xTaskCreate(poll, "camp-http", 14336, nullptr, 1, nullptr) != pdPASS) {
#endif
    screen.fillScreen(TFT_BLACK);
    screen.drawString("Unable to start Camp", 8, 20, 2);
    for (;;) delay(1000);
  }
}

void loop() {
#ifdef KING_146
  king146::servicePower();
  pollUsage();
  if ((fiveHourLeft >= 0 || weeklyLeft >= 0) && millis() - usageReceived >= 90000) {
    fiveHourLeft = weeklyLeft = -1;
    redraw = true;
  }
#endif
  provision();
  wifi.process();
  cydOta::serviceOta(WiFi.status() == WL_CONNECTED, wifi.getConfigPortalActive());
#ifdef LOCAL_CAMP
  maintenance::poll();
#endif
  static uint32_t bootPressed = 0;
  if (digitalRead(bootPin) == LOW) {
    wakeBacklight();
    if (!bootPressed) bootPressed = millis();
  } else if (bootPressed) {
    if (millis() - bootPressed >= 3000) {
      wifi.startConfigPortal(setupNetwork);
      redraw = true;
    }
    bootPressed = 0;
  }

#if defined(LOCAL_CAMP) || defined(KING_146)
  static bool portal = false;
  if (portal != wifi.getConfigPortalActive()) {
    portal = !portal;
    redraw = true;
  }
#endif
#ifdef LOCAL_CAMP
  localCamp::tick();
  defense::prepare(!localCamp::blocked && localCamp::fighting());
#endif
  static int pressed = -1;
  static unsigned touches = 0, misses = 0;
  static Snapshot next{};
  if (xQueueReceive(updates, &next, 0) == pdTRUE) {
    if (pending && next.completed != snapshot.completed) pending = false;
    if (next.status != Status::Online) next.player = snapshot.player;
    if (memcmp(&snapshot, &next, sizeof(snapshot)) != 0) {
      const bool menuChanged = snapshot.player.count != next.player.count ||
          memcmp(snapshot.player.options, next.player.options, sizeof(next.player.options)) != 0;
      if (pressed >= 0 && (snapshot.status != next.status ||
          snapshot.player.revision != next.player.revision || menuChanged)) {
        pressed = noActionTarget;
      }
      if (menuChanged) {
        page = 0;
        infoPage = 0;
      }
      snapshot = next;
      redraw = true;
    }
  }
#ifdef LOCAL_CAMP
  const bool sleeping = bedtimeScreen::scheduled();
  if (sleeping != bedtimeScreen::active) {
    bedtimeScreen::active = sleeping;
    care::down = care::dragging = care::menu = clearing::live = false;
    if (pressed >= 0) pressed = noActionTarget;
    raidFooterValid = false;
    redraw = true;
    if (sleeping) bedtimeScreen::draw();
    else {
      screen.fillScreen(panel);
      wakeBacklight();
    }
  }
  care::poll(millis(),clearing::live&&!dimmed.load()&&!wifi.getConfigPortalActive());
#endif
  const int target = touchTarget();
  if (target >= 0) {
    const bool waking = dimmed.load();
    wakeBacklight();
    misses = 0;
    if (waking) pressed = noActionTarget;
    else if (pressed < 0) pressed = target;
    else if (pressed != target) pressed = noActionTarget;
    if (touches < 2) ++touches;
  } else if (pressed >= 0 && ++misses >= 2) {
#ifdef LOCAL_CAMP
    if(care::down) {
      if(pressed==16 && clearing::live && !wifi.getConfigPortalActive()) care::release(millis());
      else care::down=care::dragging=false;
    }
    if (pressed>=10 && pressed<15 && touches>=2 && clearing::live && !wifi.getConfigPortalActive())
      life::tap(pressed-10,millis());
#endif
#ifndef KING_146
    if (pressed < noActionTarget && touches >= 2 && !wifi.getConfigPortalActive()) touchAction(pressed);
#endif
    pressed = -1;
    touches = 0;
  }
  if (wifi.getConfigPortalActive()) {
    wakeBacklight();
  } else if (!dimmed.load() && backlight.idleSeconds &&
             millis() - lastInteraction >= backlight.idleSeconds * 1000UL) {
    setBacklight(true);
  }
#ifdef LOCAL_CAMP
  if (idleClock::update(millis(), sleeping) || sleeping) {
    delay(10);
    return;
  }
  if(nearby::visible && !dimmed.load() && !wifi.getConfigPortalActive()) nearby::animate();
  if(pressed==16 && care::down && millis()-clearing::lastFrame>=60)
    drawScene(portraitHeight,false);
#endif
  if (pressed < 0 && (!dimmed.load() || backlight.dim != 0)) {
    const uint32_t now = millis();
    const bool waiting = pending && now - actionStartedAt >= actionStatusDelayMs;
    if (showActionStatus != waiting) {
      showActionStatus = waiting;
      redraw = true;
    }
#if !defined(CYD_CAMP_KING) || defined(KING_146)
    // Keep the last known orientation and frame until Camp confirms the return.
    const bool watching = snapshot.player.onExpedition && !wifi.getConfigPortalActive();
    if (watching != landscapeRaid) {
      landscapeRaid = watching;
#ifndef KING_146
      raidFooterValid = false;
#ifndef LOCAL_CAMP
      screen.setRotation(watching ? 1 : 2);
#endif
#endif
      screen.fillScreen(panel);
      page = infoPage = 0;
      if (watching) screen.drawCentreString("Loading Dungeon...", screen.width() / 2, 104, 2);
      redraw = true;
    }
    if (!watching || dimmed.load()) scene.ready.store(false);
#endif
    if (redraw) {
      render();
#ifdef KING_146
      king146::present();
#endif
      lastIdleFrame = now;
      redraw = false;
    }
#if !defined(CYD_CAMP_KING) || defined(KING_146)
    if (watching && !dimmed.load() && scene.ready.load()) paintRaid();
#ifndef CYD_CAMP_KING
    if (watching && !dimmed.load() && snapshot.status == Status::Online) cardRaid.draw(millis());
#endif
#endif
    if (portraitHeight && !wifi.getConfigPortalActive() && !dimmed.load() &&
               now - lastIdleFrame >= idleFrameMs[idleStep]) {
      idleStep = (idleStep + 1) % (sizeof(petArt) / sizeof(petArt[0]));
      drawScene(portraitHeight, false);
#ifdef KING_146
      king146::present();
#endif
      lastIdleFrame = now;
    }
#ifdef LOCAL_CAMP
    else if (portraitHeight && (clearing::live || localCamp::fighting()) && !dimmed.load() &&
             !wifi.getConfigPortalActive() && now - clearing::lastFrame >= 120) {
      drawScene(portraitHeight, false);
    }
#endif
  }
  delay(10);
}
