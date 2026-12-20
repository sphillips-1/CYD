# Project status

## Current verification summary

| Target | Confirmed | Still to check |
| --- | --- | --- |
| Ant and Cat | Both builds passed card and image checks. Both accepted authenticated OTA and answered four pings each. | Saved tribes, offline play, motion, care, Retreat stability, encounter timing and SD transitions on both screens |
| King | USB and wireless installs succeeded. Signed acknowledgements continued with Windows reporting disabled. | Bar display, reconnect behavior and battery runtime |

The entries below record individual releases. Later checks supersede earlier gaps, including King OTA. See the [field guide](HARDWARE_SETUP.md) for current procedures.

## M920 usage handoff · 2026-12-20

Deployed homelab-m920 f8e6b20 via [Deploy Codex Remote](https://github.com/sphillips-1/homelab-m920/actions/runs/50686919505). The existing container queries Codex every 45 seconds. King acknowledged both windows at 22:14:02 UTC and again at 22:14:47 UTC after the Windows reporter stopped. Disabled its Startup shortcut. The remote daemon remained available. Two Node tests and 16 Python tests passed. No firmware changes or physical screen inspection during this handoff.

## Rowanvale wireless usage · 2026-12-20

Built camp-king-146 and installed via authenticated ArduinoOTA at MAC-verified 192.168.4.21. Stopped the USB helper and verified a signed Wi-Fi acknowledgement for both live readings after reboot. Restarted Windows helper in wireless mode. 16 Python tests passed. No M920 changes. Screen appearance and battery runtime remain unverified.

## Standalone LCD-2 Category 4 · #32 and #36

Source review covered the local journey timer, touch choices, SD handoff and save recovery. Each trip generates a biome, path, secret and optional encounter. Shortcuts last only for the current journey attempt. Reboot restarts the same route. No new storage keys, network dependencies or pack changes.

Both isolated PlatformIO builds passed. The staged v1 card matched all 65 encounters. Ant (1,591,664 bytes) and Cat (1,648,624 bytes) fit both slots and passed OTA symbol and namespace checks. All 11 Python tests and four host simulations passed, including 4,096 generated trips across all 16 biome and encounter pairings.

Deployed with the speech rotation and care menu update below. Both MAC-verified boards also accepted the isolated Category 4 images via authenticated OTA and each answered four of four post-update pings. Hands-on checks remain for saved tribes, offline use with and without SD, touch timing on fast trips, passive resolution, reboot and the transition to dungeon art.

## LCD-2 speech rotation and care menu

Speech bubbles rotate 180 degrees at the leader's flip threshold and move to the opposite edge of the clearing. The fixed menu offers Pet, Berry, Soup and Back. Automatic sleep keeps leaders and scouts at full height. Both builds include concurrent wilderness changes. Both OTA image checks, staged card checks, 14 shared tests and three host simulations passed. MAC-verified Ant and Cat accepted authenticated OTA and each answered four of four post-update pings. Physical display and touch verification remains pending.

## Rowanvale Codex monitor · 2026-12-20

Removed King’s M920 polling, admin controls and status box from the active firmware. Kept his animated camp and wooden nameplate. Built camp-king-146 and passed 14 Python tests. USB flashed COM8 (80:45:6b:33:89:94) at active app1 0x1f0000, hash verified. Serial confirmed both percentages, admin disabled, touch detected and OTA active. No visual inspection, battery test or OTA upload. Browser seat 3 and server permissions unchanged.

## LCD-2 upright recovery

The player observed hanging while upright on the previous release. Corrected upright to positive raw Y, keeping lateral X unchanged. The host test now checks that a hanging goblin returns to the ground when upright. Both builds, three host simulations, 11 shared tests, OTA image checks and staged card checks passed. MAC-verified Ant and Cat accepted the upright correction via authenticated OTA. Both answered four of four post-update pings. Physical orientation remains unverified.

## LCD-2 speech and orientation follow-up

Removed the speaker and affection prefix from speech bubbles. A player reported that right-edge-down triggered hanging. Remapped landscape tilt to raw X and upright to negative Y, and required dominant vertical acceleration for inversion. Both builds, OTA and card checks, 11 shared tests and three host simulations passed, including simulated quarter turns. MAC-verified Ant and Cat accepted authenticated OTA and each answered four of four post-update pings. Speech display remains unchecked on hardware. The vertical sign is inferred and needs physical confirmation on both boards.

## Standalone LCD-2 Category 2 · 2026-12-20

Source inspection and implementation cover 10–14 and 16–20. Personality remains deferred. Tap a leader or visible scout for Pet, Berry, Soup and Nap/Wake. A short stroke pets directly. Hold or drag to lift. Naps last 24 seconds and return to the daily routine after waking. Favorite food varies by seat and stable slot. Affection and last treatment use the separate care1 record in each tribe namespace, flushed after 1.5 seconds of quiet. A shake gives a brief rest without affection loss.

[Waveshare's board guide](https://docs.waveshare.com/ESP32-S3-Touch-LCD-2) lists QMI8658C and QMI8658 revisions. Firmware checks device ID at 0x6a/0x6b on the touch bus. Tilt, inversion and shaking affect the leader. Missing IMU leaves touch care available.

Compiled camp-s3-ant (1,587,280 bytes) and camp-s3-cat (1,644,176 bytes). Release checks passed for both OTA partitions, authenticated OTA symbols, absence of the production endpoint and staged SD assets for 65 encounters. All 11 Python tests and the care, clearing and local tribe C++ simulations passed.

Both MAC-verified boards accepted the Category 2 images via authenticated OTA. Ant (192.168.4.47) and Cat (192.168.4.37) each answered four of four post-update pings. No serial ports were visible. Still pending on each board are the serial IMU address, physical axis signs and shake threshold, touch capture, bubble colors, hanging alignment, scout rotation during dragging, memory after reboot, offline startup, SD playback and OTA recovery during Wi-Fi interruptions.

## LCD-2 panel color order

The supplied photo showed blue fire and yellow-green water. Changed the shared LCD-2 setting to BGR. Both compiled ST7789 drivers contain the landscape MADCTL value 0x68. Both builds, release checks, 11 Python tests and both host simulations passed. MAC-verified Cat (192.168.4.37) and Ant (192.168.4.47) accepted authenticated OTA and each answered four subsequent pings. Visual confirmation of panel colors remains pending.

## LCD-2 physical assignments corrected · 2026-12-20

This supersedes the board labels in older entries. Cat is B8:1F:3F:C8:33:28 (COM9, 192.168.4.37), and Ant is B8:1F:3F:C9:13:98 (192.168.4.47). Match by MAC. Provisioning and local deployment helpers now use MAC-only encrypted credential filenames. Old leader saves stayed in their original namespaces.

Both boards accepted the verified weather-free images via authenticated OTA. Cat reported seat 2, tribe 1, save ready and OTA active twice over USB. Cat missed two initial pings then answered five of five. Ant answered three of three. Ant serial status and physical gameplay remain unchecked.

## LCD-2 weather removal and blue pond

Removed weather simulation, shelter reactions, precipitation and lightning from both camps. Seasons and time-of-day lighting remain. The pond uses blue water and pale ripples. A PSRAM cache skips unchanged rows and trims unchanged edges during animation, with full redraws on entry and a fallback if allocation fails.

Reviewed daylight and sunset host previews. Both builds and release checks passed (Ant 1,576,896 bytes, Cat 1,633,888 bytes), along with 11 Python tests and both host simulations. MAC-verified Ant and Cat each accepted authenticated OTA and answered four subsequent pings. Cat succeeded on retry at 192.168.4.47. COM9 identified as Ant. Cat's post-update save status and Ant's reported brightness pulsing remain unverified on hardware. The old lightning effect only covered the camp area.

## LCD-2 MutterPixel clearing

Rebuilt the landscape home scene with the supplied goblin_camp pack. The firmware includes indexed tiles, tents, props and the nine-frame cooking pot. Existing expedition cards and tribe save formats are unchanged. Reviewed host previews of Cat with one scout and Ant with two. Both firmware builds, 11 Python tests, both host simulations and release checks passed. Ant uses 1,576,736 bytes and Cat uses 1,633,712 bytes. Both OTA slots fit. MAC-verified Cat (192.168.4.47) and Ant (192.168.4.37) accepted authenticated OTA and each answered four subsequent pings. Physical screen and touch validation remain pending.

## LCD-2 camp sprite proportions and weather

Cat and Ant now use a 42-pixel resting leader height and double-size scout pixels, typically about 38 visible rows. Equipment varies by class. Adjusted companion spacing and leader shadows. Sunshine replaces fog. Rain, storm and snow odds are unchanged. Both builds, release checks, host simulations and 11 Python tests passed. Both boards accepted the scale update and then the fog-free revision via authenticated OTA. Cat and Ant each answered four pings after the final update. Physical display checks remain pending.

> The original Guition CYDs have moved to homelab. Their design, milestones and test results below are historical. Active hardware is [Waveshare Ant, Cat and King](HARDWARE_SETUP.md).

## CYD handoff to homelab

Removed the Guition build profiles and standalone device entry point. The local server rejects the retired controller identities and retains King on seat 3. Browser slots, save formats and the Waveshare OTA commands are unchanged.

PlatformIO compiled camp-s3-ant, camp-s3-cat and camp-king-146. All 78 server tests and 11 shared tests passed. No devices were flashed or physically tested. No production release or Authentik changes were made.

## Standalone LCD-2 landscape camp

Removed the time and activity strip. Cat and Ant now use 320 × 240 landscape for camp, roster and expeditions. The upper 196 rows combine seasonal scenery with the KayKit wooden room from the staged GoblinCamp/dungeon/floor-1.rgb565, embedded as firmware/cyd/kaykit_camp.rgb565. Existing SD cards need no changes.

Both builds passed. Release checks confirmed embedded art, 65 encounters and both OTA slots (Ant 1,551,216 bytes, Cat 1,608,160 bytes). Eleven Python tests and both host simulations passed. MAC-verified Cat (192.168.4.47) and Ant (192.168.4.37) accepted authenticated OTA and each answered four subsequent pings. Serial status, landscape display and touch alignment, roster paging and return from expedition remain unverified on hardware.

## Standalone LCD-2 home layout and caption

Removed the home nameplate and tribe summary panel on Cat and Ant. The camp fills the space between the caption and action buttons. Animation skips the caption rows and unchanged text stays in place. The Tribe screen retains roster details. Both firmware builds, staged card and OTA checks, 11 Python tests and both host simulations passed. MAC-verified Cat (192.168.4.47) and Ant (192.168.4.37) accepted authenticated OTA and each answered four subsequent pings. Serial status, caption stability, scenery taps and button placement remain unverified on hardware.

## Category 1 deployment · Cat completed

Verified Cat’s MAC on COM10, matching partition table and boot sequences 5/4. Wrote only app0 at 0x10000. The 1,571,280-byte image passed flash hash verification. After reboot CAMP-STATUS reported Cat seat 2, touch ACK, tribe size 2, save ready, Wi-Fi at 192.168.4.47 and OTA active. Physical display and touch behavior remain unverified.

## Category 1 deployment · Ant only

After the build checks below, MAC-verified Ant at 192.168.4.37 accepted authenticated OTA and answered four subsequent pings. Serial and screen checks remain pending. Cat was unreachable at 192.168.4.20 and absent from USB. The connected ESP32 was King and was left untouched. Cat still needs deployment.

## Standalone LCD-2 Category 1 · 2026-12-19

Cat and Ant now use a procedural home clearing with individual schedules, paired activities, population-based buildings, lighting, weather, seasonal finds, rare visitors and events, and five touch targets. Pair numbers use leader 0 and stable scout slots. Friendship and rivalry scores influence companion selection. Each tribe checkpoints its own friends1 record every 15 minutes while active at home. Recent changes can be lost on reset. Existing expedition saves and SD pack v1 remain unchanged.

Time sync uses Eastern time with automatic EST/EDT. Before sync, each boot starts at 09:00 in spring, advances one game hour per minute and changes seasons every seven simulated days. Discoveries and visitors are ambient effects.

Both PlatformIO builds passed. Release checks verified the staged 65 encounters, authenticated OTA symbols and both slots for Ant (1,514,288 bytes) and Cat (1,571,280 bytes). Eleven Python tests and both host simulations passed, including roster bounds, weather, routines, touch selection, relationship serialization and expedition recovery. No deployment. Physical rendering, touch, clock sync, NVS persistence, SD playback and OTA on this revision remain unverified. Cat wireless remains unreliable.

## LCD-2 Retreat button · 2026-12-19

Source inspection showed timer updates erased and repainted the expedition footer. The firmware now preserves unchanged footer pixels. Ant and Cat compiled, both passed release checks, and 11 shared tests passed. Both MAC-verified devices accepted authenticated OTA and answered four Wi-Fi pings each afterward. Post-boot serial and physical screen checks remain pending.

## Standalone LCD-2 clearing · 2026-12-19

Ant and Cat now stand on the grass with a contact shadow. Up to four rescued scouts walk beside the leader. Larger groups rotate one scout every eight seconds. Rebuild the embedded clips with `python firmware/cyd/bake_walkers.py <path-to-GoblinCamp>` using the staged card PNGs.

Both builds and OTA size checks passed, along with 11 shared tests, the existing simulation binary and the clearing test for 0–65 rescues. Reviewed a host preview. MAC-verified Ant (192.168.4.37) and Cat (192.168.4.20) accepted authenticated OTA and responded on Wi-Fi afterward. OTA mDNS is disabled. Post-boot serial status and physical screen checks remain unverified.

## LCD-2 expedition label · 2026-12-19

Source inspection found SD playback overwrote the party label every frame. Moved the count to the footer during SD playback. Ant and Cat compiled and passed release checks, 11 shared tests and the existing local simulation test binary. Check the footer during travel and battles on hardware.

Cat received the update by authenticated OTA. The final reply timed out, but read-only USB verification confirmed boot sequences 3/2 and the matching 1,170,432-byte app0 digest. After reboot Cat reported tribe 1, save ready and OTA active. Ant reconnected at 192.168.4.37 and authenticated OTA succeeded. MAC-verified COM9 reported tribe 2 and save ready before and after reboot, with OTA active again. Visual verification remains pending.

## Cat LCD-2 deployment and OTA verification - 2026-12-19

Verified COM10 MAC b8:1f:3f:c9:13:98 and matching partition table. Installed camp-s3-cat in app0 over USB with hash verification and provisioned the unique Windows DPAPI key in .pio/lcd2-cat-b81f3fc91398.ota-key.dpapi. Two standard OTA transfers stalled after authentication with packet loss observed. A continuous TCP transfer using the same ArduinoOTA authentication timed out waiting for the final reply, but boot sequences changed from 1/0 to 1/2. USB verify_flash matched all 1,170,544 bytes of app1 at 0x1f0000 to the release image.

Repeated boots detected GoblinCamp v1, touch ACK, tribe 1, save ready, Wi-Fi 192.168.4.20 and OTA active. Verify slot and digest before retrying ambiguous uploads. Wireless reliability, on-screen touch and animation playback remain to be tested.

## Ant LCD-2 deployment and OTA verification - 2026-12-19

Verified COM9 factory MAC b8:1f:3f:c8:33:28 and partition layout. Wrote only app0 over USB and verified its hash. Used watchdog reset to exit ROM download mode. Confirmed the dedicated OTA credential and authenticated wireless installation of the same camp-s3-ant image at 192.168.4.37. Boot metadata changed from sequences 1/0 to 1/2 (app1). After OTA and another reset, Ant reported tribe 1, save ready, Wi-Fi connected and OTA active. Keep the Windows DPAPI key in .pio/lcd2-ant-b81f3fc83328.ota-key.dpapi. No changes to Cat, King or M920.

Touch acknowledged. One boot missed the SD pack and the latest detected GoblinCamp v1. Physical touch, display, SD playback and persistence of earned rescues through OTA remain untested.

## Standalone LCD-2 foundation - 2026-12-19

Local simulation uses two alternating NVS saves per leader, optional SD animations and authenticated OTA independent of the server. Each tribe starts solo. Reboot restarts the saved phase. Shared raids and Challenge King remain online features. No server changes.

Compiled camp-s3-ant (1,113,568 bytes), camp-s3-cat (1,170,544 bytes) and camp-king-146. Both LCD-2 images fit both 1,966,080-byte OTA partitions. Release checks found OTA password and update symbols, no production endpoint and matching staged artwork for 65 encounters. Catalog validation, 11 shared tests and C++ host tests for full progression, retreat, class retention, phase restoration and save validation passed.

Neither board was flashed. No USB serial ports were visible. Per-board OTA credentials, physical OTA, wireless reconnection, power interruption, touch, display and SD playback remain unverified. See [LCD-2 acceptance](HARDWARE_SETUP.md#wireless-updates).

## Cat LCD-2 installation · 2026-12-18

After USB provisioning, both the setup script and an independent CAMP-STATUS query confirmed Iriwick online in seat 2 with two actions. Wi-Fi was connected and the setup portal was closed.

Verified the Cat build and all 11 shared tests. COM10 reported ESP32-S3 b8:1f:3f:c9:13:98 with 16 MiB flash and 8 MiB PSRAM. Backed up the factory image (3 MiB app slots, slot 0 selected), erased the replacement and verified the firmware write. USB confirmed Cat seat 2, touch ACK, PSRAM and Wi-Fi connected. Ant also reported Wi-Fi connected. No additional M920 reset. Physical display and touch tests remain pending.

## Ant and Cat LCD-2 migration · 2026-12-18

Checked Waveshare's factory example and built camp-s3-ant and camp-s3-cat. All 11 shared tests passed. Ant's original factory app used OTA slot 0 with 3 MiB slots. Saved a local 16 MiB factory image before erasing the new board. Traced an initial boot crash to TFT_eSPI SPI register selection and rebuilt both targets with USE_FSPI_PORT. COM9 Ant (b8:1f:3f:c8:33:28) verified the flash write and reported seat 1, touch ACK, 8 MB PSRAM and an active setup portal. Wi-Fi and Authentik provisioning, visual orientation, physical taps and expedition streaming remain unverified. TF playback is disabled on LCD-2. Cat has not been flashed.

GitHub Actions commit 7f85e44 backed up the M920 database and reset only seats 1 and 2, retaining identities and starter equipment. The reset fixture checked expedition refusal, scope and repeat execution. Verified the maintenance record, backup, level 1 and 0 XP for both seats, 18 inactive recruit records and King's 10 active recruits. The running Camp API showed Pipmere and Iriwick with zero rescues. Original CYDs were untouched.

## Ant and Cat camp menu · 2026-12-17

Filtered Tribe before drawing and hit testing. Source inspection confirmed that Expedition and Challenge King fit on one page without More or Previous. All three Camp builds and 11 shared tests passed. Authenticated OTA succeeded on Ant and Cat. Both replied twice on Wi-Fi after reboot. Screen and tap checks remain pending. King and the server were unchanged.

## Original controller orientations restored · 2026-12-17

Restored the original display and touch mappings. All three Camp builds and 11 shared tests passed. Authenticated OTA succeeded on King and Ant. King confirmed 180° with 3° counterclockwise trim, touch detection and seat 3 online over USB. Ant replied twice on Wi-Fi after reboot. Cat's proposed rotation never reached the device. Physical screen and tap checks remain pending.

## King and Ant rotation · 2026-12-17

Rotated display and touch 180° on King and Ant, including Ant's expedition view. Preserved King's 3° trim and Ant's calibration. All three Camp builds and 11 shared tests passed. Checked coordinate math over both pixel grids. Authenticated OTA succeeded on both devices. King reported 0° plus trim, touch detected and seat 3 online over USB. Ant responded on Wi-Fi at 192.168.4.76 after reboot. Ant's seat, visual orientation and physical taps remain unverified. Cat was not flashed.

## King display alignment · 2026-12-16

Applied a 3° counterclockwise correction estimated from the case photo to the shared display and touch mapping. Built camp-king-146 and passed all 11 shared tests. A numerical simulation checked all 133,344 pixel centers inside the circle and three coordinate round trips. Verified partitions and app0 flash hash on COM8. Provisioned a unique OTA key and successfully deployed the same image over authenticated Wi-Fi. After reboot, USB confirmed the trim, active OTA, touch detection and Rowanvale online in seat 3 with two actions. Visual alignment and physical tap checks remain pending.

## Goblin King challenges · 2026-12-16

Local server and browser changes reserve seat 3 for the King admin controller. Ant and Cat can challenge the King from camp. All 78 server tests and 11 shared tests passed. Browser JavaScript syntax checked. Inspected controller menu rendering in source. GitHub Actions [49815246469](https://github.com/sphillips-1/homelab-m920/actions/runs/49815246469) deployed b0d26f6 without the separate pending controller auto-join change. Two targeted tests passed against the staged module. Verified active service, five installed hashes and live browser options for Ant, Cat and the King. No firmware changes or hands-on hardware checks.

## King fixed orientation · 2026-12-15

Removed IMU polling. Display and touch share the previous upright 180° mapping. Built camp-king-146 and passed all 11 shared tests. Verified partitions and flashed only app0 on COM8. The image hash passed. After reboot USB reported fixed 180° rotation, touch detected, Wi-Fi connected and Rowanvale online in seat 3. Hands-on tilt and touch checks remain pending.

## Ant and Cat local expedition playback · 2026-12-15

Implemented personal Camp responses and local SD countdowns, encounters and boss transitions between 15-second party checks. M920 still handles starts, persistence and shared outcomes. Restart requires a snapshot.

Built cyd-camp-ant, cyd-camp-cat and camp-king-146. All 77 development server tests and 11 shared tests passed. GitHub Actions run 49607867135 released 37b096f. Verified the active service and all three installed file hashes. Cat (.44) and Ant (.45) accepted authenticated OTA and answered at their factory MACs after reboot. King was unchanged. Camp GETs returned HTTP 200 behind the proxy. No USB ports were available for individual seat checks. Hands-on checks of disconnects, party changes, SD playback and traffic remain pending.

## Ant and Cat SD expeditions · 2026-12-15

The controller firmware reads the v1 card pack and caches the current room and animation strips. The local view shows one leader, the opponent, progress and party size. Camp still determines the phase, enemy and outcome. King continues to stream.

All 77 development server tests, two card scene tests against staged release modules with local content, and 11 shared tests passed. Checked all 140 staged RGB565 file sizes and sampled both leaders and all enemy attack strips. Built cyd-camp-ant, cyd-camp-cat and camp-king-146.

GitHub Actions run 49596082776 released 2ecfab4. The M920 service was active with the metadata code installed. Authenticated OTA succeeded on MAC-verified Cat (.44) and Ant (.45), and both responded on Wi-Fi after restart. King was not flashed. No hands-on confirmation of SD mounting, visible animation, frame rate, battery runtime, touch, wake or streaming fallback yet. Check the SD Party badge during a journey and boss fight.

## Controller expedition joining · 2026-12-15

Ant, Cat and Waveshare King now prioritize joining the oldest open raid when Expedition is tapped, including when another player left after the last poll. Browser choices are unchanged. All 75 development server tests passed. Both controller tests also passed with release server modules and local content. Inspected the firmware command path. No firmware changes, device testing or production deployment.

## Waveshare King expedition combat · 2026-12-15

Source inspection found King excluded from the M920 scene requests. The 1.46 firmware now shows live expedition frames in place of the idle portrait. King, Ant and Cat compiled and all 11 shared tests passed. Checked both frame formats against the round bezel and control bounds. Verified the partition layout and flashed only the active application on COM8. The image hash passed. After restart USB diagnostics reported touch detected, Wi-Fi connected and Rowanvale online in seat 3. The initial firmware deployment stalled on loading because the server rejected seat 3 with HTTP 403. Extended the existing authenticated party lookup to King. All four Camp web tests passed, including independent frames for three simultaneous parties. GitHub Actions run 49581830129 deployed ee102d6 successfully. King reported 17 and 23 downloaded frames over consecutive five-second intervals. Visible motion, touch interaction, rotation and return to camp still need hands-on verification.

## King battery power · 2026-12-14

Waveshare's PWR_Key example maps SYS_EN to GPIO 7 and active-low PWR to GPIO 6. King now enables battery power at startup and ignores the initial hold. Hold PWR again for three seconds and release to shut down on battery. USB keeps the board running.

Built camp-king-146 and passed 11 shared tests. Verified layout and flashed the application on COM8 with hash verification. USB status showed SYS_EN high, PWR released, touch detected and Rowanvale online in seat 3. The user confirmed King stayed on after unplugging USB-C without holding PWR. Battery cold start, shutdown and runtime still need hands-on verification.

## CYD raid OTA · 2026-12-14

Ant and Cat accepted their respective raid playback builds over authenticated OTA and answered at their verified MAC addresses after reboot. USB CAMP-STATUS on COM5 confirmed Cat online as Iriwick in seat 2 with two actions. Ant USB status and live raid frame rates on both devices remain unverified.

## CYD raid playback · 2026-12-13

Source inspection found a forced reconnect every five seconds and skipped intervals while the display held the frame buffer. Ant and Cat now reuse HTTPS for header refreshes, disable modem sleep while watching, and target up to 10 fps. USB serial reports downloaded frames and errors. Ant, Cat and King compiled. All 11 shared tests and four Camp web tests passed. No flash or hardware validation yet. Check visible motion across header refreshes, wake, return controls and battery use on both CYDs.

## Per-leader rescue counts · 2026-12-13

The local browser roster credits each current scout to the leader who started its latest successful rescue. Existing saves use reward history to restore credit. Scouts without matching history remain shared and unassigned. Python compilation, JavaScript syntax, 12 dungeon tests and 4 Camp web tests passed. No production deployment or device testing.

## Device summary · 2026-12-13

| Target | Latest recorded evidence | Still open |
|---|---|---|
| Ant and Cat | Raid playback builds installed over OTA. Both responded after reboot. Cat confirmed online in seat 2 over USB. | Ant USB seat check, live raid motion, physical header, wake and touch, reconnect and battery runtime |
| Waveshare King 1.46 | USB image hash verified, IMU and touch detected, flat 180° and seat 3 online. Earlier photo confirmed paired controls. | Final nameplate, tilted orientation and tap alignment, action execution. No OTA key or microSD test. |

This summary reconciles chat reports and source inspection. The [field guide](HARDWARE_SETUP.md) and [deployment steps](DEPLOYMENT.md#waveshare-firmware) supersede older operational instructions below. Previous builds, flashes and photos are dated evidence. During this documentation pass, PlatformIO compiled `cyd-camp-ant`, `cyd-camp-cat` and `camp-king-146`. All 11 shared tests passed. Cat’s TFT_eSPI warning about missing `TOUCH_CS` is expected because Cat reads touch over I²C. No devices were flashed or physically tested.

## King orientation calibration, 2026-12-13

Measured upright (-X) and clockwise (+Y) over USB. Flat and upright now share 180°, clockwise maps to 90°, inverted to 0° and counterclockwise to 270°. All 11 shared tests and seven simulated orientation checks passed. Built and USB-flashed camp-king-146 with hash verification. After reboot COM8 confirmed 180° flat and Rowanvale online in seat 3. Tilted display and tap alignment still need visual verification after the update.

## King auto-rotation, 2026-12-13

Built camp-king-146 and flashed the application on COM8 with hash verification. All 11 shared Python tests passed. CAMP-STATUS confirmed live QMI8658 readings at 0x6b, 180° while flat, SPD2010 touch detected and Rowanvale online in seat 3. The renderer and touch input share one coordinate transform. Physical verification of tilted axis directions and tap alignment is pending.

## King wooden sign, 2026-12-13

The previous photo confirmed paired actions and ground placement. Enlarged King 25%, lowered the action row and added a wooden nameplate. Build, 11 shared tests and circular bounds checks passed. USB flash hash verified. Rowanvale reconnected in seat 3 with one action. Updated visuals and touch remain unverified by hand.

## King round layout, 2026-12-13

Moved King to the grass, placed status above him and paired actions side by side on the Waveshare. The build, 11 shared tests and round button boundary check passed. USB application write verified. King reconnected to Rowanvale in seat 3 with two actions. Physical alignment and tap testing remain open.

## Waveshare King installation, 2026-12-13

Built and USB-flashed camp-king-146 on COM8 after a 16 MB recovery backup. The flash hash verified and all 11 shared tests passed. After reboot CAMP-STATUS reported QSPI initialized, SPD2010 touch detected, Wi-Fi connected and setup portal inactive. The user photo confirmed upright artwork and setup text. Provisioned a new one-year goblin-camp-king app password over USB after HTTP 200 validation. After reboot CAMP-STATUS confirmed Rowanvale online in seat 3 with two actions. Tap alignment and action execution remain unverified. No microSD or OTA key provisioning on this board.

## Fixed expedition header

- 2026-12-13 · Ant and Cat show boss, remaining time and floor together in landscape. Removed the expedition Info button and its touch target. Reviewed the M920 status format, compiled both firmware targets and passed 11 shared tests. Both devices accepted authenticated OTA updates and responded at their verified MAC addresses after reboot. Physical display and touch checks remain pending.

## One-tap CYD expeditions

- 2026-12-13 · [Actions release ee4fe66](https://github.com/sphillips-1/homelab-m920/actions/runs/49137294263) deployed automatic selection of the highest eligible encounter for the controller seat. The M920 service was active and the deployed file matched the committed SHA-256 checksum. Server compilation, 73 server tests and 11 shared tests passed. Inspected the firmware command path. Firmware is unchanged and was not rebuilt or flashed. Physical touch validation remains pending.

## Landscape expeditions

- Ant and Cat rotate during expeditions and return to portrait at camp. A 160 × 84 camera view doubles to 320 × 168 above the touch controls. The renderer tightens party formation and attack distances. The controller retains the last landscape frame during reconnects, superseding the ten-second portrait fallback.
- On 2026-12-13 Ant and Cat firmware builds, 72 server tests and 11 shared tests passed locally. Inspected RGB332 previews of the three skirmishes and Cratebreaker. [Actions release a008716](https://github.com/sphillips-1/homelab-m920/actions/runs/49130989162) succeeded. All three deployed files matched the tested renderer, the service was active and anonymous landscape requests redirected to sign-in. Ant and Cat accepted authenticated landscape OTA updates and responded at their verified MAC addresses after reboot. Cat succeeded on the second transfer. USB seat confirmation, rotation and physical touch checks remain pending.

## Controller expedition continuity

- Ant and Cat keep the live strip in place during status redraws. While online and awake, they hold the last frame for up to 10 seconds during a stream interruption before restoring the portrait.
- On 2026-12-12 Ant and Cat firmware builds and 11 shared tests passed locally. Ant and Cat accepted authenticated OTA updates and answered at their verified MAC addresses after reboot. No USB serial ports were available to check Camp status. Hands-on checks across status refreshes and network interruptions remain pending.

## Three fights and a boss

- The shared browser and controller renderer shows three numbered corridor fights followed by the selected boss. A random reward encounter no longer interrupts the animation. Three dots and a crown show progress in the action strip.
- On 2026-12-12 the local Python compilation check, 72 server tests and 11 shared tests passed. The new sequence test covers a random encounter spanning parts of two fights. Released with a008716. Physical screen checks remain open.

## Live CYD expeditions

- Ant and Cat follow their own party through the browser renderer's 240 × 63 action strip. Awake controllers request up to 6.25 RGB332 frames per second from the Authentik-protected /api/v1/camp/scene route. Idle mode pauses frames. The local dungeon portrait remains available during interruptions.
- On 2026-12-12 all 71 server tests, 11 shared tests and the Ant and Cat firmware builds passed. Tests covered separate raids, idle responses and access checks. [Actions release c81b7fb](https://github.com/sphillips-1/homelab-m920/actions/runs/49033827599) succeeded. The two deployed Python files matched the release with LF line endings and anonymous frame requests redirected to sign-in.
- Both MAC-verified boards accepted authenticated OTA updates and answered after reboot. Physical playback, touch during combat, wake behavior and sustained frame rate remain unverified.

## CYD battery settings and idle polling

- Camp controller firmware defaults to 50% active brightness and turns off the backlight after 60 seconds of inactivity. Saved power settings still apply. Idle Camp polling now runs every 60 seconds, the firmware skips drawing while the backlight is off, and touch or BOOT wake requests a fresh snapshot.
- Ant and Cat firmware builds and all 11 shared tests passed. On 2026-12-11, Ant and Cat accepted their matching firmware over authenticated OTA and answered on the LAN after reboot. Cat reported seat 2 online, 50% active brightness, PWM enabled, and a 60-second timeout over serial.
- Hands-on screen timeout, wake, and battery-runtime measurements remain open on Ant and Cat.

## Camp controller screen timeout

- Camp firmware defaults to switching off the backlight after three minutes without input. Touch or BOOT wakes it. Saved brightness and timeout settings still apply.
- Ant and Cat firmware builds and all 11 shared tests passed. On 2026-12-10, Ant and Cat accepted their matching firmware over authenticated OTA and responded on the LAN afterward. Hands-on timeout and wake checks remain open.

## Browser expedition attack animations

- The four leaders and all 18 scout classes play their Tiny RPG attack clips in corridor skirmishes and boss fights. Travel uses walking clips. Older artwork bundles use a simple strike motion.
- Python byte-compilation, all 71 server tests, and all 11 shared tests passed. A headless browser render exercised all three corridor enemies and a boss fight using the licensed attack strips.
- GitHub Actions deployed `e91e5df` to the M920 on 2026-12-10 and verified the installed attack artwork, existing world ID, and synchronized clock. Signed-out page, camp API, and scene WebSocket requests redirected to Authentik. Signed-in playtesting remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48620781509)

## Cat and Ant model size

- Moved both 1.5× models 8 pixels lower while keeping their feet aligned. A host pixel check verified that all idle frames still fit in all four layouts. Both builds and all 11 shared tests passed. Both controllers accepted the Wi-Fi update and responded after reboot. Physical LCD verification remains open.
- Aligned both 1.5× models' feet to the original ground line. A host pixel check verified the shared baseline and complete idle frames in all four layouts. Both builds and all 11 shared tests passed. Both controllers accepted the alignment update over Wi-Fi and responded after reboot. Physical LCD verification remains open.
- The Cat and Ant Camp controllers now render their character models at 1.5× the original scale after a trial at 2×. A host check confirmed that every resting frame fits in all four portrait layouts. Wide attack frames can extend past the portrait edges.
- Both Camp controller firmware builds and all 11 shared tests passed. Ant and Cat accepted their matching authenticated Wi-Fi updates on 2026-12-10 and responded on the LAN after reboot. Camp sign-in and hands-on LCD verification remain open.

## Browser expedition combat alignment

- Front-rank goblins and ground enemies share the dungeon floor line in corridor and boss fights. Rear ranks stand behind the front rank, large parties keep the same corridor spacing as solo goblins, and the Hellbat hovers above the floor.
- Python byte-compilation, all 70 server tests, and all 11 shared tests passed. Local headless renders covered all three corridor enemies and Cratebreaker with parties of 1, 12, and 24.
- GitHub Actions deployed `d77f1db` on 2026-12-10 and verified the existing world ID after restart. Read-only M920 checks matched both installed renderer hashes and confirmed a synchronized clock. Signed-out page, API, and scene WebSocket requests redirected to sign-in. Signed-in production playtesting remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48617524562)

## CYD Camp button sizing

- All Camp action and navigation buttons use 112 × 40 px touch targets. Menus show up to two actions per page, with Previous and More above the action row and Info above the page controls when needed.
- Both Camp firmware builds and all 11 shared tests passed. A layout check confirmed that the controls fit without overlap and pagination covers menu sizes up to 58 actions. Deployment and physical LCD and touch verification remain open.

## CYD single-action buttons

- A menu with one action uses a centered 112 × 40 px button and touch target, including Run away during raids and Continue on result screens.
- Both Camp firmware builds and all 11 shared tests passed. Deployment and physical LCD and touch verification remain open.

## CYD Back button

- Back and Back to floors use 112 × 40 px buttons with matching touch targets. On menus with one or three actions, Back is centered in the bottom row.
- Both Camp firmware builds and all 11 shared tests passed. Ant and Cat accepted the matching authenticated Wi-Fi updates on 2026-12-10 and responded on the LAN after reboot. Physical LCD and touch verification remain open.

## CYD Camp header

- Removed the legacy class label from the Ant and Cat Camp controller headers. The header shows the goblin name and clan, with a second line when a Camp action is pending.
- Both controller builds and all 11 shared tests passed. Both devices accepted the authenticated Wi-Fi update on 2026-12-10. Ant reported Camp online on seat 1 after reboot, and Cat responded on the LAN after its retry. Cat's Camp sign-in and both LCDs remain unverified.

## CYD two-button layout

- Menus with exactly two actions use side-by-side 112 × 40 px buttons with matching touch targets and an 8 px gap. Larger menus retain the three-column layout and pagination.
- Both Camp firmware builds and all 11 shared tests passed. Ant and Cat accepted their matching authenticated Wi-Fi updates on 2026-12-10 and responded on the LAN after reboot. Camp session and physical LCD and touch verification remain open.

## 24-goblin clearing test

- The clearing can show four leaders and 20 scouts. Overflow scouts still rotate into view every six seconds.
- Python byte-compilation, all 69 server tests, and all 11 shared tests passed. A local render with recruit art confirmed 24 in-bounds tap targets and showed some sprite overlap. Signed-in phone playtesting remains open.
- GitHub Actions deployed `f2eeade` on 2026-12-10. A read-only M920 check matched the renderer hash and confirmed the existing world ID. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48603247187)

## Concurrent browser raids

- Leaders at camp can join an active raid before its boss outcome or start another boss on an accessible floor. A smaller-party option leaves spare scouts at camp. Each raid settles separately, and the roster opens each away leader's raid view.
- Python byte-compilation, JavaScript syntax checking, 69 server tests, and 11 shared tests passed. Host tests covered an in-flight save migration, raids on separate floors, shared raid outcomes, an independent retreat, scout reservation, and WebSocket scene switching.
- GitHub Actions deployed `77bca92` on 2026-12-10. The M920 release verified the existing world ID, an active service, a synchronized clock, and the installed browser script. Signed-in browser playtesting remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48596659994)

## Tiny RPG dungeon enemies

- The three corridor fights use Hellbat, Hellhound, and Lava Slime. All 65 boss rooms use animated Tiny RPG Pack 02 sprites, including Minotaur for Cratebreaker, Warlock for Wickwhistle, and Flame Golem for Clinker.
- Python byte-compilation, all 66 server tests, and all 11 shared tests passed. A headless check loaded 36 animation strips and rendered all 65 boss rooms and the three corridor fights.
- GitHub Actions deployed `685a97f` on 2026-12-10. The release preserved the world ID and checked the installed artwork. Read-only M920 checks matched both renderer files to the release, counted 36 installed strips, and confirmed an active service and synchronized clock. The page, API, and scene WebSocket redirected signed-out requests to Authentik. Signed-in playtesting remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48592170788)

## Rescued goblin size

- Rescued goblins use the regular roster's sprite scale in camp. Wider sprites stay inside the clearing's visible bounds, and two foreground roaming spots have more space between them.
- Python byte-compilation, all 66 server tests, and all 11 shared tests passed. A headless render with the local artwork verified matching sprite scale and selectable targets for all 18 rescue classes.
- GitHub Actions deployed commit `cc581c8` on 2026-12-10. Read-only M920 checks confirmed both installed file hashes, an active service, and a synchronized clock. Anonymous page, API, and scene WebSocket requests redirected to sign-in. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48590862303)

## Camp leader roster

- The browser roster lists the four leaders in save-slot order and shows the shared number of rescued goblins beside each name. Scouts still roam in the clearing and open their menus when selected.
- All 65 server tests and 11 shared tests passed. JavaScript syntax and DOM checks covered roster order, rescue counts as scouts join or leave, and scout selection.
- GitHub Actions deployed commit `c2bfe96` on 2026-12-10. Read-only checks matched the installed JavaScript and HTML hashes, confirmed the existing world ID, and reached Authentik sign-in from the public Camp address. Signed-in browser verification remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48588972405)

## CYD Camp clan labels

- The Ant and Cat handheld headers append ` - Ant Clan` and ` - Cat Clan` to their goblins' names. The second line shows the class without a level.
- Both Camp firmware builds and all 11 shared tests passed. Both controllers accepted the authenticated Wi-Fi update on 2026-12-10 and responded on the LAN after reboot. Camp sign-in and physical LCD verification remain open.

## CYD Camp action feedback

- The handheld keeps its current Camp scene and menu visible while an action is in flight. After 750 ms, the character header shows “Waiting for Camp…” until the reply arrives. The firmware blocks repeat submissions during that wait and gives player actions priority over a queued wake-up refresh.
- Both Camp firmware builds and all 11 shared tests passed. Both controllers accepted their matching firmware over authenticated OTA on 2026-12-10 and responded on the LAN afterward. Camp sign-in and physical LCD and touch validation remain open.

## CYD expedition backdrop

- The Ant and Cat Camp controllers show the same stone dungeon corridor behind their animated goblins during an expedition. Each controller follows its assigned seat and restores the camp backdrop when that goblin returns.
- Both Camp firmware builds and all 34 targeted host tests passed. A host check verified all 19,200 RGB565 pixels against the corridor crop and confirmed both backdrops are present in both firmware images. Physical LCD validation remains open.

## Camp population

- Rescued scouts fill eight roaming spots as the tribe grows. At capacity, one spot changes occupants every six seconds. The browser roster lists the full tribe in save-slot order and shows its headcount.
- Python byte-compilation, the browser JavaScript syntax check, all 65 server tests, and all 11 shared tests passed. Headless coverage verified gradual growth, in-bounds tap targets, and rotation through a full-size tribe.
- GitHub Actions deployed commit `9bfb6d4` on 2026-12-10 and verified that the existing world ID was preserved. Read-only M920 checks matched both installed file hashes to the release. Anonymous requests to the page, API, and scene WebSocket redirected, and the page reached Authentik sign-in. Signed-in browser validation remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48586835252)

