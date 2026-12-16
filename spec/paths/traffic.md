# Traffic: the car AI

## Purpose

Every vehicle driven by a non-player driver is steered by its **autopilot**: a small state machine
that knows where the car is on the road network, what it is trying to do (its *mission*), how it
drives (its *driving style*) and how fast it wants to go (its *cruise speed*). This page describes
the autopilot's state, how a car follows the road (on rails when it is far from the action, with
real physics near the player), how it chooses its next node and lane at junctions, how it steers and
picks its pedals, how it slows down for cars, pedestrians, obstacles and traffic lights, how it gets
unstuck, how police and emergency vehicles behave, and how a recorded drive hooks into the AI.
Route searches are on [routing.md](routing.md); creating and removing traffic is on
[peds/population.md](../peds/population.md).

## Concepts

- **Simple car** (entity status 2, see [core/entities.md](../core/entities.md) *Status*): a car that
  is moved along a curve between two lane points by time, without physics ("on rails"). Ambient
  traffic is created this way.
- **Physics car** (status 3, or 12 while waiting for collision): a car driven by the physics engine;
  the AI only sets steering, gas, brake and handbrake, like a player would. A simple car becomes a
  physics car when it collides, gets stuck, turns back, is involved in a mission, and in the other
  cases named below.
- **Node chain**: the car's *previous*, *current* and *next* node; the current node is the corner the
  car is driving round, between the *current link* (arriving at it) and the *next link* (leaving it).
  Links are navi records ([formats/path-nodes.md](../formats/path-nodes.md)).
- **Direction sign** of a link: +1 or −1. Travel direction = sign × the navi direction. For a link
  from node C to node X the sign is **−1 if C < X**, else +1 (addresses compared by area, then index,
  unsigned).
- **Lane**: 0 is the lane nearest the centre line; higher lanes lie further to the right of the
  travel direction.
- **Mission**: the current goal (cruise, chase, go to a point, escort, park, follow a recording …), a
  number 0 … 68. **Temp action**: a short override (reverse, swerve, wait, boost …) with an end
  time. **Driving style**: 0 … 6, which rules the car obeys.
- **Cruise speed**: an unsigned byte in *cruise units*. Physics cars compare it with
  `|move speed| × 60`, so for them **1 cruise unit = 1/60 of a move-speed unit = 50/60 m/s
  ≈ 0.833 m/s (3 km/h)** (move speed is metres per 1/50 s). Simple cars use it as **metres of curve
  per second** (see *Fidelity notes*).

## Data

### The driving state of a vehicle **[V]**

| Item | Type | Meaning |
|---|---|---|
| previous, current, next node | node address | the node chain (none = area `0xFFFF`) |
| previous, current, next link | navi address | the links of the chain (`0xFFFF` = none) |
| previous, current, next direction sign | signed byte, ±1 | |
| current lane, next lane | signed byte | lane on the current / next link |
| link start time | unsigned ms | when the simple car entered the current curve |
| link duration | signed ms | how long the curve takes |
| timing speed | float, m/s | the simple car's speed along its curve (default 10.0) |
| desired speed | float | target of the timing speed (simple cars) |
| cruise speed | unsigned byte | cruise units |
| speed multiplier | float | eased towards a target every frame (see *Per-frame decisions*) |
| speed class of the next node | signed byte | 0–3 from the node, −1 for node types 8 and 9 |
| mission | signed byte | see *Missions* |
| temp action, its end time | signed byte, unsigned ms | see *Temp actions* |
| driving style | byte, 0–6 | see *Driving styles* |
| destination | 3 floats | for go-to missions |
| route | 8 node addresses + signed 16-bit count | [routing.md](routing.md) |
| target entity | reference | for chase / escort / ram missions |
| obstructing entity | reference | the car that made this one brake last |
| straight-line distance | byte, metres | distance under which a mission switches from "follow roads" to "drive straight" |
| follow distance | byte, metres | for the "follow at a distance" mission |
| lane-change countdown | unsigned byte | initial value `(rand() & 7) + 2` |
| stuck reference time, last-moved time | unsigned ms | see *Getting unstuck* |
| last stuck reaction time, stuck reaction counter | ms, 0–3 | |
| flags | bits | *honk at car*, *honk at ped*, *always lane 0*, *always the outer lane*, *route lanes* (passed as *check lanes* to every route search, [routing.md](routing.md)), *waiting for paths*, *turn round* |
| recording slot | signed byte | −1, or the playback slot driving this car ([formats/vehicle-recordings.md](../formats/vehicle-recordings.md)) |
| forced-route seed | 16-bit | if non-zero, the C runtime generator is re-seeded with it before every node choice, so the car always takes the same turns |

Defaults of a new car: lanes 0, signs +1, link start 0, duration 1000, timing speed 10.0.

### Driving styles **[V]**

What each style value turns on (derived from the tests listed in this page):

| Rule | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| Stops at red and amber lights | yes | yes | – | – | – | yes | yes |
| Slows for cars ahead | yes | yes | – | – | yes | – | – (peds and objects only) |
| Slows for peds ahead | yes | yes | – | – | yes | – | yes |
| Steering avoids obstacles (physics) | – | – | yes | – | – | yes | yes (no peds) |
| Simple car: full stop behind obstacles (else averaged speed) | yes | – | – | – | yes | – | – |
| Long stuck patience (20–27.5 s instead of 1 s) | yes | – | – | – | yes | – | – |

Style 2 is what the AI switches cars to when they get stuck or start chasing.

## Behaviour

### Order of the car AI in a frame **[V]**

For each automobile in its processing step (the vehicle pages describe the rest of the step):

