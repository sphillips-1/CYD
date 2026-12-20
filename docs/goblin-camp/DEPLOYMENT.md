# Deployment

## Production access

Open [Goblin Camp](https://goblin.shelfgoblin.dev/) or launch it from the **Games** section of the [Authentik portal](https://auth.shelfgoblin.dev/if/user/). Authentik admins and members of `goblin-camp-users` can play. To grant access, add the person's existing Authentik account to that group. Players share the four camp saves.

Cloudflare Tunnel routes the hostname to the Authentik embedded proxy. The proxy serves the entire game, including HTTP APIs and the `/camp-scene` WebSocket. The M920 upstream listens on `172.18.0.1:8000` on the private Docker bridge. The former direct LAN URL is retired.

## M920 service

The app lives at `~/goblin-village`. Keep `shared/` beside `server/raspberry-pi/` so the Python server can load the catalogs. Install `server/raspberry-pi/requirements.txt` into that directory's `.venv`. Use a synchronized system clock and the extracted Craftpix pack under `~/goblin-village/sprite-pack` with its `Male Goblin`, `Chief Goblin`, and `Female Goblin` directories.

Install `server/raspberry-pi/systemd/goblin-village.user.service` under `~/.config/systemd/user/`. The unit expects `~/goblin-village/web-hosts.env` and an existing `~/goblin-village/var/world.sqlite3`. Keep the environment file present. For a new protected install it can be empty because the drop-in supplies the hosts on the command line. The production drop-in settings are:

```ini
[Unit]
StartLimitIntervalSec=0

[Service]
Environment=CYD_GOBLIN_SPRITE_PACK=%h/goblin-village/sprite-pack
ExecStart=
ExecStart=%h/goblin-village/server/raspberry-pi/.venv/bin/python -m cyd_world api --no-discovery --host 172.18.0.1 --camp-web-host 172.18.0.1 --camp-web-host goblin.shelfgoblin.dev --camp-web-origin https://goblin.shelfgoblin.dev
```

Preserve the existing SQLite file when deploying code. For a new world only, initialize the file at the configured database path before enabling the user unit. From the server directory:

```sh
.venv/bin/python - <<'PY'
from pathlib import Path
from cyd_world.database import WorldDatabase

path = Path.home() / "goblin-village/var/world.sqlite3"
if path.exists():
    raise SystemExit("World database already exists")
WorldDatabase(path).initialize()
PY
```

With user lingering enabled for unattended startup, run `systemctl --user daemon-reload` and `systemctl --user enable --now goblin-village.user.service`. Check the live service with `systemctl --user status goblin-village.user.service` and `journalctl --user -u goblin-village.user.service`.

## Release and verification

**GitHub Actions is the only deployment path for production M920 server updates and server code rollbacks.** Commit the server change to the release repository, then release the reviewed commit through its GitHub Actions workflow. Use SSH for read-only verification and diagnostics. Direct file copies, edits on the M920, and manual service restarts to activate a server update bypass the release process. If the server workflow is missing or blocked, resolve that before releasing.

The Goblin Camp server release runs from the `release/goblin-camp` branch of `homelab-m920`. The workflow stages the server and browser files against a copy of the current save, backs up the production database, installs the files, and checks the existing world ID and synchronized clock after restart. If activation fails, it restores the previous server files and database. The camp sprite pack has a separate installation script in the release repository. [Release branch](https://github.com/sphillips-1/homelab-m920/tree/release/goblin-camp)

1. Stage app changes with a separate database. Run the server suite and check the roster, touch and mouse controls, expedition preview, and scene stream.
2. Use [homelab-m920](https://github.com/sphillips-1/homelab-m920/pull/19) for DNS, the tunnel route, and Authentik application access. A merge to `main` triggers the infrastructure workflow. Terraform and the M920 container job can each require a GitHub `infrastructure` environment approval. For game server changes, verify that the GitHub Actions run installed the intended commit on the M920 before marking the release complete.
3. Verify the public hostname redirects signed-out requests to Authentik. Check the page, the camp API, and a WebSocket upgrade. Verify a signed-in browser loads the roster and receives the scene.
4. On the M920, query `http://172.18.0.1:8000/api/v1/world` and `/api/v1/time`. Confirm the world ID survives the app restart and the clock is synchronized. From another LAN machine, verify that the retired direct port remains unreachable.

## Save backup and recovery

The live M920 world was initialized fresh. The earlier Pi world is a separate save. For current backups, use the SQLite backup API or the SQLite CLI's `.backup` command on the M920, then run `PRAGMA integrity_check;` on the copied file. Record the world ID and keep the backup outside the active save path.

To restore an authorized backup, stop the M920 service. Move the current database and any SQLite `-wal` and `-shm` sidecars together into a separate recovery directory. Restore the verified copy with the service user's ownership, restart the service, and confirm the expected world ID, roster, and pending activity. Restoring an earlier snapshot rolls back later gameplay.

## Local browser development

From `server/raspberry-pi`, use a separate save and a loopback listener:

```sh
.venv/bin/python -m cyd_world api --database var/browser-trial.sqlite3 --host 127.0.0.1 --camp-web-host localhost --no-discovery
```

Open `http://localhost:8000/`. Add `--goblin-sprite-pack PATH` to test the production artwork. Timed gameplay requires the development host's synchronized clock.

### Recruit artwork

Rescued goblins use the licensed Tiny RPG Goblin Edition idle, walk, and attack strips. The development checkout reads the strips from `server/raspberry-pi/var/tiny-rpg-recruits`. Set `CYD_CAMP_TINY_RPG_RECRUITS` to the staged `Characters(100x100 split)` directory on another host. Keep its original character folder layout. Deploy the purchased files through the private artwork release channel. A host without the artwork uses the built-in sprites.

To bake the four leader attack strips, run `firmware/cyd/bake_tiny_rpg_roster.py` with the licensed `Characters(100x100 split)` folder, the private roster output directory, and `--browser-only`. Set `CYD_CAMP_TINY_RPG_ROSTER` to that output directory when testing locally. The renderer provides a simple strike motion for artwork bundles without attack strips.

The dungeon renderer loads Pack 02 enemy strips from `cyd_world/art/tiny-rpg-enemies`. Each strip uses 100 × 100 frames and is named `<character>-idle.png` or `<character>-attack.png`. The paid strips stay out of Git. The production workflow assembles their ZIP from the three `CAMP_TINY_RPG_ENEMIES_V1_*` Actions secrets, checks its SHA-256, and verifies the installed files after restart. Local checkouts without the strips use the built-in dungeon enemies.

## Waveshare firmware

### Choose and build the correct image

Check the [device table](HARDWARE_SETUP.md#identify-the-device-first) before connecting a programmer. From the workspace root, with PlatformIO installed, build the King monitor explicitly.

```powershell
pio run -d firmware/cyd -e camp-king-146
```

Before first installation or partition changes, record the chip, MAC, flash size, partition table and active app slot. Keep a private full-flash backup, including NVS. King uses `min_spiffs.csv` on 16 MB flash. An application-only update requires matching partitions and the correct boot slot. Use USB for recovery or layout migration, preserve NVS and initialize the OTA selection to match the installed app. Do not restore a different board’s flash.

### King installation and verification

Use USB for first installation or recovery after verifying the partition layout and active slot. Configure Wi-Fi through Shelf-King-Setup. The usage monitor needs no Camp account or Authentik app password.

With the Windows fallback stopped, check for a fresh signed receipt on the M920 and inspect both bars on the device. Follow the [King guide](HARDWARE_SETUP.md#waveshare-king-146) for diagnostics and OTA. A signed receipt confirms delivery only.

### Wireless updates

Follow the [Waveshare field guide](HARDWARE_SETUP.md) for standalone LCD-2 and King updates. Verify the board identity and use its own key.

### Power and wake

At 115200 baud send `CAMP-POWER` to inspect saved settings and PWM availability. Send `CAMP-POWER 50 0 60` to restore the defaults of 50% active brightness, backlight off while idle and a 60-second timeout. Active brightness accepts 1–100%, idle accepts 0 through the active percentage, and timeout accepts 0–3600 seconds. Zero seconds disables the timeout. Saved settings survive updates.

Idle roster polling slows to one minute. The board remains connected with its backlight off. Tap once to wake and request a refresh, then tap again to act. BOOT also wakes the screen. Wi-Fi setup keeps it lit. The browser’s overnight blackout is a separate schedule.

## Legacy Pi setup

See Raspberry Pi setup (`server/raspberry-pi/README.md`) for the native server and display.