## Ant and Cat portrait size

- Aligned Cat's torso with the center of the path between the tents. A host check verified horizontal alignment and room for every sword frame in all four layouts. Both firmware builds and all 11 shared tests passed. Cat accepted the OTA update on 2026-12-10. Physical LCD validation remains open.

- Lowered Ant and Cat to the tents' ground line in the full handheld scene. Shorter layouts preserve room above the status panel for the entire sword swing. A host preview used the current compiled portraits, and host pixel checks covered all 30 frames in all four layouts. Both firmware builds and all 11 shared tests passed. Both controllers accepted the OTA update on 2026-12-10. Physical LCD validation remains open.

- The handheld renderer scales both portraits by their resting silhouette and aligns their feet. The weapon animations fit within all four portrait layouts.
- Both Camp firmware builds and all 11 shared tests passed. A host pixel check measured standing heights and foot positions within one pixel across all four layouts.
- Centered the resting portraits in the handheld camp scene and capped their size in roomier layouts so Cat’s full swing fits. Both builds and all 11 shared tests passed. A host pixel check verified centering and that all 30 animation frames fit across the four layouts. On 2026-12-10 both controllers accepted the update over authenticated OTA and responded on the LAN afterward. Camp sign-in and physical LCD appearance remain unverified.

## Tiny RPG recruit roster

