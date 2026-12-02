# CYD

Firmware and hardware for Shelf Goblin, Shelf Cat, Shelf Ant, and the CYD status display. Includes the alternate TamaPoke Cat and Ant builds, the JC2432W328 battery prototype, and the CYD audiobook firmware and download helper.

Firmware targets, GitHub Actions configuration, and deployment setup are documented in [ESP32 deployment](docs/esp32-deployment.md).

See the [network inventory](docs/network-inventory.md) for the device addresses and the [display hardware guide](docs/display-hardware.md) for the dual-USB board and enclosure measurements.

Before deploying from this repository, grant the M920 runner access and configure the protected infrastructure environment with the device variables and secrets listed in the deployment guides. Keep the Audiobookshelf download helper's existing cache and token on the M920.

For the cutover, merge the Homelab workflow removal before running a device deployment from this repository. Check that any earlier Homelab device deployments have finished before using the shared M920 runner.
