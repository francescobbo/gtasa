# The world manager

## Purpose

The world manager owns the set of entities that exist in the game world. It adds entities to and
removes them from the spatial grids ([sectors.md](sectors.md)), keeps the list of entities that need
a per-frame update (the **moving list**), and runs that update once per frame in a fixed order:
events, animation, control (AI and driving decisions), collision and shift passes, then the systems
that must run after movement. It also provides area operations used by scripts and game logic
(clear an area, remove vehicles in a box, call off chases, set an area on fire) and the clean-up of
entities that fell through the map.

## Concepts

- **In the world**: an entity is in the world when it is in the grid lists. Creating an entity
  does not put it there; the creator adds it.
- **Moving list**: a list of the entities the world updates each frame. Vehicles, peds and
  objects are in it unless they are static; animated buildings with an animation are also in it (see
  [core/entities.md](../core/entities.md)). New entries are put at the head.
- **Special-object list**: objects that have their own extra per-frame step (owned by the objects
  page, phase 3).
- **Static**: an entity flag; a static vehicle, ped or object stays in the grids but leaves the
  moving list. A collision or explosion can make it non-static again, which puts it back.
- **Frozen** **[?]**: a second entity flag with the same effect on the moving list (set by script
  commands and for some mission vehicles; meaning beyond that not traced).
- **Marked for removal**: an entity flag; the world deletes the entity at its next control pass.
- **Settled** / **unsettled**: two entity flags that the collision and shift steps set; the world
  uses them to decide which entities get another collision pass (meanings: physics page).
- **Postponed**: an entity flag a ped or vehicle sets in its control step when the entity it stands
  on has not been processed yet; it is processed again in a second pass.
- **Area code** (interior number): every entity has one byte; the world has one **current area**
  (0 = outside). See *Areas and interiors*.
- **Players**: the world holds **two** player records; one of them is the **current player**. Most
  "player" operations take a player number, where −1 means the current player.

## Data

| State | Type | Notes |
|---|---|---|
| Moving list | doubly linked list of entities | head insertion |
| Special-object list | doubly linked list of objects | |
| Current area | integer, 0 = outside | the area the camera / player is in |
| Two player records | ped, remote-controlled vehicle, wanted state, … | owned by the player pages (phase 3) |
| Current player index | 0 or 1 | |
| Ignored entity | entity or none | skipped by line tests ([queries.md](queries.md)) |
| Line-test options | a float and three on/off options | see [queries.md](queries.md) |
| Cutscene-only mode | two flags | see step 6 of the update |
| Forced-control flag | on/off | on during the second control pass |
| Collision-pass flags | two on/off values | tell the collision and shift steps which pass runs (physics page) |
| Frame counter | 32-bit | owned by the timer ([core/timer.md](../core/timer.md)) |

## Behaviour

### Adding an entity **[V]**

1. Copy the entity's position and rotation to its render object, if it has one, and update the
   render frame.
2. Insert it into the grids by its bounding rectangle ([sectors.md](sectors.md)).
3. If it is not a building, not a dummy, not static and not frozen: add it to the moving list.

### Removing an entity **[V]**

1. Remove it from the grids.
2. If it is a vehicle, ped or object: remove it from the moving list.

Removing does not delete. **Deleting** an entity through the world means: a vehicle or object is
removed and destroyed; the player's ped is only removed (never destroyed here); any other ped goes
through the ped population's remove-ped routine ([peds/population.md](../peds/population.md)), which
also handles its group and references.

**Dropping references.** When an entity is destroyed, every ped, vehicle and object (other than it)
forgets it as a recent collision partner; peds also forget it as the entity they stand on, and
vehicles drop their own references to it (their virtual "remove references to vehicle" step). **[V]**

### Start-up and shutdown

- **Initialise** **[V]**: all world flags and line-test options are cleared, the ignored entity is
  cleared, and the IPL store is created (its pool, the `generic` slot and its quad tree; see
  [formats/ipl.md](../formats/ipl.md)).
- **Shutdown** **[V]**: the IPL store is shut down; then every entity in every LOD list, every
  vehicle, ped and object in every repeat sector, and every building and dummy in every sector is
  removed and destroyed, in that order. Lists left non-empty are reported (debug text only) and
  emptied. The moving list and the special-object list are emptied, and both player records' data
  is cleared.