- GitHub Actions deployed commit `3e82a39` on 2026-12-09. The release verified the existing world and all 36 installed recruit art strips. Read-only M920 checks confirmed four leader seats, a synchronized clock, and a rendered scene WebSocket frame. Anonymous requests to the page, Camp API, and scene WebSocket returned HTTP 302. A signed-in rescue remains unverified. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48430572959)

- Rescue pools now use 18 character types from Tiny RPG Goblin Edition. More types become available on Floors 4, 7, and 10. Existing scouts with retired classes receive a type from their original floor and keep their names and save slots. The camp and expedition views use the matching idle and walking artwork.
- Python byte-compilation, all 64 server tests, and all 11 shared tests passed. A local render verified all 36 art strips, both directions, all 18 scout tap targets, and the expedition sprites. The development art lives in the local game data directory. The production workflow installs the private artwork bundle from encrypted Actions secrets.

## Rescued goblin classes

- Rescued goblins get a random cosmetic class from a pool that expands on Floors 4, 7, and 10. The roster and rescue result show the class. Existing recruits receive a class from their original floor, and a recovered goblin keeps its class and save slot. Expedition rules still use party headcount.
- Python byte-compilation, all 64 server tests, and all 11 shared tests passed. Coverage includes all floor pools, save migration, class persistence through retreat and recovery, and class IDs in the expedition roster. This milestone is local.

