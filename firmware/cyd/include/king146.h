#pragma once
#include <driver/spi_master.h>

// Keep the round King UI in its original coordinates. TFT_eSPI only draws
// into the PSRAM sprite. The physical display uses a separate QSPI bus.
namespace king146 {
constexpr int powerKey = 6;
constexpr int systemEnable = 7;

void beginPower() {
  pinMode(systemEnable, OUTPUT);
  digitalWrite(systemEnable, HIGH);
  pinMode(powerKey, INPUT);
}

void servicePower() {
  // Ignore the press that started the board, however long it lasts.
  static bool armed = false, pressing = false;
  static uint32_t since;
  if (digitalRead(powerKey) == HIGH) {
    armed = true;
    pressing = false;
  } else if (armed && !pressing) {
    pressing = true;
    since = millis();
  } else if (armed && millis() - since >= 3000) {
    digitalWrite(systemEnable, LOW);
    while (digitalRead(powerKey) == LOW) delay(10);
    delay(150);
    // USB can keep the board alive. Restore battery takeover in that case.
    digitalWrite(systemEnable, HIGH);
    armed = pressing = false;
  }
}

constexpr int size = 412;
TFT_eSPI fonts;
TFT_eSprite canvas(&fonts);
spi_device_handle_t lcd;
uint16_t *pixels;
constexpr int rows = 4;
DMA_ATTR uint16_t stripe[size * rows];

void send(uint8_t cmd, const void *data = nullptr, int length = 0, bool quad = false) {
  spi_transaction_t t{};
  t.cmd = quad ? 0x32 : 0x02;
  t.addr = cmd << 8;
  t.flags = quad ? SPI_TRANS_MODE_QIO : 0;
  t.tx_buffer = data;
  t.length = length * 8;
  ESP_ERROR_CHECK(spi_device_polling_transmit(lcd, &t));
}

void expander(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(0x20);
  Wire.write(reg);
  Wire.write(value);
  if (Wire.endTransmission()) Serial.println("King reset expander unavailable");
}

void begin() {
  Wire.begin(11, 10, 400000);
  pinMode(4, INPUT_PULLUP);
  expander(1, 0xfc);
  expander(3, 0xfc);
  delay(30);
  expander(1, 0xff);
  delay(150);
  pixels = static_cast<uint16_t *>(canvas.createSprite(240, 240));
  ESP_ERROR_CHECK(pixels ? ESP_OK : ESP_ERR_NO_MEM);
  spi_bus_config_t bus{};
  bus.sclk_io_num = 40;
  bus.mosi_io_num = 46;
  bus.miso_io_num = 45;
  bus.quadwp_io_num = 42;
  bus.quadhd_io_num = 41;
  bus.max_transfer_sz = sizeof(stripe);
  ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO));
  spi_device_interface_config_t dev{};
  dev.mode = 3;
  dev.clock_speed_hz = 40000000;
  dev.spics_io_num = 21;
  dev.command_bits = 8;
  dev.address_bits = 24;
  dev.flags = SPI_DEVICE_HALFDUPLEX;
  dev.queue_size = 1;
  ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &dev, &lcd));
  struct Init { uint8_t cmd, data[4], count, wait; };
  static const Init init[] = {
    {0x01, {}, 0, 30},
    {0xff, {0x20,0x10,0}, 3, 0},
    {0x36, {0}, 1, 0},
    {0x3a, {0x55}, 1, 0},
#include "spd2010_init.inc"
    {0x29, {}, 0, 20}
  };
  for (const auto &step : init) {
    send(step.cmd, step.count ? step.data : nullptr, step.count);
    if (step.wait) delay(step.wait);
  }
}

// Panel is mounted ~3 degrees clockwise. Inverse sample the corrected
// image for both display and touch, retaining the upright 180 degree flip.
inline int source(int x, int y) {
  // Twice the pixel-center offset. Fold scaling into the coefficients
  // (32768 * 240 / 412 times cos and sin of 3 degrees).
  constexpr int c = 19062, s = 999;
  const int dx = size - 1 - 2*x, dy = size - 1 - 2*y;
  const int u = ((120 << 16) + c*dx - s*dy) >> 16;
  const int v = ((120 << 16) + s*dx + c*dy) >> 16;
  // Rotated corners outside the circular bezel can miss the sprite.
  if (unsigned(u) >= 240 || unsigned(v) >= 240) return -1;
  return v*240 + u;
}

void present() {
  const uint8_t columns[] = {0,0,1,155};
  send(0x2a, columns, 4);
  for (int y = 0; y < size; y += rows) {
    for (int i = 0; i < rows; ++i) {
      for (int x = 0; x < size; ++x) {
        const int index = source(x,y+i);
        stripe[i*size+x] = index < 0 ? 0 : pixels[index];
      }
    }
    int end = y + rows - 1;
    uint8_t range[] = {uint8_t(y>>8), uint8_t(y), uint8_t(end>>8), uint8_t(end)};
    send(0x2b, range, 4);
    send(0x2c, stripe, sizeof(stripe), true);
  }
}

bool read(uint16_t reg, uint8_t *data, uint8_t len) {
  Wire.beginTransmission(0x53);
  Wire.write(uint8_t(reg));
  Wire.write(uint8_t(reg >> 8));
  if (Wire.endTransmission() || Wire.requestFrom(uint8_t(0x53), len) != len) return false;
  return Wire.readBytes(data, len) == len;
}

void command(uint8_t cmd, uint8_t arg) {
  Wire.beginTransmission(0x53);
  Wire.write(cmd);
  Wire.write(0);
  Wire.write(arg);
  Wire.write(0);
  Wire.endTransmission();
}

bool touch(int &x, int &y) {
  static uint32_t at;
  static int lastX, lastY;
  uint8_t status[4], packet[64], tail[8];
  if (!digitalRead(4) && read(0x20, status, 4)) {
    int len = status[2] | status[3] << 8;
    if (status[1] & 0x40) {
      command(2,1);
      command(4,1);
    } else {
      if (status[1] & 0x20) {
        command(0x50,0);
        command(0x46,0);
      } else if ((status[0] & 3) && len >= 4 && len <= sizeof(packet) &&
                 read(0x300, packet, len)) {
        if ((status[0] & 1) && len == 10 && packet[4] <= 10 && packet[8]) {
          int px = packet[5] | (packet[7] & 0xf0) << 4;
          int py = packet[6] | (packet[7] & 15) << 8;
          if (px < size && py < size) {
            int index = source(px,py);
            if (index >= 0) {
              lastX = index % 240;
              lastY = index / 240;
              at = millis();
            }
          }
        }
        for (int i=0; i<4 && read(0x2fc, tail, 8) && !tail[5]; ++i) {
          if (tail[3] || !tail[2] || tail[2] > sizeof(packet) ||
              !read(0x300, packet, tail[2])) break;
        }
      }
      command(2,1);
    }
  }
  x = lastX;
  y = lastY;
  return at && millis() - at < 90;
}
}
