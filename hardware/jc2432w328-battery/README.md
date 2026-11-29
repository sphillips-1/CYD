# JC2432W328 battery display

Standalone PlatformIO firmware for the Guition JC2432W328 with its ST7789 screen.
The landscape screen shows an estimated battery percentage and the charger state.
It runs without Wi-Fi or a server.

Build with `pio run -d hardware/jc2432w328-battery`.

The photographed unit has a battery connector. Guition's published board
specifications and pin table do not identify an ESP32 battery voltage or charge
status input. Both inputs are disabled in `src/main.cpp` pending verification.
With the defaults, the display reports both readings as unavailable.

The level input expects a divided battery voltage on a verified free ADC pin.
The default conversion assumes the ADC sees half the cell voltage. The charge
input expects a verified 3.3 V-compatible, active-low charger status signal that
has a defined level with USB connected and disconnected. Confirm the charger
interface before connecting a GPIO. In particular, the LED circuit may be
referenced to USB voltage. A USB-present signal cannot tell whether charging
has stopped. The voltage-based percentage is approximate and should be checked
against the actual pack under load.

The homelab ESP32 deployment targets a different board. This project was flashed
and boot-checked over USB on the new board on COM5. The complete factory flash
backup is in the ignored `.esp32-backups/` directory.

[Guition board specifications](https://www.guition.com/icms/upload/fb081940d6fc11f09850077a33e1404f/file/productmanager-productfile/441be618b1e14c739d109d535f45fe87/Directory/JC2432W328%20Specifications-EN_1776244021310.pdf) ·
[Guition board package](https://components.espressif.com/components/guition/guition_boards/versions/0.2.3/readme)