## Party-size progression

- The browser Camp now uses the expedition party’s headcount for floor access, travel time, and deterministic boss outcomes. Bosses show their minimum party size. Rescues are the progression reward. Class evolutions, XP gain, gear bonuses, and dungeon keys are retired from the browser flow. Existing saves retain their data, and the legacy rules still handle expeditions that were already underway.
- All 63 server tests and 11 shared tests passed, along with Python byte-compilation and the browser JavaScript syntax check. Tests cover floor access after a loss, count-based boss outcomes, older saves, all 13 floors, and the full walking party. This milestone is local.

## Tribe progression

- Browser Camp bosses rescue scouts into stable save slots. Every scout travels with the selected leader and adds five combat power. A failed fight or voluntary retreat loses the last scout in the departing roster. A rematch can recover that scout in the same slot. The four original leaders, shared floor unlocks, equipment, and class artifacts carry forward. Browser training, XP gain, and level requirements have been retired.
- Python byte-compilation, the browser JavaScript syntax check, all 63 server tests, and all 11 shared tests passed. Coverage includes restart recovery, automatic and voluntary retreat, all 13 floors, the 65-member walking formation, and the browser scene WebSocket. The change is local. Production deployment and hands-on playtesting remain open.


## Tiny RPG Camp roster

- Removed the added antennae and cat ears from the browser and handheld artwork. Both firmware builds and 17 Camp tests passed. Both CYDs accepted the updates over Wi-Fi and authenticated to Camp after reboot. GitHub Actions deployed the browser update, and the installed artwork hashes and transparent top padding matched the local exports. The physical LCDs were not visually checked. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48423642104)

