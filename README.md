# CYD

Firmware and hardware for Shelf Goblin, Shelf Cat, Shelf Ant, and the CYD status display. Includes the alternate TamaPoke Cat and Ant builds, the JC2432W328 battery prototype, and the CYD audiobook firmware and download helper.

Firmware targets, GitHub Actions configuration, and deployment setup are documented in [ESP32 deployment](docs/esp32-deployment.md).

See the [network inventory](docs/network-inventory.md) for the device addresses and the [display hardware guide](docs/display-hardware.md) for the dual-USB board and enclosure measurements.

Firmware deployment uses the `cyd-pi4` runner on the Goblin Village Pi 4. Configure the `infrastructure` environment and the device variables and secrets in the deployment guides. The audiobook download helper uses an M920 runner and its existing cache and token.

Complete the Homelab workflow removal and let any earlier Homelab device jobs finish before dispatching firmware from this repository.
