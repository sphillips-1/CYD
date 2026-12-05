# Project status

## M920 server release tracking

- The 1 XP per connected hour server update was deployed directly to the M920. It has no corresponding GitHub Actions run. Production server updates and server code rollbacks now require GitHub Actions. [Release procedure](DEPLOYMENT.md#release-and-verification)

## Cat touchscreen diagnostic

- Cat now renders in portrait with camp controls and contextual choices in the bottom strip. Both firmware builds and all 11 shared tests passed. Cat's portrait application was flashed over USB and booted successfully. Physical touch alignment in portrait remains unverified. Ant's landscape firmware is built and awaits device access.
- Moved camp actions, confirmations, and reward choices to the leftmost 80 pixels for both Ant and Cat. Both firmware builds and all 11 shared tests passed. Cat's USB flash and boot were verified. Ant's firmware is built and awaits device access. Hands-on verification of the new button layout remains open.
- Built the Cat firmware and passed all 11 shared tests. Installed the application over USB and confirmed that Cat booted and accepted the serial command to open the touch grid. Both original application slots were backed up before writing to them. [Touch test instructions](HARDWARE_SETUP.md#cat-touch-test)
- In a hands-on grid test, the user reported that only the two leftmost columns appeared to register taps in the correct location. Taps in the affected area registered elsewhere. The two columns span approximately the leftmost 80 pixels in 320 × 240 landscape mode. Whether misplaced taps can trigger controls in that strip remains unverified.

## M920 browser camp

- The Raspberry Pi 4's attached 7-inch DSI touchscreen was reported broken on 2026-12-04, prompting the move to the M920 browser camp. The report concerned the Pi display. In the earlier two-device bench run, both Ant and Cat completed the same expedition and received rewards. Their current hardware condition is unverified.
- Cat was the CYD with unreliable touch input during TamaPoke testing. Its controller responded, but quick taps could report incorrect coordinates or go undetected. The diagnostics did not establish a hardware failure. [Cat touch diagnostic](https://github.com/sphillips-1/homelab-m920/actions/runs/46278813773)

- Authentik SSO went live on 2026-12-04. All 49 server tests passed, and the signed-in browser loaded all four goblins and the rendered scene. Anonymous page, API, and WebSocket requests redirected to Authentik. The live world ID survived the cutover and the old LAN endpoint was unreachable. [Production deployment run 133](https://github.com/sphillips-1/homelab-m920/actions/runs/47412292352)

- The M920 browser uses the Pi 4 renderer and its Craftpix pack. All four goblins appear in save-slot order with black antennae, black cat ears, a crown, and pink hair. The Pi renderer supplies the idle routines, class drills, training countdowns, result markers, expedition scenes and previews, and fixed EST night and blackout schedule. The player can open a goblin's menu from its sprite or the roster. Desktop places controls alongside the clearing and narrow screens stack them below it.
- Deployed the Pi renderer and art on 2026-12-04. Python byte-compilation and JavaScript syntax checks passed. Browser checks against isolated saves covered desktop and mobile layouts, the fourth goblin's training, expedition departure and joining, and switching between the expedition and camp views. Physical phone testing remains open. No CYD firmware build was required.
- The M920 started with a fresh world and preserved it through the art and SSO updates. The systemd user service is enabled, the game listens on the private Docker bridge, and mDNS discovery is disabled. The temporary preview was stopped.

## Waveshare ESP32-S3 bench identification

- On 2026-12-03, Windows USB enumeration and a read-only flash ID probe confirmed the chip, flash size, and PSRAM configuration documented in [Hardware verification](HARDWARE_SETUP.md#waveshare-esp32-s3-bench-board). Exact board SKU and peripheral validation remain pending. This documentation update required no firmware build or flash.

## Camp prompt indicator

- A yellow question mark follows goblins with a pending result or evolution confirmation and clears when they return to ordinary camp activity.
- Python byte-compilation and 15 targeted headless display tests passed on Windows. No CYD firmware build was required.
- Deployed to the Pi 4 on 2026-12-02. On-device byte-compilation and both headless checks for the prompt indicator and training timer passed. Seven health checks over 30 seconds showed zero automatic display restarts, the same API process, and the same world ID. Hands-on DSI display validation remains open.

## Camp actions and expedition loot

- Removed standalone battles from Goblin Camp. Expedition returns automatically equip strict upgrades and show the equipped items in the result. Other equipment drops are discarded. Class artifacts prompt for input, and evolution still requires confirmation.
- Python byte-compilation, 22 Pi gameplay and headless display tests, and 11 shared tests passed on Windows. The full Pi suite stalled in HTTP integration tests. No CYD firmware build was required. Pi deployment and hands-on validation remain pending.

## Camp sprites on expeditions

- The expedition preview and full view now select camp goblin artwork by saved adventurer ID. The antennae, cat ears, and chief sprites follow their goblins regardless of join order.
- Python byte-compilation and 21 headless display tests passed on Windows. A check using the Craftpix pack verified all three sprites during travel, the boss scene, and return. The full Pi suite stalled in HTTP integration tests. No CYD firmware build was required.
- Deployed to the Pi 4 by its LAN address on 2026-12-02. On-device byte-compilation and 14 targeted display tests passed. A headless render using the installed Craftpix pack confirmed the original three goblins during travel, the boss scene, and return. All seven health checks passed over 30 seconds with zero automatic display restarts and the same world API process. Hands-on display validation remains open.
- The full on-device suite passed 44 of 46 tests after deployment. Both remaining gameplay failures also reproduced against the pre-deployment files. The sprite regression failed before the patch and passed with it.

## Forward-facing camp goblins

- Camp goblins use front-facing sprites while walking, eating, and resting. Cooking, training, and scuffles use side profiles.
- Python byte-compilation and all 12 headless display tests passed on Windows, including a check that each camp slot uses front-facing walk frames. No CYD firmware build was required.
- Deployed to the Pi 4 on 2026-12-02 after on-device byte-compilation. All seven health checks passed over 30 seconds with zero automatic display restarts and the same world API process and world ID. Hands-on display validation remains open.

## Black camp antennae

- The first Craftpix goblin now has solid black antennae. Python byte-compilation and 12 display and camp-render tests passed on Windows. A headless pixel check verified black antennae in all four directions.
- Deployed to the Pi 4 on 2026-12-02. On-device byte-compilation passed, and a headless check verified black antenna tips in all 56 idle and walk frames from the installed sprite pack. Seven health checks over 30 seconds confirmed zero automatic display restarts and the same world API process and world ID. Physical display validation remains open.

## Expedition loot sprites

- Removed equipment overlays from the camp display on 2026-12-02. Loot, equipped bonuses, and equipment menus remain active. All 43 staged Pi tests passed, including a pixel comparison across equipment loadouts. The live display passed four health checks with zero automatic restarts, and the API stayed up. Physical display validation remains open.
- Runner's Vest and Ember Mail now use side-view shapes fitted inside the animated torso silhouette. A headless check covered both directions and all idle and walk frames for the four goblins. All 43 Pi tests passed, and the deployed display passed four health checks with zero automatic restarts. Hands-on DSI validation remains open.
- Added Ember Mail and Wayfinder artwork. All six non-starter equipment items now have overlays, including every configured Whispering Woods equipment drop. The reward pools are unchanged.
- Python byte-compilation and all 43 staged Pi tests passed. The new test checks each equipment overlay in all four directions. The updated display was deployed on 2026-12-02 and passed four health checks with zero automatic restarts. The API stayed up. Hands-on DSI validation remains open.
- The four Craftpix goblins are live in the Pi camp. The camp display uses equipped item IDs to draw the Iron Sabre, Runner's Vest, Tinker Band, and Watchman's Pike. Loot appears after equipping it through the existing reward menu.
- Python byte-compilation and all 42 tests passed in a staging copy on the Pi. A headless render exercised each equipment overlay across idle and walk frames and verified that all four seat menus open.
- Deployed on 2026-12-02. Seven health checks over 30 seconds confirmed the same world ID and roster, equipment data for all four seats, and zero display restarts. Hands-on DSI validation remains open. No CYD firmware build was required.

## Craftpix camp sprite trial

- The playable display can load the extracted Craftpix pack with `--goblin-sprite-pack`. The first two save slots use male sprites with antennae and black cat ears with pink interiors, respectively. The third uses the chief and the fourth uses the pink-haired female. All four use animated idle and four-direction walk frames.
- A headless render verified the two accessories across every idle and walk frame in all four directions. Python byte-compilation and 15 display tests passed on Windows.
- Windows Python byte-compilation, 15 display tests, and a headless render with the supplied pack passed. The render check loaded all 24 animation clips and opened all four seat menus. The full suite stalled in HTTP integration tests and was stopped. The trial is local and has no Pi hardware validation or CYD firmware changes.

## Unique camp goblin names

- New camp saves draw names from unused combinations. On startup, the earliest save slot keeps a duplicate name and later slots receive unused names. Active expedition rosters reflect the repaired names.
- Python byte-compilation, an isolated SQLite check, and all 42 tests in a staging copy on the Pi passed. Coverage included fresh names, case-insensitive duplicate repair, preservation of saved progress, active expedition names, and restart stability. No CYD firmware build was required.
- Deployed on 2026-12-02. The second slot kept Rowanbrook and the fourth became Bramsong. The world ID was preserved across the API restart. The API and camp display passed seven health checks over 30 seconds, with a synchronized clock and zero display restarts. Hands-on display and touch validation remain open.

## Camp nighttime and overnight blackout

- Nighttime lighting starts at 7 p.m. EST. The display renders black at 9 p.m. and returns to daylight at 7 a.m. The schedule uses fixed UTC−5, and the world service continues to process activities overnight.
- Deployed the 7 a.m. wake time on 2026-12-03. Pi byte-compilation and on-device schedule checks passed. The camp display restarted successfully and the world service kept running. Of 47 host tests, 46 passed, including the display schedule tests. One expedition test hit a Windows SQLite file-lock error during temporary directory cleanup.
- Python byte-compilation and all 41 Pi host tests passed. Headless tests covered the schedule boundaries in winter and summer, the nighttime palette, ignored input during blackout, and automatic morning wake.
- Confirmed the update was already deployed to the Pi on 2026-12-02. On-device checks passed at all three schedule boundaries. Both services were active, the world clock reported synchronization, and the camp service reported zero automatic restarts. Hands-on DSI validation remains open.

## Expedition preview in Goblin Camp

- Goblins now leave camp while on an expedition and return to their original save slots. Python byte-compilation and all 41 Pi host tests passed. The targeted fix was deployed and verified with a headless Pi render using the live roster and simulated departure and return states. All seven health checks passed over 30 seconds with zero automatic display restarts and the world API process staying up.
- Active expeditions appear in a live preview in the top-right corner. Tap or click it to open the full expedition, then use the lower-right Camp preview to return. The display returns to camp when the expedition ends.
- Python byte-compilation and all 38 Pi host tests passed. Headless rendering covered preview animation, both view switches, camp selection, and automatic return on completion.
- Deployed to the Pi 4 on 2026-12-02. On-device byte-compilation and a headless render with the live camp roster verified the preview and its absence when idle. All seven health checks passed over 30 seconds. The display had zero automatic restarts, the world API process stayed up, and the world ID was preserved. Physical DSI touch validation remains open.

## Black cat ears

- Recolored the cat goblin's outer ears black and kept the pink interiors. Python byte-compilation, 12 display and animation tests, and a headless pixel check passed.
- Deployed the artwork to the Pi 4 on 2026-12-01. The Pi's headless render confirmed the colors. All seven health checks passed over 30 seconds, with zero automatic display restarts and the world API process staying up. Physical DSI display validation remains open.

## Camp idle activities

- Goblins brush their teeth and let out a green puff before dozing. Two nearby walking goblins sometimes stop for a brief cartoon scuffle. Opening either goblin's menu ends the scuffle. These animations have no gameplay effects.
- Python byte-compilation and all 42 Pi host tests passed. Deployed to the Pi on 2026-12-02 and verified all three animations in a headless render. All seven health checks passed over 30 seconds with zero automatic display restarts and a stable world API process. Hands-on DSI validation remains open.
- Goblins cook at the campfire, carry their food to one of two spots elsewhere in camp, eat it, then rest. Python byte-compilation and all 37 Pi host tests passed. The deployed Pi's headless render verified the sequence for all four goblins. An SSH disconnect interrupted the first monitoring window. After reconnecting, the deployed file matched the tested version and all seven health checks passed over 30 seconds with zero automatic display restarts.
- Camp goblins walk between nearby spots and pause to stir a steaming pot, take bites, or sit and doze. The routines are cosmetic. Training still takes over in place, and goblins can open their seat's interaction menu during idle actions.
- Python byte-compilation and all 37 Pi host tests passed. Headless tests covered idle pauses, training in place, and seat-scoped menus. No CYD firmware build was required.
- Deployed the display update to the Pi 4 on 2026-12-01. Byte-compilation and a headless render using the live roster passed on the Pi. All seven health checks passed over 30 seconds. The display had zero automatic restarts, the world API stayed up through the rollout, and the world ID was preserved. Hands-on DSI display and touch validation remain open.

## Overhead training countdown

- Training goblins display the Pi's countdown above their heads. The confirmation menu closes when training starts, and the goblin becomes selectable again when its result is ready.
- Python byte-compilation and all 36 Pi host tests passed, including the rendered camp test for countdown updates, disabled selection, and result selection. This display change has not been deployed or tested on physical Pi hardware. No CYD firmware build was required.

## Pink-haired fourth goblin

- Added bright pink pigtails with gold ties. Python byte-compilation and all 37 Pi host tests passed. Deployed the sprite to the Pi 4 on 2026-12-01 and verified both pigtails on the fourth save slot in a headless render using the live API. The camp display stayed active with zero automatic restarts during 30 seconds of monitoring, and the world API answered all three checks. Hands-on display verification remains open.

- Redrew the pink hair with three lifted, right-swept tufts based on the original concept. Python byte-compilation and all 36 Pi host tests passed. Deployed the asset and verified the revised render on the Pi, healthy services, and zero automatic camp display restarts during the rollout check.

- The fourth saved goblin roams camp with bright pink, swept hair. Its interaction menu uses the existing fourth slot and the roster keeps its save-slot order.
- Refined the fourth goblin with a rounded side-swept fringe, a longer side lock, small lashes, and rosy cheeks. Python byte-compilation and all 36 Pi host tests passed. Deployed the sprite asset and verified a headless render on the Pi, a healthy API, and zero automatic camp display restarts during the rollout check.
- Python byte-compilation and all 36 Pi host tests passed. Headless Pygame coverage verified four distinct sprites, roaming, and menu routing to each slot.
- Deployed the display update to the Pi 4 on 2026-12-01. On-device byte-compilation and a headless render using the live camp API verified pink hair, roaming, and the fourth-slot menu. The display stayed active with zero automatic restarts during 30 seconds of monitoring, and the world API answered every check. Physical DSI display and touch validation remain open.

## Goblin Village rename

- Renamed the project in the documentation, Raspberry Pi display titles, API documentation title, CLI help, and desktop launcher. Goblin Camp is the in-game location.
- Python byte-compilation, all 36 Pi host tests, and all 11 shared tests passed. The rename was verified on the host.

## Class-specific training

- Training stops the goblin's walking clock and plays its current class drill at that spot. Other goblins keep roaming, and the selected goblin's menu shows the drill and remaining time.
- Python byte-compilation and all 36 Pi host tests passed. Deployed the display on 2026-12-01 and rendered all seven drills headlessly on the Pi. The fullscreen service restarted successfully and the world service stayed active. Physical DSI validation remains open.

## Historical Pi three-goblin roster

- The Pi build at this milestone showed the first three save slots for antennae, cat ears, and crown. The fourth save and API slot remained available. Walking paths spaced goblins by the visible roster size.
- Python byte-compilation and all 35 Pi host tests passed. A host render confirmed the three silhouettes. Physical Pi 4 display and touch validation remain open.
- Deployed to the Pi 4 on 2026-12-01. The world API and fullscreen camp service were active after restart, the world ID was preserved, and the Pi clock reported synchronization. An on-device headless render against the live API verified all three goblins and their menus. Hands-on DSI touch and performance checks remain open.

## Roaming goblins and interaction menus

- The four goblins now roam one undivided camp. Touch or click a goblin to open its menu and highlight it while it keeps walking. The menu sends actions to the selected seat and shows that seat's activity status and rewards.
- Python byte-compilation and all 35 Pi host tests passed. A rendered host preview verified that the menu and all four sprites remain visible together. Physical Pi 4 DSI touch and performance checks remain open.

## Pi 4 playable Goblin Camp

- The Pi display now opens one playable camp with four persistent goblins, one per quarter. Touch and mouse controls are scoped to the seat. Each goblin starts as a fresh Novice, with independent training, battles, XP, equipment choices, and class evolution. Expedition participants stay visible at camp while their quarters show the expedition timer and result.
- The Pi shares the existing expedition engine and content IDs with legacy CYDs. Seat saves and expedition changes commit in the same SQLite transaction. Physical CYD saves remain on their devices.
- Python byte-compilation succeeded. All 35 Pi host tests and 11 shared contract tests passed. Host validation included a rendered camp preview, quadrant hit targets, training across a restart, and two local seats joining an expedition and recovering its rewards across a restart.
- Deployment and hands-on Pi 4 DSI touch, fullscreen, and performance checks remain open. This milestone did not require an ESP32 firmware build.

## Phase 1

- Preserved the approved specification verbatim and established the ten-milestone implementation plan.
- Audited candidate legacy source from `homelab-m920`, branch `codex/cyd-ota`, at `f76c2aa3a42bdf6c662d7d5dde142e730f70826a`. A scoped Git status showed no changes in the candidate pet source and referenced helpers.
- Added a starter catalog, two versioned JSON schemas, a content validator and host tests. The CLI validated the starter catalog and all six tests passed on Python 3.11.
- Built both legacy environments from an isolated source copy using PlatformIO Core 6.1.19 and Espressif32 6.9.0. Both reported 15.4% static RAM and 71.8% of the application flash partition. TFT_eSPI warned that `TOUCH_CS` is undefined. PlatformIO replaced its cached SCons 4.41101.0 with the platform's required 4.40801.0.
- The workspace remains without Git metadata. The audited legacy firmware and helper paths match the local `origin/main` reference in the source repository.
- Physical verification is pending. No boards were flashed or tested. The exact CYD board revision, touch controller and pinout, PWM behavior, and Pi display configuration require physical confirmation.

## Phase 2

- Implemented a training prototype in `firmware/cyd` using the audited PlatformIO profiles, OTA helper, Wi-Fi setup, and camp renderer. It generates a randomized Novice and saves identity, attributes, starter equipment, progress, and activity state in a dedicated NVS namespace.
- Training starts deliberately and awards XP once. Completion and the pending result share one saved record. A saved seed makes pending growth deterministic across restarts. The validated shared catalog supplies duration and reward options, XP thresholds, and Novice growth weights.
- Added LAN NTP configuration, monotonic timers during uptime, and deferred resolution after power loss until time synchronizes. The BOOT button provides training selection, confirmation, and acknowledgment for the prototype.
- Verified both firmware builds (`cyd-ant` and `cyd-cat`), each at 15.5% static RAM and 73.4% of the application flash partition. The expected `TOUCH_CS` warning remains. The starter catalog validator, six Python contract tests, and deterministic host C++ gameplay tests passed. The C++ tests cover identity creation, training gates, replay after loading a saved record, growth distribution, and the level cap.
- Physical verification remains open. Priorities are display and BOOT behavior, actual touch controller wiring and calibration, LAN clock availability, backlight dimming, and retention after power loss at each training transition. A configurable brightness UI and touchscreen controls remain pending.

See [deployment](DEPLOYMENT.md) for configuration and bench controls.

## Phase 3. Regular battles

- Added three enemy types, relative-level selection, visible D20 odds, and a single escape attempt. The chosen enemy, difficulty, rolls, and rewards are saved before the player acts. Battles and retreats advance on the same recovery clock as training.
- Native tests passed for level boundaries, exact D20 ties, both escape outcomes, battle replay after save restoration, and XP loss limited to the current level's progress.

## Phase 4. Equipment and evolution

- Added three equipment slots, side-by-side comparisons, sequential offers, an artifact ledger, and irreversible branching evolution. The current class supplies future growth weights and replaces its prior passive. Regular battle and training consume the applicable bonuses.
- The combined version 3 save migrates both earlier layouts. Host tests passed for migration, reward replay, offer order and resolution, class eligibility, hidden paths, and preservation of base attributes through evolution.
- The dedicated developer build uses an isolated save for test rewards. Production rewards depend on the future adventure flow.
- The production Ant and Cat firmware builds and the isolated RPG developer build passed. The two production builds reported about 15.8% static RAM and 76.9% of the application flash partition. Four native C++ suites and eleven shared Python tests passed.

## Phase 5. Pi world foundation

- Added the Pi API, persistent SQLite world and registration receipts, mDNS, synchronized time endpoint, display-only Goblin Camp, and startup units. The CYD discovers the API and registers in a background task.
- Ten Pi host tests passed. Local HTTP and mDNS smoke checks passed, including an HTTP/1.0 registration reply. Registration and clock replies matched the shared schemas, and the same request returned the same receipt after SQLite reopened. Dependencies resolved for Linux ARM64 with Python 3.11.
- On-device verification remains open for CYD controls and save recovery, device-to-Pi LAN discovery and registration, Pi boot startup, and memory and rendering performance with the DSI display.

## Phase 6. Solo expeditions

- Whispering Woods runs through an hour of travel, a randomized encounter, the Briar Sentinel boss, and a return. The Pi persists the planned stages and rolls, keeps one active expedition, and releases the slot when the durable reward is ready. Both successful and rejected start requests have durable receipts.
- The CYD saves departure intent before sending the request. It locks local activities while away and commits XP, equipment offers, artifacts, and the reward serial together on return. Equipment choices are presented in order. The acknowledgment request is retried until the Pi confirms it.
- The Pi display shows parallax travel, encounter, boss, victory or retreat, and camp scenes. The display has no gameplay controls.
- Ant, Cat, and developer CYD builds passed, along with five native C++ suites, eleven shared Python tests, and twenty-one Pi host tests. Tests covered simultaneous starts, a delayed duplicate of the losing request, SQLite reopen through boss resolution, guaranteed equipment on defeat, v1 database and v3 character migration, and reward acknowledgment replay. A live loopback run drove the display through camp, journey, boss, return, and camp.
- Physical CYD-to-Pi testing remains open, including power loss and Wi-Fi interruptions during an expedition and DSI performance. Phase 7 adds drop-in joining and party scaling.

## Phase 7. Drop-in multiplayer

- CYDs can join an active expedition while its boss result is unresolved. The CYD persists the exact join intent before sending it. A retry recovers the same membership and local save version 5 preserves in-flight Phase 6 adventures.
- The Pi applies travel acceleration to remaining work, freezes the combat roster when it resolves the boss, and delivers private rewards per participant. Late joins preserve encounter eligibility, and each participant receives level-appropriate equipment.
- The Pi display animates arrivals and shows the party count, levels, ETA, and loot bonus.
- Ant, Cat, and RPG developer builds passed, along with all five native suites and 30 Pi host tests. Tests covered simultaneous joins, the encounter and boss boundaries, mixed-level rewards, compact firmware responses, and recovery after a restart. Physical two-CYD verification and DSI testing remain open.
- A live loopback run rendered a mixed-level party from the Pi API and verified that joining reduced the ETA and raised the loot multiplier.
- The two-device bench run confirmed Cat joined Ant's active Whispering Woods expedition over Wi-Fi. The Pi reported both appearance variants and a 1.25× loot multiplier. Both CYDs received their rewards, and the Pi recorded both acknowledgments.

## Phase 8. World progression

- Added a world achievements API backed by the completed expedition records. It reports completed expeditions, bosses defeated, largest party, total expedition time, and first boss defeats. Retries and restarts reuse the same source records.
- Added per-adventurer artifact bad-luck protection. Eligible misses persist with reward creation and reset when an artifact drops. Expeditions that were already active retain their original loot rules.
- All 31 Pi host tests passed, including restart and reward replay checks for artifact protection. Destination unlocks and character backups and recovery are still ahead. The artifact change has not been deployed.