1. Clear the *honk at car* and *honk at ped* flags.
2. If the car is in a **direct** recording playback (its slot's "AI mode" flag is 0): nothing of the
   AI runs.
3. (Physics only, not AI) a catch-up assist for chasing police, see *Police and emergency vehicles*.
4. A law-enforcement car not controlled by the player scans for crimes ([ai/wanted.md](../ai/wanted.md)).
5. *Pull over when idle* check (see below).
6. By status:
   - **simple (2)**: per-frame decisions ([below](#per-frame-decisions)); basic physics step; move
     along the curve ([below](#simple-cars-moving-along-the-curve)); gear and wheel animation from the
     timing speed; play the horn if requested; the rest of the vehicle step is skipped.
   - **physics (3) and waiting for collision (12)**: per-frame decisions; driving
     ([below](#physics-cars-driving)); the stuck re-route check ([routing.md](routing.md) *Car
     routes*); the horn; if the vehicle's *hold still* flag is set: handbrake on, gas 0, brake 1; then
     the physics step.

Bikes, BMX bikes and boats call the same per-frame decisions from their own processing; helicopters
and planes use other missions ([vehicles/aircraft.md](../vehicles/aircraft.md)).

### Joining the road and routes

Placing a car on the network, routes to a destination, following a moving target and what happens
in unloaded areas: [routing.md](routing.md) *Car routes*.

**Rejoining by mission** (after a teleport by script and when the paths around a waiting car are
loaded) **[V]**:

| Missions | Rejoin with |
|---|---|
| 0, 1, 7, 10, 11, 34, 45, 46, 49, 50 | join the road |
| 2–6, 21, 24–26, 43, 44, 64 | route to the player's position |
| 8, 9, 12–14, 33 | route to the destination |
| 15–19, 27–32, 52–55, 60, 61, 65–68 | route to the target entity's position (if there is one) |
| others | nothing |

Boats (vehicle type 5) route over water nodes.

### Reaching a node: which picker **[V]**

When the car passes its current node (simple cars: when the link time is over; physics cars: the
*reached* test in *Following the road*), the engine sets the speed class of the next node (node byte
25 bits 4–5, or −1 if the next node's type is 8 or 9) and picks the next node by mission:

| Missions | Picker | On failure |
|---|---|---|
| 2, 4, 43 | towards the player ([routing.md](routing.md) *heading for a moving target*) | returns "failed" |
| 15, 17, 52, 54, 61, 65–68 | towards the target entity (same) | returns "failed" |
| 8, 12 | follow the route to the destination | returns "failed" |
| all others | wandering (below) | never fails |

A failure makes a physics car on a path mission switch to its "drive straight" mission (see
*Following the road*).

### Wandering: choosing the next node at a junction **[V]**

Used by all ambient traffic. Let C0 be the old current node, N the node the car arrives at, and k the
next lane.

1. If the forced-route seed is set, re-seed the C runtime generator with it.
2. If the areas of C0, N or the next link are not loaded: do nothing.
3. Let *lanes* be the number of lanes of the arriving link in the car's direction, and *arriving
   one-way* = the arriving link has no lanes the other way.
4. **Turn mask** from the lane: k = 0 allows a left turn; k = lanes − 1 allows a right turn; if lanes
   < 3, or neither applies, straight is allowed. So on 1 lane everything is allowed; on 2 lanes lane 0
   may go left or straight and lane 1 right or straight; on 3 or more lanes the inner lane only turns
   left, the outer lane only turns right and the middle lanes only go straight.
5. Models 403, 406, 431, 437, 443, 455, 514, 515 and 524 (long vehicles: trucks, buses) are limited
   to straight ahead in pass 1.
6. **Random order of the candidates**: with n = N's link count, `start = rand() % n` and `dir = bit 4
   of a second rand()`; item i is `(start + i) mod n` when dir is 1, else `(start − i + n) mod n`.
   The same order is used in all passes. (`rand` is the C runtime generator,
   [core/random.md](../core/random.md).)
7. **Turn direction** of a candidate X: d1 = N − C0 and d2 = X − N, normalised in 2D (a zero length
   gives "unknown", which no mask accepts). If `d1 · d2 > 0.4`: straight. If `d1 · d2 < −0.3`: the
   turn is *sharp*. Otherwise left if the cross product `d1.x·d2.y − d1.y·d2.x > 0`, else right
   (sharp turns are also left or right).
8. **Pass 1**: the first candidate that passes all of: its area and the link's area are loaded; for a
   simple car the turn is not sharp; *may enter* (below) is true; its turn direction is in the mask;
   not (arriving one-way and the new link is one-way too).
9. **Pass 2**: the first candidate whose area and link area are loaded, that is not C0, whose link
   has lanes in the car's direction, and that is not switched off unless C0 is switched off.
10. **Pass 3**: the same without the switched-off rule.
11. If nothing passed: **turn back** to C0 on the old link.
12. If the car turned back and is not a physics car: switch it to physics (*Switch to physics*
    below).
13. **Special node types** of the chosen node ([path-nodes.md](../formats/path-nodes.md) *Node
    type*): type 1: switch to physics, mission 46, style 0; type 2: switch to physics, mission 45,
    style 0 (the two parking missions); type 10: temp action 1 (wait) for 10 000 ms, and a simple car
    stops (timing speed 0). If the node just reached has type 9 and the car was not created by a
    script: temp action 1 for 4500 ms, a simple car stops.
14. Advance the chain (below).
15. **Lanes on the new link**: if the new next link has no loaded area, lanes = 1.
16. **Lane change**: if the new link is longer than 16 m (2D squared distance of its two nodes > 256),
    decrement the lane-change countdown; when it reaches 0, reload it with `(rand() & 3) + 4` and
    change the next lane by +1 if a further `rand() < 0x3FFF`, else by −1.
17. Clamp the next lane to 0 … lanes − 1. The *always lane 0* flag forces lane 0; otherwise the
    *always outer lane* flag forces lanes − 1.
18. For a simple car only: recompute the link duration (below), at least 10 ms.

**May enter** a candidate X from N (C0 = the node before N):

1. X's area must be loaded, and X ≠ C0.
2. N and X must have the same water bit, except for model 539 (hovercraft).
3. Node type 1 or 2 (entrances of car parks and similar places): see [path-nodes.md](../formats/path-nodes.md)
   *Node type* for the full rule (not script cars or drivers, side test, no law-enforcement models,
   no vehicles of class `big`, no driver of ped type 20, no vehicle anywhere on missions 45, 46, 49
   or 50, no vehicle within 5 m). For these two types the answer is final: the rules of step 6 are
   **not applied**, so such a node can be entered against the lanes **(original behaviour)**.
4. Types 5 and 10: the new link must have lanes our way, and the car's collision box must reach
   2.0 m or higher.
5. Types 8 and 9: lanes our way, and the box must fit max z ≤ 1.5, max x ≤ 2.0, max y ≤ 4.0.
6. All types (except 1 and 2): a script-created car on mission 1 does not enter a *don't wander*
   node from a node without it; no car enters a *no-through* node or a *switched-off* node from a
   node without that flag; the result is "the new link has lanes in our direction".

### Advancing the chain **[V]**

When a picker accepts a new node X: previous node ← current; current ← next; next ← X; link start
time += the old duration; previous link ← current link; current link ← next link; signs shift the
same way; current lane ← next lane; next link ← the navi link from the new current node to X; next
sign from the address order. The new next lane is then chosen by the picker.

Pickers other than wandering:

- **Towards a target**: lanes are clamped with the lane count of the **opposite** direction (bits
  0–2 when current < next, the other half than wandering uses) **(original bug)**. Lane changes as
  in wandering (the distance is measured between the two navi points), except on missions 2, 4, 15,
  17, 43, 52, 54 and 61. BMX bikes always use the outer lane. The link duration is **not** recomputed.
  After advancing, if any route area is unloaded the car starts *waiting for paths*.
- **Follow the route**: lane change on links over 16 m (navi points) with probability 1/4
  (`(rand() & 0x600) == 0`), then `rand() < 0x3FFF` → +1 else −1, no countdown; clamp and overrides
  as in wandering; duration recomputed (at least 10 ms) for every car. If the new next node has type
  2: switch to physics, mission 45.

Lanes change **only** when the car reaches a node; nothing moves a car to another lane in the middle
of a link.

### Lane points **[V]**

For a link L with direction sign s and lane k:

    d   = (L.dirX × 0.01 × s, L.dirY × 0.01 × s)
    off = (one-way lane offset of L + k) × 5.4
    P   = (L.x / 8 + off × d.y,  L.y / 8 − off × d.x)

(the one-way lane offset is in [path-nodes.md](../formats/path-nodes.md); 0.01 and 5.4 are the
single-precision values widened to double; the products are rounded to single precision). BMX bikes
(vehicle subtype 10) add **1.458** m to `off` (they ride near the kerb) in the simple-car movement and
in path following.

### Link timing and the curve **[V]**

A simple car runs from the lane point P of its current link (direction a = travel direction of that
link) to the lane point Q of its next link (direction b) in *duration* ms.

**Curve length**:

1. Intersect the line through P along a with the line through Q along b. With
   `D = a.x·b.y − a.y·b.x`: `s1 = −((P − Q) × b) / D` (distance from P to the intersection) and `s2 =
   −((Q − P) × a) / (−D)` (from the intersection to Q); both are −1 when D = 0.
2. If s1 > 0 and s2 > 0: `m = min(s1, s2, 5.0)`; length = `(s2 − m) + (s1 − m) + 2m` (each term
   rounded to single precision): practically s1 + s2.
3. Otherwise: length = `|P − Q|₂D / (1 − r)` with the **curve factor** r: `a·b ≤ 0` → 1/3;
   `a·b ≤ 0.7` → `(1 − a·b / 0.7) / 3`; else r = (distance of P from the line through Q along b) /
   |P − Q| / 3. So a straight-ish connection is stretched by up to 1.5×.

**Duration** = `trunc(length × (1000 / timing speed))` (double precision, truncation toward zero).

**Changing the timing speed** keeps the progress: s = max(new speed, 0.01); t = (now − start) /
duration (the unsigned difference divided by the integer duration, in extended precision, then
rounded to single precision); store s; if both link areas are loaded: new duration from the length
as above, and `start = trunc(now − duration × t)` (computed in extended precision; **do not** round
the game time to single precision).

**Position on the curve** at progress t (clamped to 0 … 1), with directions a′, b′ (see the wobble
below):

- If s1 > 0 and s2 > 0 (the corner case): total = (s1 − m) + 2m + (s2 − m); d = t × total. While
  `d < s1 − m` the car is on the straight `P + a·d`; in the middle part, with `u = (d − (s1 − m)) / 2m`,
  A = P + a·(s1 − m) and B = Q − b·(s2 − m), the position is `(A + a·u·m)(1 − u) + (B − b·(1 − u)·m)·u`;
  after it, `Q + b·(d − total)`.
- Otherwise, with dist = |P − Q|, L = dist / (1 − r) and s = L·t: if L < 0.00001 the weight is 0.5
  and s = 0; else `w = 0.5 − 0.5 cos(π s / L)` and `s′ = s(1 − r) + r L / (2π) sin(2π s / L)`;
  the position is `(P + a·s′)(1 − w) + (Q + b·(s′ − dist))·w`.
- The curve velocity is `(a(1 − w) + b w) × length / (duration × 0.001)` in m/s.

### Simple cars: moving along the curve **[V]**

Every frame:

1. If the route areas are not loaded the car is *waiting for paths* and does nothing.
2. Temp actions 1 and 24: move speed 0, timing speed 0; when now > end time the action ends (and the
   stuck reference and last-moved times are set to now). Temp action 12: the same without an end.
   Then stop for this frame.
3. Speed control (below).
4. If `now ≥ start + duration`: reach the node (picker above). **(original bug)** the sum is a
   signed 32-bit value compared with the unsigned time, so after 2³¹ ms (24.8 days) of game time it
   fires every frame.
5. If the car became a physics car, stop.
6. Compute P and Q with the un-wobbled directions, then **wobble** the directions used for the curve:
   with the car's random seed r (16-bit) and the link address L, `a = ((r + L) & 7) − 3`, `b = (((r +
   L) >> 3) & 7) − 3`; the direction gets `+ (a, b) × 0.009` and is normalised in 2D. So each car
   follows a slightly different line.
7. Position on the curve; z = 15.0; then place the car on the ground (below).
8. If the current link differs from the next link: move speed = curve velocity × (1/60).

**Placing on the ground**: the car's length is (collision box max y − min y) × 0.95. The rear point
is the point on the circle of that radius around the new front position T along the old heading
(from the old rear). For both points the ground height is found: first against the stored front/rear
ground triangle, else with a vertical line test (buildings only) from z + 1.5 to z − 0.5, then from z
+ margin to z − margin, margin 3.0, or 100.0 when the last 16 placements found no ground (the last
height is kept when nothing is hit; a hit resets that count). The pitch is atan((zFront − zRear) /
length); the car's matrix is built from it with no roll; the position is the midpoint plus the height
above road. The steering angle shown is `clamp(−10 × (new forward × old forward).z, −0.5, 0.5)`.

**Speed control** (simple cars): every 4th frame of the car (`(seed + frame counter) & 3 == 0`)
the desired speed is set: 0 if the car must stop at a light or at a switched-light border
(*Traffic lights*; also stuck reference time = now), else the *desired speed* below. On every
frame the timing speed moves towards it: if it is higher, `max(speed − 0.7 × time step, desired)`
(below 0.1 it drops to 0 at once); if lower, `min(speed + 0.05 × time step, desired)` (time step 1.0
= 1/50 s).

### Desired speed and the look-ahead **[V]** (rules) **[D]** (the two swept-box tests)

The desired speed starts as `cruise × speed multiplier`.

1. Styles 2, 3 and 5: return it unchanged.
2. Look at the 28 × 28 m square centred on the car (±14 m; the world's 50 m sector grid,
   [world/sectors.md](../world/sectors.md), each entity once): **vehicles** (not for style 6),
   **peds**, then **objects**, each rule below lowering the speed.
3. Styles 0 and 4 return the lowered speed; the others return `(cruise × multiplier + lowered) / 2`.

**Cars ahead**: a vehicle (using collision, not the car itself) whose bounding-sphere centre is in
the square, within 10 m in height and within 3 m of the car's road plane (`|c.z − (pos.z + fwd.z ×
ahead)| < 3`, ahead = 2D distance along the forward direction):

1. f = the car's forward direction (2D, normalised; zero → x = 1). If the other car lies behind
   (`(other − pos) · f < 0`) ignore it.
2. Relative velocity `rel = 60 × other's move speed − cruise × f` (2D, in cruise units): the car's
   own **cruise speed**, not its actual speed, is used.
3. t = the earliest time (in units of one "relative velocity step", 0 … 1, 1 = no contact) at which
   either car's front corners sweep into the other's box (two swept-box tests).
4. If t < 1.5: set *honk at car*, remember the other car as the obstructing entity; then if
   `t < 1 / cruise`: speed 0; else if `t < 3 / cruise`: speed ≤ 1.0; else `r = max(0, (t − 0.2) /
   1.3)` and speed ≤ `r × cruise`, and from here on t is replaced by r **(original quirk)**.
5. **Deadlock breaker**: if `0 ≤ t < 0.5`, the other is a vehicle, both cars were last switched to
   physics or restarted more than 15 000 ms ago, the other is not the player's car, they face each
   other (`forward · forward < −0.5`) and this car's object address is lower than the other's (only
   one of the pair acts): speed ≥ `0.2 × cruise`, a simple car switches to physics, driving style
   becomes 2 and the temp action end time is set to now + 1000 (the temp action itself is not set)
   **(original behaviour)**.

**Peds ahead** (W = half width = collision box max x, L = front extent = box max y; fs = forward
component of the car's move speed; look = fs × 200 m, the distance of 4 seconds):

1. A ped in the square, within 6 m in height and 3 m of the road plane; `along` = (ped − car) ·
   forward (3D), `side` = |(ped − car) · right|.
2. **Slow down** (styles 0, 1, 4 and 6; not for the player when this car is his "last target
   vehicle"): if `along > L` and `gap = along − L < look`: for a bike (class 9) W is multiplied by 1.6
   and **kept** for the following peds of the same scan **(original bug: compounds)**; if `side ≤ W
   + 0.5` and `gap < 13`: speed ≤ `max(1, max(0, gap − 1) / 13 × cruise)`, set *honk at ped*; if `gap
   < 4`: temp action 1 for 4000 ms; if `gap < 2.5`: temp action 24 for 4000 ms instead.
3. **Warn the ped** (a "may be run over" event, [ai/events.md](../ai/events.md)): when the car is the
   player's car, its horn is sounding and the ped is within 7 m; or, when the car is the player's car,
   a physics car, of class 3, 4 or 6, or of a style other than 0 and 6: the ped is ahead in the
   direction of motion, `|fs| > 0.05`, `along − L` within one second of travel (`50 × |fs|` m) and
   `side ≤ W + 0.35`. If the driver is a player, his ped's anger at the player rises by 2 **[D]**.

A second, ped-only scan runs for vehicles that do not use the desired-speed rules (from their own
processing): ±44 m around the player's car, ±11 m around others; its speed result is thrown away
and *honk at ped* is restored afterwards, so only the ped warnings and the temp actions take effect.

**Objects**: only the models `DYN_ROADBARRIER_6`, `la_fuckcar1` and `la_fuckcar2`: centre in the
square, within 10 m in height and on the road plane; `ahead = (obj − car) · forward` (3D) must be
between 0 and 20, and `|side| < W + object bounding radius`: `ahead < 7` → speed 0, else speed ≤
`(1 − (ahead − 7) / 13) × cruise`.

### Physics cars: driving **[V]**

Every frame for a physics AI car:

1. Steer, gas and brake start at 0, handbrake off.
2. If the car is in a direct recording playback: write nothing.
3. Collision wait: a script-created car (not a helicopter, plane or boat) with one physical flag
   **[?]** set switches from status 3 to 12 when the collision at its position is not loaded, and
   back to 3 when it is ([core/entities.md](../core/entities.md) *Status*). The obstructing entity is
   cleared.
4. **Lost target**: if there is no target entity, missions 15–19, 27–32, 37, 52–55 become 0 and
   mission 39 becomes 42.
5. If *waiting for paths*: brake 0.2; if all path areas within ±270 m (x and y) of the car are
   loaded, clear the flag and rejoin by mission. Skip to step 8.
6. Else, if *turn round* is set and the mission is neither 0 nor 11: temp action 22 for 2000 ms,
   clear the flag, and swap the chain: current ↔ next, previous = the old current.
7. Temp action (table below), or else the mission (table *Missions*).
8. Write steer (the steering angle), gas, brake and handbrake directly (no smoothing). For model 539
   (hovercraft) gas and steer are also copied to its own fan controls.

**Steering limit** (radians) as a function of s = |move speed| (3D): 0.7 for s ≤ 0.2, then `0.9 − s`,
down to 0.2 for s ≥ 0.7.

**Angle helper** `f(a, start, end, min)`: wrap a into −π … π, `x = max(|a| − start, 0)`; return min if
`x > end − start`, else `1 − (1 − min) × x / (end − start)`.

Angles: headings are `atan2` of 2D directions as on [core/math.md](../core/math.md) *Angles*; a
difference is wrapped into −π … π by adding or subtracting 2π (single-precision π) one step at a time.

#### Temp actions **[V]**

A temp action ends when `now > end time` (unsigned); it then becomes 0 unless said otherwise.

| Action | Steer | Gas | Brake | Handbrake | Notes |
|---|---|---|---|---|---|
| 1 (wait) | 0 | 0 | 0.2 | – | on end: stuck reference and last-moved time = now |
| 24 (wait hard) | 0 | 0 | 1.0 | – | as 1 |
| 3 (reverse) | − the mission's steer | −0.5 if forward speed ≤ 0.04, else 0 | 0 if reversing, else 0.5 | – | the mission runs to get the steer; on end the stuck reference = now |
| 4 / 5 | +1 / −1 | 0 | 0 | on | handbrake turn |
| 6 | 0 | 0 | 0 | on | |
| 7 / 8 | +1 / −1 | 1 | 0 | – | swerve |
| 9 | 0 | 0.5 | 0 | – | |
| 10 / 20 | −0.25, +0.25 in the last 1250 ms | 0 | 0.001 | – | pull aside; 20 then becomes 1 for 4000 ms |
| 11 / 21 | +0.25, −0.25 in the last 1250 ms | 0 | 0.001 | – | mirror of 10 / 20 |
| 13 / 14 | ± steering limit | −0.75 | 0 | – | reverse with full lock |
| 15–18 | mission | mission | mission | mission | aircraft manoeuvres |
| 19 | the current steering angle moved away from 0 by 0.05 × time step, at most ±0.5 | 0 | 1 on the last frame | – | |
| 22 (back up) | 0 | −0.5 if forward speed ≤ 0.1, else 0 | 0 if reversing, else 0.5 | – | used by *turn round* |
| 23 (boost) | current steering angle | 1 | 0 | – | move speed += forward × 0.012 × time step every frame |
| 2, 12, others | mission | mission | mission | mission | 2 and 12 never end here |

Forward speed = move speed · forward (3D), in move-speed units.

#### Missions **[V]**

Numbers are the original's mission values (the script pages name the commands that set them).
"Follow the road" = *Following the road* below; "toward(P)" = *Steering toward a point*.

| Mission | Behaviour |
|---|---|
| 0, 10, 11 | stop: brake 0.5, handbrake on (11 is also "parked, occupants leaving") |
| 1 | cruise: follow the road, wandering |
| 2 → 3 | chase the player: follow the road towards him; close: drive at him (beside him or with a small offset, see below) |
| 4 → 5 | chase the player: follow the road; close: ram (aim ahead of him) |
| 5 → 6, 18 → 19 | ram the player / the target: aim at `target + target velocity × 60` (velocity capped at 0.13), driving style becomes 2; within 5 m of the aim point switch to "stopped at the rammed target" |
| 6, 19 | stopped at the rammed target: brake 1, handbrake; beyond 10 m go back to ramming; see *Police* for getting out |
| 7, 27, 28 | nothing (outputs 0) |
| 8 → 9, 12 → 13 | go to the destination: follow the road (route); close: toward(destination). 12/13 is the accurate version (arrives at 1 m instead of 3 m) |
| 9, 13, 24 | toward(destination) |
| 14 | straight to the destination with a simple controller (below) |
| 15 → 16, 17 → 18, 52 → 53, 54 → 55, 61 → 60 | approach the target entity by road, then directly: 16 and 55 toward(target); 18 rams; 53 keeps the follow distance; 60 circles |
| 21 | chase the player's predicted position (law boats), see below |
| 25 | toward(player) |
| 26 | block the player (below) |
| 29–32 | escort the target: left, right, behind, in front |
| 65–68 | the far versions of 29–32 (follow the road) |
| 33 | go to the destination with its own route and corner planner (bike style) |
| 34 | follow a vehicle recording (AI mode) |
| 43 → 44 | police bike chase: follow the road, then meet the player's vehicle at its side |
| 45, 49 / 46, 50 | park (two variants) and get out |
| 53 | follow the target at the follow distance |
| 60 | circle the target at 10 m |
| 64 | circle the player (law boats while the player is not in a vehicle), see below |
| 20, 22, 23, 35–42, 47, 48, 51, 56–59, 62, 63 | aircraft missions ([vehicles/aircraft.md](../vehicles/aircraft.md)) |
| above 68 | nothing |

#### Following the road **[V]**

Used by missions 1, 2, 4, 8, 12, 15, 17, 43, 52, 54, 61 and 65–68.

1. If the route areas are not loaded: write nothing (the car waits for paths). If the area of the
   current or the next link is not loaded: brake 1, nothing else.
2. P = the lane point of the current link (with the current lane), Pn = that of the next link.
3. `rel = V − P` (V = the car's position, 2D), dist = |rel|, `dot = (Pn − P) · rel`.
4. **Reached** if `dist < 5`, or `dot > 0` and `dist < 8`, or `dot / (|Pn − P| × dist) > 0.7`, or the
   current link is the next link. Then reach the node (picker); if the picker failed, switch: 2 → 3,
   4 → 5, 43 → 44 (toward the player), 8 → 9, 12 → 13 (toward the destination), 15 → 16, 17 → 18,
   65–68 → 29–32 (toward the target), steer toward that point this frame and stop. Otherwise P and
   dist are recomputed for the new current link (without the BMX shift).
5. Aim point T = P; if `dist ≤ 40`, T is pulled back towards the car by `dir × dist × 0.35` (dir =
   travel direction of the current link): the car joins the lane line before the node.
6. want = heading to T; head = the car's heading. Styles 2, 5 and 6: `want = avoid(want, head, 1.0)`
   (*Avoiding obstacles*).
7. steer = wrap(want − head), clamped to ± steering limit.
8. Speed factor F = min of:
   - **traffic** Ft: styles 0, 1, 4, 6: desired speed / cruise (*Desired speed*); else 1;
   - **lights**: styles 0, 1, 5, 6: 0 if the car must stop at a light; any style: 0 at a
     switched-light border; both also set the stuck reference time to now;
   - **heading** Fh = `f(heading to P − head, 0.4, 1.2, 0.4)`;
   - **curve** Fc = `f(heading of the current link − heading of the next link, 0.1, 1.2, 0.4)`; if
     `dist > 40` or cruise < 12: Fc = 1, else `Fc = 1 − (1 − Fc)(1 − dist / 40)`.
9. wanted = cruise × F; v = forward speed × 60; err = wanted − v:
   - wanted < 0.05 and err < 0.03: gas 0, brake 1;
   - err ≤ 0: gas 0, brake `min(−err / 12, 0.5)`;
   - else gas `min(err × (v < 2 ? 0.25 : 0.125), 1)`.
10. Missions 8 and 12 with no temp action: if the distance to the destination is below 8 m and
    `|V · forward| / distance < 0.2`, reverse (temp action 3) for 2000 ms. **(original bug)** V is
    the car's absolute position vector, not the vector to the destination, so the test depends on
    where the car is on the map.

#### Steering toward a point **[V]**

Used by most direct missions. want = heading to the point; styles 2, 5, 6 run the avoidance; diff =
wrap(want − head). Handbrake on if `|move speed| > 0.3` and `|diff| > 0.7`. steer = diff clamped to
± steering limit. F = `f(heading to the point − head, 0.4, 1.2, 0.4)`; speed = |move speed| (3D) × 60;
err = cruise × F − speed: err ≤ 0 → brake `min(−err / 20, 0.5)`; else gas 1 if speed ≥ 25, else
`min(err / 10, 1)`. No light or traffic checks.

#### Other mission controllers **[V]**

- **Simple controller** (mission 14): diff = wrap(heading to point − head) clamped to ±0.5; speed =
  2D speed × 60; delta = cruise − speed. delta ≤ 0: gas −0.1 (−0.2 if delta < −5), **steer = −diff**;
  else `r = delta / cruise`, gas 1 if r > 0.25 else `1 − (0.25 − r) × 4`, steer = diff. No brake.
- **Law boat chase** (21): lead = min(distance / 20, 2); aim = player + player velocity × lead × 60;
  steer = the wrapped angle, **not clamped**; gas as in the simple controller. Model 430 fires its
  gun when the player is within 40 m and the angle is below 0.15 — a signed test, so any angle to the
  left fires **(original bug)**.
- **Circle the player** (64): aim at the player plus a sideways offset of −12 m or +26 m (by bit 0 of
  the car's seed) perpendicular to the line car → player; pedals as above.
- **Drive at / beside the player** (3): if bit 0 of the seed is set and the player's vehicle points
  the same way (`forward · forward > 0.5`): aim beside it, offset along its right vector by ±(own
  half width + his half width − 0.2) (sign by bit 1 of the seed), and swerve towards it (temp action
  7 or 8 for 250 ms) when closer than `|relative speed| × 12 + 2`. Otherwise aim at the player moved
  sideways by `(seed & 0xFF − 128) × 0.00625` m along his right vector. If he drives towards the car
  (`dot < 0`), aim ahead by `velocity × (−dot × 0.02)`. A law car near a fast player (2D speed > 0.4)
  makes a random passenger of the player say a phrase ([audio/speech.md](../audio/speech.md)).
- **Meet at the side** (44): within 10 m: brake 1. Else, if the player has a vehicle and `dx ×
  forward.x + dx × forward.y > 0` (dx = car x − player x; **(original bug)**: dx is used twice), aim at
  the nearer of the two points 4 m to the right and left of his vehicle, else at the player.
- **Follow at a distance** (53): toward(target); then if the distance d < follow + 10: gap = d −
  follow; `g = (gap ≥ 0 ? 2 gap : 5 gap) + target speed × 60 − own speed × 60` (2D speeds); g < 0 →
  gas 0, brake `min(−g / 10, 1)`; else gas `min(g / 20, 1)`, brake 0.
- **Circle the target** (60): aim at the target plus 10 m perpendicular to the line car → target
  (side by bit 0 of the seed).
- **Escort** (29–32): offset in the target's frame: left `−(target half width + own half width + 2)`,
  right `+(…)`, behind `−(target front + own front + 7)`, in front `+(…)`. P = target position +
  offset (rotated) + target move speed; aim = P + target forward × 3; the avoidance always runs; steer
  clamped. `along = (P − V) · forward` (2D), dist = |P − V| (2D). `along ≤ 0.5`: within 15 m stop (brake
  0.1, or 1.0 if along < −3), else wanted = 8; `along > 0.5`: wanted = 300 beyond 15 m, else `max(dist ×
  3.5, target speed + min(along − 0.6, 4))`; wanted ≤ target speed + 10 (speeds = 3D magnitudes × 60).
  Pedals as in *Steering toward a point* (brake `/20`, gas 1 above 25).
- **Block the player** (26): steer 0; the car only moves along its own axis to where the player's
  path crosses its forward line: Pv = player velocity + his forward × 0.1; R, F = own right and
  forward (z = 0, normalised); t = −(R · D) / (R · Pv) (D = player − car; denominator 0 → 0.01); t < 0
  → no pedals; s = F · D + t (F · Pv) − t (F · move speed). s > 0: gas `min(0.1 s, 1)`; s ≤ 0 and moving
  forward: brake `min(−0.1 s, 1)`, handbrake if brake > 0.95; s ≤ 0 and not moving forward: gas
  `max(0.1 s, −1)` (reverse).
- **Park** (45 → 49 → 11): A = current node, B = next node. Drive toward A until the car is within 6 m
  of the line B–A (then 49), then toward B; cruise ≤ 8; within 2 m of B: set *turn round*, clear two
  vehicle flags, mission 11, and every occupant gets a leave-car task. **Park** (46 → 50 → 11):
  toward the point 1 m beyond B (direction A → B normalised in 3D) until within 4 m (then 50), then
  toward B; within 2 m: the same without *turn round*. If a node area is unloaded: mission 11.
- **Accurate route** (33): like *Following the road* but reaching at 8 m / 12 m, its own route search
  when fewer than 4 route nodes are left (empty → mission 9), a corner planner that looks up to 4
  links ahead (turn thresholds 30° / 60°, or 20° / 40° for BMX bikes; slow-down distance 40 m or 50 m),
  avoidance with scale 2.0, light borders only (not light phases); gas 0 while the steering is clamped
  above speed 7; BMX braking `min(−err / 15, 1)` **[D]** (the corner planner's geometry).
- **Follow a recording** (34): see *Recorded drives*.

### Avoiding obstacles **[V]** (scan and result) **[D]** (vehicle footprint test)

`avoid(want, head, scale)` returns a new wanted heading:

1. Radius `R = min(|v₂D| / 0.4 + 1, 2) × 12 × scale` (12–24 m at scale 1).
2. Two candidate headings A = B = want. Scan the square ±R around the car (each entity once):
   vehicles (using collision, centre inside, within 8 m in height, not the ignored entity, not both
   marked "ignore each other"), peds (not for style 6; within 4 m in height; not standing on or
   attached to the car), upright objects (up.z > 0.9, within 8 m). The scan is written as "repeat
   until A and B stop changing" with a second vehicle pass, but every entity is skipped after its first
   visit, so in effect each obstacle is considered **once, in list order (original behaviour)**.
3. **Vehicle**: skipped when it is the chased player's car (mission 3), the target (16), the target
   or a car marked "ignore each other" (53), a ped's car that is the target (55), or when it is
   escorting this car; skipped when behind (`(other − car) · forward < 0`). Otherwise both cars'
   footprints (box sides facing each other, 0.2 m margin) are swept for one step of relative motion
   (×100); while they would meet on heading A, A turns by −6° (at most 8 times); the same for B with
   +6°.
4. **Ped** at distance d ≥ 1 (2D): half-angle `h = (own half width × 2.4 + 0.8) / d × 0.5`; if the
   ped's bearing is within h of A, A = bearing − h; if within h of B, B = bearing + h.
5. **Object**: the same with `0.3` instead of 0.8, at a model-dependent point (street lights and
   traffic lights have small offsets); no d ≥ 1 test.
6. mid = want + 0.5 × wrap(head − want); eA = |wrap(A − mid)|, eB = |wrap(B − mid)|. If both > π/2:
   return mid. If `|eA − eB| ≥ 0.08` and eA < eB: return A; else return B.

### Traffic lights **[V]**

**The cycle.** `t = (game time in ms >> 1) & 0x3FFF`: one cycle is **32 768 ms**.

| Game time within the cycle (ms) | 0–9 999 | 10 000–11 999 | 12 000–21 999 | 22 000–23 999 | 24 000–30 767 | 30 768–32 767 |
|---|---|---|---|---|---|---|
| Cars, light kind 1 | green | amber | red | red | red | red |
| Cars, light kind 2 | red | red | green | amber | red | red |
| Pedestrians | don't walk | don't walk | don't walk | don't walk | walk | flashing |

The light kind is the navi record's light bits ([path-nodes.md](../formats/path-nodes.md) navi byte
12). Car lights are **green all the time** while a cheat flag is active (the cheat typed `ZEIIVG`) and
while the player is in the *special area*: player z ≤ 950, in the main world (no interior), and either
another cheat flag, or a script-set flag together with the player inside one of the boxes
`1620 < x < 2824, −2178 < y < −1067` or `157 < x < 1630, −1950 < y < −1192`. The pedestrian
lights ignore both. There, the light objects flash amber and dark, changing every 512 ms.

**Must a car stop?** Aircraft never stop. Up to three links are checked in order: the current link
(compared node: current node, its sign, limit **12 m**), the next link (next node, 12 m), and, for
physics cars only, the previous link (previous node, 6 m). For each link:

1. It must exist, be loaded and have a light kind; its facing bit must match (bit 6 of navi byte 11
   set: the navi's attached node equals the compared node; clear: it differs). Otherwise go on to the
   next link.
2. If the light shows **green**, the answer is **no** for the whole test (later links are not
   looked at). Amber and red both mean stop.
3. `d = (pos − navi point) · navi direction` (2D; the direction × 0.01). With the link's sign s: if s
   = −1 stop when `0 < d < limit`, else when `−limit < d < 0`, i.e. stop when the car is less than the
   limit before the navi point along its travel direction. Otherwise go on.

The navi point is the stop line. A variant ignores the phase (any light within range counts); the
removal of distant cars uses it so that cars waiting at lights are not removed
([peds/population.md](../peds/population.md)).

**Switched-light border**: a car must also stop when its next link has the script-switched bit
(navi byte 12 bit 2) and its current link has not, without a distance test.

**Who obeys**: simple cars (every 4th frame, all styles), physics cars in *Following the road*
(styles 0, 1, 5, 6 for lights; all styles for borders), the accurate-route mission (borders only).
Pedestrians use the pedestrian phase: a ped about to walk a link with the pedestrian-light flag waits
(task with a 2000 ms limit) and goes as soon as the phase is "walk"
([ai/task-catalogue.md](../ai/task-catalogue.md)).

**Light objects** (models `trafficlight1`, `MTraffic1`, `MTraffic2`, `MTraffic4`,
`vgsstriptlights1`; only when upright, up.z ≥ 0.96): an object whose heading (degrees, from its
forward vector) is in (60, 150) or (240, 330) shows the kind-1 cycle, otherwise kind 2. Their coronas
are a render matter (render pages, phase 5).

### The horn **[V]**

The look-ahead sets *honk at car* (time to contact < 1.5) and *honk at ped* (a ped within 13 m ahead).
Both are cleared at the start of each frame. If one is set and the car is not on a link with a
traffic light, the horn routine runs: nothing while the car's alarm sounds or the horn already sounds;
a delay counter, when non-zero, is decremented; otherwise it is set to `(rand() & 0x7F) − 106` (as a
byte) and `k = counter & 7`: k < 2: horn for 45 frames; k < 4: horn and, when honking at a car, the
driver speaks ([audio/speech.md](../audio/speech.md)); else the driver speaks without horn.

### Per-frame decisions **[V]**

Run every frame for simple and physics AI cars (before the movement), in this order:

1. Stop if the car is in a direct playback, or is a helicopter.
2. Mission 59 when the wanted level is below 3 or the player is not in a vehicle: mission 22,
   destination (−6000, 10000, 500) (an aircraft leaves).
3. Law-enforcement cars in missions 2–5, 43, 44, 54, 55: cruise from the wanted level (*Police*).
4. Abandoned (4) or wrecked (5) cars: cruise 0, mission 0.
5. Mission switches for simple, physics and waiting cars (*Mission switches* below).
6. A law-enforcement car with wanted level ≥ 1 while the player is in a zone where pursuit is off
   [?] (a zone attribute bit): all occupants leave, cruise 0, mission 0.
7. If the 2D move speed² > 0.0025: stuck reference time = last-moved time = now.
8. Stuck reaction (*Getting unstuck*).
9. Random parked cars (*Getting unstuck*).
10. A law car on mission 2 or 3 while the player rides a bike: mission 4.
11. Car on its roof or side (forward vector z < −0.7): temp action 1 for 1000 ms.
12. Chase manoeuvres (*Police*).
13. Siren blip: if the siren is on and `(seed ^ rand()) & 0xFF == 0xAD`, the horn sounds for 45
    frames.
14. **Speed multiplier**: target 1.0, or on mission 1 the factor of the next node's speed class
    (−1 → 0.5, 0 → 0.65, 2 → 2.3, others 1.0); it moves towards the target by `0.01 × time step` per
    frame (snapping when closer than that).
15. Law cars, wanted ≥ 1: a boat while the player is on land (in a car or bike, or on foot and not
    swimming), or a car or bike while the player is in a boat or swimming: temp action 1 for 1000 ms.
16. Every 16th frame (`frame & 15 == 14`): a law car (status 2 or 3, mission 1, plain car) in a zone
    where the gangs' total density is above 20: cruise = `max(1, 10 − the number of gang and dealer
    peds within 10 m)`.

#### Mission switches **[V]**

Distances are 2D. *straight* = the car's straight-line distance byte; *lose* = 50 m for law cars,
else straight + 5.

| Mission | Rule |
|---|---|
| 2, 4 | to 3 / 5 (siren on if the model has one) when the player is closer than *straight*, or when car and player face each other (dot products beyond ±0.8) and he is closer than 40 m; else the give-up check |
| 3, 5 | beyond *lose*: if routing to the player fails, back to 2 / 4 (horn timer 0, siren off). Close: see *Police* (ramming, arrest) |
| 8 → 9, 12 → 13 | when closer to the destination than *straight* |
| 9, 13 | arrive at 3 m (9) / 1 m (13): mission 0, temp action 0 (13 also makes the occupants leave if the car was told to); if farther than *straight* + 5 (checked every 8th frame): back to 8 / 12 (or 9 / 13 if routing fails) |
| 15, 52, 54, 61 | to 16, 53, 55, 60 when the target is closer than *straight*; no target → 0 |
| 17 | to 18 with siren; no target → 0 |
| 16 | no target → 1; beyond *lose*: back to 15 and join the road; touching the target while its own speed is below 0.04 → reverse (temp action 3) for 800 ms |
| 18, 53, 55, 60 | beyond *lose*: back to 17 (siren off), 52, 54, 61, and join the road; no target → 0 |
| 21 / 64 | law boat: player on foot → 64, in a vehicle → 21; cruise by wanted level (8, 10, 15, 20, 25, 30, 40 for levels 0–6); 64 has cruise 10 |
| 24 → 25 | destination within 1.5 m; then 25: within 13 m of the player all occupants leave (cruise 0, mission 11); also when he is farther than 70 m, or the police "back off" script flag is set, or (law car) the wanted level is 0 or pursuit is off in the zone |
| 26 | when the player has no vehicle or moves towards the car faster than 0.05: mission 5 |
| 29–32 | if the car is farther than *lose*, *straight* < 240 and routing fails: +36 (65–68) |
| 65–68 | back to 29–32 when closer than *straight* |
| 43 → 44 | police bike, see *Police* |
| 0, 1 and all others | the *police pickup* rule (*Police*) |

### Getting unstuck **[V]**

**Stuck reaction** — only when there is no temp action, the cruise speed is not 0 and the mission is
not 0, 6, 11, 27–32 or 53:

1. If the car has not collided in the last 500 ms, the stuck reference time = now (the stuck clock
   only runs while it keeps touching something).
2. If the 2D move speed² < 0.000144 (0.6 m/s) and now − stuck reference > the patience (1000 ms;
   styles 0 and 4: `((seed & 15) + 40) × 500` ms, 20 to 27.5 s):
   - the reaction counter becomes `(counter + 1) mod 4` if the last reaction was less than 10 s ago,
     else 0; the last reaction time = now;
   - a random car (not created by a script, without the "no reverse" flag **[?]**) on mission 1:
     reverse (temp action 3) for 700 ms;
   - others by counter: 0 → reverse 1500 ms; 1 → reverse 4000 ms; 2 → temp action 13 (reverse with
     full lock one way) 2500 ms; 3 → temp action 14 (the other way) 2500 ms;
   - stuck reference = now; a random car of style 0, 1, 4 or 6 becomes style 2; a simple car becomes a
     physics car; the horn sounds.

**Parked for 30 s**: one car in 8 (`seed & 7 == 0`) on mission 1 that has not moved for 30 s (the
frame that crosses the 30 000 ms mark), unless it is at a switched-light border: switch to physics,
style 2, reverse for 400 ms.

**Switch to physics**: status 3, temp action 0, stuck reference = now + 2000, last-moved = now.

**Turned back at a dead end** (wandering, step 11): switch to physics.

**Upside down / on the side**: temp action 1 every frame (the car waits).

The re-route of stuck physics cars never happens ([routing.md](routing.md) *Car routes*, original
bug). AI traffic is never teleported back to the road; only the script stuck check below warps cars.

**Script stuck check** (16 entries, added by script commands for mission cars): each entry has a
car, a radius, an interval in ms and flags (warp enabled, warp when stuck, when upside down, when in
water) and a number of nodes to try. Every script update, for each entry:

1. A missing car frees the entry. A car without a driver only refreshes its last position and time.
2. Every *interval*: stuck = moved less than *radius* (3D) since the last check.
3. If warping is enabled and (stuck and *when stuck*) or (upside down and *when upside down*) or (in
   water and *when in water*), and the camera does not see the car's bounding sphere:
   - nodes < 0: the point beside the link between the car's current and next nodes, with its heading
     ([routing.md](routing.md) *Node and link helpers*);
   - nodes > 0: for n = 0 … nodes − 1, the point beside the n-th closest vehicle node, with the node
     heading, until a warp succeeds;
   - a warp fails if a 4 m sphere at the point is visible (camera or mirror) or any vehicle, ped or
     object is within ±4 m; otherwise the car is placed there (rejoining by mission) and turned to the
     heading.
   The mission is not changed.

*Upside down* means (forward-up axis z < 0.3 with fewer than 4 wheels on the ground, or z < 0) and the
occupants could step out; the script's upside-down check counts such time and reports it after
2000 ms.

### Police and emergency vehicles **[V]**

Law-enforcement models: 427, 430, 432, 433, 490, 523, 528, 596–599, 601. A siren is fitted to 407,
416, 423, 427, 430, 433, 490, 523, 528, 596–599 and 601 (not 432). Wanted levels and when cops are
created: [ai/wanted.md](../ai/wanted.md), [peds/population.md](../peds/population.md).

**Police pickup** (the default of the mission switch, for law cars): if the wanted level is ≥ 1 and
pursuit is not off in the zone: within 10 m of the player (|dx| and |dy| ≤ 10) a car on mission 1
becomes a physics car and its occupants get out; otherwise the car becomes a physics car with the
cruise speed for the wanted level, driving style 2, temp action 0, and a chase mission:

- boats: 21 if the player is in a vehicle, else 64;
- police bikes: 43;
- cars by wanted level, with `r = rand() & 3`: levels 0, 1 and above 6 → 4; level 2 → 4 if r < 3,
  else 2; level 3 → 4 if r < 2, else 2; levels 4–6 → 4 if r < 1, else 2.

**Cruise for the wanted level**: 0: `trunc(random 12 … 16)`; 1: 25; 2: 34; 3–6: `trunc(handling max
velocity × 60 × k)` with k = 0.9, 1.2, 1.25, 1.3. In the close chase (3, 5, 44) the cruise is set
again by distance d (3D): level 1: in a vehicle 15 / 22 / 25 for d < 10 / < 20 / else, on foot 5 / 13 /
25 for d < 20 / < 40 / else; level 2: 27 / 30 / 34 and 5 / 18 / 34; a player on foot slower than 0.07
within 30 m caps it at 10.

**Give up** (law cars, checked in the far chase missions): when the police "back off" flag is set,
or the wanted level is 0, or other script back-off flags, or pursuit is off in the zone: join the
road, siren off, style 0, mission 1 (mission 0 in the no-pursuit zone).

**Close chase** (3, 5): mission 3 rams: on touching the player's vehicle it reverses (temp action 3)
for 800 ms if his speed < 0.05, else 50 ms. A timer counts (`time step × 16.666666` per frame)
while the player's vehicle is slower than 0.05 (mission 3) or 0.04 (mission 5), else resets. When
the player has no vehicle, or it is upside down, or the timer passes 2500: a law car within 10 m
stops and its occupants get out (the arrest is ped AI); siren off at wanted level ≤ 1. The tank (432)
only does so when its seed > 10 000.

**Police bike** (43 → 44): 44 meets the player's vehicle at its side; the stop timer limit is 2500,
or 20 000 for model 523; model 523's driver is given a drive-by sequence (enter the car, drive-by at
the player, 50 m) with weapon 22.

**Chase manoeuvres** (missions 2–5, 43, 44, player in a vehicle, temp action 0 or 23):

- the car is ahead of the player within 60° of his motion and he is faster than it (and faster than
  0.1), both pointing the same way: more than 12 m away → wait (temp action 1) for 250 ms; within
  20 m, well aligned (> 0.8), player faster than 0.6 and 0.2 faster than the car → boost (temp action
  23) for 250 ms and steer at where the player will be in 120 frames;
- head-on (forward dot < −0.8), player faster than 0.3, within 45 m, car faster than 0.5, the player
  less than 15 m to one side: handbrake turn away (temp action 4 or 5) for 2000 ms. The end time is
  written even when the side distance is ≥ 15 **(original quirk)**.

**Catch-up assist** (vehicle physics, [vehicles/engine-transmission.md](../vehicles/engine-transmission.md)):
an AI car on missions 2–5 while the player drives faster than 0.3 and is wanted above level 3 gets a
stronger engine for that frame (the same as a cheat's effect).

**Pull over when idle**: a random car on mission 1 that carries the "pull over" flag **[?]** (who sets
it is not known) looks 10 m forward and 3 m right every 16th frame; if the line is clear it drives
there (cruise 10, style 0) and its occupants get out on arrival.

**Siren traffic** — when the player drives a siren vehicle with the siren on (every 8th frame): random
traffic cars (simple or physics, not law, ambulance or fire trucks, not class 5, within 5 m in height,
moving faster than 0.05, within `player speed × 45 + 40` m) react: a car ahead (`along > 0.8`) driving
the same or the opposite way pulls aside (temp action 20, or 1 for 2500 ms when it would pull to the
wrong side) and becomes a physics car; a crossing car moving towards the player waits 4000 ms; a car
not ahead moving towards him waits 2000 ms.

**Emergency crews** (when an emergency vehicle is created for an incident): ambulance (416): siren on,
driver and front passenger with medic tasks; fire truck (407): siren on, crew with fire-truck tasks;
police 427, 523, 596–599: police crews as below. Police crews: 427 and 490: driver and three
passengers; 432 and 523: driver only; 433 and 596–599: a driver, a passenger above wanted level 1
(below it only with a 50 % chance unless forced), and above level 2 a 25 % chance that the driver,
else 25 % that the passenger, gets a weapon; the pair are given the cop-in-car task. The police boat
(430) above level 1 gets a gunner on deck. The tasks are on [ai/task-catalogue.md](../ai/task-catalogue.md).

### Recorded drives **[V]**

A playback ([formats/vehicle-recordings.md](../formats/vehicle-recordings.md)) in **direct** mode
switches the whole car AI off for that car (per-frame decisions, driving, the AI part of the
automobile step). In **AI mode** the car gets mission 34 and drives itself:

1. No data: all controls 0, mission 11. Paused: brake 0.5.
2. While the car is within 10 m of the current frame's position, or the next frame is nearer than the
   current one: step to the next frame; at the end of the data the playback stops, the car's slot is
   cleared, mission 11.
3. Steer toward the position of the frame that was current **when this frame started** (the
   advanced frame is used only from the next frame on) **(original bug)**, through the avoidance with
   scale 2.0, clamped to the steering limit.
4. wanted = playback speed × 60 × |recorded 2D velocity| (the stored value / 16383.5); at least 5
   while within the first 25 frames (byte offset ≤ 800). Pedals: err = wanted − 2D speed × 60; err ≤ 0
   → brake `min(−err / 20, 0.5)`; else gas `min(err × (speed < 2 ? 0.25 : 0.125), 1)`.

The car still runs the per-frame decisions: a law car following a recording while the player is
wanted is turned into a chaser by the police pickup rule **(original behaviour)**.

## Interactions

- [routing.md](routing.md): joining the road, route searches, node queries.
- [formats/path-nodes.md](../formats/path-nodes.md): nodes, links, lanes, flags, node types.
- [core/entities.md](../core/entities.md): status values; [core/random.md](../core/random.md): `rand`.
- [vehicles/automobile.md](../vehicles/automobile.md), [vehicles/controls.md](../vehicles/controls.md):
  what steering, gas, brake and handbrake do; status changes on collisions.
- [peds/population.md](../peds/population.md): creating and removing traffic (initial lanes, speeds,
  missions); [ai/wanted.md](../ai/wanted.md): wanted levels, police creation.
- [ai/events.md](../ai/events.md), [ai/task-catalogue.md](../ai/task-catalogue.md): ped warnings,
  drivers' tasks.
- [formats/vehicle-recordings.md](../formats/vehicle-recordings.md): playback.
- Script commands (phase 4) set missions, cruise speeds, driving styles, destinations, targets and
  the stuck checks.

## Fidelity notes

- **Speed units differ between simple and physics cars.** Simple cars move at *cruise* metres per
  second of curve; their move speed is stored as velocity / 60 although physics uses metres per 1/50 s.
  Physics cars compare `|move speed| × 60` with the cruise speed, i.e. they drive at cruise × 50/60
  m/s. Keep both.
- The look-ahead uses the car's **cruise** speed for the relative velocity, not its real speed.
- The light cycle is tied to the game clock: all lights of a kind change together everywhere.
- Ambient cars choose turns with the C runtime `rand()`, shared with other users; a car with a forced
  route seed re-seeds it on every node.
- Keep the original bugs listed: compounding bike width in the ped scan, the absolute-position test
  of missions 8/12, the stale frame in recording following, the signed gun angle of the law boat,
  the dx-twice side test of mission 44, the never-running re-route.
- Lanes are only chosen at nodes; there is no gradual lane change.
- Times are compared unsigned (`now > end`); the link end test of simple cars is signed.

## Open questions

- The zone attribute bits that switch police pursuit off (two bits of the zone at the player).
- Who sets the "pull over when idle" flag; the role of the "no reverse" flag in the stuck reaction.
- The exact swept-box geometry of the car-ahead and steering-avoidance tests (draft).
- The velocity weight in the corner branch of the curve.
- The special-area boxes' purpose (a script switches them on).
