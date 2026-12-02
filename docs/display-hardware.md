# ESP32-2432S028 dual-USB display

Identity is supported by the photographed board and firmware guide:
ESP32-D0WD-V3 revision 3.1, 4 MB flash, ST7789 profile, 320 × 240 landscape.
Pixel resolution does **not** specify the physical display aperture. Similar
ESP32-2432S028 boards have different panel and connector layouts; a generic ESP32
DevKit or single-USB case is not a verified mechanical match.

No dimensioned drawing or caliper measurements for this exact board revision
are recorded. Before making a fitted case, record:

| Measurement | Needed for |
| --- | --- |
| PCB length, width, thickness, corner shape | Internal footprint and edge supports |
| All mounting-hole centres, diameters, and edge offsets | Standoffs and screw selection; do not assume a Pi hole pattern |
| PCB-to-display-front height and maximum rear component height | Case depth and bezel seating |
| Active display and outer glass dimensions/offsets | Bezel opening without pressure on the glass or touch area |
| Both USB connector types, locations, heights, and projecting plug bodies | Power/programming cutouts and cable clearance |
| BOOT and RST locations and travel | Recessed access or button actuators; BOOT is used for Wi-Fi setup |
| microSD and any fitted expansion connectors | Card extraction and optional wiring access |
| Antenna location and rear component keep-outs | Clear space around the antenna and electronics |

Retain power/programming access, avoid clamping the display glass, and leave
space for cable strain relief. See the [firmware guide](../hardware/cyd-status/README.md)
for the verified board identity and button behavior. Mechanical values remain
unconfirmed until measured on this dual-USB unit.
