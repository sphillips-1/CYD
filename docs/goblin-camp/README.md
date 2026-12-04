# Goblin Village

Goblin Village is an idle fantasy RPG. The M920 hosts the persistent shared world and serves [Goblin Camp](https://goblin.shelfgoblin.dev/) to desktop and mobile browsers. Sign in with Authentik. Access is available to Authentik admins and members of `goblin-camp-users`.

Tap or click a roaming goblin, or choose it in the roster, to open its menu. The four shared save slots appear in order with black antennae, black cat ears, a crown, and pink hair. Choose **Train** to preview and confirm a one-hour session, **Expedition** to depart for Whispering Woods, or **Join party** when an existing expedition permits it. Tap the expedition preview to follow the party and the **Camp** preview to return.

The browser goes dark from 9 p.m. to 7 a.m. EST (UTC−5 year-round). Activities and expeditions continue on the M920. Legacy ESP32 CYDs keep their own adventurer saves and can use a separate legacy Pi world.

- [Approved game design](GAME_DESIGN.md)
- [Legacy audit and target architecture](ARCHITECTURE.md)
- [Implementation roadmap](IMPLEMENTATION_PLAN.md)
- [Verification status](PROJECT_STATUS.md)
- [Production deployment, access, and recovery](DEPLOYMENT.md)

The build commands and source paths below refer to the Goblin Village development workspace.

Run the shared catalog and protocol checks from the workspace root. With Windows PowerShell and Python 3.11:

```powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements-dev.txt
.\.venv\Scripts\python.exe -m shared.validate_content
.\.venv\Scripts\python.exe -m unittest discover -s tests -v
```

On Linux, use `.venv/bin/python` for the last three commands.

[Build and configure the CYD firmware](DEPLOYMENT.md). After a firmware build creates the generated headers, compile and run the C++ gameplay tests with a host compiler. Substitute `battle_test`, `rpg_test`, `character_save_test`, or `adventure_test` to run the other suites:

```sh
c++ -std=c++11 -I firmware/cyd/include -I firmware/cyd/.pio/build/cyd-ant/generated tests/adventurer_test.cpp -o firmware/cyd/.pio/adventurer_test
./firmware/cyd/.pio/adventurer_test
```

[Run the browser locally or start the legacy Pi display](SERVER.md).