- On 2026-12-09, replaced the king's seat 3 artwork with Goblin Elite Orc using its original headgear. No separate crown is drawn. All 17 Camp tests passed. GitHub Actions deployed the roster, and all eight installed sprite hashes matched the local exports. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48421578439)

- Prepared Goblin Archer with antennae for seat 1, Goblin Greatsword Skeleton with cat ears for seat 2, and Goblin Priest with pink hair for seat 4. The browser renderer showed all four tap targets with the original crown sprite in seat 3. Three browser tests, 14 playable Camp tests, and seven shared-contract tests passed.
- Both Camp CYD firmware builds passed with the new portraits and weapon animations. On 2026-12-09, both controllers authenticated and accepted the matching update over Wi-Fi. Fresh authenticated M920 polls verified that seats 1 and 2 reconnected after reboot. The handheld LCDs remain unverified.
- GitHub Actions deployed the browser roster on 2026-12-09. The six purchased artwork strips entered staging through an encrypted Actions secret. Read-only production checks verified all six hashes, the four Camp seats, and the synchronized clock. Signed-out page, API, and WebSocket requests redirected to Authentik. Signed-in visual verification remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48420937927)

## Ant CYD Guard preview

- Replaced the portrait bob with a brief sword raise and return to idle. Both poses use the same foot baseline and corrected palette. Both controller builds and seven shared-contract tests passed. Ant's USB flash hash matched, and Pipmere reconnected in seat 1. Motion on the physical LCD remains unverified.

