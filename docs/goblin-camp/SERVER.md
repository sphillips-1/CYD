# Goblin Village server and Pi display

The browser connects through Authentik. [Ant and Cat](HARDWARE_SETUP.md) run offline. King receives Codex usage from a separate M920 service. The Pi LAN instructions cover legacy adventurers.

The Python server in this directory runs production [Goblin Camp](https://goblin.shelfgoblin.dev/) on the M920. See [production deployment](DEPLOYMENT.md) for Authentik access, the private upstream, the world database, and the systemd user service. See [game protocols](PROTOCOL.md) for the browser and CYD interfaces.

## Local browser development

Install the requirements in a Python virtual environment, then start the browser server from this directory with a separate database:

```sh
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
.venv/bin/python -m cyd_world api --database var/browser-trial.sqlite3 \
  --host 127.0.0.1 --camp-web-host localhost --no-discovery
```

Open `http://localhost:8000/`. Add `--goblin-sprite-pack PATH` to render the Craftpix art used in production. Timed gameplay requires a synchronized clock. Browser controls use the same camp API and renderer as the native Pi display.

## Legacy Raspberry Pi setup

For a fresh Pi 4 install, use Raspberry Pi OS (Legacy, 64-bit) with Desktop. This Bookworm image matches the tested Python 3.11 environment. Complete the first-boot setup and join the same LAN as the CYDs. The display uses a graphical session, and the API can run before the desktop starts. [Official Raspberry Pi OS downloads](https://www.raspberrypi.com/software/operating-systems/#raspberry-pi-os-legacy-64-bit)

From this directory, install the service and its dependencies in a virtual environment.

```sh
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
.venv/bin/python -m cyd_world api
```

In another terminal in the desktop session, start Goblin Village. Omit `--windowed` for the fullscreen DSI view. Tap or click a roaming goblin to open its menu. Tap another goblin to switch, or tap empty camp space to close the menu. Each seat starts with a fresh Novice and keeps its own progression across service restarts. Use the full repository layout so the service can load the catalogs under `shared/content`.

```sh
.venv/bin/python -m cyd_world display --windowed
```

The playable camp uses the local API at `http://127.0.0.1:8000` by default. Pass `--api-url` or set `CYD_WORLD_API_URL` for a different loopback port. Use `display --spectator` for the legacy expedition view, which can follow another host.

To try the Craftpix goblins, point the playable display at the extracted pack with its `Male Goblin`, `Female Goblin`, and `Chief Goblin` folders. The first two save slots use the male sprite, the third uses the chief, and the fourth uses the pink-haired female. Omit the flag to restore the standard camp art.

For KayKit model assignments, use the stable model IDs and Goblin Camp gender labels in camp-models.json (`cyd_world/art/camp-models.json`). Strip prefixes and outfit directories are relative to the sprite pack's `KayKit` directory. Each class outfit inherits the gender of its base model.

Set `CYD_GOBLIN_SPRITE_PACK` in the display service environment to use the pack at startup.

```sh
.venv/bin/python -m cyd_world display --windowed --goblin-sprite-pack "/path/to/free-top-down-goblin-character-sprite"
```

The API listens on port 8000 by default and advertises `_cyd-world._tcp.local.`. On a Pi with multiple network interfaces or an isolated LAN, use `--advertise-ip <Pi LAN IPv4>` to choose the advertised address. For local development, `--host 127.0.0.1 --no-discovery` confines the API to the machine.

The SQLite file defaults to `var/world.sqlite3`. Choose another path with `--database` or `CYD_WORLD_DB`. The world id, starter discovery, and registration receipts survive service restarts. The API serves the local LAN without accounts. Keep it on the trusted gameplay LAN.

Configure the Pi's system clock to synchronize with a trusted time source available on the LAN. The HTTP endpoint returns a null timestamp while the clock is unsynchronized according to `timedatectl`. CYD firmware configured for SNTP needs a LAN NTP service as well.

## Legacy API v1 reference

| Method and path | Result |
| --- | --- |
| `GET /api/v1/world` | Protocol version, persistent world id, world revision, and discovered destination ids |
| `GET /api/v1/time` | Protocol version, clock synchronization status, and UTC Unix milliseconds when synchronized |
| `POST /api/v1/devices/register` | Registers a physical device and adventurer with a permanent owner id |
| `POST /api/v1/adventures/start` | Starts or recovers a solo expedition to Whispering Woods |
| `GET /api/v1/adventures/current` | Public display snapshot or an idle world |
| `GET /api/v1/adventures/{id}` | Private expedition status and pending rewards |
| `POST /api/v1/adventures/{id}/join` | Joins the active journey or recovers an accepted membership |
| `POST /api/v1/adventures/{id}/ack` | Acknowledges the participant's reward |

Registration accepts `protocol_version` equal to 1 and `request_id`, `device_id`, and `adventurer_id` strings of one to 64 ASCII letters, digits, underscores, or hyphens. Keep the request id across retries. A successful repeat returns the same receipt with the world, owner, device, and adventurer ids. Reusing the same device-scoped request id for a different adventurer, changing a registered device's adventurer, or registering an adventurer already bound to another device returns HTTP 409.

## Start automatically on the Pi

Place this repository at `/opt/cyd` and create the virtual environment from that location, or edit the service paths to match your installation. Install the API unit.

```sh
sudo install -m 644 systemd/cyd-world.service /etc/systemd/system/cyd-world.service
sudo systemctl daemon-reload
sudo systemctl enable --now cyd-world.service
```

Install the display unit for the user who owns the desktop session. If the desktop starts `graphical-session.target`, enable the user unit there. For a desktop that uses XDG autostart, install the provided launcher in the same user's `~/.config/autostart/` instead of enabling the user unit. Configure desktop auto-login if the display should launch at boot.

```sh
mkdir -p ~/.config/systemd/user
install -m 644 systemd/cyd-camp.service ~/.config/systemd/user/cyd-camp.service
systemctl --user daemon-reload
# For desktops that activate graphical-session.target:
systemctl --user enable cyd-camp.service
# For XDG autostart desktops:
# mkdir -p ~/.config/autostart
# install -m 644 systemd/cyd-camp.desktop ~/.config/autostart/cyd-camp.desktop
```

## Verification

```sh
.venv/bin/python -m pip install -r requirements-dev.txt
.venv/bin/python -m unittest discover -s tests -v
```

Check service discovery with an actual CYD on the same LAN. Raspberry Pi frame rate, memory, and graphical startup require a bench run with the DSI display.
