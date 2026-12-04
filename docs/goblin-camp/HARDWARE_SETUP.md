# Hardware verification

Cat uses a 240 × 320 portrait layout with game controls in the bottom 80 pixels, the same physical strip that was on the left in landscape. Ant uses the left-side controls in landscape.

## Cat touch test

On Cat's Goblin Village firmware, hold BOOT for at least seven seconds and release to open the touch grid. Yellow dots mark the start of a detected touch. Cyan dots trace continued contact. Press BOOT briefly to exit. Over USB serial at 115200 baud, send uppercase `T` to open the grid or clear it for another pass. The log shows `DOWN x y`, `POINT x y`, and `UP duration_ms samples` using portrait screen coordinates before calibration.

Tap across both bottom rows to test the control area. Repeat missed or misplaced taps, then hold for two seconds and swipe across the same area. Compare where you touched with where the dots appeared.

## M920 browser camp

The Linux M920 runs the game server and renders the scene headlessly. A desktop or mobile browser provides the screen and input. The M920 deployment needs Docker networking, Authentik, and a synchronized system clock. It has no dependency on the Pi 4's 7-inch DSI touchscreen.

Desktop and mobile browser layouts were exercised using viewport checks. Touch testing on a physical phone remains open. See [deployment](DEPLOYMENT.md) for the service setup.

## Waveshare ESP32-S3 bench board

Verified over USB on Windows on 2026-12-03 using `pnputil` and a read-only `esptool.py` 4.11.0 `flash_id` probe with `--no-stub`.

| Component | Observed specification |
|---|---|
| SoC | Espressif ESP32-S3, QFN56, silicon revision v0.2 |
| Crystal | 40 MHz |
| Wireless | Wi-Fi and Bluetooth Low Energy |
| PSRAM | 8 MB embedded PSRAM (`AP_3v3`) |
| SPI flash | 16 MB, quad data lines, 3.3 V, JEDEC ID `20 40 18` |
| USB | Native USB Serial/JTAG, VID:PID `303A:1001`, enumerated as `COM4` on the bench PC |

The exact Waveshare SKU, PCB revision, and any display, touch, or GPIO wiring require confirmation from the board markings or the SKU-specific schematic. Espressif shares this USB VID/PID across multiple chips. [Espressif USB descriptor reference](https://docs.espressif.com/projects/esp-iot-solution/en/latest/usb/usb_overview/usb_device_const_COM.html)

## Legacy CYD hardware

The candidate firmware configures an ST7789 panel with BGR order, inversion off and 40 MHz HSPI. The configured panel is 240 × 320 and rotation 1 is intended to produce the 320 × 240 landscape layout.

| Signal | Candidate setting |
|---|---|
| TFT MISO, MOSI, SCLK | GPIO 12, 13, 14 |
| TFT CS, DC | GPIO 15, 2 |
| TFT reset | No dedicated pin configured |
| Backlight | GPIO 27, active high, 5 kHz PWM with digital fallback |
| Touch | Driver and wiring unverified. Legacy input uses BOOT. |
| BOOT | GPIO 0, internal pull-up |
| Battery sense and charge status | Both disabled in the candidate |

Code names suggest a Guition board. Confirm the physical SKU and revision before assigning a touchscreen controller or pins. On each intended CYD variant, verify serial boot, SPI orientation and colors, touch coordinates at all four corners, backlight duty and wake, Wi-Fi provisioning, and available flash and heap. Test timer behavior across dimming and complete power loss when the activity slice lands.

The sibling monitor firmware has an XPT2046_Touchscreen implementation for its legacy CYD with SCLK 25, MISO 39, MOSI 32, CS 33 and IRQ 36 on VSPI. It also stores touch calibration in Preferences under `touch-v1`. Verify the controller and wiring against the Cat and Ant hardware before adapting that driver and calibration code.

## Legacy Raspberry Pi display

The earlier world station used a Raspberry Pi 4 and a 7-inch DSI display. The touchscreen failure prompted the M920 browser deployment. For a separate legacy Pi setup, verify orientation, resolution, touch input, and RAM headroom with the native Pygame client.