- Adjusted the Guard portrait palette to neutral steel and brighter olive skin after the original read as blue on the LCD. The baked color check, Ant firmware build, and seven shared-contract tests passed. The USB flash hash matched and Pipmere returned online in seat 1. The revised palette still needs a visual check on the LCD.

- Ant's portrait uses the pixel-art Guard with black antennae and a six-frame idle loop at three bob positions. The host check verified the encoded frames, transparency, and portrait width. Both Camp firmware builds and all seven shared-contract tests passed.
- On 2026-12-09, backed up Ant's active application slot and flashed that slot over USB. The flash hash matched. After reboot, Ant reported Pipmere online in seat 1 with three actions. The physical LCD appearance remains unverified.

## Camp controller Wi-Fi updates

- Both Camp builds passed at under 62% of the application slot, and all 11 shared tests passed.
- On 2026-12-09, provisioned individual ArduinoOTA keys over USB and verified the current LAN leases by MAC. Both controllers authenticated, accepted their matching application images over Wi-Fi, and rebooted. USB status then confirmed Ant online as Pipmere in seat 1 and Cat online as Iriwick in seat 2, with three actions each. Physical display and touch checks remain open.

## Idle expedition approach

- The party now walks through scrolling dungeon corridors using each floor's artwork and tint. The three automatic skeleton fights still punctuate the approach. All 25 targeted server tests and 11 shared tests passed, and a headless preview covered the first three floor themes. GitHub Actions deployed `d3263c1` on 2026-12-09 and verified the existing world after restart. A signed-in expedition remains unverified. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48319959716)
- Dungeon parties cross a scrolling meadow, stop for three automatic skeleton skirmishes, and enter the selected boss room. Skirmish animations follow the server's travel progress, including when a player opens an expedition already in progress.
- Python byte-compilation, 25 targeted server tests, and 11 shared tests passed. A headless render used all four goblins from the release sprite pack. The full server suite stalled locally. The change is in the server renderer and required no firmware build.
- Deployed to the M920 on 2026-12-09 through GitHub Actions. The workflow verified commit `e8f1d2c` against the existing world after restart. The public page, camp API, and scene WebSocket returned HTTP 302 to signed-out requests. A signed-in live expedition remains unverified. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48319057379)

## Cat's male Novice artwork

- Cat in save seat 2 now wears the male Novice outfit with black cat ears. The Camp model catalog records the Barbarian body, unhelmeted Knight head, and Novice outfit for Cat. The artwork release preserved the existing world and player progression.
- Verified all eight Cat animation strips through the full sprite loader, inspected the four views, and passed two targeted Camp rendering tests. GitHub Actions installed the artwork, verified the installed files, and checked the world ID and synchronized clock. This release updated browser artwork. The handheld uses its compiled portrait. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48196706122)

## Expedition movement and facing

- Corrected the KayKit side views so goblins face and travel right on the approach and retreat. Dungeon bosses appear on the right and face left throughout combat.
- Python byte-compilation, all 64 server tests, and all 11 shared tests passed. A local render using the release sprite pack confirmed the directions.
- Deployed to the M920 on 2026-12-08 through GitHub Actions. The release verified commit `83a089c` against the existing world. Signed-out HTTP and scene WebSocket requests both returned redirects after rollout. A signed-in live fight remains unverified. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48195360297)

