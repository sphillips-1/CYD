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

## Legacy Pi and CYD setup

For a separate legacy world, the workspace includes the CYD personal adventurer firmware and the native Pi server and display. The Pi display runs separately from the API process. In playable camp, tap the active expedition preview in the top-right corner to expand it, then tap the Camp preview to return. See [Raspberry Pi setup](SERVER.md) for dependencies, SQLite configuration, and startup units.

Install PlatformIO and the packages in `requirements-dev.txt` into the same Python environment. From the workspace root, run `pio run -d firmware/cyd` to build both targets. The build validates and bundles the shared progression catalog. See [HARDWARE_SETUP.md](HARDWARE_SETUP.md) before flashing any board.

The CYD uses the Pi's synchronized HTTP clock after automatic registration, or accepts a LAN NTP synchronization. Set `CYD_NTP_SERVER` before building to change the fallback host from `cyd-world.local`. An NTP server IP works without local hostname resolution. The first valid synchronization anchors the current boot's monotonic clock. Timed activities continue if Wi-Fi drops and wait for reliable time after complete power loss.

At camp, tap **Train**, **Battle**, or **Adventure** on the left, or **Gear**, **Class**, or **Wi-Fi** on the right. Training previews the one-hour session and offers a separate **Start training** button. Wi-Fi setup uses the portal on a phone or computer. BOOT remains a fallback. A short press cycles camp choices, a one-second hold confirms, and a five-second hold opens Wi-Fi setup.

For the first solo expedition, run the updated Pi API and display against the same world service and connect the CYD to the same LAN. Once the Pi's clock is synchronized, open **Adventure**, then tap **Depart** at **Whispering Woods**. The hour-long journey includes an encounter, a short boss scene, and a return. Resolve each equipment offer on the CYD, then acknowledge the result. A CYD that was powered off can recover its expedition and reward after reconnecting.

To test drop-in play, open **Adventure** on a second CYD while the first device's expedition is active, then tap **Join party**. The Pi should show the arrival, a higher loot bonus, and a shorter ETA when the party is still traveling. Each CYD receives and acknowledges its own reward.

On reward screens, tap **Keep mine** on the left or **Use new item** on the right. After the last offer, tap **Back to camp**. BOOT also works on these screens. A touch on a dimmed display wakes it.

Build `cyd-rpg-dev` explicitly to verify equipment and evolution using the **Load test rewards** menu item. It uses an isolated `cyd-rpg-dev` save, 10-second training sessions, and skips Pi registration and OTA. It needs LAN NTP to run those timed sessions.

The world progression milestone will document administrative recovery using server-held revisions and transaction records.