- **Before a new game** **[V]**: if a cutscene is running it is cleared; all projectiles are
  removed; objects of the two temporary object kinds are deleted; another reset runs **[?]**; every
  ped and vehicle in every repeat sector is deleted (peds first, in each cell); pickups are
  re-initialised; another pool reset runs **[?]**.

### The per-frame update **[V]**

Called once per game frame by the game's process step (order of the whole frame:
[core/frame.md](../core/frame.md)). The steps, in order:

1. For each moving entity that is a ped: copy the **global events** into the ped's event list.
2. For each of the **8** ped groups that is active: hand the global events to the group.
3. Deliver the scripted ped events whose time has come, then the group events whose time has come.
4. Empty the global event list.
5. Every 64th frame (frame counter & 63 = 0): prune stale entity references (all peds, vehicles,
   objects).
6. **Cutscene-only mode**: if both cutscene flags are set, then for each of the **50** cutscene
   object slots that holds an object which is in the grids: animation step, control step, collision
   step, update its render frame. **Then the update ends** (no other entity moves this frame).
7. **Animation pass**: every moving entity not marked for removal gets its animation step.
8. **Control pass**: for every moving entity (list order):
   - marked for removal: it is deleted as in *Removing an entity* (the player's ped only leaves the
     world);
   - otherwise its **control step** runs; if it is now static or frozen it leaves the moving list.
9. **Postponed pass**: with the forced-control flag on, every moving entity that is marked postponed
   gets step 8 again. Then the flag is cleared.
