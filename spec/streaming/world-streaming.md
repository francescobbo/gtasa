# World streaming: what the game requests

## Purpose

The streamer ([streaming.md](streaming.md)) loads what it is asked for. This page describes **who
asks for what, and when**: the per-frame update that requests the map models around the camera,
the LOD models seen from high up, collision files and IPL files around the player, the population
models (cops, zone peds, gangs, zone cars), the blocking "load scene" used for teleports, interior
changes, and the graphics that are deleted as the player moves away.

## Concepts

- **Camera position**: most map requests are centred on the camera, not the player. Collision and
  IPLs are centred on the player (or on the player's remote-controlled vehicle).
- **Height above ground**: camera z minus the ground height under the camera. Above **50 m** the
  game streams LOD models instead of detailed ones and stops population streaming.
- **Sectors**: the 50 m sector grid, the 16 × 16 repeat grid and the 200 m LOD grid of
  [world/sectors.md](../world/sectors.md). Map entities (buildings, dummies) sit in the sector
  lists; the streamer also scans the **object** list of each repeat sector.
- **Graphics (RW object)**: an entity of a loaded model is drawn only once it has created its own
  graphics instance from the model. Deleting an entity's graphics does not unload the model;
  removing the model needs the model to have no users ([core/model-info.md](../core/model-info.md)).
- **Area**: the current interior number (0 = outside). Entities of another area are neither
  requested nor given graphics; area **13** means "every area".
- **LOD distance factor**: a camera value (draw-distance setting) that multiplies every model's
  draw distance.
- **Scan code**: the world's de-duplication counter ([world/sectors.md](../world/sectors.md)); each
  request scan takes a new value so an entity in several sectors is handled once.

## Behaviour

### Per-frame update **[V]**

Once per frame (see [core/frame.md](../core/frame.md) for its place in the frame):

1. The request count is recorded for the load monitor (a profiler; it has no effect on streaming).
2. Nothing else happens while the game is paused (user pause or code pause).
3. *h* = camera height above ground.
4. If IPL/collision streaming is enabled (a script switch; enabled by default) and the renderer did
   not report a missing visible model this frame:
   - *h* < 50: if the cull zone at the camera allows it (*World models around the camera*), request
     the world models around the camera with no flags;
   - *h* ≥ 50 and the current area is 0: request the **LOD models** around the camera with no flags.
5. Every 128 frames (frame counter mod 128 = 106): "water nearby" = (camera z < 500 and a water
   path node lies within **80 m** of the camera), else false. It controls how many boat models are
   kept ([streaming.md](streaming.md), *Free a vehicle model*) and whether boats are chosen as
   zone cars.
6. If IPL/collision streaming is enabled, animation streaming is not blocked, the current area is
   0, no replay is playing back, and *h* < 50: **population streaming** (below): zone cars and
   gangs; then, unless the streamer is very busy, the wanted-level and zone models and the zone
   peds.
7. The channels are serviced ([streaming.md](streaming.md), *Servicing the channels*).
8. With the player's position *P*: if the player controls a remote-controlled vehicle at *R*:
   the collision "extra position" is set to *P*, collision is streamed around *R* and loaded now
   around *R*, the IPL extra position is set to *P*, IPLs are streamed around *R* and loaded now
   around *R*. Otherwise collision streamed and loaded now around *P*, then IPLs streamed and loaded
   now around *P* (*Collision* below; IPLs: [formats/ipl.md](../formats/ipl.md), *Streaming the
   IPLs while playing* and *Loading at once*).
9. Every **plain request** (none of the flags `0x02`, `0x04`, `0x08`, `0x10`) still waiting in the
   requested list is removed.

Step 9 means a model requested without flags is read only if a channel takes it during the same
frame's step 7; otherwise it is dropped and must be requested again next frame. Because the
request scans run every frame, this keeps the queue limited to what is near the camera **now**.

### World models around the camera

The request scan around a point *p* with request flags *f*: **[V]**

1. Radius *r* = **80 m** outside (area 0), **40 m** in an interior. Box = *p* ± *r* on x and y
   (each edge rounded to single precision).
2. *k* = (int)(*r* ÷ 50) (1 outside, 0 inside). The centre sector (cx, cy) of *p* and the sectors
   of the box edges use the sector formula of [world/sectors.md](../world/sectors.md)
   (floor(float32(v ÷ 50 + 60))). The **centre is not clamped**; the box's low sectors are clamped
   at 0 and its high sectors at 119.
3. A new scan code (on wrap-around, only the building and dummy entities of the 120 × 120 grid have
   their stored codes cleared; repeat-sector and LOD entities keep theirs).
4. For each sector (x, y) of the range, with *d²* = (x − cx)² + (y − cy)²:
   - *d²* ≤ (*k* − 1)² (signed integers): **inner** sector: its building list, then the object
     list of its repeat sector ((y mod 16) × 16 + (x mod 16) with the unclamped loop values), then
     its dummy list, with no distance test;
   - (*k* − 1)² < *d²* ≤ (*k* + 2)²: **rim** sector: the same lists with the distance test;
   - else nothing.
   Rows (y) are the outer loop, columns (x) the inner loop.
5. An entity is considered once per scan (its scan code is set before any other test, so a rejected
   entity is not looked at again in this scan). It is skipped if its model is loaded, if it is
   flagged as not streamed **[?]** (an entity flag), if its area is neither the current area nor
   13, if it is flagged invisible or not "visible" **[?]** (two entity flags), or if its model has
   a time-of-day range that excludes the current hour (with on hour *a* and off hour *b*: visible
   when *a* ≤ *h* < *b* if *a* ≤ *b*, else when *h* ≥ *a* or *h* < *b*; *a* = *b* never). Models
   being requested or read are requested again (harmless).
6. Distance test (rim sectors): *lod* = float32(draw distance × LOD factor), *L²* =
   min(float32(*lod*²), float32(*r*²)); the entity's position must be strictly inside the box
   (min < p < max on x and y) and float32((*p*ₓ − x)² + (*p*ᵧ − y)²) < *L²* (strict).
7. A passing entity: if its model already has graphics (it is loaded but this entity was never
   given its own instance) the entity creates its graphics; then the model is requested with *f*.

**Cull-zone condition** (step 4 of the update): the scan runs when the cull zone at the camera
has attribute bit `0x80`, or does not have bit `0x800` (cull zone attributes:
[formats/world-config.md](../formats/world-config.md)). **[D]**

### LOD models from high up **[V]**

LOD scan around the camera with flags *f*: *r* = the renderer's stream range of this frame (the
camera's far clip distance, or 300 in some render paths **[D]**, phase 5). The 200 m LOD grid
cells from (int)((*p* − *r*) ÷ 200 + 15) to (int)((*p* + *r*) ÷ 200 + 15) (truncation towards
zero, no float rounding; low ends clamped at 0, high ends at 29) are walked, rows outer; every LOD
entity goes through the same filters and the distance test of a rim sector (box *p* ± *r*).

### Requests from the renderer **[D]**

The renderer (phase 5) walks the visible sectors every frame. For an entity it would draw whose
model is not loaded, when the entity is on screen and IPL streaming is enabled (and the player is
not flying high in a vehicle): if the entity is in view and not occluded, the renderer sets the
**visible model missing** flag for this frame and requests the model with no flags; otherwise it
requests it only if the flag is clear or no request is queued. The flag makes the streamer *very
busy* and stops the radius scan of the next update (step 4), so the queue holds only what is on
screen. The flag is cleared at the start of each render scan.

### Graphics of entities **[V]**

The **RW-object list** holds the entities that have graphics (1000 nodes). An entity that creates
its graphics is put at the newest end; vehicles and peds are not put in the list. If the list is
full, the graphics of the oldest entity not flagged "keep graphics" are deleted first (which frees
its node); if no entity can be deleted, the new entity is simply not put in the list. **[D]** The renderer moves entities it draws towards the newest end of the list each
frame (render pages), so the oldest end holds entities not drawn recently; this is the order used
by *Distant entities* ([streaming.md](streaming.md)).

Graphics are deleted:

- by the memory logic ([streaming.md](streaming.md): *Distant entities*, *The sector sweep*);
- on **load scene** and **reset**: every entity of every sector's building and dummy lists and
  every repeat sector's object list, except those flagged "keep graphics" **[V]**;
- on **teleport**: with (px, py) the destination's sector (unclamped), the same lists of every
  sector (x, y) with |px − x| > 3 **and** |py − y| > 3 (strict). Only the four corner regions are
  cleared; the band of 7 sector columns and 7 sector rows through the destination keeps its
  graphics, however far away **(original bug)** **[V]**;
- on an **area change**: every building, every object of the "map object" kind, and every dummy
  that has graphics, whose area is neither the new area nor 13, unless flagged to keep them **[V]**;
- when a model is removed: the model's graphics go, so entities using it lose theirs.

### Collision **[V]**

Collision files ([formats/col.md](../formats/col.md)) are streamed per **slot** with the slot's
rectangle, which was grown by **120 m** on each side at start-up (all tests below use the grown
rectangle). Collision streaming does nothing while IPL/collision streaming is disabled.

**Candidates**: a quad tree over the map (3 levels) holds the slots in its leaves; a point query
visits the root-to-leaf path of the point (choosing children by the node's midpoints) and runs the
test on every slot stored along it. A point outside the map still reaches an edge leaf. The test
alone decides.

**Required tests** (the *request area* *a*, point (x, y)); comparisons are inclusive, done in
extended precision with the margins as double constants:

- **normal** test: the slot is required if the point is inside its rectangle; **interior** slots
  only when *a* ≠ 0;
- **reduced** test: the point must be inside the rectangle shrunk by **80 m** on each side (40 m
  beyond the file's real rectangle); for *a* = 0 only non-interior slots, otherwise only interior
  slots.

Marking around a point for an area (−1 = the player's area, or the current area without a player)
uses the normal test when the area is the current area, else the reduced test.

**Each frame** (streaming around the player's position):

1. Look-ahead: if the player exists, look-ahead is allowed and the player is in a vehicle,
   x += 20 × speed x and y += 20 × speed y (velocity in the game's per-frame unit; computed in
   extended precision, stored as single). There is no clamp.
2. Marking at that point with the player's area (normal test if it is the current area, else
   reduced).
3. If an **extra position** is pending (set by entrances/exits and for remote-controlled vehicles),
   marking around it with the current area (normal test).
4. Every vehicle and ped of the **mission clean-up list** (75 entries) whose handle is still valid:
   vehicles with status `0x28` in the status bits (wrecked **[?]**) and peds in the two dead/dying
   states are skipped, and so is any entity with either of two "no streaming" physical flags; the
   others get the **reduced** test around their position in their own area (always reduced, even
   in the current area).
5. For slots 1–254 (slot 0 is the `generic` slot): if not required, not procedural (`procobj`,
   `proc_int`, `proc_int2`) and its reference count ≤ 0 (signed): removed if loaded. Otherwise
   (required, procedural or referenced): requested with flags `0x18` (keep request + priority) if
   not loaded; the required mark is cleared.
6. Unless the call was made without look-ahead, the extra position is cleared (also when there was
   no player or vehicle).

"Loaded" in step 5 is the slot's own loaded mark (set when its file was read successfully).

**Load now** (each frame after step 6, and from load-scene code): nothing if disabled, or if the
player exists and is not in the current area. Marking with the normal test. Then for each required
slot, in slot order: if the point is inside its rectangle **shrunk by 110 m** (10 m beyond the
file's real rectangle) and its resource is not loaded: request it (`0x18`); if the screen is not
fading, show `LOADCOL`; suspend the game clock; load all **priority** requests; resume the clock.
This is done **per slot**. Every required mark is cleared. The game stops until the collision under
the player is there.

**Has collision loaded** (scripts, mission code): marks around the point for an area; false if a
required slot whose rectangle shrunk by 110 m contains the point has not its loaded mark. **Request
collision** (scripts): marks, then requests (`0x18`) every required slot whose shrunk rectangle
contains the point, loaded or not.

**Remove unused collision** (memory emergencies): every slot whose resource has neither `0x02` nor
`0x04` is removed.

The request area is one shared value that each marking step overwrites: a test always uses the
area of the marking step that called it.

### IPL files, path areas

IPL slots follow the same pattern with their own margins and look-ahead; see
[formats/ipl.md](../formats/ipl.md) (*Streaming the IPLs while playing*, *Loading at once*). Path
areas are requested by the path streamer every 512 ms of game time
([formats/path-nodes.md](../formats/path-nodes.md), *Which areas are loaded*) with flag `0x04`
(urgent) or `0x08` (normal).

### Load scene **[V]**

Load scene at *p* is the blocking load used after teleports, at the start of a game, after a
death or arrest and by scripts:

1. The level (city) at *p* and the player's position (0, 0, 0 without a player) are noted; the
   load-scene flag is set.
2. Every queued request with none of `0x02`, `0x04`, `0x08`, `0x10`, `0x20` is removed (walked
   from the back of the queue).
3. The "visible model missing" flag is cleared.
4. Every streamed entity loses its graphics (*Graphics of entities*).
5. Every building flagged as a big building (LOD entity) that is in the current area (or 13),
   visible at this hour, and closer to *p* (3D) than its draw distance × LOD factor and not
   farther than the camera far clip + its bounding radius, gets its model requested (no flags)
   **[D]** (the distance test is in render code).
6. IPLs around *p* are streamed without look-ahead.
7. Load all requests.
8. The world models around *p* are requested with flag `0x20` (*World models around the camera*).
9. Radar map tiles around *p* are requested (radar page, phase 4); path areas around *p* are
   requested ([formats/path-nodes.md](../formats/path-nodes.md), *Load scene*).
10. In area 0: if the population is enabled and the zone at *p* differs from the zone at the
    player's position, five times (each only if a current zone exists): a car group is chosen
    for the **current** zone and a random car of that group that is not loaded yet (up to 16
    tries) is requested with `0x08`. Then, in area 0 always, the cop models of the level at *p* are
    requested (*Cops* below).
11. Load all requests again.
12. Every entity around *p* (same radius and sectors as step 8) of the current area (or 13) that has
    no graphics creates them.
13. Flag `0x20` is cleared from **every** resource; the load-scene flag is cleared.
14. If a player ped exists, the population is created (phase 3; around the player, not *p*).

While the load-scene flag is set, the memory logic does not use the distance-based eviction
passes ([streaming.md](streaming.md), *Freeing one resource*).

### Teleport **[V]**

When the game moves the player far (respawn, script teleports), it "sorts out streaming and
memory" at the destination *p* with heading *h*:

1. The game clock is suspended.
2. The camera's far clip becomes the time-cycle far clip at *p*.
3. Every queued request is removed; the channels are flushed.
4. Graphics far from *p* are deleted (*Graphics of entities*).
5. Two renderer cache calls **[?]**.
6. Collision around *p* is streamed without look-ahead, IPLs around *p* likewise, then everything
   requested is loaded.
7. A render scan from a virtual camera at *p*, looking horizontally along *h*, requests the models
   it would draw, with flag `0x20` **[D]**.
8. Load scene at *p*.
9. The game clock resumes.

### Interior changes **[D]**

The streaming side of entering or leaving an interior (the entrance/exit logic itself: phase 4):

- When the transition starts (screen fades), the collision and IPL **extra positions** are set to
  the destination, so their slots are loaded there; if the destination needs it, the world models
  around the destination are requested with `0x20` and the path areas at the destination are
  requested.
- When the current area changes (entrance/exit, script "set area", respawn), the graphics of
  entities of other areas are deleted (*Graphics of entities*); from then on the scans use the 40 m
  radius (interior) or 80 m (outside) and the area filter.
- Population streaming (below) runs only in area 0.

### Population models (streaming side) **[V]**

What the population systems (phase 3) choose is on their pages; here is what they request.

**Zone cars and gangs** (step 6 of the update, skipped when the player is in a plane, or in a
helicopter moving faster than **0.1** per frame horizontally):

1. Every 64 frames, if fewer than 3 vehicle models are "appropriate" for the zone, one zone car
   model is chosen and requested with `0x08`.
2. **Gangs** **[V]**: the set of gangs present = gangs 0–9 whose density in the zone is not 0;
   with the gang cheat gangs 0–7 are added; during a gang war the attacked gang is added when the
   player is closer than **150 m** (2D, strict) to the war's position. If the set equals both the
   "gang peds loaded" and the "gang cars loaded" sets, nothing happens. Otherwise for each gang:
   - appears (not in the peds set): its two current ped models (cycle index mod group size, and
     the next one) are requested with `0x08`, and the gang joins the peds set; leaves: **every**
     member of its ped group is made no longer needed (model and dictionary), and it leaves the
     peds set;
   - cars: if the gang's loaded-car list already holds a vehicle, nothing more for this gang.
     Otherwise, if it appears in the cars set: a random car of the gang's car group
     (`rand()` mod group size) is requested with `0x08` unless loaded. If it leaves: each car of
     its (empty) loaded-car list would be released; since the list is empty this does nothing, so
     **gang cars are never released here (original behaviour)**; they go through the normal
     vehicle eviction.
   - At the end the cars set becomes the new set.
3. When the zone's population type changes, all loaded vehicle models are re-sorted into the
   appropriate / inappropriate lists.

**Wanted level and zone models** (only when not very busy):

1. **Cops**: in area 0, the cop ped and cop car of the current level (city) are requested with
   `0x02` every frame: country sheriff `csher` + `copcarru` (level 0), `lapd1` + `copcarla`,
   `sfpd1` + `copcarsf`, `lvpd1` + `copcarvg`; set 4 is `lapdm1` + `copbike`. With a wanted level
   of 1 or 2 in a city (and the bike set not blocked by a script), the game switches between the
   city set and set 4 when the game time passes a random deadline 30 000–50 000 ms after the
   previous switch (the deadline is not reset when the switching stops). Once the wanted set's ped
   and car are both loaded, the cop models of levels 0–3 other than the wanted one are made no
   longer needed (car and its dictionary always; ped and its dictionary only when not on set 4).
   Set 4 itself is never released here.
2. SWAT (`enforcer`, `swat`), FBI (`fbiranch`, `fbi`), army (`rhino`, `barracks`, `army`) and
   helicopters (`polmav`; `vcnmav` when more than one heli is required and a game switch allows
   it): requested with `0x02` while the wanted level requires them, else made no longer needed (the
   ped model only once its vehicles are not loaded).
3. One ped model of a fixed ped group is kept: *want* = none, unless a weather value is above
   0.03 (strictly; the float compared with the double nearest to 0.03f) **[?]** (which weather
   value): then *want* = 3 when the weather region is 2, else by the zone's race bits (bit 0 → 0,
   bit 1 → 1, else 2). Member *want* is requested with `0x02`; every other member (model only, not
   its dictionary) is made no longer needed.
4. A countdown of 350 updates: when it has run out (below 0) and the number of loaded vehicle
   models is at most the vehicle limit and a zone exists, one more zone car model is requested and
   the countdown restarts; otherwise it stays expired and is retried every update.
5. A script switch requests four configured models with `0x02` for one update; once the switch is
   off they are **removed** (not just released). The switch must be set again every update.

**Zone peds** **[V]**: 8 ped model slots and a count. Nothing happens without a zone or while a
special population (cheat) is active.

- When the zone's population type changes: every filled slot is released (model and dictionary
  made no longer needed) and emptied; *n* = max(old count, 4); count = 0; for slots 0 … *n* − 1 a
  ped model is chosen (phase 3; it may fail): it is requested with `0x02 | 0x08`, then `0x02` is
  cleared (so it can be evicted once unused), the count increases and the slot takes it; a failed
  choice leaves the slot empty. The swap timer is set to 299.
- Otherwise, while the swap timer is ≥ 0 it decreases by 1. When it is below 0: find the first slot
  that is empty or whose model has no users; if there is one, choose a model; if it differs from
  that slot's model and the choice succeeded: request it as above; if the count is 8, the old model
  is released and its slot emptied, else the count increases; the new model goes into the first
  empty slot; the timer becomes 300. If any step fails the timer stays below 0 and the swap is
  retried next update.
- Then, in every case except the early return: the **gang cycle**. A gang timer counts down from
  550; when it is below 0 the cycle index advances (mod 21) and the timer restarts at 550; for each
  gang in the gang-peds set, the members at positions old, old + 1 (mod group size) that are not at
  new, new + 1 are released (model and dictionary), and the members at new, new + 1 that were not
  at old, old + 1 are requested with `0x02` (model only).

**Car model lists**: a vehicle model that finishes loading is added to the loaded-vehicle list and
to one of: *special* (boats), *appropriate* for the current zone, or *inappropriate*; and to the car
list of every gang whose car group contains it. A removed vehicle model leaves all lists. **[V]**

### What is removed as the player moves

There is no explicit "unload everything behind" step for map models. Removal happens through:

- the per-frame drop of plain requests (update step 9);
- **collision** and **IPL** slots that are no longer required (unloaded each frame);
- **path areas** outside the wanted squares ([formats/path-nodes.md](../formats/path-nodes.md));
- the **memory logic** when a new resource needs room: least-recently-used resources first, then
  distant or off-screen entities, then the sector sweep behind the camera
  ([streaming.md](streaming.md));
- population models made "no longer needed" and then evicted like the rest.

So detailed models of a district stay in memory after the player leaves it until the budget needs
the room.

## Interactions

- [streaming.md](streaming.md): requests, flags, removal, memory logic.
- [world/sectors.md](../world/sectors.md): grids, cell formulas, scan codes.
- [formats/ipl.md](../formats/ipl.md), [formats/col.md](../formats/col.md),
  [formats/path-nodes.md](../formats/path-nodes.md): slots and their own streaming.
- [core/entities.md](../core/entities.md): entity flags, area code, graphics.
- [core/model-info.md](../core/model-info.md): draw distance, time-of-day range, users.
- [core/frame.md](../core/frame.md): where the update runs.
- Renderer (phase 5), population and cops (phase 3), entrances/exits, scripts, radar (phase 4).

## Fidelity notes

- Map requests are centred on the **camera**; collision and IPLs on the **player**.
- Above 50 m only LOD models are requested and no population is streamed.
- The inner/rim split uses squared **sector** distances: outside (*k* = 1) only the camera's own
  sector is inner and rim sectors go up to *d²* ≤ 9; in an interior (*k* = 0) the camera's sector
  and its 4 direct neighbours are inner ((0 − 1)² = 1) and rim goes up to *d²* ≤ 4. The box range
  limits both.
- Plain requests last one frame.
- Collision look-ahead is 20 frames of velocity with no clamp; IPL look-ahead differs
  ([formats/ipl.md](../formats/ipl.md)).
- Cop models are re-requested every frame with `0x02`, so they are never evicted while the level
  stays the same.

## Open questions

- Entity flags tested by the request scan (not streamed, visible) and "keep graphics": names on
  [core/entities.md](../core/entities.md) once identified.
- The game switch that allows the second police helicopter model.
