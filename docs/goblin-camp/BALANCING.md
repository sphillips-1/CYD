# Balancing

> The original Guition CYDs have moved to homelab. Their design, milestones and test results below are historical. Active hardware is [Waveshare Ant, Cat and King](HARDWARE_SETUP.md).

Ant and Cat progress independently. Each rescue adds a scout to that device’s tribe. Camp decorations unlock at tribe sizes 5, 7, 9 and 12. Browser challenges compare personal tribe sizes and award no loot. See [game rules](GAME_DESIGN.md). Earlier discovery and connected-hour XP experiments are historical. The XP targets below apply to legacy adventurers.

[Game design](GAME_DESIGN.md) records the balance targets. starter.json (`shared/content/starter.json`) defines the current one-hour session, its 60 base XP, and Novice growth weights. The validator checks that class weights total 100 and each training duration appears once.

Progression uses an increasing threshold of `25 + (level - 1) × 5` XP, configurable in the starter catalog, and caps at level 50. Each level grants three independently rolled points using the class weights. The 30-day progression target still needs simulation across playstyles.

The legacy CYD's battle catalog (`shared/content/battles.json`) defines enemy offsets, relative level odds, and XP rewards. Its battle screen counts winning faces from the same D20 check used to resolve combat. Goblin Camp uses expedition encounters and bosses. The shared RPG catalog (`shared/content/rpg.json`) establishes starter items, gear bonuses, and class evolution paths.

The Whispering Woods catalog (`server/raspberry-pi/cyd_world/adventure-v1.json`) defines the one-hour base journey, fixed Briar Sentinel difficulty, stage times, and loot pools. Additional participants accelerate the remaining journey and add 25 percentage points each to the treasure multiplier. Clearing the boss adds XP and equipment and can yield an eligible artifact. Retreat still yields journey equipment and XP. Camp automatically equips strict upgrades and reports them in the result.

An eligible artifact starts with a 30% drop chance on a boss win. Each completed expedition with an eligible artifact that did not drop increases the next chance by 20 percentage points, up to 100%. A drop resets the count. The expedition saves its roll before play and commits the count with the reward.
