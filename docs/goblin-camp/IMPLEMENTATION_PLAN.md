# Goblin Village implementation plan

> The original Guition CYDs have moved to homelab. Their design, milestones and test results below are historical. Active hardware is [Waveshare Ant, Cat and King](HARDWARE_SETUP.md).

## Standalone LCD-2 milestone

Keep the local tribe playable without Wi-Fi, a server or an artwork card. Preserve authenticated OTA through every milestone. Verify both OTA slots, offline startup, card rendering, reboot recovery and physical input before adding multiplayer or new activities.

## Device acceptance

Both LCD-2 builds received living camp, care, procedural wilderness (#32) and random encounters (#36). Other Category 4 ideas remain deferred. Category 5 awaits selection. Verify the [physical checks](HARDWARE_SETUP.md#hands-on-acceptance) before recording gameplay acceptance.

King accepted authenticated OTA and acknowledged M920 usage packets with the Windows reporter stopped. Check the display, Wi-Fi recovery and battery runtime separately. King microSD remains unverified. See [verification history](PROJECT_STATUS.md).

## Current browser camp

- The M920 now hosts the [production browser camp](https://goblin.shelfgoblin.dev/) behind Authentik. The rollout started a fresh world and preserved it through the SSO cutover. The Pi renderer and Craftpix pack supply all four goblins, camp routines, class drills, and expedition scenes.
- Server tests and browser viewport checks cover the four-seat roster, training, expedition play, and desktop and mobile layouts. The production release verified the authenticated browser, anonymous access gate, private upstream, and durable world ID. See [project status](PROJECT_STATUS.md) for test evidence.
- Hands-on phone acceptance remains open. Sign in on a physical phone, tap each goblin, open and close the expedition preview, and verify recovery after reconnecting while an activity runs.

## Browser dungeon milestone

- Support overlapping raids across bosses and floors. A leader can join until the boss outcome is decided. Reserve each scout for one raid, settle each party independently, and let players switch raid views from the leader roster.

- The browser dungeon spans 13 floors and 65 bosses. The tribe progression milestone adds boss rescues, full scout formations, and casualties on retreat. Rescued goblins draw permanent cosmetic classes from pools that expand on floors 4, 7, and 10. Playtest party-size requirements and recovery after casualties across the full dungeon. Floors 4–13 reuse existing room and boss assets.
- The GitHub Actions release staged the new code against a copy of the prior world and verified the production service after restart. Signed-in browser playtesting and a save restore rehearsal remain open.

The numbered handheld phases below retain their historical acceptance criteria. See [Game design](GAME_DESIGN.md) for approved behavior and [Project status](PROJECT_STATUS.md) for evidence and remaining work.

## 1. Foundation

- Dependencies include the legacy source and its build configuration, PlatformIO and its ESP32 packages, and representative CYD hardware for physical verification.
- Establish the current source, Git provenance, dependencies, hardware assumptions, and build status. Keep candidate legacy builds isolated until the source for the new project is confirmed.
- Record the product specification, audit, architecture, and milestone criteria. Establish versioned schemas and a repeatable host test command that checks valid fixtures and rejects invalid or unsupported inputs.
- Accept the documentation and schema slice when the host suite passes. Close the baseline build and hardware checks when the source revision is confirmed, both applicable legacy firmware variants build, and display, input, and backlight behavior are observed on the intended board.

## 2. Personal adventurer

- Depends on Phase 1 and a confirmed source for device wall-clock synchronization after reboot.
- Generate one randomized Novice per device. Persist identity, attributes, equipment, XP, and the activity state. Add manual training initiation, elapsed-time completion, and acknowledgment.
- Accept when deterministic host tests prove creation invariants, class-weighted growth, XP rewards and level cap, recovery without trusted time, and exactly one reward through repeated restarts. On-device checks cover display and input, restarting a timed activity, and keeping timers independent of backlight dimming.

## 3. Battles

- Depends on the personal activity state machine and persisted outcomes.
- Add a small enemy roster, difficulty and estimated win chance, one escape attempt, and a timed D20 battle. Use the same modifiers for displayed odds and resolution.
- Accept when tests cover relative enemy levels at the boundaries, ties, both escape outcomes, reroll prevention, and XP loss bounded by the current level. Confirm battle animation and manual result acknowledgment on the CYD.

## 4. RPG progression

- Depends on persisted personal progression and reward acknowledgment. Use reward fixtures to exercise the device flow before the server produces rewards.
- Add three equipment slots and item comparison, the evolution artifact ledger, and class definitions with branching eligibility and passive effects.
- Accept when equipment choices survive restart, multiple offers resolve in order, and irreversible evolution consumes eligibility exactly once while preserving prior progression. Prove that only the current class passive applies and that undiscovered hidden classes stay hidden.

## 5. Raspberry Pi foundation

- Depends on the shared schema and protocol conventions. Prototype concurrently with personal progression where files and state models are independent.
- Run FastAPI and SQLite with explicit migrations. Add local service discovery, time retrieval, device registration, and a display-only Pygame Goblin Camp. Package automatic startup with systemd.
- Accept when a clean database initializes, registration retries preserve identities, world state survives restart, and a CYD finds the service on the LAN. Measure the camp frame rate and memory on the Pi 4 with its DSI display.

## 6. Adventures

- Depends on the Pi foundation, the CYD activity state machine, and the reward flow from Phase 4.
- Implement one repeatable destination with transactional adventure initiation, travel work, encounter opportunities tied to journey progress, fixed boss resolution, and return with pending rewards.
- Accept when concurrent initiation leaves one active adventure, the Pi restart preserves travel and the committed boss outcome, the adventurer appears on the Pi while away, and completion frees the global slot with rewards outstanding.

## 7. Multiplayer

- Depends on the solo lifecycle and persisted, retryable reward delivery.
- Add drop-in joins and update travel speed prospectively. Record encounter eligibility at resolution, freeze the boss roster atomically, and calculate individual rewards using recipient level.
- Accept when a second CYD joins mid-journey, ETA decreases, the treasure bonus increases, and both sprites appear. Tests cover mixed levels, join races with both encounters and boss resolution, durable membership through disconnects, guaranteed equipment, large-party loot bounds, late-join eligibility, and exactly-once reward application after retries.

## 8. World progression

- Depends on durable adventure results and stable adventurer and player identities.
- Add shared discoveries, achievements, character backups, and an administrative recovery procedure. Implement persisted bad-luck protection for currently eligible evolution artifacts.
- Accept when a new destination becomes available to every CYD and persists through restart and device replacement. Exercise stale backups and interrupted restores around equipment choice, evolution, and reward acknowledgment. Verify that duplicate discoveries and artifact retries do not inflate rewards or counters.

## 9. Retirement

- Depends on backed-up character revisions, durable pending rewards, and the level-50 achievement snapshot.
- Add voluntary retirement, a durable Pi receipt, transactional replacement with a fresh Novice, and automatic Hall of Legends rotation on the Pi.
- Accept when lost responses and reboots recover to one retired record and one replacement, the prior character cannot resume, shared discoveries persist, and competitive rankings use the approved frozen statistics. Test final class and equipment scoring against the retirement record.

## 10. Content and polish

- Depends on the complete progression loop and durable device and world state.
- Expand content toward the approved targets and validate definitions at build and startup. Add shared original or licensed assets, personality reactions, adventure join and return animations, and idle display rotation. Verify LAN deployment and recovery on two CYDs and one Pi.
- Accept when reproducible simulations cover thousands of lifecycles across the approved playstyles, report progression, reward and class outcomes, and demonstrate roughly 30 days to level 50 for regular play. Verify accelerated developer sessions use isolated saves and leaderboards. Record the full two-device acceptance run and Pi rendering performance.

## Milestone workflow

For each slice, record dependencies and acceptance checks, implement through normal entry points, run affected tests and builds, and update [Project status](PROJECT_STATUS.md) with results and blockers. Use seeded random sources and controllable clocks in tests. Delegate tasks with independent file ownership where appropriate. Coordinate changes to shared state and protocol contracts before implementing both sides.