## Male and female Camp class artwork

- Baked male antennae and female pink-haired KayKit-based outfits for all 21 current browser classes. The art bundle includes versioned model metadata keyed by Camp model ID and class ID. The outfits reuse class equipment silhouettes and distinguish specializations with different silhouettes or palettes.
- Verified all 336 idle and walking strips for dimensions, visible frames, and animation changes. Inspected the three preview sheets. Python compilation and the targeted headless class outfit test passed. The bundle is available for art review and has no production assignment or release.
- Replaced the Barbarian's bearded head in the male variants with the unhelmeted KayKit Knight head and kept the antennae. Verified all 168 rebuilt male strips and confirmed the 168 female strips match the prior bundle. Inspected the male front, side, and back views. Python compilation and the targeted class outfit test passed.
- Lowered the male Warden and Beast Knight breastplates, Brigand shoulder pads, Arcane Trickster neck cloth, and Shaman and Grovekeeper collars. Verified the revised front and side previews, animation strips, and ZIP integrity.

## Camp model metadata

- Added a versioned KayKit model catalog for future artwork assignments. It records the Barbarian and Knight as male and the Rogue and Ranger as female. The seven pink-haired class outfits inherit the Ranger's label. The catalog describes artwork only.
- Verified the catalog against all 88 animation strips in the release checkout. Python byte-compilation and seven targeted headless display tests passed. The broader suite stalled in its first HTTP integration test. This change is local metadata with no firmware or deployment work.

## Per-goblin dungeon clears

- The floor picker only lists unlocked floors with a boss left for the selected goblin. A victory blocks both starting and joining that boss fight until the goblin is reset. Losses can be retried. The shared world still controls floor unlocks.
- Camp save version 3 tracks the reset cutoff for boss wins. The migration uses the original roster reset backup to distinguish wins before and after that reset. All 62 server tests and 11 shared tests passed on Windows, including party eligibility, floor visibility, and reset migration. Python byte-compilation and the JavaScript syntax check passed. No firmware build was required.
- Deployed on 2026-12-08 through GitHub Actions. The workflow tested floor visibility on a copy of the production save before activation. Read-only checks confirmed all four saves migrated with their roster, levels, equipment, and shared dungeon progress preserved. The installed modules matched the release commit and the live camp WebSocket returned a scene. Hands-on validation remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48165607093)

## Class evolution redesign · 2026-12-08

- Implemented the browser Camp's 13-floor dungeon and level-130 cap. Each floor has five bosses and four class artifacts. The evolution gates are levels 1, 11, 21, and so on through 121. The floor limit is tracked per goblin, and the starting discipline combines with each later artifact to produce one of 16 specializations.
- Camp save version 2 preserves legacy classes, held artifacts, and completed evolutions. Active expeditions retain their original loot rules. The handheld adventure protocol still reports levels within its version 1 range.
- Python byte-compilation, the browser JavaScript syntax check, all 60 server tests, and all 11 shared tests passed on Windows. Server checks covered the camp HTTP and WebSocket flow, all 13 unlocks, the level cap, save migration, and solo difficulty and headless rendering for all 65 bosses. Floors 4–13 reuse tinted art from the first three floors. No firmware build was needed.
- Deployed through GitHub Actions on 2026-12-08. After the service passed its checks, the workflow backed up the live save and reset all four goblins to level 1 Novices with zero XP and empty equipment and artifact inventories. Read-only checks confirmed their original names and seats, the same world and dungeon progress, four live scene tap targets, and Authentik redirects for signed-out page, API, and WebSocket requests. Signed-in browser and hands-on hardware checks remain open. The pre-reset backup is `~/goblin-village/backups/goblin-camp/reset-roster-2026-12-08.sqlite3`. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48161173396)

## Browser dungeon floors 1–3

- The local browser build includes The Bone Pantry, The Flooded Watch, and The Ember Foundry. Players can choose an unlocked floor and a remaining boss. A victory records the defeat and fixed artifact or key together. It ends the expedition immediately. Key choices and clears persist in the world database, and cleared floors remain selectable while bosses are standing. The foundry key records the Floor 4 unlock for future content.
- Added nine browser class evolutions alongside the six existing artifact routes. Baked 18 room backgrounds and 15 boss sprites from KayKit assets. The existing camp and expedition preview render the staged dungeon artwork and boss animations with the original Camp roster.
- Python byte-compilation, the browser JavaScript syntax check, all 55 server tests, and all 11 shared tests passed on Windows. The server tests cover the browser HTTP and WebSocket flow, restart recovery, key and artifact rewards, party play, solo difficulty at each floor's level cap, and rendering all 15 bosses. Production deployment and hands-on browser or device checks remain open. This milestone required no firmware changes or build.

## M920 Camp handheld controllers

- Removed the idle “At camp” label, enlarged the goblin portrait to 184 pixels tall at idle, and arranged actions in a bottom row of up to three 74 × 74 touch buttons. Action and information paging are directly above the row.
- Both Camp firmware builds and all 11 shared tests passed. A host geometry check covered touch boundaries, gaps, partial pages, navigation, and portrait clearance.
- Backed up both active application slots, flashed the UI update, and verified both images over USB on 2026-12-08. Ant reconnected as Pipmere in seat 1 and Cat as Iriwick in seat 2. Both reported three actions. Hands-on LCD and touch validation remain open.

- Replaced the Ant and Cat portrait animations with their corresponding KayKit Camp artwork. Both controllers use the dungeon-enabled Camp API and show full-width action buttons, action pagination, and additional status pages. The portrait exporter uses the released front-idle strips.
- Both Camp firmware builds passed at 27.6% static RAM and under 62% app flash. All 11 shared tests and nine dungeon tests passed. Host checks verified the released animation frames and that the floor picker and all 57 current and legacy artifacts fit the controller menu. The broader server test run stalled in controller HTTP integration.
- Backed up both active app slots, flashed only those slots, and verified both image digests over USB on 2026-12-08. Both devices booted and reconnected to Camp after synchronizing their clocks. Ant reported Pipmere in seat 1 with zero actions, and Cat reported Iriwick in seat 2 with three actions. Hands-on display and touch checks remain open.

