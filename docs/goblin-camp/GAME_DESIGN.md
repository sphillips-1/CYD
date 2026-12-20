# Goblin Village — Master Implementation Specification

> The original Guition CYDs have moved to homelab. Their design, milestones and test results below are historical. Active hardware is [Waveshare Ant, Cat and King](HARDWARE_SETUP.md).

## Standalone Cat and Ant

The landscape clearing uses **Goblin Camp art by MutterPixel Studio**. The leader starts with a skull tent and cooking pot. The first two rescues add side tents. At tribe sizes 5, 7, 9 and 12 the camp gains a weapon rack, drying rack, drum and totem. KayKit scenery remains in expeditions.

To repack the art, extract the user-supplied `goblin_camp.7z` locally and run `python firmware/cyd/bake_camp.py <path-to-goblin_camp>` with Pillow. Keep the source PNGs and intermediate art data private. Distribute the artwork only as part of the game per the archive's README.

Each LCD-2 has one permanent leader and independent scout slots. Expedition automatically picks the strongest eligible missing boss with deeper floors winning ties. Tribe lists rescued scouts in stable order. Retreat before victory loses the last active scout. The browser King challenge and shared raid joining require other players and are excluded from the standalone loop.

### Living camp and care

Rescued scouts wander the clearing. The care menu offers **Pet**, **Berry**, **Soup** and **Back**. Sleep happens automatically. Sleeping goblins keep their normal proportions. When the leader flips upside down, speech moves to the opposite edge and rotates with the leader. Return the board upright to bring the leader back to the ground.

### Wilderness on standalone Cat and Ant

Each outbound journey opens on a generated forest, cave, swamp or ruin. Watch for Investigate to uncover a two-second shortcut. A traveling merchant, stranded goblin, glowing beast or trap offers two responses. The left response saves two seconds. The right saves one or three. Waiting passes the encounter without penalty. Retreat keeps its usual scout cost.

The wilderness uses the first three quarters of the original travel clock. The final approach, battle and return use the existing card scenes when available. Rebooting during travel regenerates the same route from the saved revision, leader and target. The phase restarts with its choices and shortcuts reset.

## Browser dungeon

### Challenge King

The browser characters Ant and Cat can challenge the Goblin King at camp. Each challenger counts as one plus their currently rescued scouts, including those away on a raid. The larger tribe wins immediately. Equal sizes draw. Neither side loses goblins or earns loot.

The server reserves adjustments for the authenticated King controller. The current Rowanvale monitor cannot issue this action. The historical controller could adjust the royal tribe, one goblin per tap. The total includes the King and ranges from one to the leader plus all possible scouts. It starts at one plus the King’s current rescue count until first adjusted. The setting is independent of the shared scout roster. The King finishes any existing raid and cannot start or join another.


On Ant or Cat running [Camp firmware](HARDWARE_SETUP.md), tapping Expedition joins the oldest raid whose boss outcome is still undecided. If none is open, Expedition sends the leader and all scouts at camp to the unbeaten, unoccupied encounter with the highest requirement they can meet. Ties favor the deeper floor. If no encounter qualifies, the controller hides Expedition. Browser players retain manual selection and raid joining.

Goblin Camp sits above a 13-floor dungeon. Each floor has a distinct theme and five bosses. Floor 1 opens from camp. In the browser, tribe size replaces XP and levels as the main form of progression.

Any leader at camp can start an expedition to an available boss or join an active raid before its outcome is decided. Parties can raid different bosses or floors at the same time. A new party takes the scouts at camp by default. When the camp has extra scouts, the player can send only the number needed for the boss and save the rest for another party. Each goblin can belong to one active party. The expedition party’s headcount determines how quickly it travels, which floors it can enter, and whether it wins. Every boss shows the minimum party size needed for victory. Floor 1 opens with a solo leader. Each deeper floor requires three more goblins than the one above it. There are no class evolutions, XP, equipment bonuses, or combat rolls in Browser Camp.

Winning rescues the boss’s scout. A scout roams camp between expeditions and keeps its save slot across departures and returns. A failed fight or voluntary retreat costs the last scout in the departing roster. If losing a scout puts a floor out of reach, the tribe can rebuild on earlier floors. Fight a missing scout’s boss to bring that scout home. All four original goblins retain their save slots. The King in slot 3 is an admin character.

A rescued goblin gets one random Tiny RPG Goblin Edition class from the classes available on its rescue floor. Deeper floors add classes to the pool. The class stays with the goblin after a retreat and rematch and determines appearance. Each goblin contributes equally to the expedition headcount.

For the 24-goblin display test, rescues fill up to 20 scout roaming spots alongside the four leaders. When more scouts are home, one spot changes occupants every six seconds so every scout gets time in the clearing. Select a scout by tapping it in the clearing. The roster lists the four leaders in save-slot order and shows how many current scouts each leader rescued. Each scout counts once for the leader who started the most recent successful rescue, even if others joined. Lost scouts stop counting until rescued again. All leaders still share the scout pool.

| First floor | Classes added to the rescue pool |
|---|---|
| 1 | Archer, Orc, Soldier, Swordsman, Skeleton |
| 4 | Priest, Lancer, Skeleton Archer, Wizard |
| 7 | Armored Axeman, Knight, Armored Orc, Greatsword Skeleton |
| 10 | Armored Skeleton, Elite Orc, Knight Templar, Necromancer, Orc Rider |

