# Waveshare field guide

## Identify the device first

Ant and Cat run standalone. King displays Codex usage over Wi-Fi. Verify the target by hardware MAC before updating.

| Device | Board and screen | PlatformIO environment | Role and last confirmed name | Update |
|---|---|---|---|---|
| Ant | Waveshare LCD-2 | `camp-s3-ant` | Local - Pipmere | Authenticated OTA or USB |
| Cat | Waveshare LCD-2 | `camp-s3-cat` | Local - Iriwick | Authenticated OTA or USB |
| King | Waveshare ESP32-S3-Touch-LCD-1.46, round SPD2010 | `camp-king-146` | Rowanvale · Wi-Fi usage monitor | Authenticated OTA or USB |

No current device controls a browser seat. See [installation and recovery](DEPLOYMENT.md#waveshare-firmware), [wire protocol](PROTOCOL.md#active-waveshare-devices) and [dated test results](PROJECT_STATUS.md). All pin numbers below are GPIO numbers from the selected firmware profile.

## Standalone Waveshare ESP32-S3-Touch-LCD-2

Match Ant (Pipmere, `camp-s3-ant`, MAC `b8:1f:3f:c9:13:98`) and Cat (Iriwick, `camp-s3-cat`, MAC `b8:1f:3f:c8:33:28`) to the physical boards. These images create independent local tribes. No Authentik provisioning, M920 connection, SD pack or Wi-Fi setup is required for play. Browser saves stay separate.

The LCD-2 builds request BGR panel order in TFT_eSPI. Keep the RGB565 assets and byte swapping unchanged. Check the orange cooking fire, brown mud and blue pond together in daylight after flashing. A blue fire and yellow-green pond indicate reversed red and blue channels.

The [Waveshare factory example](https://files.waveshare.com/wiki/ESP32-S3-Touch-LCD-2/ESP32-S3-Touch-LCD-2-Demo.zip) uses ST7789 MOSI 38, clock 39, CS 45, DC 42, backlight 1 and no dedicated reset. Touch uses SDA 48 and SCL 47. TF uses CS 41 and MISO 40 on the display SPI bus. Copy the complete GoblinCamp v1 folder to the card root for animated expeditions. An empty or incompatible card uses a timer and progress bar. Progress is stored in internal NVS.

### Wireless updates

Keep the deployed partition table and NVS intact. Build in firmware/cyd with `pio run -e camp-s3-ant -e camp-s3-cat`. Send only the corresponding environment's firmware.bin via authenticated ArduinoOTA on port 3232. Never flash another model's image. Verify the board MAC, LAN address and unique OTA credential before uploading.

After startup hold BOOT for three seconds and release to configure Wi-Fi if needed. Join Shelf-Ant-Setup or Shelf-Cat-Setup and open http://192.168.4.1. OTA runs when connected with the setup portal closed, including during expeditions and screen dimming. Send `CAMP-STATUS` at 115200 baud for IP, OTA and local save status. If unconfigured, provision a unique 64-character lowercase hex key with the existing USB `CYD-OTA <key>` command within 1.5 seconds of the provisioning banner. Store it privately. Never commit keys.

For acceptance, check a fresh boot without Wi-Fi or a card, Tribe and Expedition taps, timed boss rescue and retreat, sleep and wake, and SD animations with a populated card. Reboot mid-journey and after a rescue. Reconnect Wi-Fi, confirm OTA active, update each board over the LAN, then check the matching tribe, rescue count, active phase and OTA availability after reboot.

## Waveshare King 1.46

The [Waveshare board guide](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.46) identifies 16 MB flash, 8 MB PSRAM, a TF/microSD slot (item 13), RTC, microphone and speaker. Camp uses embedded artwork and NVS. It requires no card and implements no card storage, audio playback or Bluetooth headphone pairing.

The King driver (`firmware/cyd/include/king146.h`) scales a 240 × 240 canvas to the 412 × 412 panel. The physical display uses SPD2010 over QSPI.

| Function | Configuration |
|---|---|
| QSPI clock / CS / D0–D3 | 40 / 21 / 46, 45, 42, 41 |
| Backlight / BOOT | 5 / 0 |
| I²C SDA / SCL | 11 / 10 at 400 kHz |
| Reset expander / touch / IMU | `0x20` / SPD2010 `0x53` / QMI8658 observed at `0x6b` |

Rowanvale keeps his wooden nameplate and animated camp. The bars show remaining five-hour and weekly Codex allowances. The M920 [Codex Remote service](https://github.com/sphillips-1/homelab-m920/tree/main/services/codex-remote) queries the signed-in CLI every 45 seconds. KCU2 authenticates updates and acknowledgements over UDP 42146. Percentages travel unencrypted. A dash indicates missing data, an expired window or 90 seconds without an update. King needs Wi-Fi and power. The Windows PC may be off.

Check the last signed receipt with `docker exec codex-remote cat /tmp/king-last-ack` on M920. If DHCP changes King's address, confirm his MAC and update KING_HOST and the homelab network inventory through GitHub Actions. The Windows helper (`firmware/king_usage.py`) remains a manual fallback. Avoid running both reporters together.

Send `CAMP-STATUS` at 115200 baud with DTR and RTS disabled to check usage, touch detection and OTA. The fixed 180° orientation keeps its 3° trim.

For wireless updates, confirm the current IP for MAC `80:45:6b:33:89:94` (last verified at `192.168.4.21`). Use ArduinoOTA on port 3232 with the camp-king-146 application image. The board-specific key is encrypted under the local Windows account in `.pio/king146-80456b338994.ota-key.dpapi`. Check the active slot before any subsequent USB flash because OTA switches slots.

## Hands-on acceptance

1. On both LCD-2 boards, check scout movement, upright recovery, speech rotation and automatic sleep. Try each care action. On a fast journey, test a timed choice and a timeout. Check that Retreat stays steady and dungeon art resumes.
2. Verify King’s bars, nameplate, idle animation and recovery after Wi-Fi reconnect.
3. Test Ant and Cat independently using the standalone acceptance steps above.

## M920 browser camp

The Linux M920 runs the game server and renders the scene headlessly. A desktop or mobile browser provides the screen and input. The M920 deployment needs Docker networking, Authentik, and a synchronized system clock. It has no dependency on the Pi 4's 7-inch DSI touchscreen.

Desktop and mobile browser layouts were exercised using viewport checks. Touch testing on a physical phone remains open. See [deployment](DEPLOYMENT.md) for the service setup.

## Legacy Raspberry Pi display

The earlier world station used a Raspberry Pi 4 and a 7-inch DSI display. The touchscreen failure prompted the M920 browser deployment. For a separate legacy Pi setup, verify orientation, resolution, touch input, and RAM headroom with the native Pygame client.