- Added a looping Craftpix idle animation to the Ant and Cat portrait firmware. Animation redraws the portrait area while the screen is bright and pauses during touch input. Both Camp firmware builds and all 11 shared tests passed. A host check verified distinct frames, stable foot placement, and matching full and partial composition at both portrait sizes. Backed up both active application slots, installed and verified the firmware over USB, and confirmed Ant reconnected as Pipmere in seat 1 and Cat as Iriwick in seat 2. Hands-on LCD and touch checks remain open.
- Deployed 1 XP per connected hour directly to the M920 and removed background Wi-Fi and Bluetooth scanning from both controllers. The server release has no corresponding GitHub Actions run. Future production server updates and server code rollbacks require GitHub Actions. The server preserves partial hours and previously recorded discovery XP. Both firmware builds and all 51 server and 11 shared tests passed. Verified both USB application images, preserved Camp saves, and confirmed that Ant and Cat reconnected and accumulated time on the M920. The first live hourly XP award remains unobserved.
- Deployed the discovery API to the M920 and verified the existing world, four seats, synchronized clock, and signed-out redirects through Authentik. Backed up both 4 MB flash chips, migrated the partitions over USB, and verified the final application hashes. The first image kept Bluetooth active and the CYDs failed to reach Camp. The deployed revision releases Bluetooth between scans so HTTPS can use the recovered memory. Ant reconnected to Pipmere and Cat to Iriwick, both reported PWM enabled with 20% brightness after 300 seconds, and the M920 stored 52 distinct discoveries for each seat on the first successful report. Physical dimming, battery runtime, and the first production noon payout remain unverified.
- Added configurable backlight dimming to Ant and Cat. The default is 20% brightness after five idle minutes, with touch or BOOT restoring active brightness. Idle roster polling slows from 2.5 to 15 seconds while discovery XP scans continue on their original schedule. Both controller builds and all 11 shared tests passed.
- Added daily wireless discovery XP for Ant and Cat. The M920 awards 1 XP per distinct reported Wi-Fi access point or Bluetooth address at noon fixed EST, then purges the prior window's hashes. All 50 server and 11 shared tests passed, including retry deduplication, seat isolation, and rollover across restarts. [Controller upgrade](DEPLOYMENT.md#waveshare-firmware)
- Added a static portrait backdrop from the Camp renderer, with transparent goblin portraits composited over it. Both firmware builds and all 11 shared tests passed, and both layouts were checked in a host preview. Both USB flashes passed hash verification. Ant reconnected to Pipmere after its clock synchronized, and Cat reconnected to Iriwick. The physical LCD appearance still needs a visual check.
- Ant and Cat now open as portrait pets for stable Camp seats 1 and 2. Each displays the matching front-facing Camp artwork, current goblin status, and context-sensitive action buttons along the bottom. Both builds and all 11 shared tests passed. Verified both USB flash hashes and authenticated live status after reboot. Ant reported Pipmere in seat 1 and Cat reported Iriwick in seat 2, each with three actions. Physical portrait and button appearance still need a hands-on check.
- Added portrait controller builds for Ant and Cat. Both use the protected browser Camp API to select existing save slots and submit the actions offered by the M920. Legacy handheld saves remain in their separate storage.
- Both controller builds and all 11 shared tests passed. An isolated API check verified the four-seat roster, a handheld action visible to the browser, and stale-revision replay. The live endpoint redirected an unauthenticated request to Authentik. Both devices were flashed and their controller boot banners verified over USB. Both devices confirmed local credential storage after interactive provisioning. Live roster and gameplay still need a hands-on check. [Controller setup](DEPLOYMENT.md#waveshare-firmware)
- Both devices showed that sign-in was required. The same credential returned HTTP 401 when tested directly from the PC. A read-only check of live Authentik found API tokens and no app-password entries. Camp's existing group bindings were present.
- Created dedicated Authentik service accounts `goblin-camp-ant` and `goblin-camp-cat` in the existing Camp group, each with a one-year app password. Both accounts independently returned the live four-seat roster, both devices confirmed saving their credentials over USB, and the Authentik proxy subsequently logged successful Camp roster requests from the ESP32 client. No gameplay action was performed during verification.

## Cat touchscreen diagnostic

- Ant now shares Cat's portrait layout with touch controls at the bottom. Both firmware builds and all 11 shared tests passed. The Ant USB flash hash matched and Ant reported `Ant portrait bottom controls (app0)` after reboot. Physical display and touch alignment still need hands-on verification.
- Rebuilt both firmware variants and passed all 11 shared tests. Over USB, erased both application slots and the OTA selection records on Ant and Cat, then installed only the current image in the first slot. Verified both image hashes, both empty second slots, and both boots. The partition tables and save regions were preserved. The screen layouts still need hands-on verification.
- Cat now renders in portrait with camp controls and contextual choices in the bottom strip. Both firmware builds and all 11 shared tests passed. Cat's portrait application was flashed over USB and booted successfully. Physical touch alignment in portrait remains unverified.
- Ant runs in landscape with camp actions, confirmations, and reward choices in the leftmost 80 pixels. The first deployment wrote to the inactive slot. That slot was restored from backup, and the update was installed in the active slot. The new firmware reported `Ant landscape left controls (app1)` over USB after reboot. Hands-on verification of Ant's layout remains open.
- Built the Cat firmware and passed all 11 shared tests. Installed the application over USB and confirmed that Cat booted and accepted the serial command to open the touch grid. Both original application slots were backed up before writing to them. [Touch test instructions](HARDWARE_SETUP.md#hands-on-acceptance)
- In a hands-on grid test, the user reported that only the two leftmost columns appeared to register taps in the correct location. Taps in the affected area registered elsewhere. The two columns span approximately the leftmost 80 pixels in 320 × 240 landscape mode. Whether misplaced taps can trigger controls in that strip remains unverified.

## M920 browser camp

- Deployed all seven pink-haired goblin outfits on 2026-12-08. Seat 4's outfit follows her saved class in camp and on expeditions. The updated sprite uses a pink adaptation of the Craftpix Female Goblin's swept fringe, bun, and hair pins. The browser menu no longer shows Boy or Girl. All 56 server tests and the JavaScript syntax check passed. Verified the 56 installed class animation strips, label-free menu assets, four live scene tap targets, preserved world ID, and zero automatic restarts. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48147372820) · [Approved art and previews](https://github.com/sphillips-1/homelab-m920/tree/art/pink-haired-goblin-classes/services/goblin-camp/artwork/pink-haired-classes)

- The pink-haired goblin in seat 4 is always a girl, and the antennae, cat ears, and crown goblins in seats 1–3 are always boys. The browser interaction menu displays this identity from the durable seat, so existing saves and new worlds use the same assignment. All 51 server tests and the browser JavaScript syntax check passed. Deployed to the M920 on 2026-12-08. Four health checks over 15 seconds verified the live roster, existing world ID, synchronized clock, and zero automatic restarts. The live scene returned all four tap targets, the new menu assets were served, and signed-out requests redirected to Authentik. Signed-in browser verification remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48142503514)

- Remade the camp clearing around a torchlit stone arch and recessed dungeon stairs using KayKit masonry, supplies, and smithing props. The entrance is scenery and the existing expedition flow is available from the goblin menus. Python byte-compilation and all 51 server tests passed. Day and night renders with the Adventurers sprites verified roaming and tap targets for all four seats. Deployed to the M920 on 2026-12-08. Verified the new entrance in the live WebSocket scene, four tap targets, the existing world ID, a synchronized clock, and Authentik redirects for signed-out page, API, and WebSocket requests. The direct LAN port remained unreachable. A signed-in browser check remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48139012744)

- Deployed the green KayKit Adventurers 2.0 Barbarian, Rogue, Knight, and Ranger to the M920 in save-slot order on 2026-12-08. The four retain black antennae, cat ears, a crown, and pink hair. Python byte-compilation and three targeted render tests passed. Verified the 32 installed animation strips, the existing world ID, the synchronized clock, and four sprite tap targets on the live upstream scene. Signed-out page, API, and WebSocket requests redirected to Authentik. Signed-in browser verification remains open. [GitHub Actions release](https://github.com/sphillips-1/homelab-m920/actions/runs/48135018435)

- Deployed a browser rendering update for reported iPad flashing. The canvas keeps the last scene visible while the next frame decodes, then draws it with matching tap targets. JavaScript syntax checks, frame recovery checks, and all 51 current server tests passed. The M920 served the new assets with the existing world ID, and signed-out page, API, and WebSocket requests redirected to Authentik. Hands-on iPad verification remains open.

- The Raspberry Pi 4's attached 7-inch DSI touchscreen was reported broken on 2026-12-04, prompting the move to the M920 browser camp. The report concerned the Pi display. In the earlier two-device bench run, both Ant and Cat completed the same expedition and received rewards. Their current hardware condition is unverified.
- Cat was the CYD with unreliable touch input during TamaPoke testing. Its controller responded, but quick taps could report incorrect coordinates or go undetected. The diagnostics did not establish a hardware failure. [Cat touch diagnostic](https://github.com/sphillips-1/homelab-m920/actions/runs/46278813773)

- Authentik SSO went live on 2026-12-04. All 49 server tests passed, and the signed-in browser loaded all four goblins and the rendered scene. Anonymous page, API, and WebSocket requests redirected to Authentik. The live world ID survived the cutover and the old LAN endpoint was unreachable. [Production deployment run 133](https://github.com/sphillips-1/homelab-m920/actions/runs/47412292352)

- The M920 browser uses the Pi 4 renderer and its Craftpix pack. All four goblins appear in save-slot order with black antennae, black cat ears, a crown, and pink hair. The Pi renderer supplies the idle routines, class drills, training countdowns, result markers, expedition scenes and previews, and fixed EST night and blackout schedule. The player can open a goblin's menu from its sprite or the roster. Desktop places controls alongside the clearing and narrow screens stack them below it.
- Deployed the Pi renderer and art on 2026-12-04. Python byte-compilation and JavaScript syntax checks passed. Browser checks against isolated saves covered desktop and mobile layouts, the fourth goblin's training, expedition departure and joining, and switching between the expedition and camp views. Physical phone testing remains open. No CYD firmware build was required.
- The M920 started with a fresh world and preserved it through the art and SSO updates. The systemd user service is enabled, the game listens on the private Docker bridge, and mDNS discovery is disabled. The temporary preview was stopped.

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

## Tiny RPG camp sprite trial

- The local browser preview accepts the extracted Tiny RPG Soldier and Orc pack through `--goblin-sprite-pack`. The four save slots alternate Soldier and Orc and retain their antennae, cat ears, crown, and pink hair. Soldier skin uses green shades. The pack supplies only side views, so the camp reuses them for front and back poses.
- Python byte-compilation and 23 targeted tests passed. The full suite stalled at an HTTP integration test. The headless render verified all 32 clips and the green palette throughout the Soldier animations. The local preview served the page and streamed a scene with hitboxes for all four seats over its WebSocket. The preview uses a separate SQLite save and the Windows host clock.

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
