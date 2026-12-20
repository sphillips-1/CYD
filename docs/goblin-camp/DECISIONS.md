# Decisions

> The original Guition CYDs have moved to homelab. Their design, milestones and test results below are historical. Active hardware is [Waveshare Ant, Cat and King](HARDWARE_SETUP.md).

## Handheld ownership

Keep three independent sources of state. The M920 game service owns the browser roster and expeditions. Ant and Cat each own a local tribe in NVS. King receives usage readings from Codex Remote and has no active game controls. Preserve the [board-specific builds](HARDWARE_SETUP.md), save keys and browser seat assignments across firmware changes.

## Production browser camp

- Host the authoritative camp on the M920 and keep the earlier Pi world separate. Start the M920 with a fresh database. Preserve that save through subsequent releases.
- Reuse the native Pi renderer, Craftpix artwork, four stable seats, and fixed EST schedule. Keep browser controls responsive while drawing the same camp and expedition scenes.
- Use the embedded Authentik proxy and Cloudflare Tunnel for the production URL. Grant access through Authentik admins and `goblin-camp-users`. Signed-in players interact with the shared camp slots.
- Bind the M920 service to the private Docker bridge, check the public HTTPS origin for browser traffic, and disable mDNS for the production browser world.

## Historical decisions

- Use the existing ESP32 stack as the compatibility baseline pending physical checks.
- Keep the attached design verbatim and track execution against the separate milestone plan.
- Begin with a narrow starter content catalog and synchronized time response. Version the catalog format, catalog data and wire format separately.
- Keep validation on the Python host in Phase 1. Introduce firmware packaging and server startup validation alongside their first runtime consumers.
- Use the legacy firmware at `homelab-m920` revision `f76c2aa3` as the reuse reference. Build verification uses a temporary copy. Import board and UI helpers with the first firmware slice.
- The training prototype reuses the PlatformIO display profiles, scene renderer, OTA provisioning, and Wi-Fi portal from that revision. BOOT provides prototype controls while touchscreen wiring is being verified.
- Store each personal transition as one Preferences blob under `cyd-rpg/state-v1`. The blob uses the ESP32 firmware's v1 record layout. Future layouts require an explicit migration. Training start stores the growth seed and base reward, and completion stores progression and the pending result together. This lets a restarted completion reproduce growth without paying XP again.
- Anchor the running clock to the first valid LAN NTP synchronization after boot and advance it with monotonic uptime. A subsequent Wi-Fi outage leaves the current boot's timer running.
- Extend the first valid clock source to include the bound Pi's synchronized HTTP clock. Pin the world ID after registration. Leave a fresh CYD unbound when more than one compatible Pi world responds.
- Save the encounter's enemy and hidden rolls before showing Fight or Escape. Save the resolved result and progression together when the timer ends.
- Migrate legacy personal records into one version 3 blob with battle and RPG state. Use a separate developer namespace for reward fixtures and accelerated training.
- Track equipment offers in reward order and discard the unchosen item after each decision. Store artifact use and class history in the same save transaction as evolution.
- Run the Pi API and Pygame display as separate processes. SQLite owns world identity, destination discoveries, and registration receipts.
