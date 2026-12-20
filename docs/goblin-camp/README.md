# Goblin Village

[Workspace rules](WORKSPACE.md) · [Server](SERVER.md) · [Protocols](PROTOCOL.md) · [Decisions](DECISIONS.md) · [Balancing](BALANCING.md)

Source paths and build commands refer to the separate Goblin Village development workspace.

## Standalone Cat and Ant

The Waveshare LCD-2 targets run independent local camps. See [setup and OTA](HARDWARE_SETUP.md#standalone-waveshare-esp32-s3-touch-lcd-2). The M920 hosts the shared browser world.

In the Goblin Village development workspace, build with `pio run -d firmware/cyd -e camp-s3-ant -e camp-s3-cat`. The local catalog is checked in. Regenerate it with `python firmware/cyd/generate_local.py` when dungeon content changes.

Run `c++ -std=c++11 -I firmware/cyd/include tests/local_tribe_test.cpp -o localtest` and execute the resulting test program. After building both images, run `python tests/check_local_release.py path/to/GoblinCamp` against a staged v1 card directory to check assets, OTA support and image sizes.


**Waveshare devices** · [Identify the board](HARDWARE_SETUP.md) · [King usage monitor](HARDWARE_SETUP.md#waveshare-king-146) · [Verification](PROJECT_STATUS.md)

Rowanvale shows remaining five-hour and weekly Codex allowances over Wi-Fi. The M920 supplies both readings even when the Windows PC is off. Browser seat 3 remains the royal admin character. The original Guition CYDs belong to homelab.

## Browser camp

Goblin Village is an idle fantasy RPG. The M920 hosts the persistent shared world and serves [Goblin Camp](https://goblin.shelfgoblin.dev/) to desktop and mobile browsers. Sign in with Authentik. Access is available to Authentik admins and members of `goblin-camp-users`.

Tap or click a roaming goblin, or choose it in the roster, to open its menu. The four shared save slots appear in order with black antennae, black cat ears, a crown, and pink hair. Choose **Train** to preview and confirm a one-hour session or **Join party** when an existing expedition permits it. Tap the expedition preview to follow the party and the **Camp** preview to return.

In the dungeon build, choose **Expedition**, an unlocked floor, and a remaining boss. The expedition ends when the party defeats that boss. One boss per floor carries a key that opens the next floor for later expeditions. You can return to unlocked floors for the other bosses and their evolution items.

The browser goes dark from 9 p.m. to 7 a.m. EST (UTC−5 year-round). Activities and expeditions continue on the M920.

- [Approved game design](GAME_DESIGN.md)
- [Legacy audit and target architecture](ARCHITECTURE.md)
- [Implementation roadmap](IMPLEMENTATION_PLAN.md)
- [Verification status](PROJECT_STATUS.md)
- [Production deployment, access, and recovery](DEPLOYMENT.md)

Run the shared catalog and protocol checks from the workspace root. With Windows PowerShell and Python 3.11:

```powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements-dev.txt
.\.venv\Scripts\python.exe -m shared.validate_content
.\.venv\Scripts\python.exe -m unittest discover -s tests -v
```

On Linux, use `.venv/bin/python` for the last three commands.

Build all three Waveshare images with `pio run -d firmware/cyd`. The directory name is retained for existing tools.

Run the browser locally or start the legacy Pi display (`server/raspberry-pi/README.md`).

For historical host gameplay tests, generate headers with `python firmware/cyd/generate_content.py .pio/host-generated` and `python firmware/cyd/generate_rpg.py .pio/host-generated/rpg_content.h`. Include `firmware/cyd/include` and `.pio/host-generated` when compiling the tests.
