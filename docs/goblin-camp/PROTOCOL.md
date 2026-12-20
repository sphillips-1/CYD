# Game protocols

## Browser camp

Production uses the same HTTPS origin for the page, the game API, and the scene stream. The Authentik proxy authenticates each connection to [Goblin Camp](https://goblin.shelfgoblin.dev/). The M920 uses a private upstream and has mDNS disabled.

| Method | Route | Response |
| --- | --- | --- |
| GET | `/api/v1/camp` | Protocol version 1 and players in stable, one-based seat order |
| POST | `/api/v1/camp` | Updated roster after a seat action |
| WebSocket | `/camp-scene` | Rendered camp or expedition scene and input regions |

Send a camp action as JSON with `seat`, `revision`, and `action`. Use a seat from 1 to 4, the revision from its latest snapshot, and an action key offered in its `options`. If the seat revision is stale or the action is no longer offered, the server returns the current roster without applying the action. Previewing and starting training are separate commands.

Each player snapshot includes `gender`, derived from the save slot. Seats 1–3 are `boy`, and seat 4 is `girl`.

The browser requests a scene frame with `selected` (a zero-based visual slot or null) and `expedition` (a boolean). The response carries a base64 PNG, the goblin and preview hit regions in 640 × 360 scene coordinates, and the active view. At night the frame uses the Pi lighting palette. During overnight blackout the stream returns `{"blackout": true}`. Frame messages are internal to the browser implementation. Camp save, content, and HTTP protocol versions evolve independently.

## Active Waveshare devices

Ant and Cat run offline. Their local saves, catalog and optional SD pack have separate versions. Wi-Fi supports setup and authenticated OTA.

Every 45 seconds M920 Codex Remote sends King the remaining five-hour and weekly allowances using KCU2 over UDP port 42146. Messages and acknowledgements are authenticated. Percentages are visible on the network. A missing or expired value shows a dash, as do stale readings after 90 seconds. See [King diagnostics](HARDWARE_SETUP.md#waveshare-king-146).

## Historical Camp handheld protocol

None of the three active images starts this controller session.

The Camp client (`firmware/cyd/src/camp_client.cpp`) uses HTTPS through Authentik with the account and app password provisioned over USB. Keep the upstream private. The legacy King account selects seat 3. The firmware reads its assigned entry from the original four leaders. Rescues do not renumber controllers.

- GET and POST `/api/v1/camp?dungeon=true` use the roster and revision rules above. After a stale response, render the returned options before acting again. The M920 selects the encounter for a handheld Expedition command.
- Waveshare King requests `GET /api/v1/camp/scene?view=landscape-v1` during raids. A 200 response carries a 160 × 84 RGB332 frame (13,440 bytes). A 204 ends the current scene fetch. The device rechecks roster state and gives queued actions priority. Waveshare King scales the frame to 184 × 97 within its round layout.
- USB diagnostics use newline-terminated commands at 115200 baud. See [power controls](DEPLOYMENT.md#power-and-wake) and [King telemetry](HARDWARE_SETUP.md#waveshare-king-146). Keep provisioning data out of logs.

## Historical LAN and CYD protocol

The legacy Pi world advertises `_cyd-world._tcp.local.` by mDNS. TXT records include `protocol=1`, `api=/api/v1`, and the durable `world_id` of the SQLite database. The default HTTP port is 8000. The CYD discovers and registers in a background task. It persists the first successful world binding and uses that identity on later boots. A fresh device waits if several distinct compatible worlds respond.

| Method | Route | Response |
| --- | --- | --- |
| GET | `/api/v1/time` | Clock status and UTC Unix milliseconds, or a null timestamp while unsynchronized |
| GET | `/api/v1/world` | World ID, revision, and discovered destination IDs |
| POST | `/api/v1/devices/register` | World, device, owner, and adventurer IDs |

The registration request separates physical device and adventurer IDs. The Pi assigns a persistent owner ID. Repeating the same request returns the stored receipt. Conflicting identity or a changed payload under an existing device-scoped request ID returns HTTP 409. Registration and clock validation use the request (`shared/protocol/register-request-v1.schema.json`), response (`shared/protocol/register-response-v1.schema.json`) and time (`shared/protocol/time-v1.schema.json`) schemas.

Legacy expedition mutations carry stable operation identifiers reused across retries. The legacy world server commits the operation result with its state changes. A repeated identity and operation ID returns the stored result for the original request. A conflicting payload using that ID is rejected. CYDs persist the operation ID before sending a request that can affect both devices.

### Solo expeditions

The first expedition runs in Whispering Woods. The Pi owns its timing, encounter rolls, boss result, and reward record. The CYD owns character progression and the local reward application.

| Method | Route | Response |
| --- | --- | --- |
| POST | `/api/v1/adventures/start` | Accepted expedition and its current snapshot |
| GET | `/api/v1/adventures/current` | Public snapshot for the Pi display, or null when camp is idle |
| GET | `/api/v1/adventures/{id}` | Snapshot and the identified participant's reward when available |
| POST | `/api/v1/adventures/{id}/ack` | Durable receipt confirming reward acknowledgment |

See the adventure schema (`shared/protocol/adventure-v1.schema.json`) for the fields. Private status reads include device and adventurer IDs as query parameters. A retried accepted start receives the same expedition ID with the latest snapshot. HTTP 409 rejects the start. A request rejected because the world was busy stays rejected if a retry arrives after the slot frees. The Pi returns HTTP 503 for new starts while its clock is unsynchronized.

The CYD saves its start intent before sending, and applies each returned reward serial at most once. The shared slot becomes free when the expedition finishes, so pending rewards can be collected independently. Reward acknowledgment is retryable and uses a separate stable request ID.

### Drop-in parties

`POST /api/v1/adventures/{id}/join` uses the start body without `destination_id`. It targets the visible expedition ID and returns the same private status envelope. The CYD saves the join intent before sending it. Accepted retries recover the same membership, and a terminal 409 prevents delayed requests from creating a membership after the cutoff.

Public snapshots expose `party_size`, `party`, `loot_multiplier`, and `joinable`. Party entries identify an adventurer and level. The display uses the roster for arrivals, while the CYD requests `include_party=false` to bound the response size. Reward status and acknowledgment remain private to each participant.

Later protocol work covers character backups and retirement.

`POST /api/v1/devices/appearance` updates a registered adventurer's visual variant and palette. Current firmware also sends `class_id` for the class outfit. Public party snapshots include the appearance when a CYD has published it, including for an active expedition.

## World achievements

`GET /api/v1/world/achievements` reports completed expeditions, bosses defeated, the largest completed party, total expedition time in milliseconds, and the first completed boss victory at each destination. Values come from durable expedition records, so retries and reward acknowledgments leave the totals unchanged.
