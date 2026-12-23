#pragma once

#include <TFT_eSPI.h>
#include <Wire.h>
#include <Preferences.h>
#ifdef CYD_GOBLIN_HARDWARE
#include <XPT2046_Touchscreen.h>
#endif

namespace cyd {

class TouchInput {
 public:
  static constexpr int landscapeWidth = 320;
  static constexpr int landscapeHeight = 240;

  void begin() {
#ifdef CYD_GOBLIN_HARDWARE
    bus_.begin(25, 39, 32, 33);
    resistiveReady_ = resistive_.begin(bus_);
#else
#ifdef WAVESHARE_LCD_2
    Wire.begin(48, 47, 400000);
#else
    Wire.begin(33, 32);
#endif
    Wire.setTimeOut(12);
    Wire.beginTransmission(address);
    capacitive_ = Wire.endTransmission() == 0;
#ifdef WAVESHARE_LCD_2
    // CST816D can sleep between touches. Keep polling after a missed probe.
    Wire.beginTransmission(address);
    Wire.write(0xfe);
    Wire.write(1);
    Wire.endTransmission();
    capacitive_ = true;
    return;
#endif
#endif
    Preferences prefs;
    if (prefs.begin("cyd-touch", true)) {
      if (prefs.getBytesLength("bounds-v1") == sizeof(bounds_)) {
        Bounds saved{};
        prefs.getBytes("bounds-v1", &saved, sizeof(saved));
        if (valid(saved)) bounds_ = saved;
      }
      prefs.end();
    }
#ifdef TOUCH_CS
    if (!capacitive_) {
      Wire.end();
      pinMode(TOUCH_CS, OUTPUT);
      digitalWrite(TOUCH_CS, HIGH);
    }
#endif
  }

  bool read(TFT_eSPI &screen, int &x, int &y) {
    if (!readUncalibrated(screen, x, y)) return false;
    if (valid(bounds_)) {
      x = map(x, bounds_.left, bounds_.right, 24, landscapeWidth - 25);
      y = map(y, bounds_.top, bounds_.bottom, 24, landscapeHeight - 25);
    }
    x = constrain(x, 0, landscapeWidth - 1);
    y = constrain(y, 0, landscapeHeight - 1);
    return true;
  }

  bool saveCalibration(int left, int right, int top, int bottom) {
    const Bounds measured{left, right, top, bottom};
    if (!valid(measured)) return false;
    Preferences prefs;
    if (!prefs.begin("cyd-touch", false)) return false;
    const bool saved = prefs.putBytes("bounds-v1", &measured, sizeof(measured)) == sizeof(measured);
    prefs.end();
    if (saved) bounds_ = measured;
    return saved;
  }

  bool readUncalibrated(TFT_eSPI &screen, int &x, int &y) {
#ifdef CYD_GOBLIN_HARDWARE
    if (!resistiveReady_ || !resistive_.touched()) return false;
    const auto point = resistive_.getPoint();
    x = map(point.y, 250, 3850, 0, landscapeWidth - 1);
    y = map(point.x, 3850, 250, 0, landscapeHeight - 1);
    return true;
#else
    if (capacitive_) {
      Wire.beginTransmission(address);
      Wire.write(0x02);
      if (Wire.endTransmission(false) || Wire.requestFrom(address, uint8_t{5}) != 5) return false;
      const int fingers = Wire.read() & 15;
      const int xHigh = Wire.read(), xLow = Wire.read(), yHigh = Wire.read(), yLow = Wire.read();
      x = ((yHigh & 15) << 8) | yLow;
      // The capacitive controller coordinates here use the landscape reference.
      y = landscapeHeight - 1 - (((xHigh & 15) << 8) | xLow);
      return fingers == 1;
    }
#ifdef TOUCH_CS
    if (screen.getTouchRawZ() < 350) return false;
    uint16_t rawX, rawY;
    screen.getTouchRaw(&rawX, &rawY);
    x = map(rawY, 250, 3850, 0, landscapeWidth - 1);
    y = map(rawX, 3850, 250, 0, landscapeHeight - 1);
    return true;
#else
    return false;
#endif
#endif
  }

 private:
  struct Bounds { int left, right, top, bottom; };
  static bool valid(const Bounds &b) {
    return b.left >= -32 && b.right <= 351 && b.top >= -32 && b.bottom <= 271 &&
           b.right - b.left >= 180 && b.bottom - b.top >= 120;
  }
  Bounds bounds_{};
#ifdef CYD_GOBLIN_HARDWARE
  SPIClass bus_{VSPI};
  XPT2046_Touchscreen resistive_{33, 36};
  bool resistiveReady_ = false;
#else
  static constexpr uint8_t address = 0x15;
  bool capacitive_ = false;
#endif
};

}  // namespace cyd
