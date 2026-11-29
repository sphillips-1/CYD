#include <Arduino.h>
#include <TFT_eSPI.h>
#include "BatteryMonitor.h"

namespace {
using battery::ChargeState;
constexpr uint16_t background = 0x0862;
constexpr uint16_t muted = 0xa596;
constexpr uint16_t accent = 0x57d5;
TFT_eSPI display;

void drawReadings(int percent, ChargeState charge) {
  char level[20] = "Level unavailable";
  if (percent >= 0) snprintf(level, sizeof(level), "%d%%", percent);

  const char* status = "Charge status unavailable";
  if (charge == ChargeState::Charging) status = "Charging";
  if (charge == ChargeState::Idle) status = "Not charging";

  display.fillRect(0, 64, 320, 151, background);
  display.setTextColor(TFT_WHITE, background);
  display.drawString(level, 160, 96, 4);
  display.drawRoundRect(48, 130, 224, 20, 5, muted);
  if (percent > 0) display.fillRect(52, 134, percent * 216 / 100, 12, accent);
  display.setTextColor(charge == ChargeState::Charging ? accent : muted, background);
  display.drawString(status, 160, 183, 2);
}
}

void setup() {
  battery::begin();

  display.init();
  display.setRotation(1);
  display.fillScreen(background);
  display.setTextDatum(MC_DATUM);
  display.setTextColor(muted, background);
  display.drawString("Battery", 160, 44, 2);
}

void loop() {
  static int previousPercent = -2;
  static ChargeState previousCharge = ChargeState::Unknown;
  const int percent = battery::batteryPercent();
  const ChargeState charge = battery::chargeState();
  if (percent != previousPercent || charge != previousCharge) {
    drawReadings(percent, charge);
    previousPercent = percent;
    previousCharge = charge;
  }
  delay(1000);
}
