# Trains and trams

## Purpose

Trains and trams are vehicles that do not steer and do not run the wheel and suspension physics.
Each carriage is a point that moves along one of four fixed tracks; its position and heading are
read from the track every frame. A train is a chain of carriages: the first one (the engine) has
the speed control, the others copy its speed and keep a fixed distance behind it. Ambient trains
run on the main line (and trams on the San Fierro street track), stop at stations, and let
passengers off and on. Scripts create mission trains. A player-driven train that is too fast in a
bend derails: from then on it is an ordinary rigid body. This page gives the run-time model. The
track files themselves are described on [formats/path-nodes.md](../formats/path-nodes.md)
(`tracks.dat` … `tracks4.dat`).

## Concepts

- **Track**: one of four lists of points, read at start-up ([formats/path-nodes.md](../formats/path-nodes.md)).
  Each point has a position (stored in 1/8 m) and a **stored distance** from point 0 (in 1/3 m,
  2D). Every track is treated as a closed loop: after the last point comes point 0 again, and the
  **track length** includes that closing segment.
- **Track distance**: a carriage's position along its track, in metres, a float in
  [0, track length).
- **Rear point / front point**: the carriage's track distance gives its rear point; its front point
  is one **carriage length** further along the track (the length is the model's collision bounding
  box size along the model's y axis, max y − min y). The carriage stands between the two.
- **Direction flag**: set = the train travels towards increasing track distance; clear = towards
  decreasing distance. The model's forward axis is turned to match.
- **Train speed**: signed, along the track, in metres per time-step unit (one unit = 1/50 s,
  [core/timer.md](../core/timer.md)); positive = increasing track distance. Speeds that scripts and
  the cruise value give are in **metres per second**; the engine divides them by 50.
- **Engine** (front carriage) and **followers**. Each carriage links to the previous and the next
  carriage of its chain.
- **Configuration**: an entry of a table built into the exe: the list of models of one train, in
  order (appendix *Train configurations*).
- **Mission train**: a train created by a script and owned by it; ambient generation does not
  remove it.
- **Derailed**: a carriage that has left the rails and runs the general physics.
- **Station**: one of 6 points of the main line (track 0), from `tracks.dat`.

## Data

### Global state

| State | Type | Notes |
|---|---|---|
| Tracks 0–3 | point lists, point count, track length (float, m) | [formats/path-nodes.md](../formats/path-nodes.md). |
| Station positions | 6 × (x, y, z) floats | The points of `tracks.dat` with a non-zero station field, in file order. The exe holds placeholder values that the file always replaces. |
| Station distances | 6 floats, m | Distance along track 0 of each station (path-nodes page). In the game's file they rise in table order: 617.3, 1135.0, 5646.3, 6804.7, 11501.0, 16645.0 m **[O]** (script `tracks.py`). |
| Train configurations | 16 lists of model IDs | Appendix. |
| Generation disabled | boolean | Set by script; cleared at start-up and by mission clean-up. |
| Near a station | boolean | Re-evaluated every 3 s. |
| Generation state | 0 = nothing chosen, 1 = a train chosen and waiting for its models | Cleared at start-up. |
| Chosen track, node, direction, configuration | integers | For state 1. |
| Last configuration | integer | Ambient configuration counter. Starts at 0 when the program starts; **not** reset by a new game or a load. |

### Per carriage

| State | Type / unit | Initial value |
|---|---|---|
| Track | 0–3 | 0 |
| Track distance | float, m | 0 |
| Node index | unsigned 16-bit: the track point at or before the rear point | – |
| Train speed | float, m per time-step unit | 0 |
| Carriage offset | float, m: track distance relative to the previous carriage | 0 |
| Gas, brake | floats; gas −255…255, brake 0…255 or 512 | – |
| Cruise speed | the vehicle's cruise speed byte (0–255), m/s | 0 |
| Previous, next carriage | registered references | none |
| Stop time | milliseconds (game time) of the last station stop | 0 |
| Passenger state | 0–4 | 0 |
| Leave count, board count | two 4-bit counters | leave = random 0–3, board = random 1–4 (see *Construction*) |
| Current passenger | ped reference | none |
| Flags | see below | see *Construction* |

Train flags (their own set, not the shared vehicle flags; names by role):

| Flag | Meaning |
|---|---|
| Station-ready | Always set at construction and never cleared **[?]** (no other use found). |
| Stopped at station | Set while the train waits at a station. |
| Boarding | Peds may board (the first part of the stop). |
| Front | This carriage is the engine. |
| Last | This carriage is the last of its chain. |
| Mission | The train belongs to a script. |
| Direction | See *Concepts*. |
| Stops at stations | Ambient trains: set. Mission trains: clear. |
| Derailed | See *Derailing*. |
| Forced slow-down | Obey the restricted-area stops (*Restricted areas*). Set at construction. |
| Long stops | The train contains a model 538 carriage: station stops last 10 s longer. |

## Behaviour

### Construction of a carriage **[V]** (writer-read)

A carriage is a vehicle of type and subtype "train" (value 6). In this order:

1. Handling from the model's handling line ([formats/handling.md](../formats/handling.md)). Set the
   model.
2. Doors 2 and 3 (the two door parts of the model): axis 2 (z) and the same "direction" value
   20 for both. Model 570: both doors open at 1.25 and are closed at 0.25 (they slide, see
   *Doors and lights*). Other models: door 2 opens at −2π/5 and door 3 at +2π/5 (±72°), both closed
   at 0.
3. Flags: *station-ready* and *stops at stations* set; *stopped at station*, *boarding* and
   *mission* clear; *forced slow-down* set; *derailed* and *long stops* clear. Passenger state 0.
4. Leave count := `rand() & 3`, then board count := `(rand() & 3) + 1` (two calls of the C
   generator, [core/random.md](../core/random.md)). No current passenger. Maximum passengers 5.
5. Entity flags: *uses collision* and bit 31 set ([core/entities.md](../core/entities.md)).
   Physical flags: the train **does not run its own collision search** and is **fixed (infinite
   mass)** for others; the related "fixed but …" physical flag is cleared
   ([physics/collision.md](../physics/collision.md); the bit numbers are those of the physics pages:
   bit 17 set, bit 2 set, bit 3 clear) **[D]** (meanings).
6. Track distance 0, speed 0, creation time = now, stop time 0, track 0.
7. Colours chosen from the model's colour list ([formats/vehicle-config.md](../formats/vehicle-config.md)).
8. Mass, turn mass, centre of mass and buoyancy from the handling line; elasticity 0.05; air
   resistance = the handling drag value, but if it is above 0.01 it becomes
   drag × 0.5 / 1000.
9. Status 6 ("train", [core/entities.md](../core/entities.md)); no previous or next carriage; cruise
   speed 0; the vehicle audio is initialised.

### The carriage update (each frame) **[V]** (writer-read)

The update of a carriage that is **not derailed** runs these steps in order. (A derailed carriage
runs *Derailed carriages* instead.)

1. Clear the vehicle's "ped-danger scan done" mark; service the vehicle audio.
2. Remember the current position and heading ([core/conventions.md](../core/conventions.md)).
3. **Speed and distance**:
   - The **engine** (front flag): *Engine control* below. This also moves its track distance.
   - A **follower** with a previous carriage: speed := previous carriage's speed; track distance :=
     previous carriage's track distance + own carriage offset. (The previous carriage's values are
     those it has at this moment: this frame's if it was updated earlier in the frame, else last
     frame's. See *Fidelity notes*.)
   - A carriage without front flag and without previous carriage (a loose carriage): speed :=
     speed × 0.99^Δt; distance += speed × Δt (Δt = the time step).
   - Then, for followers only: *Passengers at stations*.
4. **Wrap** the track distance into [0, L) (L = track length): while it is below 0 add L; then while
   it is ≥ L subtract L.
5. **Find the rear segment**. Starting at the carriage's node index *i*: let *s* = stored distance
   of point *i* (in m: stored value / 3, as a float) and *e* = stored distance of point *i* + 1, or
   L when *i* is the last point. If *s* ≤ distance ≤ *e*, stop. Otherwise step to *i* − 1 when the
   distance is below *s*, else to *i* + 1 (modulo the point count), **send audio event 100** (track
   point passed, [audio pages]) and test again.
6. **Interpolate the rear point**: *j* = (*i* + 1) mod count; *seg* = (stored distance of *j*) − *s*;
   if *seg* < 0 add L (the closing segment). *t* = (distance − *s*) / *seg*. Rear =
   P*i* × (1 − *t*) + P*j* × *t*, per axis, where P = the point position in metres (the stored
   1/8 m integers × 0.125, each rounded to a float).
7. **Front point**: front distance = distance + carriage length; if it is **greater than** L,
   subtract L once. Search its segment **forward only**, starting at the rear segment *i*, with the
   same test as step 5 (stepping *i* + 1 mod count, no audio event). Interpolate it the same way;
   keep its *t* (call it *t*f).
8. **Position** = (rear + front) / 2, then z += (−collision bounding box min z) + the handling
   line's *suspension lower limit* (field 25 as stored, [formats/handling.md](../formats/handling.md)).
9. **Orientation**: *f* = normalise(front − rear); if the direction flag is clear, *f* := −*f*.
   *r* = normalise(*f* × (0, 0, 1)); *u* = *r* × *f*. The matrix gets right = *r*, forward = *f*,
   up = *u* (a train never rolls; it pitches with the track).
10. **Ground brightness** (the vehicle's lighting value, render pages): the lighting value of the
    front segment's two points, blended by *t*f. A point's lighting value is computed once and
    cached: a vertical line test from 1 m above the point down to z = −1000; the hit's lighting byte,
    or 72 when nothing is hit (not cached then); converted to brightness with factor 0.5 by the
    shared vehicle lighting conversion (render pages).
11. **Speeds for collisions**: move speed = (new position − old position) × (1/Δt) (1/Δt computed
    once, as a float). Turn speed = (0, 0, *h*/Δt) where *h* = new heading − old heading, then
    *h* −= 2π if *h* > π, else *h* += 2π if *h* < −π.
12. If the carriage was **derailed during step 3** (only the player's engine can be, see
    *Derailing*): negate the move and turn speeds, move the carriage by the move speed (that is,
    back towards where it was), negate them again, run the general physics step
    ([physics/rigid-body.md](../physics/rigid-body.md)), and continue at step 14 without the
    clamps.
13. Otherwise clamp each move speed component to [−2, 2] and each turn speed component to
    [−0.1, 0.1].
14. Update the render matrix and the entity's sector lists ([world/world.md](../world/world.md));
    entity flags: "unsettled" and "postponed" cleared, "settled" set. Moved distance = |old position −
    new position|.
15. **Clear the way** (front and last carriages only): see below.
16. Unless the vehicle's ped-danger scan already ran this frame, run it (peds in the train's way
    are warned, [ai/events.md](../ai/events.md)).

A debug switch that is never set would skip everything after step 1 **(dead in the original)**.

### Engine control **[V]** (writer-read)

For the front carriage, every frame:

1. *n* = 3 + the number of carriages after it (an engine with 4 carriages: *n* = 7).
2. If the direction flag is clear, negate the speed (from here on, positive = forwards in the
   direction of travel).
3. Gas and brake: from the pad when the carriage's status is 0 (the player drives it), else from
   the AI. Status 0 is set when the player becomes its driver ([core/entities.md](../core/entities.md)).
4. **Restricted areas** (only with the *forced slow-down* flag), see below.
5. Integrate:
   - speed := speed + Δt × gas × (1/256) × 0.002 / *n* (stored as a float once at the end);
   - if brake ≠ 0: *a* = Δt × brake × (1/256) × 0.006 / *n*; if *a* ≤ |speed| the speed moves
     towards 0 by *a*, else speed := 0;
   - speed := speed × 0.99975^Δt (the power is computed and rounded to a float first).
6. If the direction flag is clear, negate the speed back. Track distance += speed × Δt.
7. Player's engine only (status 0): *Derailing*.

All products above run in extended precision with double constants and are rounded to a float when
stored ([core/math.md](../core/math.md), "x87 precision mode").

**Pad control** (status 0). The pad is pad 0, or the driver's own pad when the driver is a player
([core/input.md](../core/input.md)); *A* = its accelerate value, *B* = its brake value (0–255).

| Speed (in travel direction) | Gas | Brake |
|---|---|---|
| \|speed\| < 0.001 | *A* − *B* | 0 |
| > 0 | *A* | *B* |
| otherwise (moving backwards) | −*B* | *A* |

So brake reverses a stopped train and accelerate brakes a reversing one.

**AI control** (any other status). *wanted* = the cruise speed byte (m/s), then:

| Time since the stop time *E* (unsigned ms); *x* = 10 000 with *long stops*, else 0 | Effect |
|---|---|
| *E* < *x* + 10 000 | *wanted* = 0. If *stopped at station* is clear: on every carriage of the chain (this one and all next links) set *stopped at station* and *boarding*, passenger state := 0. |
| *E* < *x* + 18 000 | *wanted* = 0. If *stopped at station* is set: on every carriage clear *boarding*, passenger state := 4. |
| *E* < *x* + 22 000 | (*wanted* stays the cruise speed: the train leaves.) If *stopped at station* is set: on every carriage clear it, passenger state := 4. |
| otherwise, with *stops at stations* | Ask *Station approach*: if it says "stop", stop time := now and *wanted* = 0; else *wanted* := min(*wanted*, its speed limit). |

Then *err* = *wanted* / 50 − speed (float). If *err* ≤ 0: gas = 0, brake = min(−*err* × 30, 1) × 255.
Else gas = min(*err* × 30, 1) × 255, brake = 0. (The min result is rounded to a float before
× 255.)

**Station approach** (track 0 only; any other track: limit 50, never stop):

1. *best* = 10 000. For each of the 6 stations: *d* = station distance − track distance (float);
   *d* += 40 when the direction flag is set, else *d* −= 40; while *d* > L/2: *d* −= L; while
   *d* < −L/2: *d* += L; if the direction flag is clear, *d* := −*d*. If 0 < *d* < *best*: *best* = *d*.
2. Speed limit (m/s) = (1 − (500 − *best*) / 500) × 50 (= *best* / 10) when *best* < 500, else
   100 000.
3. "Stop" when *best* < 5.

So a train aims to stop 40 m past the station point (measured at the engine's rear point), slowing
linearly over the last 500 m.

### Restricted areas **[V]** (writer-read)

With *forced slow-down* set (the default), the engine is held back from parts of the map that are
still locked. Let *S* = stat 181 ([peds/player.md](../peds/player.md) uses the same stat). The
candidate points (x, y) are: (82, −1021) when *S* = 0; (−1568, 537) when *S* = 1;
(2770, 277) when *S* ≤ 1. For each candidate: offset = (x − pos.x, y − pos.y, 0 − pos.z); in
"ahead only" mode the point is skipped unless dot(move speed, offset) > 0; distance = 2D length of
the offset; the smallest distance (start 100 000) and its offset are kept.

1. If the smallest distance with both directions is < 230: if dot(model forward axis, offset) ≤ 0,
   gas := max(gas, 0), else gas := min(gas, 0) (no gas towards the point).
2. Then, if the smallest distance in "ahead only" mode is < 230: brake := 512.

### Derailing **[V]** (writer-read)

Only the engine of a player-driven train (status 0), after step 6 of *Engine control*:

1. If |speed| > 0.95 (47.5 m/s): pad 0 shakes (300 ms, strength 70) and the camera shakes with
   strength 0.1 at the train's position ([core/input.md](../core/input.md), game/camera.md).
2. If |speed| > 1.0 (50 m/s): take the node index *i* (from the previous frame's rear segment);
   *p* = *i* − 1, or the point count if that is negative; *q* = *p* − 1, or the point count if that is
   negative. *ahead* = P*i* − P*p*, *behind* = P*p* − P*q* (3D, metres), both normalised. If
   dot(*ahead*, *behind*) < 0.996 (a bend sharper than about 5.1° between two segments) and **no**
   carriage of the chain (this one and its next links) is in a tunnel, the train derails:
   - every carriage of the chain gets the *derailed* flag, loses the two physical flags of step 5 of
     *Construction* (it now searches its own collisions and can be pushed) and stops being static;
   - the general physics step runs once on the engine;
   - the engine then continues its update with step 12 of *The carriage update*.

   **(original bug)** For *i* = 0 or 1, the index "point count" is one past the end of the track's
   point list: the engine reads whatever lies after the list in memory **[?]**.

"In a tunnel": a vertical line test from the carriage position up to 100 m above it hits a
building ([world/queries.md](../world/queries.md)).

The two limits are constants of the exe (1.0 and 0.996) that nothing changes.

With the constants above, a single engine (*n* = 3) under full gas gains at most
0.002 × 255/256 / 3 ≈ 0.00066 m per unit per unit: about 1.66 m/s² at Δt = 1; its drag-limited
top speed is about 2.66 (133 m/s), so it can reach the derail limit. Derived, not measured.

### Derailed carriages **[V]** (writer-read)

A carriage with the *derailed* flag does none of the track logic. Each frame:

1. Unless its "unsettled" entity flag is set: choose thresholds *a*, *b*, *c* = 0.003, 0.005, 0.0009
   when its status is 0 (player), else 0.006, 0.015, 0.0015. Replace the accumulated force by
   (force + move speed) / 2 and the accumulated torque by (torque + turn speed) / 2. If
   |force|² > (*a* Δt)², or |torque|² > (*c* Δt)², or moved distance ≥ *b*, or (the last collision
   impulse > 0 and the last collision was with a ped): rest counter := 0. Otherwise rest counter + 1,
   and if it is above 10: rest counter := 10, move and turn speed := 0, skip the physics this frame
   ([physics/rigid-body.md](../physics/rigid-body.md)) and stop here.
2. Run the general physics step.
3. Buoyancy ([physics/buoyancy.md](../physics/buoyancy.md)): if the carriage is in water, set its
   "in water" physical flag; *k* = (1 − (buoyancy force z / (mass × 0.008 × max(Δt, 0.01))) × 0.05)^Δt;
   multiply move and turn speeds by *k*; apply the buoyancy force at its point as a move force and a
   turn force.

A derailed train never returns to the rails. Its engine and followers are separate rigid bodies;
the links between carriages stay but nothing uses them for motion.

### Clearing the way **[V]** (writer-read)

The front and the last carriage of a chain, every frame (not derailed): probe = position + forward
axis × (collision bounding box max y) + move speed × Δt. Every entity in the repeat-sector cells
([world/sectors.md](../world/sectors.md)) that overlap the square of half-size 3 m around the probe
(cell = floor((coordinate ± 3) / 50 + 60), clamped 0–119) is marked, except the carriage itself;
the vehicle, ped and object lists of each cell are visited:

- it gets the physical flag that makes its collision test run this frame even when it is at rest
  ([physics/collision.md](../physics/collision.md)) **[D]** (meaning);
- if it is an object that is static or frozen (entity flags 2 or 18) and its model is one of
  `kmb_container_red`, `kmb_container_yel`, `kmb_container_blue`: it is made non-static, put on the
  moving list and its rest counter cleared.

Entities are not de-duplicated: one in two cells is marked twice (harmless).

### Passengers at stations **[V]** (writer-read) / **[D]** (ped choice)

Only for followers of model 570 (`streakc`) that are not in a mission train, while both
*station-ready* and *stopped at station* are set. The states run in order in one frame (one can
fall through to the next):

| State | Action |
|---|---|
| 0 | If the player ped is in this carriage, leave count := 0; else leave count := `(rand() & 3) + 1`. State := 1. |
| 1 | *Let one off*. If leave count is now 0, state := 2. |
| 2 | If the player is in this carriage, board count := 0; else board count := `(rand() & 3) + 1`. Leave count stays 0. State := 3. |
| 3 | Only while *boarding* is set: *Let one on*. If leave count = board count, state := 4. |

In state 3 the leave counter counts the peds that started boarding.

**Let one off** (nothing happens in replay playback, when the player is in this carriage, or when
the player's current primary task is entering this carriage; nothing either when leave count is 0):

1. If there is a current passenger: if it is still in a vehicle, stop; else drop it.
2. Draw a value 0–11 (the shared 16-bit random range helper with 0 and 12, 12 → 11) and then
   `rand() & 0xFFFF` (< 100 picks the alternative value 25). Both draws are made, but for model 570
   the passenger is chosen by the ped population's carriage rule, which ignores them
   ([peds/population.md](../peds/population.md)) **[D]**.
3. Create the passenger in the carriage: as its driver when the direction flag is clear, else as
   the passenger of seat 0 (this decides the side it gets out). If created: mark it as "got off a
   train" (a ped flag), leave count − 1, it becomes the current passenger, and it gets the primary
   task "leave the vehicle and wander" ([ai/tasks.md](../ai/tasks.md)).

**Let one on** (nothing when the player is in this carriage or entering it, or when leave count =
board count):

1. If there is a current passenger: stop while it is still walking to the train (not "got off a
   train" and not in a vehicle), while it is still getting off ("got off a train" and in a
   vehicle), or while its task of type 707 (task numbers: [ai/task-catalogue.md](../ai/task-catalogue.md))
   runs. Otherwise drop it, and if it was a boarding ped (not "got off a train") sitting in this
   carriage, **remove it from the world** (boarded peds vanish).
2. Look for the nearest ped (squared 2D distance ≤ 625, i.e. 25 m; strictly nearer wins; pool order
   from the last slot down) that: was created by the population (created-by 1), is in no group and is
   not a player, has ped type ≠ 6, is not in a vehicle, is not marked "got off a train", is not in
   ped state 54, 55 or 56, has no running task of type 700; and is on the train's side for the
   direction: *side* = dot(ped position, train right axis) − dot(train position, train right
   axis); direction flag clear takes *side* ≤ 0, set takes *side* ≥ 0.
3. Target = the door entry position for that ped and this carriage (vehicle entry pages), turned
   into the carriage's local frame, then moved 1 m outwards: minus the carriage's right axis when the
   direction flag is clear, plus it when set.
4. Give the ped the primary task: a sequence of "go to the carriage at that local offset" (seek the
   carriage, target radius 1.0, 2.0 and 2.0, time limits 50 000 and 1000 ms, moving at move state 7)
   then "enter the carriage" as driver (direction flag clear) or as passenger of seat 0 (set). Leave
   count + 1; the ped becomes the current passenger.

### Mission trains: creation **[V]** (writer-read)

Inputs: position *p*, direction, configuration index *c*, track node (or "none") and track, and
"mission" (scripts: yes; ambient generation: no).

1. Without a node: take the track point nearest to *p* (3D, over all four tracks in order, first
   strictly nearest wins, as for stations on [formats/path-nodes.md](../formats/path-nodes.md)); its
   track is used.
2. *d* = the point's stored distance / 3.
3. For each model of configuration *c* in order (the list ends at the first 0):
   1. Create a carriage of that model (creator kind 4), place it at (0, 0, 0). Track distance := *d*;
      node index := the start point; status 4; *mission* and *direction* from the inputs; track.
      A vehicle flag (byte 0 bit 3, also set on script-created cars) is set **[?]** (name).
      Mission trains clear *stops at stations*.
   2. **First carriage**: for a mission train, its position := *p* and *Placing on the track from a
      position* runs. Carriage offset 0. It gets the *front* flag.
   3. **Other carriages**: *len* = carriage length of this model when the direction flag is set,
      else of the previous carriage's model. Direction set: offset = −*len*, *d* −= *len*; clear:
      offset = +*len*, *d* += *len*. So carriages touch end to end, the engine first in the direction of
      travel. It loses *front*, gets a vehicle flag (byte 2 bit 1) **[?]**, and the previous carriage
      loses *last*.
   4. It gets *last*. Link it with the previous carriage (both references registered).
   5. Run *The carriage update* on it once (this sets its position and matrix).
4. Remove and re-add every carriage to the world, last carriage first.
5. Unless the first carriage is a tram (model 449), create a driver in it (the ped population's
   driver choice for the model) and give the driver decision-maker type 6. **Trams have no driver.**
6. If any carriage is model 538 (`streak`), every carriage gets *long stops*, else every carriage
   loses it.

Configuration indices above 15 read past the table **(original behaviour: no check)**; the
16 entries are listed in the appendix.

### Placing on the track from a position **[V]** (writer-read)

Used for the first carriage of a script-created train and by the script command that moves a
train. For each point *i* of the carriage's track in order (segment *i* → *i* + 1 mod count, 2D):

1. *f* = dot(position − P*i*, P*i+1* − P*i*) / |P*i+1* − P*i*|² (2D).
2. If 0.001 < *f* < 1.001: *dist* = 2D distance from the position to P*i* + *f* (P*i+1* − P*i*).
   - If *dist* < 3: track distance := lerp(stored distance of *i*, of *i* + 1 (both / 3), *f*) −
     carriage length / 2; if negative, + L. Speed := |move speed| (3D). Let *fwd* = (dot(move speed,
     segment) > 0). If the direction flag equals *fwd*, speed := −speed. **Stop.**
   - Else: ground brightness := lerp of the two points' lighting by *f*; continue.

If no segment is within 3 m the carriage keeps its previous track distance. The speed sign rule
gives the right sign for a train with the direction flag clear and the opposite sign for one with
it set **(original bug)**; a train created at rest (speed 0) is not affected.

### Scripts **[V]** (writer-read)

Command numbers and parameters are on [script/commands.md](../script/commands.md). What the train
side does:

| Command (hex, decimal) | Train side |
|---|---|
| `0x06D7` (1751) | Parameter ≠ 0: ambient generation on; 0: off. |
| `0x06D8` (1752) | Create a mission train (configuration, x, y, z, direction ≠ 0): *Mission trains: creation* with no node; returns the first carriage. |
| `0x06D9` (1753) | Delete every carriage with the *mission* flag, except the carriage the player is in (its neighbours are deleted too). |
| `0x06DA` (1754) | Clear *mission* on every carriage except the one the player is in. |
| `0x06DB` (1755) | Delete every carriage whose chain (previous and next links) does not contain the player's vehicle **[D]**. |
| `0x06DC` (1756) | Set speed := value / 50, negated when the direction flag is clear (m/s). |
| `0x06DD` (1757) | Cruise speed := the value truncated to an integer, stored in a byte. |
| `0x06DE` (1758) | The last carriage of the chain. |
| `0x078A` (1930) | The *n*-th carriage after the given one (*n* a byte), or −1. |
| `0x07BD` (1981) | Delete the given carriage and all carriages after it. |
| `0x07BE` (1982) | Clear *mission* on the given carriage and all after it. |
| `0x07C7` (1991) | Set the carriage position (x, y, z), then *Placing on the track from a position*. |
| `0x0981` (2433) | True when derailed. |
| `0x09CF` (2511) | Set or clear *forced slow-down*. |
| `0x09E3` (2531) | True when the direction flag is set. |
| `0x0A06` (2566) | True when the next station is open: see below. |
| `0x0A07` (2567) | Skip to the next open station: see below. |

**Next station** (from the first carriage of the chain, its track distance *d* and direction):
*k* = the first station whose distance is > *d* (station 0 when none); with the direction flag clear
*k* := *k* − 1 (wrapping to 5). If |*d* − station *k*| < 100, step once more in the travel direction
(with wrap). "Open" = the level of station *k*'s position ([world/zones.md](../world/zones.md),
"Which level contains a point") ≤ stat 181 + 1.

**Skip to the next open station**: repeat *Next station* from the last answer until it is open
(no limit: the loop does not end if no station is open **(original behaviour)**). Then the first
carriage's track distance := station − 20 and speed := 0.1 when the direction flag is set, else
station + 20 and speed −0.1; load the scene at the station and every requested model
([streaming/streaming.md](../streaming/streaming.md)); the game clock passes
truncate(2D distance from the first carriage to the station / 20 + 23) minutes
([core/timer.md](../core/timer.md)).

**Mission clean-up** turns ambient generation back on and clears *mission* on every carriage except
the player's (mission clean-up: script pages).

A train model created by the general vehicle creator (for example the script's "create car"
command) starts **derailed**: it never runs on a track. It keeps the two physical flags of
*Construction* step 5 **[?]** (the consequence for its physics).

### Ambient trains: generation and removal **[V]** (writer-read)

Runs inside the random car generation step ([paths/traffic.md](../paths/traffic.md)), after the cars,
so it does not run when that step is skipped (inside interiors, for example). *Cam* = the camera
position, *pl* = the player's position; all distances are 2D.

1. When the 3-second period changes (now / 3000 ≠ previous / 3000, integer): *near a station* :=
   some station is at distance < 60 from *pl*.
2. Near a station: radius 100, period 1 ms; else radius 70, period 950 ms. Return unless
   now / period ≠ previous frame's / period.
3. **Removal**: for each vehicle of the pool (last slot first) that is a train carriage with *front*
   and without *mission*: note "an ambient train exists"; the train is far when every carriage of its
   chain is not the player's vehicle and is at distance ≥ 220 from *cam*; a far train is deleted
   carriage by carriage. (A deleted train still counts as existing in step 6.)
4. Return if generation is disabled.
5. **State 1** (a train was chosen): request every model of the chosen configuration that is not
   loaded ([streaming/streaming.md](../streaming/streaming.md), request flag 8); if one was missing,
   return. Then, if the chosen point is at distance > 60 from *cam*: create the train (no mission,
   chosen direction, configuration, point and track) and set its speed:
   - track 0: *n* = `rand() % 30` + 15; if the chosen point is within 300 of (2222, −1750), *n* := *n* / 2
     (integer);
   - other track: *n* = `rand() % 7` + 7;
   - speed := min(the *Station approach* limit for the new engine, *n*) / 50 with the direction sign;
     cruise speed := *n*.

   Created or not (too close to the camera), mark the configuration's models and their texture
   dictionaries as deletable and set state 0. Return.
6. Any other state, or "an ambient train exists": return.
7. **Choose on the main line**: track 0; point := `rand() % point count`; *d* = distance from the
   point to *cam*. It is a candidate when *d* < radius, except when the player is at least 6 m above
   the point (point z + 6 ≤ *pl* z), the cull zones at *pl* have neither attribute 0x800 nor 0x80
   and the cull zones at the point have attribute 0x800 ([formats/ipl.md](../formats/ipl.md), `cull`).
   For a candidate:
   1. direction := `rand() & 1`;
   2. walk point by point in that direction (set: point − 1 with wrap; clear: point + 1) until the
      point is at distance ≥ 170 from *cam*, remembering the point before;
   3. configuration := last configuration := (last + 1) mod 8; state := 1;
   4. if the final distance is > 220, use the remembered point (the last one closer than 170).

   (A candidate is always closer than 100, so the walk always runs.)
8. **Otherwise, the tram**: only when the weather region is 2 (the camera is in the rectangle
   x < −1430, −580 < y < 1430; weather pages): track 1 (`tracks3.dat`); point := `rand() % point
   count`; if *d* < radius: direction := `rand() & 1`; walk to ≥ 170 as above; if the final distance
   is < 220: state := 1 and configuration := 8 + `rand() % 2`.

Results: the main line cycles configurations 1, 2, …, 7, 0, 1, … (freight and passenger trains);
tracks 2 and 3 (`tracks2.dat`, `tracks4.dat`) never get ambient trains; trams (configurations 8 and 9)
run on track 1 at 7–13 m/s; main-line trains cruise at 15–44 m/s, or 7–22 m/s when they start near
(2222, −1750). Only one ambient train or tram exists at a time. Derived, not measured.

### Trams

A tram is a train of model 449 on track 1. Everything above applies; the differences come from data:
configurations 8 (two trams) and 9 (one tram), no driver, front lights of their own (below), and
track 1 has no stations (station logic is for track 0), so trams never stop on their own. Being
model 449, they take no passengers. **[V]** (from the rules above)

### Doors and lights **[V]**

- Front carriages draw the front light set (light mask 5 for model 449, 37 for other models); a last
  carriage that is not a front carriage draws the rear light set (mask 21). The masks are those of the
  shared vehicle light drawing (render pages) **[?]** (meaning of each bit).
- Doors: model 570 doors slide (the door frame is moved along y from the closed to the open value),
  the other models' doors swing about z by ±72° (values in *Construction*). The door opening itself
  follows the vehicle door rules of [vehicles/damage.md](damage.md) **[D]**.

## Interactions

- [formats/path-nodes.md](../formats/path-nodes.md): the track files, stored distances, station table.
- [core/timer.md](../core/timer.md), [core/math.md](../core/math.md), [core/random.md](../core/random.md):
  time step, precision, the `rand()` calls listed above.
- [core/entities.md](../core/entities.md), [core/pools.md](../core/pools.md): status 6, flags, the
  vehicle pool order of the removal scan; carriage links are registered references.
- [physics/collision.md](../physics/collision.md), [physics/rigid-body.md](../physics/rigid-body.md):
  a train on the rails is a fixed body that others collide with, with the move and turn speeds of
  step 11; the collision code has train cases (a ped hit by a train, friction with a train) that are
  described there. Derailed carriages use the general physics.
- [vehicles/automobile.md](automobile.md), [vehicles/controls.md](controls.md),
  [vehicles/engine-transmission.md](engine-transmission.md): **not** used by trains on the rails (no
  wheels, gears or steering).
- [vehicles/damage.md](damage.md): doors.
- [streaming/streaming.md](../streaming/streaming.md): model requests for ambient trains.
- [world/zones.md](../world/zones.md): levels of stations.
- [script/commands.md](../script/commands.md): train commands.
- Objects page (later): level-crossing barriers look for the nearest **front** carriage (2D, any
  train, first strictly nearest in pool order) and close within 120 m.
- Audio pages (later): event 100 for each track point passed; the train engine sounds.
- game/camera.md (later): train camera modes, the derail camera shake.

## Fidelity notes

- **Update order**: a follower reads its previous carriage's distance at the moment it is updated.
  If the previous carriage is updated later in the same frame, the follower lags by one frame. The
  order is the world's processing order ([world/world.md](../world/world.md)).
- **Track start crossing**: the rear segment search moves one point per step. When a carriage
  crosses point 0 (distance wraps from near L to near 0, or back) the search walks through almost the
  whole track in one frame and sends one audio event per point passed (about 900 on track 0)
  (derived from the rules above, not measured).
- **Open tracks**: `tracks2.dat` and `tracks4.dat` are not loops; their closing segments are 395 m and
  4751 m long straight lines **[O]** (script `tracks.py`). A train that runs past their end follows
  those lines.
- The front point search only steps forward: it relies on the front distance being ahead of the
  rear one.
- Gas and brake are floats; *brake* = 512 (restricted areas) is twice the pad maximum.
- The station timers use the stop time, which is 0 for a new carriage: a train created in the first
  22 s (32 s with *long stops*) of game time behaves as if it had just stopped at a station.
- The derail test looks at the two segments behind the engine's rear point, for both directions.
- All divisions by Δt assume Δt > 0.

## Open questions

- The memory read for the derail test at point index 0 or 1 (see *Derailing*).
- The meaning of the *station-ready* flag (set at construction, tested with *stopped at station*).
- The names of the two vehicle flags set on carriages at creation.
- The physics of a train created by the general vehicle creator (derailed, but still flagged as
  fixed and without its own collision search).
- The meaning of the light mask bits (render pages).
- Who opens the carriage doors during a stop (the passenger tasks, presumably; ai pages).

## Appendix: train configurations **[V]** (exe data) / **[O]** (model names)

Read from the exe's data (script `exedata.py`); names from `data/vehicles.ide`, all of type `train`
with handling lines `FREIGHT`, `STREAK`, `FREIFLAT`, `CSTREAK`, `TRAM` in `handling.cfg`:
449 `tram`, 537 `freight` (freight engine), 538 `streak` (passenger engine), 569 `freiflat`
(flat car), 570 `streakc` (passenger carriage).

| Index | Models, engine first | Used by |
|---|---|---|
| 0 | 537, 569, 569, 569, 569 | main line |
| 1 | 538, 570, 570 | main line |
| 2 | 538, 570, 570 | main line |
| 3 | 537, 569, 569, 569 | main line |
| 4 | 538, 570, 570 | main line |
| 5 | 538, 570, 570, 570 | main line |
| 6 | 537, 569, 569 | main line |
| 7 | 538, 570, 570 | main line |
| 8 | 449, 449 | tram |
| 9 | 449 | tram |
| 10 | 537, 569 | scripts only |
| 11 | 538, 570, 570 | scripts only |
| 12 | 537, 569, 569, 569, 537 | scripts only |
| 13 | 537, 569, 569, 569, 569, 569 | scripts only |
| 14 | 449 | scripts only |
| 15 | 538 | scripts only |