10. Every object of the special-object list gets its special step.
11. **Collision passes** (skipped during replay playback, see below). In each pass the list is
    walked in order and only entities that are **not settled** take part:
    1. Pass-flag A = 0. One pass: collision step, update render frame.
    2. Pass-flag A = 1. Four more identical passes.
    3. One pass: mark the entity unsettled, collision step, update render frame, and if it is still
       not settled mark it unsettled again.
    4. Pass-flag B = 0. One **shift** pass: shift step, update render frame, mark unsettled if still
       not settled.
    5. Pass-flag B = 1. A second shift pass as 4; in addition, an entity still not settled whose
       status value is 0 **[?]** (the status the player's entities have) has its move speed
       multiplied by 0.707^*timestep* (single precision `pow`), then its move speed and turn speed are
       applied to its position (physics page).

    During **replay playback** instead: every moving entity is marked settled and its render frame
    updated.
12. Vehicle recordings are played back ([formats/vehicle-recordings.md](../formats/vehicle-recordings.md)).
13. The inverse-kinematics manager runs with *timestep* ÷ 50.
14. **Attached entities** **[V]**: every vehicle attached to another entity (pool order, last slot
    first) stops colliding with that entity, moves to its attachment and updates its render frame; then every attached object is taken
    out of the grids (and the moving list), moved to its attachment, its render frame updated
    (twice), put back into the grids, and back into the moving list unless static or frozen.
15. For every moving ped: its intelligence's after-collision step; if it is attached to something it
    is positioned on it and its render frame updated.
16. The on-screen message queues are advanced **[D]** (HUD page, phase 4).
17. For each of the two players that has a ped: the player's per-frame step (player page).
18. Scripted task records are processed; then all ped groups are processed.
19. **Fallen entities**: when (frame counter & 7) = 1, fallen peds are handled; when it is 5, fallen
    vehicles (below).

A separate step of the game frame (after rendering preparations) gives every ped of the moving list
its intelligence's "after pre-render" step, unless a global "skip" flag is set **[V]**.

The order of the moving list matters: control and collision steps of earlier entities see the
already-updated state of the entities processed before them.

### Fallen entities **[V]**

Every 8 frames, phase 1:

- Each ped with z < **−100**: a random ped (created by population) that is not a player is
  removed. Any other ped is put at the **nearest pedestrian path node** to its position, 2 m above
  it; if no node is found its z is set to **−95** directly (x, y unchanged, no teleport). Its move speed is set to zero.

Every 8 frames, phase 5:

- Each vehicle with z < **−100**: if it is a mission vehicle (unless a "may be lost" physical flag
  **[?]** is set), the current player's vehicle, or driven by a player: it is put at the **nearest
  car path node**, 3 m above it (if none is found: same x, y and z = 0); its move speed is set to
  zero. Else, if it is a random or parked-generator vehicle (created-by 1 or 3): it is removed and
  destroyed. Any other vehicle (for example a mission vehicle with the "may be lost" flag) is left
  alone.

The node search has no distance limit in practice (999 999.88).

### Areas and interiors **[V]**

- Each entity has an **area code** (0 … 255). Placed entities get it from their IPL line
  ([formats/ipl.md](../formats/ipl.md)); entities created at run time copy the current area or the
  area of the entity that made them.
- The **current area** is set when the player passes an entrance/exit (to that entrance's target
  area), by script command, from a saved game or replay, and reset to 0 when the game restarts.
- An entity is **in the current area** when its area code equals the current area **or is 13**.
  Area **13** means "in every area". Rendering, shadows and the population use this test (their
  pages).
- **The grids and the queries ignore area codes** ([queries.md](queries.md)). Interiors are placed
  far from the city (high z, see the IPL required test) so they do not collide with it.
- Zone and population code treat "current area ≠ 0" as "inside an interior" (see [zones.md](zones.md)).

### Clearing an area **[V]**

Given a centre, a radius and a flag (scripts, cutscenes and game logic use it):

1. **Peds**: every ped that is not a player and can be removed (not a mission ped in use, etc.: ped
   page) whose 2D distance to the centre is less than the radius is removed, unless it is a follower
   in the current player's group.
2. **Vehicles**: every vehicle is removed with its driver and passengers unless:
   - one of its passengers is a follower in the player's group (the driver is not checked);
   - it is the entity the player is standing on and its vehicle type is 5 **[?]** (the type of a
     boat-like class; vehicle pages);
   - its 2D distance to the centre is not below the radius;
   - it carries a "keep" flag **[?]**, or it reports it cannot be deleted (only random and
     parked-generator vehicles can be; vehicle page);
   - its position is inside a garage of a car-storing or tuning type.

   A removed vehicle that is one of the kept cars **[?]** is released first.
   Peds and vehicles use the **2D** distance; everything below uses the **3D** distance.
3. Temporary objects (object kind 3) in the radius are deleted; fires in the radius are put out;
   vehicle fires in the radius are put out; explosions in the radius are stopped.
4. If the flag is set: **every** projectile in the world is removed and all permanent shadows are
   reset (both global, not limited to the area).
5. Pickups of two pickup types **[?]** (the internal types 4 and 8) in the radius are removed.

Related operations **[V]**:

- **Remove vehicles in a box** (x1 … x2, y1 … y2, z1 … z2, inclusive, by position): as step 2 without
  the group and garage tests.
- **Remove peds in a box** **[V]**: every non-player ped that can be removed whose position is in the
  box (inclusive).
- **Call off chases in a box** (x1, y1, x2, y2, used by garages): the box grown by **10 m** on each
  side is walked over the repeat sectors with a new scan code.
  - Vehicles (not the player's) strictly inside the grown box, driven by AI with one of the car
    missions 2, 3, 4, 5, 60 or 61 (chase and ram missions; car AI page): their temporary action is set
    to 1 for **2000 ms**; if the 2D bounding square of one of their collision spheres overlaps the original box (strict), the x speed is
    clamped so the vehicle does not move towards the box centre (if the vehicle is right of the centre
    a negative x speed becomes 0, else a positive one), and the same for y.
  - Peds strictly inside the original box that are not the player nor led by the player, alive, and
    whose active task is "kill ped on foot" aimed at the player or "destroy car" aimed at the
    player's vehicle: a cop leaves the player's pursuit list; every such ped gets a script-command
    event with a "stand still" task.
- **Set peds on fire in an area** (x, y, z, r, creator): every ped not dying **[?]**, not in a
  vehicle, not already burning and not fire-proof, with |Δz| < 5 and |Δx|, |Δy| < r (half r for the
  creator itself), is set on fire by the creator (fire size 0.8, 7000 ms), unless it has an "immune to non-player fire" flag
  **[?]** and the creator is not a player.
- **Set vehicles on fire in an area** **[V]**: every vehicle not wrecked, not burning and not
  fire-proof with |Δz| < 5, |Δx| < r, |Δy| < r is set on fire.
- **Choke peds in an area** (tear gas): the same exclusions and box test (no halving, no immunity
  test); every such ped that is not a mission ped gets a damage event of weapon type 17 (tear gas),
  damage 1, body part 3, direction from the area centre.
- **Find an unsuspecting target vehicle / ped** (x, y, z, target): the nearest (2D, start 9999.9 m)
  random vehicle with driver status 2 or 3 and vehicle subtype 0 (a car), or random living ped of ped
  type 4 or 7 … 16 whose current task is not a particular one **[?]** (a ped with no task passes),
  whose forward axis points towards the target point (dot product > 0). z of the search point is
  never used.
- **Extinguish vehicle fires in an area**: every vehicle within the 3D radius.
- **All vehicles can (not) be damaged** **[V]**: a per-vehicle flag set or cleared on all vehicles.
- **Stop marked vehicles** **[V]**: every vehicle with a certain flag **[?]** gets zero move speed.

### Player-centred helpers **[V]** (unless noted)

- **Player ped** (player *n*, −1 = current): the record's ped.
- **Player vehicle**: the ped's vehicle if the ped is in one, else none; with the "remote" option,
  the remote-controlled vehicle wins when there is one.
- **Player speed**: the vehicle's move speed when in a vehicle, else the ped's.
- **Player position** **[D]**: if a debug camera mode is on **[?]**, the camera's position; else the
  remote-controlled vehicle's; else the vehicle's when in one; else the ped's. A second variant
  returns (0, 0, 0) when there is no ped.
- **Player heading** **[D]**: the same order of subjects; the heading of its matrix
  (atan2(−forward.x, forward.y)) or of its simple placement.
- Index lookups: the player whose ped is a given ped; whose remote vehicle is a given vehicle
  (−1 if none); whose ped is in a given vehicle (**0** if none **(original behaviour)**: callers
  cannot tell "player 0" from "none").

### Repositioning objects on the ground **[D]**

At load time a fixed set of object models (barrels, signs and similar, listed by model IDs that the
engine resolves by name at start-up **[?]**) are moved vertically to stand on the ground: a vertical
line from above the object (its collision height, at least 2 m) down to −1000 against buildings
finds the ground z, and the object's z becomes ground − collision box min z (0 − min z if nothing is
hit). For a second set of models the line starts above the centre of the model's single collision box
or its lowest collision sphere. One model is instead set to a fixed height **(original bug: the
ground hit is computed and not used)**.

### World-wide limits **[V]**

| Item | Limit |
|---|---|
| Map extent covered by sectors | −3000 … +3000 m in x and y |
| Ped groups handed global events | 8 |
| Cutscene objects processed in cutscene-only mode | 50 |
| Players | 2 |
| Hits collected by a multi-hit vertical line | 32 ([queries.md](queries.md)) |
| Scan codes before a full reset | 65 535 |

Pool sizes (how many vehicles, peds, objects, list nodes exist): [core/pools.md](../core/pools.md).

**Deleting far entities** is not done by the world manager: the ped and car population remove far
random peds and vehicles ([peds/population.md](../peds/population.md)), and object streaming removes
far dynamic objects.

## Interactions

- [sectors.md](sectors.md): insertion and removal.
- [queries.md](queries.md): queries other systems use, and the line-test options.
- [core/frame.md](../core/frame.md): when the world update and the after-pre-render step run.
- [core/entities.md](../core/entities.md): entity types, flags, control / collision / shift steps as
  interfaces.
- [physics/collision.md](../physics/collision.md): what the collision and shift steps do.
- [formats/ipl.md](../formats/ipl.md): placed instances are added through *Adding an entity*.
- [zones.md](zones.md): zone updates run in the same frame.

## Fidelity notes

- In cutscene-only mode **nothing else** in the world is updated, not even peds' events beyond steps
  1–5.
- The collision step runs up to 7 times and the shift step twice per frame for an entity that does
  not settle; the pass flags change what those steps do.
- The 0.707^*timestep* damping applies only to entities still unsettled after both shift passes and
  only with status value 0.
- Fallen-entity checks run every 8 frames, not every frame; a ped can be below −100 m for up to 7
  frames.
- The "player in vehicle" index lookup returns 0 when nothing matches.
- Areas do not filter the grids: two entities in different interiors at the same position collide
  and see each other in line tests.

## Open questions

- Meaning of the "frozen" flag, the "keep" vehicle flag and the "may be lost" physical flag tested by
  the fallen-vehicle check.
- The two resets of the new-game step marked [?].
- Exact model list for *Repositioning objects on the ground*.