The first three floors use KayKit Dungeon geometry and furnishings. Bosses use animated Tiny RPG Character Asset Pack 02 sprites. Cratebreaker uses Minotaur, Wickwhistle uses Warlock, and Clinker uses Flame Golem. Keep the four camp goblins recognizable in expedition scenes. [KayKit Dungeon Pack](https://kaylousberg.itch.io/kaykit-dungeon-pack)

### Floor 1 — The Bone Pantry

Below the camp hatch, an amber-lit stockroom opens onto a loop of five pantry rooms. KayKit crates, barrels, tables, and chests make a maze of supplies. Each room has a landmark visible from its doorway. The boss rooms can each be reached from the stockroom entrance.

| Room | Boss | Art and signature move |
|---|---|---|
| Loading bay | Cratebreaker | A broad axe carrier wears an iron badge across its chest and splits a crate with an overhead chop. |
| Candle cupboard | Wickwhistle | A skeleton caster carries a staff and a glowing book. It snuffs the candles before sending a bright ring across the floor. |
| Barrel maze | Barrelfox | A crossbow scout wears a copper fox token at its belt. It ducks behind a barrel and fires from the next aisle. |
| Cold store | Brineguard | A guard bears a round, salt-stained buckler. It crouches behind it, then slides across the flagstones in a shield rush. |
| Spice loft | Pepperjack | A nimble skeleton wears a bulging red pouch. It scatters pepper and slips sideways as the dust rises. |


### Floor 2 — The Flooded Watch

A sunken guard post surrounds a blue-green cistern. Raise KayKit stone floor pieces into narrow crossings, use stairs for waterline changes, and put each boss on a dry platform or balcony. A central pumping hall branches to all five rooms.

| Room | Boss | Art and signature move |
|---|---|---|
| Sluice gate | Lockjaw | A shield captain has the engraved stone set into its shield. It plants its feet, raising a brace of stone before a shield slam. |
| Split bridge | Riptide | A sword fighter wears a split rune. Each blade sweep sends a second, blue arc down the bridge. |
| Mist gallery | Fogglass | A caster holds a violet prism above its staff. It projects two reflections in the mist, then strikes from the real silhouette. |
| Watch balcony | Reedshot | A crossbow lookout winds green cord around its stock. It leaves a taut line in the shot's wake, then snaps the line with a second shot. |
| Pump room | Chainbone | A heavy skeleton swings the same chain it wears around one arm, dragging a loose grate across the arena before striking. |


### Floor 3 — The Ember Foundry

A dark forge ring overlooks an orange furnace trench. Use KayKit stone arches, pillars, stairs, and grates to frame five workshops opening off the catwalk. Ash and ember effects distinguish the arena from the pantry's warm lamplight.

| Room | Boss | Art and signature move |
|---|---|---|
| Stamping press | Clinker | A smith's hammer bears a square rune that it stamps onto the floor. The imprint flashes before the next slam. |
| Quench bay | Cinderwink | A dark skeleton pins an ash-colored scarf with the clasp. It ducks into quench steam and lunges as the plume breaks. |
| Crucible walk | Coalwick | A caster cages a glowing coal at the end of its staff, then rolls a glowing ember along the catwalk. |
| Slag chute | Rivetjaw | An oversized bronze gauntlet winds back and hammers a rivet into the floor, throwing a fan of sparks. |
| Bellows platform | Bellowsback | A shield fighter carries a dragon-headed bellows. It braces behind the shield and blows a cone of embers. |


The approach takes 90 seconds with a solo leader and as little as 23 seconds with a larger party, followed by a 24-second boss scene. The party walks through scrolling dungeon corridors, stops to fight Hellbat, Hellhound, and Lava Slime automatically, and continues to the selected boss room. The trail fights are visual and follow the server's travel progress. A loss normally takes 15 seconds to retreat.

Floors 4–13 are Rootvault, Salt Catacombs, Fungal Warrens, Gilded Ruins, Frost Reservoir, Forgotten Library, Stormworks, Obsidian Court, Deep Menagerie, and the Buried Throne. Their bosses are in the browser dungeon catalog (`server/raspberry-pi/cyd_world/dungeon-v2.json`). These floors currently reuse tinted room and boss art from Floors 1–3.


## 1. Project objective

Goblin Village is a persistent, multiplayer, idle fantasy RPG. Its current playable camp runs on the M920 and is available through a desktop or mobile browser. The original design used ESP32 Cheap Yellow Display (CYD) devices as personal adventurers and a Raspberry Pi 4 as the shared world server. The original handheld milestones are retained below for reference.

The project is referred to as **Goblin Village**.

This is no longer a traditional virtual pet simulator. It is an adventurer progression game inspired by virtual pets, idle RPGs, branching character evolution, and cooperative fantasy adventures.

The design phase has been completed. Treat the following specification as the approved product direction.

## 2. Initial instructions

Before implementing anything:

1. Audit the existing repository.
2. Identify existing functionality that can be reused.
3. Identify the CYD hardware configuration, display driver, touchscreen driver, graphics libraries, storage mechanisms, and development environment.
4. Identify technical limitations and dependencies.
5. Review the existing Git repository and working tree.
6. Create a persistent project specification and implementation roadmap within the repository.
7. Break implementation into independently testable milestones.
8. Begin with the foundation milestone.

Do not blindly replace working functionality or assume the existing hardware configuration.

Preserve existing functionality where it aligns with the new design. Avoid unrelated changes and destructive Git operations.

Use separate agents for independent implementation tasks where supported and appropriate.

## 3. Design principles

All implementation decisions should follow these principles:

- Minimal management, meaningful decisions.
- Cooperation is always beneficial.
- Every adventurer develops a unique identity.
- Every activity requires deliberate player initiation.
- The world persists independently of individual adventurers.
- Randomness creates variety without unnecessarily blocking progression.
- The game should be approachable for children while remaining interesting for adults.
- No unnecessary resource management.
- Simulate and persist gameplay on the world host. The production entry point uses Cloudflare Tunnel and Authentik for remote access and sign-in. The legacy LAN setup can operate independently.
- No monetization or microtransactions.

## 4. Hardware architecture

The M920 is the authoritative world server. Players use [Goblin Camp](https://goblin.shelfgoblin.dev/) from a responsive browser after Authentik sign-in. The game server stores camp saves and resolves activities and expeditions.

Four persistent goblins roam a single camp in stable save-slot order. Black antennae, black cat ears, a crown, and bright pink hair distinguish the four seats. Tap or click a goblin, or select it from the roster, to open its menu. The M920 stores the camp roster, rescues, and expeditions. Expedition participants leave camp and appear in the expedition view. Survivors return to their saved seats, and the leader’s menu shows the result.

### Legacy personal adventurer devices

Each player uses an ESP32 CYD.

The legacy Ant and Cat UI uses a 240 × 320 portrait screen with bottom controls.

Each CYD is responsible for:

- Personal character state.
- Character creation.
- Training.
- Regular battles.
- Character attributes.
- XP and level progression.
- Equipment decisions.
- Class evolution.
- Adventure initiation and joining.
- Reward acknowledgment.
- Character retirement.
- Local persistence.
- Personal animations and user interface.

Each CYD supports exactly one active adventurer.

### Original shared world device design

The original CYD-only design specified a Raspberry Pi 4 with approximately 1 GB of RAM and a 7-inch DSI display. A playable local Pygame camp was added on the Pi later, and its art and renderer now serve the browser camp.

The original Pi world server was responsible for:

- Shared world state.
- Adventure processing.
- Multiplayer coordination.
- Party membership.
- Adventure encounters.
- Boss encounters.
- Adventure rewards.
- Shared destination discoveries.
- World achievements.
- Character backups.
- Retired character records.
- Hall of Legends leaderboard.
- Shared world visualization.

In the original CYD-only design, gameplay input came from the handhelds and the Pi displayed the shared world.

## 5. Recommended technology stack

Use the following stack unless the existing project audit identifies a compelling reason to change it.

### CYD

- C++
- Arduino framework
- PlatformIO
- Existing compatible display and touchscreen libraries
- TFT_eSPI where appropriate
- LittleFS and/or NVS for persistent storage
- Wi-Fi networking
- REST API client
- mDNS service discovery

### World server and display

- Python
- Pygame for the camp and expedition artwork and animation
- FastAPI for the local API
- SQLite for persistent world state
- systemd for automatic application startup
- Browser controls and a same-origin WebSocket for rendered scenes
- Authentik and Cloudflare Tunnel for the production browser entry point
- mDNS service advertisement for the separate legacy LAN world

### Shared components

- Versioned JSON content definitions
- Shared gameplay configuration
- Shared asset definitions
- Versioned communication protocol
- Automated tests
- Progression and balancing simulations

The legacy LAN world can run without internet access given reliable time synchronization. The M920 continues processing activities independently of browser connections. Production sign-in and remote browser access use the configured tunnel and identity provider.

## 6. Repository organization

Prefer a monorepo containing both applications and their shared content.

Adapt this proposed structure to the existing repository rather than unnecessarily reorganizing working code.

```text
cyd-pet-2/
├── firmware/
│   └── cyd/
├── server/
│   └── raspberry-pi/
├── shared/
│   ├── classes/
│   ├── enemies/
│   ├── bosses/
│   ├── equipment/
│   ├── artifacts/
│   ├── destinations/
│   ├── encounters/
│   ├── balancing/
│   └── protocol/
├── assets/
│   ├── characters/
│   ├── monsters/
│   ├── bosses/
│   ├── environments/
│   ├── animations/
│   └── items/
├── simulations/
├── tests/
├── scripts/
└── docs/
```

Maintain documentation such as:

- `AGENTS.md`
- `docs/GAME_DESIGN.md`
- `docs/ARCHITECTURE.md`
- `docs/IMPLEMENTATION_PLAN.md`
- `docs/PROTOCOL.md`
- `docs/BALANCING.md`
- `docs/HARDWARE_SETUP.md`
- `docs/DEPLOYMENT.md`
- `docs/DECISIONS.md`
- `docs/PROJECT_STATUS.md`

Use these documents to preserve project context between Codex sessions.

## 7. Core gameplay loop

The player has three primary actions:

1. Train
2. Battle
3. Adventure

Each activity must be manually initiated.

Only one activity can be active per adventurer.

Activities execute autonomously after initiation and require no continuous player interaction.

When an activity completes, the player manually acknowledges its result before starting another activity.

Never implement:

- Automatic activity repetition.
- Activity queues.
- Passive XP generation outside the connected CYD reward.
- Automatic battle initiation.
- Automatic adventure initiation.
- Hunger.
- Thirst.
- Happiness.
- Stamina management.
- Pet maintenance.
- Idle penalties.

When no activity is active, the adventurer rests at camp.

## 8. Character creation

Character creation is completely randomized.

Generate:

- Fantasy character name.
- Cosmetic appearance.
- Personality.
- Unique adventurer identifier.

Do not require the player to choose a name, appearance, race, class, or attributes.

Do not provide ordinary character creation rerolls.

All new adventurers begin with:

| Property | Value |
|---|---|
| Class | Novice |
| Level | 1 |
| XP | 0 |
| Strength | 5 |
| Dexterity | 5 |
| Intelligence | 5 |
| Endurance | 5 |
| Luck | 5 |
| Equipment | Standard starter equipment |

Appearance and personality are purely cosmetic.

Example personalities:

- Brave
- Cowardly
- Curious
- Lazy
- Cheerful
- Grumpy
- Reckless
- Stoic

Personality influences:

- Idle animations.
- Facial expressions.
- Short dialogue.
- Reactions to encounters.
- Reactions to victory and defeat.
- Reactions to treasure.

Personality must never modify gameplay statistics, initiate activities, or make gameplay decisions.

Preserve recognizable cosmetic features throughout class evolution.

## 9. Character attributes

Use five core attributes.

| Attribute | Purpose |
|---|---|
| Strength | Physical combat |
| Dexterity | Precision, combat and escape |
| Intelligence | Magical combat |
| Endurance | Training efficiency |
| Luck | Treasure quality |

Attribute growth is randomized and weighted by the adventurer's current class.

Use three randomly assigned attribute points per level as the initial balancing assumption.

Each point is independently assigned using the class's growth probability distribution.

Example initial growth weights:

| Class | STR | DEX | INT | END | LCK |
|---|---:|---:|---:|---:|---:|
| Novice | 20 | 20 | 20 | 20 | 20 |
| Warrior | 45 | 15 | 5 | 30 | 5 |
| Mage | 5 | 10 | 60 | 10 | 15 |
| Rogue | 15 | 40 | 5 | 10 | 30 |
| Knight | 35 | 10 | 5 | 45 | 5 |
| Spellblade | 35 | 10 | 35 | 10 | 10 |
| Ranger | 20 | 40 | 5 | 20 | 15 |

These weights are configurable balancing values.

Rules:

- No manual attribute allocation.
- No attribute resets.
- No attribute rerolls.
- No attribute loss from defeat.
- Equipment bonuses remain separate from base attributes.
- Random growth results are permanently saved.
- Class evolution changes future growth probabilities only.

Two adventurers following the same class evolution path should develop different attributes.

## 10. Level progression

Maximum level: **50**.

Target progression duration: approximately **30 days of regular play**.

Assume approximately three to five manually initiated activities per day.

Initial progression targets:

| Day | Target level |
|---|---:|
| 1 | 5 |
| 3 | 10 |
| 7 | 20 |
| 14 | 30 |
| 21 | 40 |
| 30 | 50 |

These are balancing targets, not guaranteed outcomes.

Implement a configurable XP curve and validate it through automated simulations.

XP requirements should increase with level.

Training and battle rewards may scale with level, but progression must remain appropriately paced.

Do not implement:

- Levels above 50.
- Prestige.
- Reincarnation bonuses.
- Seasonal character wipes.
- Forced retirement.

At the level cap, players may continue adventuring, improving equipment, discovering secret classes, and helping other adventurers.

This level progression applies to the legacy CYD adventurer. Browser Camp uses boss rescues.

## 11. Legacy training

Training is a single, safe activity that exclusively rewards XP.

Do not implement specialized attribute training.

A training session lasts one hour and awards 60 base XP. Tap Train at camp to see the duration and XP, then tap Start training to begin.

Endurance, equipment, and class abilities may modify training efficiency.

Training always succeeds.

Training never directly grants attributes, equipment, artifacts, or maps.

Attribute gains occur through leveling.

Display an animated training scene and remaining duration.

## 12. Regular battles

Standalone battles are a legacy CYD activity. Browser Camp offers expeditions with corridor skirmishes and bosses.

Regular battles are idle encounters against randomly selected enemies.

When initiating Battle:

1. Randomly select an enemy within approximately two levels of the adventurer.
2. Display the enemy.
3. Display its difficulty and estimated victory probability.
4. Allow the player to fight or attempt to escape.

Initial enemy level distribution:

| Relative level | Probability |
|---|---:|
| -2 | 10% |
| -1 | 20% |
| Equal | 40% |
| +1 | 20% |
| +2 | 10% |

Respect valid enemy level boundaries.

### Combat resolution

Use a single combat check:

```text
Player combat power + D20 roll >= fixed enemy difficulty
```

A tie is a victory.

The enemy does not roll dice.

Do not implement turn-based combat, hit points, spell selection, or manual combat actions.

Class, attributes, equipment, and passive abilities determine combat power.

Natural 1 and natural 20 do not automatically determine the result unless a future explicitly approved mechanic changes this.

Display animated combat while the activity is underway.

Initial battle durations: approximately 5–15 minutes.

### Battle rewards

Initial base reward assumptions:

| Enemy relative level | Victory XP | Defeat XP loss |
|---|---:|---:|
| -2 | 30 | 10 |
| -1 | 45 | 15 |
| Equal | 60 | 20 |
| +1 | 90 | 30 |
| +2 | 120 | 40 |

These values require balancing.

A defeat may remove XP accumulated toward the next level but cannot remove an earned level.

Characters cannot permanently die.

Defeat never removes attributes, equipment, artifacts, or classes.

### Escape

Escape is available only at the beginning of an encounter.

Use a check similar to:

```text
Dexterity + applicable bonuses + D20 >= enemy pursuit difficulty
```

Successful escape:

- No XP gained.
- No XP lost.
- Short retreat animation or timer.
- Return to camp.

Failed escape:

- The normal battle is mandatory.
- No additional XP penalty for failing the escape attempt.

Allow exactly one escape attempt per encounter.

Persist enemy selection and random outcomes so restarting the device cannot reroll an encounter.

## 13. Class evolution

### Legacy CYD

Class evolution is permanent, branching, and irreversible.

Every character begins as a Novice.

Evolution requires:

1. Minimum character level.
2. Compatible current class.
3. Specific evolution artifact discovered through an adventure.
4. Manual player confirmation.

Evolution preserves:

- Character identity.
- Level.
- XP.
- Existing attributes.
- Equipment.
- Character history.

Evolution changes:

- Class.
- Character sprite and visual appearance.
- Future attribute growth probabilities.
- Class-specific passive ability.
- Available future evolution paths.

The previous class's passive ability is replaced rather than stacked.

Incompatible evolution paths become inaccessible.

Consume or mark the required evolution artifact as used.

Do not implement class switching, respecialization, or evolution resets.

### Branching evolution

Use a branching network rather than a rigid tree.

Multiple classes may evolve into the same advanced class.

Example paths:

```text
Novice
├── Warrior
│   ├── Knight
│   └── Spellblade
├── Mage
│   ├── Spellblade
│   └── Illusionist
└── Rogue
    ├── Illusionist
    └── Assassin
```

Potential advanced classes include:

- Paladin
- Rune Knight
- Shadow Lord
- Ranger
- Scholar
- Dragon Knight
- Chronomancer
- Lich
- Beastmaster
- Voidwalker

These are examples, not an exhaustive approved class roster.

Target approximately 25 total classes, including approximately five hidden classes.

Use approximately five evolution tiers within the level 50 cap.

### Passive abilities

Every evolved class should have a meaningful automatic passive ability.

Examples:

- Warrior: Increased battle combat power.
- Mage: Increased boss combat contribution.
- Rogue: Improved treasure rarity.
- Knight: Reduced XP loss.
- Spellblade: Hybrid Strength and Intelligence combat.
- Illusionist: Improved escape probability.
- Assassin: Improved dice mechanics.
- Ranger: Increased party travel speed.
- Paladin: Improved party boss combat effectiveness.
- Chronomancer: Reduced activity duration.
- Scholar: Increased training XP.

No active skills, cooldown management, or spell selection.

Hidden classes remain undisclosed until relevant discovery requirements are met.

## 14. Equipment

Use an equipment-only inventory system.

The character has three equipment slots:

1. Weapon
2. Armor
3. Accessory

There is no backpack or traditional inventory.

Goblin Camp applies expedition equipment on return. For each drop in reward order, compare its bonuses with the gear currently equipped in the same slot, treating missing bonuses as zero. Equip it if at least one bonus increases and none decrease. Discard duplicates, downgrades, and tradeoffs. The result names the upgrades and prompts players to review eligible class choices or keep a found artifact for later. Evolution requires explicit confirmation.

In the legacy CYD flow, display the currently equipped item and newly discovered equipment side by side.

The player chooses:

- Keep current.
- Replace.

The rejected or replaced item is permanently discarded.

There is no selling, salvage, storage, crafting, or item recovery.

If multiple equipment rewards are pending, present them sequentially.

Persist pending rewards until acknowledged.

Equipment should support meaningful tradeoffs rather than always being a direct numerical upgrade.

Potential bonuses include:

- Combat power.
- Escape power.
- Training efficiency.
- Treasure quality.
- Adventure speed.
- XP loss mitigation.
- Attribute bonuses.

### Equipment rarity

Use five rarity tiers.

| Rarity | Initial baseline probability |
|---|---:|
| Common | 50% |
| Uncommon | 30% |
| Rare | 15% |
| Epic | 4% |
| Legendary | 1% |

These are provisional baseline probabilities.

Modify rarity based on:

- Luck.
- Class abilities.
- Equipment bonuses.
- Destination difficulty.
- Party size.

Equipment should be generated from predefined templates with configurable modifiers.

Target approximately 60 initial equipment templates.

## 15. Currency and resource management

There is no currency system.

Do not implement:

- Gold.
- Coins.
- Gems as currency.
- Merchants.
- Buying.
- Selling.
- Crafting materials.
- Salvage materials.
- Consumable resource management.
- Alternative spendable currencies.

The only progression rewards are:

- XP.
- Equipment.
- Evolution artifacts.
- Destination discoveries.

Evolution artifacts are recorded automatically in a discovery ledger rather than managed as inventory items.

Legacy CYD loot excludes duplicate or incompatible artifacts. Goblin Camp bosses have fixed drops, and the camp save stores one copy per artifact ID.

## 16. Shared adventure world

The server represents one persistent shared fantasy world.

The legacy CYD world runs one adventure at a time. The handheld can initiate an adventure when that world is idle. In Browser Camp, a leader can start or join a raid from their goblin's menu while other parties are away.

The initiating player selects an available destination.

The adventure starts immediately.

There is no lobby, party leader, ready check, invitation, or waiting period.

If an adventure is already active, another player may:

- Join the active adventure.
- Return to camp.

They cannot start a separate solo adventure.

The world server enforces the single-adventure rule atomically.

If two players attempt to initiate adventures simultaneously, only one succeeds. The other receives the current adventure state and can choose to join.

## 17. Drop-in cooperative multiplayer

Players can join an adventure at any time while it is active and before boss resolution is committed.

There is no fixed gameplay limit on party size.

Practical hardware and rendering limitations must be handled gracefully without introducing an arbitrary gameplay cap.

When a player joins:

- Their goblin leaves camp, or their adventurer leaves the handheld's camp in legacy mode.
- Their character appears in the expedition view.
- Their sprite joins the traveling party.
- Remaining adventure duration decreases.
- Treasure bonuses increase.
- Combined boss combat power increases.

The original destination and boss never change when players join.

Players cannot participate in training or regular battles while adventuring.

Closing the browser or powering off a legacy CYD leaves the adventurer in the expedition.

There is no mid-adventure voluntary departure mechanic in the initial design.

### Mixed-level participation

There are no minimum level restrictions on joining an active adventure.

Do not scale adventurer attributes to the destination.

Every participant contributes their actual combat power.

Every participant contributes equally to the baseline party-size travel and treasure bonuses.

Personal equipment rewards must remain appropriate to the recipient's level.

A low-level adventurer accompanying a high-level party must not immediately acquire endgame equipment.

### Dynamic travel progress

Track journey progress as work remaining rather than repeatedly changing the original duration.

Use the following initial travel-speed formula:

```text
travel_speed = 1 + (party_size - 1) / 3
```

Remaining time is calculated using the current speed.

Before changing party size, settle progress using the previous speed and elapsed real-world time.

Then apply the new speed to the remaining journey.

Example:

| Party size | Travel speed | Duration if together from start |
|---:|---:|---:|
| 1 | 1.00x | 100% |
| 2 | 1.33x | 75% |
| 3 | 1.67x | 60% |
| 4 | 2.00x | 50% |
| 5 | 2.33x | 43% |

Use configurable formulas.

Do not retroactively accelerate progress already completed.

### Party treasure bonus

Initial treasure multiplier:

```text
loot_multiplier = 1 + 0.25 * (party_size - 1)
```

Apply this to configurable treasure-generation mechanics.

Do not interpret the multiplier as an uncapped raw probability increase.

Large parties must remain mathematically valid.

The exact balance between additional loot rolls and improved rarity should be validated through simulations.

## 18. Adventure lifecycle

An adventure has three stages.

### Stage 1: Journey

The expedition view displays a side-scrolling fantasy environment.

Adventurers walk together toward their destination.

The journey includes randomized automatic encounters.

Players can join while the journey is active.

The number of encounter opportunities is based on original journey progress or base duration, not accelerated wall-clock duration.

Cooperation must not reduce the number of encounter opportunities.

### Stage 2: Boss encounter

The party faces the destination's boss.

Resolve the encounter using combined adventurer combat power and individual dice rolls against the boss's fixed difficulty.

Conceptually:

```text
party_combat_power =
    sum(participant_combat_power + participant_D20_roll)

victory =
    party_combat_power >= boss_fixed_difficulty
```

Class and equipment bonuses may modify individual contributions.

Boss difficulty never scales with party size or player level.

A larger party must always be beneficial.

Freeze the participating roster atomically when committing boss resolution.

Persist the outcome so restarting the world server cannot reroll it.

### Stage 3: Return

Generate individual rewards.

Return each adventurer to its saved camp slot in the browser world or to its handheld in the legacy world.

Display pending treasure for manual acknowledgment.

Release the shared world for the next adventure.

Unclaimed rewards must not prevent other players from starting another expedition.

## 19. Adventure encounters

Implement randomized encounters during the journey.

Examples:

- Abandoned campsite.
- Ancient shrine.
- Hidden passage.
- Treasure chest.
- Wandering monster.
- Mysterious traveler.
- Ambush.

Potential outcomes:

- Equipment.
- Evolution artifact.
- Destination discovery.
- Automatic combat check.
- Rare treasure.
- Temporary travel slowdown.

Encounters resolve automatically.

Do not require player interaction during an adventure.

Journey encounters should generally be harmless.

Adventure failure must never remove XP, levels, equipment, attributes, or class progression.

Target approximately 10 initial encounter types.

## 20. Adventure rewards

Rewards are individual, except shared world discoveries.

Players never compete over equipment.

### Journey treasure

A player is eligible for journey encounters occurring after they join.

Do not retroactively grant treasure from encounters that occurred before they joined.

### Boss treasure

All participants included in the boss encounter receive individual boss rewards on victory.

On defeat:

- Previously earned journey treasure is retained.
- Boss victory treasure is not awarded.
- No personal progression is lost.

### Guaranteed treasure

Every completed adventure awards at least one piece of equipment to each participant, even if the boss is defeated.

A guaranteed item is not a guaranteed upgrade.

Boss victories provide additional treasure.

### Bad-luck protection

Implement bad-luck protection for eligible evolution artifacts.

Repeated adventures without an eligible artifact should increase its discovery probability.

Persist bad-luck protection counters.

Exclude duplicate and permanently incompatible artifacts.

Reset or adjust counters appropriately when eligible artifacts are discovered.

Balance the system so unlucky players are not prevented from meaningful class progression during the intended 30-day character lifecycle.

## 21. Adventure destinations

All players initially share access to one destination.

Additional destinations are discovered through adventures.

Proposed initial destinations:

| Destination | Base duration | Suggested level |
|---|---:|---:|
| Whispering Woods | 1 hour | 1 |
| Forgotten Ruins | 2 hours | 5 |
| Arcane Tower | 4 hours | 10 |
| Shadow Marsh | 4 hours | 10 |
| Deep Caverns | 6 hours | 20 |
| Dragon's Reach | 8 hours | 35 |
| The Void | 12 hours | 50 |

These are initial content and balancing proposals.

Each destination should define:

- Environment.
- Base duration.
- Suggested level.
- Unique boss.
- Fixed boss difficulty.
- Encounter tables.
- Equipment tables.
- Evolution artifact tables.
- Potential destination discoveries.
- Visual assets.

Suggested levels do not restrict joining an active adventure.

Do not add hard initiation-level requirements without documenting and obtaining approval for that design change.

In Goblin Camp, a defeated boss remains available to goblins who have yet to beat it in their current character run.

## 22. Shared world discovery

Destination discovery is stored in the shared world.

When any adventurer discovers a destination, it becomes permanently available to everyone using that shared world.

Maps are not inventory items or consumable resources.

The world server should record:

- Discovered destinations.
- First discoverer of each destination.
- First defeat of each boss.
- Total completed expeditions.
- Largest adventuring party.
- Legendary discoveries.
- Total adventure time.
- World achievement history.

Shared discoveries persist across character retirement and replacement of CYD devices.

## 23. Retirement

Retirement becomes available at level 50.

Retirement is voluntary and irreversible.

A player may continue playing a level 50 character indefinitely.

Retirement requires:

- Level 50.
- No active activity.
- Resolution of pending rewards.
- Connectivity to the Raspberry Pi.
- Manual confirmation.

Retirement lifecycle:

1. Player selects Retire.
2. Player confirms the irreversible action.
3. Raspberry Pi records the final character state.
4. Raspberry Pi confirms successful persistence.
5. CYD permanently retires the existing character.
6. CYD generates a new randomized level 1 Novice.

Retirement must be transactional and idempotent.

Never delete the active character before the Pi confirms successful recording.

Do not allow a retired character to resume gameplay.

The new character inherits no:

- Equipment.
- Attributes.
- XP.
- Artifacts.
- Passive abilities.
- Gameplay bonuses.

Shared world discoveries remain available.

## 24. Hall of Legends

The Raspberry Pi hosts a permanent leaderboard of retired adventurers.

Record:

- Adventurer name.
- Appearance.
- Personality.
- Final class.
- Evolution history.
- Final attributes.
- Final equipment.
- Character creation date.
- Retirement date.
- Time taken to reach level 50.
- Lifetime achievements.
- Legacy Score.

### Legacy Score

Initial proposed scoring:

| Achievement | Points |
|---|---:|
| Reach level 50 | 500 |
| Win a regular battle | 2 |
| Complete an adventure | 10 |
| Defeat an adventure boss | 15 |
| Discover a new world destination | 50 |
| Discover a secret class | 100 |
| Retire with rare equipment | 25 per item |
| Retire with epic equipment | 50 per item |
| Retire with legendary equipment | 100 per item |

These values are configurable.

Freeze achievement-based scoring when the character reaches level 50.

Final equipment and class-related bonuses may still change until retirement.

Ensure secret class bonuses cannot be repeatedly accumulated.

Legacy Score is not currency and provides no gameplay advantages.

Leaderboard categories:

- Highest Legacy Score.
- Fastest to level 50.
- Most battles won.
- Most adventures completed.
- Most bosses defeated.

For competitive categories, use the appropriate level-50 achievement snapshot so indefinitely delaying retirement does not create an unfair advantage.

Lifetime statistics may still be recorded separately.

The leaderboard is displayed automatically on the Raspberry Pi.

## 25. Goblin Camp visual experience

Use a consistent, lighthearted, 16-bit fantasy pixel-art aesthetic inspired by classic SNES-era RPGs.

### Goblin Camp

The default idle environment is a **Goblin Camp**.

Do not use a generic human fantasy village.

Ambient goblin animations may include:

- Tending campfires.
- Cooking.
- Carrying supplies.
- Sleeping.
- Practicing combat.
- Walking around camp.
- Humorous interactions.

The four goblins represent playable save slots. Players use their menus for training, expeditions, stats, and pending results. Resource collection and camp upgrades are outside the design.

The Goblin Camp is the visual starting point for expeditions.

### Planned idle display rotation

The original rotation design proposed alternating between these views:

- Goblin Camp.
- Hall of Legends.
- Discovered world map.
- World achievements and statistics.

Camp shows a live expedition preview when a party leaves. Open it to see the full expedition or select an away leader and choose **View raid** to follow their party. Use the Camp preview to return.

### Active adventure visualization

Display:

- Side-scrolling pixel-art environment.
- Animated adventurer sprites.
- Parallax backgrounds where practical.
- Party membership.
- Adventure progress.
- Remaining time.
- Treasure bonus.
- Encounter animations.
- Boss encounter.
- Victory or retreat animation.

When a new player joins, animate their character entering the scene and catching up with the party.

Display a brief notification indicating the new participant and updated party bonuses.

After the adventure concludes, return to Goblin Camp.

The native Pi client targets approximately 30 FPS. The browser scene stream runs at up to 15 frames per second and scales to the available screen. Desktop places controls alongside the scene, and narrow screens place controls underneath.

## 26. Legacy CYD visual experience

The CYD should feel like a miniature living adventurer rather than a collection of menus.

Assume a 320 × 240 landscape interface pending hardware verification.

The home screen should display:

- Character name.
- Level.
- Current class.
- XP progress.
- Animated character.
- Current environment.
- Train button.
- Battle button.
- Adventure button.
- Character information access.
- Settings access.

### Character animation states

| State | Animation |
|---|---|
| Idle | Resting near a campfire |
| Training | Practicing or exercising |
| Battle | Fighting the selected enemy |
| Adventure | Empty campsite and countdown |
| Evolution | Magical transformation |
| Rewards pending | Treasure chest or notification |
| Level 50 | Legendary visual aura |

The adventurer should be visually absent from the CYD while present in the Raspberry Pi adventure.

### Equipment presentation

Display side-by-side equipment comparisons.

Clearly communicate:

- Current item.
- New item.
- Rarity.
- Attribute changes.
- Passive bonus changes.

Provide only Keep Current and Replace actions.

### Visual character progression

Character appearance should reflect:

- Current class.
- Cosmetic identity.
- Equipped weapon.
- Equipped armor.
- Exceptional equipment rarity.

Preserve recognizable cosmetic features through evolution.

Share compatible sprites and assets between the CYD and Raspberry Pi.

## 27. Power management

### CYD

Dim the backlight after five minutes without interaction.

Do not completely turn off the display by default.

Touch restores full brightness.

Activities and timers continue independently of display brightness.

Make brightness and timeout configurable.

### Goblin Camp display

- The camp uses nighttime lighting from 7 p.m. to 9 p.m. EST, with the campfire still visible.
- The shared display goes black from 9 p.m. to 7 a.m. EST and resumes automatically. The schedule uses UTC−5 year-round. Activities and expeditions continue overnight.
- Automatic M920 service startup after reboot.
- Tap and click controls for the roaming goblins and expedition preview.
- Timed activities continue when no browser is open.

Validate backlight controls when testing the legacy native display.

## 28. Offline progression and persistence

Activities use real-world elapsed time, not powered-on time.

If a player starts a one-hour training session and powers off the CYD, the session should complete after one real-world hour.

No additional activity starts automatically.

Expected behavior:

| Scenario | Behavior |
|---|---|
| CYD powered off during training | Training continues according to elapsed time |
| CYD powered off during battle | Battle resolves normally |
| CYD powered off during adventure | Adventurer remains in the expedition |
| CYD loses Wi-Fi | Local activities remain available when otherwise eligible |
| Pi restarts during adventure | Adventure state resumes or resolves correctly |
| Device restarts with pending rewards | Rewards remain available |
| Device restarts during evolution or retirement | Transaction recovers safely |

The ESP32 may not maintain reliable wall-clock time through complete power loss.

Use network time synchronization and/or the Raspberry Pi as a trusted time source.

If reliable time is unavailable after reboot, defer resolution of interrupted timed activities until time is synchronized.

Do not invent elapsed time.

Do not allow clock changes, reboots, or disconnects to duplicate rewards or reroll outcomes.

Persist:

- Activity identifiers.
- Start timestamps.
- Expected duration.
- Activity state.
- Random outcomes.
- Pending rewards.
- Reward acknowledgment state.
- Character state revisions.
- Relevant transaction identifiers.

Use atomic persistence and recoverable state transitions.

The M920 is authoritative for browser camp progression and shared world state. Each legacy CYD remains authoritative for its own personal character progression, and its separate Pi world owns legacy expedition state.

## 29. Legacy CYD character backups

Automatically back up character state to the Raspberry Pi when connected.

Backups protect against:

- Hardware failure.
- Corrupted storage.
- Accidental firmware erasure.
- Device replacement.

Do not expose ordinary gameplay backup restoration or rollback controls.

Restoring a backup must not allow:

- Rerolling random outcomes.
- Reversing evolution.
- Reversing retirement.
- Duplicating rewards.
- Restoring discarded equipment.

Document a safe administrative recovery procedure.

## 30. Device identity and registration

Separate:

- Physical device ID.
- Persistent player or device-owner identity.
- Unique adventurer ID.

Use stable identifiers rather than character names as primary keys.

Prefer automatic local discovery through mDNS.

First-time setup should require minimal interaction.

Wi-Fi provisioning may require player input.

Character name, appearance, and personality are always generated automatically.

Do not require character creation forms, cloud accounts, or passwords.

A simple persistent player label may be supported for leaderboard attribution, but do not make manual player naming a prerequisite for gameplay.

Provide an appropriate local device registration mechanism to prevent accidental identity collisions.

## 31. API and synchronization

Implement a versioned local API.

Required capabilities include:

- Device registration.
- Server discovery.
- Time synchronization.
- Character backup.
- Shared world state retrieval.
- Destination discovery retrieval.
- Adventure initiation.
- Adventure joining.
- Adventure status retrieval.
- Pending reward retrieval.
- Reward acknowledgment.
- Character retirement.

Use unique request and transaction identifiers for mutating operations.

All critical operations must be idempotent.

Handle retries, duplicate requests, network timeouts, stale state, and interrupted transactions.

Ensure:

- Only one active adventure exists.
- A character cannot join the same adventure twice.
- A character cannot join while training or battling.
- Adventure rewards are applied exactly once.
- Retirement is recorded exactly once.
- The next character is not generated prematurely.
- World discovery persists.
- Completed adventures do not remain locked by disconnected players.

Do not assume the network is always available.

## 32. Data-driven content architecture

Do not hardcode all game content into the engine.

Use versioned content definitions for:

- Classes.
- Attribute growth weights.
- Evolution requirements.
- Passive abilities.
- Enemies.
- Bosses.
- Equipment templates.
- Equipment rarity.
- Evolution artifacts.
- Destinations.
- Random encounters.
- XP progression.
- Training rewards.
- Battle rewards.
- Multiplayer scaling.
- Legacy Score.
- Personality dialogue.
- Visual asset mappings.

Validate content definitions during builds and application startup.

Use stable content identifiers.

Support schema migrations.

Existing characters and shared world data must survive content updates.

Initial content targets:

| Content | Target |
|---|---:|
| Total classes | 25 |
| Hidden classes | 5 |
| Evolution tiers | Approximately 5 |
| Regular enemy types | 30 |
| Destinations | 7 |
| Unique bosses | 7 |
| Equipment templates | 60 |
| Rarity tiers | 5 |
| Encounter types | 10 |
| Maximum level | 50 |

These are proposed initial scope targets, not requirements to implement all content before the first playable prototype.

## 33. Testing and balancing

Create automated tests for core gameplay and persistence.

At minimum, test:

- Randomized character generation.
- Attribute growth distributions.
- XP progression.
- Level 50 cap.
- Training rewards.
- Battle resolution.
- Escape success and failure.
- XP loss without level loss.
- Permanent class evolution.
- Equipment replacement.
- Pending reward persistence.
- Adventure initiation concurrency.
- Drop-in multiplayer.
- Dynamic journey speed.
- Late-join reward eligibility.
- Fixed boss difficulty.
- Mixed-level parties.
- Guaranteed equipment.
- Artifact bad-luck protection.
- Shared destination discovery.
- Duplicate request handling.
- Exactly-once rewards.
- Power-loss recovery.
- Retirement transactions.
- Legacy Score.
- Character backup and recovery.

### Progression simulations

Implement a simulation harness capable of running thousands of character lifecycles.

Measure:

- Time to level 50.
- Time to first evolution.
- Time between subsequent evolutions.
- Attribute distribution by class.
- Battle win rates.
- XP loss frequency.
- Equipment rarity distribution.
- Artifact discovery rates.
- Bad-luck protection effectiveness.
- Solo versus multiplayer progression.
- Party-size scaling.
- Legacy Score distribution.

Validate the approximately 30-day progression target under realistic player behavior.

Simulate different playstyles:

- Casual.
- Regular.
- Highly active.
- Training focused.
- Battle focused.
- Adventure focused.
- Solo.
- Cooperative.

Use results to adjust provisional balancing values.

### Developer mode

Implement an isolated developer/testing mode with accelerated time.

Allow testing a month of progression in minutes.

Developer mode must not contaminate normal gameplay saves or production leaderboards.

Support deterministic random seeds and simulated clocks for automated testing.

## 34. Implementation roadmap

### Phase 1: Foundation

- Audit existing repository.
- Verify hardware.
- Verify existing firmware build.
- Document current architecture.
- Establish project specification.
- Establish implementation plan.
- Establish shared schemas.
- Establish automated testing foundation.

### Phase 2: Personal adventurer

- Randomized character generation.
- Character persistence.
- Timekeeping.
- Character state machine.
- Training.
- XP progression.
- Level cap.
- Randomized attribute growth.

### Phase 3: Battles

- Enemy generation.
- Difficulty estimation.
- Dice-based combat.
- Escape mechanics.
- XP rewards and penalties.
- Combat animations.
- Persistent outcomes.

### Phase 4: RPG progression

- Equipment.
- Equipment comparison UI.
- Evolution artifacts.
- Permanent class evolution.
- Class passive abilities.
- Hidden evolution support.

### Phase 5: Raspberry Pi foundation

- Python application.
- SQLite database.
- FastAPI server.
- Device discovery.
- Registration.
- Shared world persistence.
- Goblin Camp visualization.
- Automatic startup.

### Phase 6: Adventures

- Destination selection.
- Single global adventure.
- Adventure lifecycle.
- Dynamic journey progress.
- Journey visualization.
- Random encounters.
- Boss resolution.
- Treasure generation.

### Phase 7: Multiplayer

- Drop-in joining.
- Mixed-level participation.
- Dynamic travel acceleration.
- Party treasure bonuses.
- Late-join rewards.
- Reliable reward synchronization.
- Concurrent request handling.

### Phase 8: World progression

- Shared destination discovery.
- World achievements.
- Character backups.
- Power-loss recovery.
- Network interruption recovery.

### Phase 9: Retirement

- Level 50 retirement.
- Hall of Legends.
- Legacy Score.
- Leaderboard categories.
- Transactional character replacement.

### Phase 10: Content and polish

- Expanded class roster.
- Enemy roster.
- Equipment templates.
- Destination assets.
- Character animations.
- Personality dialogue.
- Performance optimization.
- Progression simulations.
- Hardware validation.
- Deployment documentation.

## 35. Implementation workflow

Work incrementally.

For each milestone:

1. Define acceptance criteria.
2. Identify dependencies.
3. Implement the smallest complete functional slice.
4. Add automated tests.
5. Build the affected components.
6. Run available tests.
7. Document changes.
8. Update project status.
9. Identify blockers and remaining work.

Parallelize independent work where appropriate.

Do not parallelize conflicting changes to the same core state models without coordination.

Keep commits focused and descriptive.

Do not claim hardware testing occurred unless it actually occurred.

Do not claim a build or test succeeded unless it was executed successfully.

Use original, appropriately licensed, or placeholder pixel-art assets. Do not assume copyrighted commercial game sprites can be redistributed.

## 36. Acceptance criteria

The complete project must support the following end-to-end scenario:

1. A CYD generates a randomized Novice.
2. The player trains and earns XP.
3. The character levels and gains randomized attributes.
4. The player battles enemies using dice-based resolution.
5. The player initiates an adventure on the Raspberry Pi.
6. The adventurer disappears from the CYD and appears in the shared world.
7. A second CYD joins the adventure while it is underway.
8. Remaining travel time decreases.
9. Party treasure bonuses increase.
10. Both characters appear together on the Pi.
11. Random encounters occur.
12. The party faces a fixed-difficulty boss.
13. Individual rewards are delivered reliably.
14. Each player chooses whether to replace equipment.
15. An evolution artifact enables permanent class evolution.
16. A discovered destination becomes available to everyone.
17. Device restarts and network interruptions do not corrupt progression or duplicate rewards.
18. Regular play allows a character to reach level 50 in approximately 30 days.
19. The player voluntarily retires the character.
20. The retired character appears in the Hall of Legends.
21. The CYD generates a new randomized Novice.
22. Shared world discoveries remain available.

## 37. Immediate task

Begin with Phase 1.

Inspect the existing repository and report:

- Current project architecture.
- Existing functionality.
- Reusable components.
- Hardware assumptions.
- Build environment.
- Current build status.
- Existing technical debt.
- Compatibility risks.
- Recommended repository changes.
- Proposed implementation milestones.
- Dependencies and blockers.

Create the persistent project documentation and begin the foundation work.

Do not reopen finalized gameplay decisions unless a genuine technical blocker or contradiction requires clarification.

Treat numerical balancing values, content names, exact formulas, and initial content quantities as configurable starting assumptions rather than immutable requirements.

Where implementation details are unspecified, choose the simplest reliable approach consistent with the approved design principles and document the decision.

The original Phase 1 target was a local game on multiple CYDs and one Pi 4. The current browser milestone is tracked in the [implementation plan](IMPLEMENTATION_PLAN.md).
