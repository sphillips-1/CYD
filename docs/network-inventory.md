# CYD network inventory

These are the last documented addresses. Verify the lease against the factory MAC before changing an OTA target.

| Device | Role | LAN IPv4 | Access |
| --- | --- | --- | --- |
| ESP32-2432S028 desk display | M920Q status monitor | `192.168.4.34` (verified by MAC, 2026-11-24) | Fetches `http://192.168.4.27:8091/status` |
| Cat CYD | Shelf Cat | `192.168.4.57` (verified by MAC, 2026-11-29) | Authenticated OTA on UDP 3232. |
| Ant CYD | Shelf Ant | `192.168.4.40` (verified by MAC, 2026-11-28) | Authenticated OTA on UDP 3232. |

## CYD hardware MACs

| Board | Factory MAC | M920Q USB port | Verification |
| --- | --- | --- | --- |
| Shelf Goblin / M920Q status CYD | `48:9d:31:c0:27:5c` | `pci-0000:00:14.0-usb-0:7:1.0-port0` | USB deployment and M920Q LAN neighbor entry, 2026-11-24. |
| Cat CYD | `68:09:47:85:8e:cc` | `pci-0000:00:14.0-usb-0:8:1.0-port0` | USB deployment and M920Q LAN neighbor entry, 2026-11-24. |
| Ant CYD | `68:09:47:85:c6:d8` | `pci-0000:00:14.0-usb-0:4:1.0-port0` | USB deployment and M920Q LAN neighbor entry, 2026-11-24. |
