# Goblin Village workspace

Read [GAME_DESIGN.md](GAME_DESIGN.md), [IMPLEMENTATION_PLAN.md](IMPLEMENTATION_PLAN.md), and [PROJECT_STATUS.md](PROJECT_STATUS.md) before implementation. Read [ARCHITECTURE.md](ARCHITECTURE.md) before moving or adapting legacy firmware.

The M920 is authoritative for the browser Goblin Camp players, expeditions, and shared world state. Match the Pi 4 camp behavior and artwork, including the four roaming goblins with antennae, cat ears, a crown, and pink hair. Open a goblin's interaction menu when the player taps or clicks it. Keep roster order tied to stable save slots as the camp grows. Legacy CYD firmware retains its own saves. Preserve stable content identifiers and version save, content, and protocol formats independently.

Production browser access goes through Authentik at `https://goblin.shelfgoblin.dev/`. Keep the game upstream private and route both HTTP requests and the scene WebSocket through Authentik. See [DEPLOYMENT.md](DEPLOYMENT.md) for the service and release procedure.

Run the affected build and tests during each milestone. Distinguish source inspection, compiled firmware, and hands-on hardware validation in project status.
