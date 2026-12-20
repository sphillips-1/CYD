# Architecture and legacy audit

> The original Guition CYDs have moved to homelab. Their design, milestones and test results below are historical. Active hardware is [Waveshare Ant, Cat and King](HARDWARE_SETUP.md).

## Standalone LCD-2 handhelds

The camp-s3-ant and camp-s3-cat targets use LOCAL_CAMP. The loop drives a local simulation instead of starting the HTTP task. Display and SD reads share the same task and SPI instance. Wi-Fi serves optional setup and authenticated OTA. Each leader has a separate NVS namespace with two alternating checksummed records. State transitions commit before publication. Reboot restarts the current phase, with no offline clock credit. A successful boss decision saves the rescue and return phase together. Save format 1, catalog mapping 1 and card pack 1 evolve independently. The M920 remains authoritative for the browser. Neither LCD-2 syncs its tribe to a browser seat.

## Current handheld clients

PlatformIO (`firmware/cyd/platformio.ini`) selects `src/camp_client.cpp` for all three Waveshare builds. The selected build determines which tasks run. Only the browser uses the shared game service in the current configuration.

King displays Codex usage from the signed-in M920 codex-remote service over Wi-Fi and no longer starts the M920 controller task. Wi-Fi remains available for authenticated OTA. See the [device guide](HARDWARE_SETUP.md).

## Production Goblin Camp

Cloudflare Tunnel sends `goblin.shelfgoblin.dev` to the Authentik embedded proxy. Authentik admits its admins and members of `goblin-camp-users`, then forwards HTTP and WebSocket traffic to the M920's private Docker bridge at `172.18.0.1:8000`. The browser uses the public HTTPS origin for both. FastAPI checks the allowed host and browser origin. The game backend uses shared save slots, and Authentik identities determine access to those slots.

The systemd user service runs the FastAPI application under `server/raspberry-pi`. SQLite stores the authoritative world, the four camp seats, timed activities, equipment, expedition plans, and rewards. Seat revisions prevent a stale browser command from applying over newer state. Camp and expedition changes that belong to the same operation commit in one transaction.

The browser fetches the camp roster and sends actions over HTTP. It receives rendered frames and clickable regions over a same-origin WebSocket. Each connection owns its cosmetic scene state and selected view. The headless Pygame renderer and Craftpix assets come from the Pi implementation. The browser places accessible menus alongside the scene on desktop and below it on narrow screens. Synchronized host time drives activities, while the camp's lighting uses fixed EST.

The M920 browser installation uses a fresh world created during cutover. The Pi's earlier deployment and the physical CYDs have their own saves. The M920 runs with mDNS discovery disabled.

## Source and Git

The CYD task workspace started empty, with no Git metadata, remote, or firmware checkout. The connected GitHub repository `sphillips-1/CYD` reported size zero and a default branch name of `main`. A separate local `homelab-m920` repository contains several copies of `hardware/cyd-pets` in worktrees. This audit used `.cyd-ota-work` because it had source and cached build dependencies. The candidate copies shared their PlatformIO configuration and main sketch but had differing `egg.h` hashes.

The audited branch was `codex/cyd-ota` at `f76c2aa3a42bdf6c662d7d5dde142e730f70826a`. A scoped Git status showed no changes in the pet project or referenced helpers. The branch was six commits behind the local `origin/main` reference, which matched the audited firmware and helper paths. Use those audited files as the legacy reference for the firmware import.

## Firmware in the inspected worktree

- The `cyd-ant` and `cyd-cat` PlatformIO environments target Arduino on `esp32dev` using Espressif32 6.9.0. Both use TFT_eSPI 2.5.43 and WiFiManager 2.0.17. The variant flag changes the habitat and setup access point name.
- `src/main.cpp` owns display setup, egg animation, battery status, Wi-Fi, OTA servicing, and BOOT-button input. The short press toggles the screen. A five-second hold enters Wi-Fi provisioning.
- `src/egg.h` handles visual animation timing. `src/BatteryMonitor.h` provides battery and charge readings when pins are configured. The candidate leaves both pins disabled. The sketch has relative dependencies on `hardware/cyd-ota/ota.h` and `hardware/esp32-monitor/src/pet_scene.h`.
- The OTA helper uses Preferences. The pet sketch has no personal save implementation or LittleFS integration. `game.h` contains legacy battle and passive XP helpers, depends on the monitor's `experience.h`, and is outside the running sketch's include graph.
- The legacy deployment documentation describes paused pet progression and historical NVS namespaces `shelf-cat` and `shelf-ant`. Preserve those keys during firmware development and use a separate namespace for RPG state.
- Reuse the candidate's TFT initialization, small sprite rendering, nonblocking Wi-Fi portal, and PWM setup after confirming they match the selected board. Review battery ADC behavior on that board before carrying it over. Preserve OTA provisioning settings independently of gameplay saves.

## Legacy Pi and CYD boundaries

The Pi can still run the interactive `display` process with its local game API, or use `display --spectator` for a read-only view of expeditions. Physical CYDs use their firmware saves and the existing LAN expedition protocol.

- Firmware lives under `firmware/cyd`. Host tests exercise character, battle, reward, and adventure state independently of the TFT UI. Save version 5 preserves the earlier equipment and progression records and the version 4 expedition intent, receipts, and acknowledgment state.
- The Pi application under `server/raspberry-pi` uses FastAPI, SQLite, and a display-only Pygame process. The Pi advertises the API via mDNS. The CYD's background worker registers and exchanges expedition messages without blocking timers or input. The Pi display polls the public snapshot on a background thread.
- An SQLite transaction and unique index enforce the single active expedition. A persisted expedition plan provides restart-safe stages and rolls. The Pi commits the completed expedition and reward together. The CYD commits XP, items, artifacts, and the receipt serial together before sending the acknowledgment.
- Keep stable, versioned content under `shared`. Validate it on development hosts before packaging. Plan a build step that bundles only firmware-relevant data, and run catalog validation before the Pi starts serving gameplay.
- Store distinct device, owner, and adventurer identifiers. Save personal state and applied reward IDs atomically on the CYD before acknowledging a reward. Store prior results for retried mutations on the Pi. Persist local random outcomes with the activity state before exposing the outcome or allowing retries.
- Use monotonic time during a boot and synchronized epoch time for recovery across boots. An interrupted activity with no trustworthy elapsed time stays pending until synchronization.

## Compatibility and debt

The legacy sketch ties Wi-Fi, input and rendering to a single Arduino loop. Hardware definitions are inline and touch is absent. The sibling relative includes complicate extracting firmware into this workspace. Its millisecond animation timers and old XP helpers have different semantics from the approved activity system. Plan for ESP32 RAM and flash limits, sprite allocation failure, pin conflicts, calibration, asynchronous network requests, and intermittent connectivity. Establish physical board profiles before assuming that an apparently similar CYD revision has the same controller or pins.
