# Task catalogue: vehicle

## Purpose

This page describes the tasks peds use with vehicles: walking to a door, opening it, pulling the
occupant out, getting in, closing the door, sitting and driving, getting out (normally, by jumping,
by being thrown or dragged out), and the tasks a car uses to run a ped over. The task framework
(simple and complex tasks, sub-tasks, abort requests, task slots, the type ID table) is on
[tasks.md](tasks.md); this page only describes what each task of this family does. The vehicle's
driving AI (autopilot, path following, the driving missions) is on
[../paths/traffic.md](../paths/traffic.md) and [../paths/routing.md](../paths/routing.md): the
driving tasks here only set it up.

## Concepts

### Doors and seats

The engine names the ways into a vehicle by a **door ID**. The same IDs are used for cars, bikes
and boats.

| Door ID | Cars | Bikes, quads and vehicles with the handling flag `TANDEM_SEATS` |
|---|---|---|
| 8 | front right (front passenger seat) | rider seat, from the right |
| 9 | rear right (rear passenger seat 2) | pillion seat, from the right |
| 10 | front left (driver's seat) | rider seat, from the left |
| 11 | rear left (rear passenger seat 1) | pillion seat, from the left |
| 18 | – | rider seat, from behind (jumping on) |

A vehicle has a driver seat and up to 8 passenger seats; doors reach the driver and passenger
seats 0 (front), 1 (rear left) and 2 (rear right). **[D]**

**Seat → door** (the door a seated ped uses to get out) **[D]**: the driver uses 10. In vehicles of
the vehicle anim groups 15 and 16 every passenger uses 8. Passenger 0 uses 8 (11 on bikes and
tandem-seat vehicles), passenger 1 uses 11, passenger 2 uses 9; other seats have no door.

**Door → seat** (whose seat is behind a door) **[D]**: cars: 8 → passenger 0, 9 → passenger 2,
10 → driver, 11 → passenger 1. Bikes and tandem: 8, 10, 18 → driver; 9, 11 → passenger 0. In
anim groups 15 and 16 only door 10 has a seat (the driver's).

The **vehicle anim group** is a byte of the vehicle's handling line ([../formats/handling.md](../formats/handling.md)).
It selects the get-in / get-out animations and the per-group entry-point offsets used below. **[?]**
The table of the anim groups (entry points, timings) is built into the exe; its page is not written yet.

### Door states

A door can be **missing** (torn off), **closed**, **fully open**, or in between. The door physics
and damage states belong to the vehicle pages ([../vehicles/damage.md](../vehicles/damage.md)). The tasks use
these combinations **[V]**:

- **open**: not missing and not closed.
- **can be opened**: not missing and not fully open.
- **half way**: not missing, not fully open and not closed.
- **ready**: the vehicle's own "door ready" test or fully open (vehicle pages).

**Locks** **[V]**: a ped can open the locks unless the vehicle's lock state is 2, 4, 5 or 7, or the
ped is a player and the state is 3.

An automobile's door also has a **damage status** (0 to 4; vehicle pages). Several steps below
"spring" a door: when its status is 0 or 2, it is increased by 1.

### Doors in use

Each vehicle has two small bit sets, **getting in** and **getting out**, with one bit per door,
and a **count** of peds getting in or out. **[V]**

| Door | Bit (cars) | Bit (bikes and tandem, when entering or leaving) |
|---|---|---|
| 10, 18 | 1 | 5 (1 + 4) |
| 11 | 2 | 10 (2 + 8) |
| 8 | 4 | 5 |
| 9 | 8 | 10 |

On bikes both sides of a seat are marked together. A door is **in use** when its bit is set in either
set. A task that marks bits remembers what it marked and clears exactly those bits (and its share of the
count) when it ends or is destroyed.

### Door position

The **door position** is where a ped stands to open a door, in world coordinates **[V]**:

1. Take the model's front-seat dummy position (rear-seat dummy for doors 9 and 11; boats use the
   first dummy) in the vehicle's space ([../formats/dff.md](../formats/dff.md)).
2. Cars: move it sideways by the handling's *seat offset distance*: x becomes −(x + d) for the
   left doors 10/11 and x + d for the right doors 8/9. (The code means to use d = 0 for the rear doors
   of one anim group, but compares the group number with a value no group has, so d is always used:
   **(original bug, dead branch)**.)
3. Subtract the vehicle anim group's entry-point offset (entry 0 for front doors, 1 for rear doors),
   with its x mirrored for the right doors. Door 18 on a car: the plain front-seat dummy, no offset
   and no entry point.
4. Monster trucks and vehicles with handling flag `0x8` (not planes): z = 0.95 − the vehicle's height
   above the road.
5. Rotate by the vehicle's matrix and add its position.

Bikes and `TANDEM_SEATS` vehicles: the same idea, with the bike's own correction for its lean
(vehicle pages); door 18 uses entry point 2 as (seat x − e.x, seat y + e.y, seat z − e.z).

### Door clear test

A door can be used when all of these hold **[V]**:

1. The line from the seat (world position) to a point 0.35 m beyond the door position (extended in
   x/y by (0.35 + L)/L, L = the 2D seat-to-door length; target z = door z) hits no building or object.
   Bikes: the target is the door position raised by 0.2 m (no extension), and the sphere of step 2 is
   0.35 m higher still. Cars accept only doors 8–11.
2. No entity (buildings — not for trains —, vehicles, objects) is within 0.35 m of the door position,
   except the vehicle itself and the entity it is attached to (and model 608 when the vehicle is
   model 577).
3. A vertical line up from the door position (1000 m): if it hits something above the door but less
   than 0.6 m above it, the door is blocked. "No ceiling" is recognised by the hit height being exactly
   0.
4. A vertical line down must hit the ground (boats and models 460, 539, 447 and 417 skip this), and
   the ground must not be above the ceiling found in 3.

For an upside-down vehicle (up-axis z < 0) both the seat and the door positions are raised by 0.5 m
first. A caller may pass an offset (vehicle space, x mirrored for doors 8/9, rotated by the vehicle's
matrix) that is added to the door position. The constants are single-precision floats (0.35, 0.2,
0.6, 0.95) widened to double.

### Choosing a door

**As driver** **[V]**:

1. Bikes (not BMX) and quads standing upright (|right-axis z| < 0.1), when the ped's active task is
   not "enter car as passenger" (700) and the ped is **in front of** the vehicle (the direction from
   the vehicle to the ped within 30° of the vehicle's heading): door 18, if the ped asked for 18, or (with no door
   asked) the ped is a player running faster than move blend ratio 1.5, or a non-player
   that is not a cop sprinting with temper above 65 — and door 18 is clear.
2. A vehicle this one is towing that blocks the straight line to the nearer front door makes that door
   count as 999.9 m away.
3. Automobiles with the handling flag `0x8000` that lack one of the two front door parts: door 10 if
   it exists and is clear, else door 8 if it exists and is clear (the position returned is door 10's:
   **(original bug)**), else none.
   For bikes and quads the occupied-seat offsets (below) are never used.
4. A door asked for that is clear: 10 or 8 (any other asked door gives none), even when the driver is
   a friend. A door asked for that is not clear: go on with the automatic choice.
5. A driver who is in the ped's group, or marked as not to be dragged out: none.
6. Door 8 nearer (2D, ties included): if door 8 is clear, door 10 is taken instead when it is clear
   and either the front passenger (cars) is in the ped's group, marked not to be dragged out or the
   vehicle is a mission vehicle, or door 8 is already marked as getting in; otherwise door 8. If door
   8 is not clear: door 10 if clear, else none.
7. Otherwise (also always for vehicles with a certain flag **[?]**): door 10 if clear, else door 8
   if clear, else none.

When a seat is occupied, the clear test of its door gets an offset: the seat offset taken from the start
of a sitting animation (the ped must step further out). Vehicles with either of two flags **[?]** use no
offsets.

**As passenger** **[V]**: the candidates are door 8 (cars) or 11 and 9 (bikes and tandem), plus
doors 11 and 9 for models with more than 2 doors. Vehicles of anim groups 15 and 16 have only door
8. The search can skip doors whose seat is taken, doors in use and doors that are not clear (each
test can be switched off by the caller; anim groups 15/16 ignore the seat test). One-sided vehicles
(handling flag `0x8000`) offer a rear door only when its part exists. The nearest remaining candidate
(2D, strictly nearer) wins; ties keep 8, then 11. The result is "found" when any candidate passed;
when none did, the output door is still 8 with an undefined position **(original behaviour)**.

### Too fast to get in

A vehicle moving faster (2D) than **0.1** (non-player) or **0.2** (player) metres per 1/50 s
(5 or 10 m/s) cannot be boarded: a non-player falls ("fall and get up" (208)), a player just stops.
**[V]**

### Can step out

A ped can step out of a vehicle when **[V]** (verified):

- the vehicle lies on its side (|z of its up axis| ≤ 0.1): vertical speed ≤ 0.05, 2D speed ≤ 0.01
  and turn speed² ≤ 0.0004;
- (not on its side) a boat: always;
- else: 2D speed ≤ 0.01 and vertical speed ≤ 0.05 (unless the caller ignores speed), and turn speed²
  ≤ 0.0004.

(Speeds in metres per 1/50 s, turn speeds in radians per 1/50 s; see
[../core/conventions.md](../core/conventions.md).)

### Line-up

While a door, get-in, shuffle or get-out animation plays, the ped is held to the vehicle by a
**line-up** **[D]** (checked for its constants, not branch by branch). A line-up has a starting
offset (from the ped to the door position when it was made), a fade time (**600 ms** for entering,
0 for leaving), a mode (0, 1 or 2) and the door. Each frame, after the animation update:

1. Mode 0: the ped's move speed is set to 0.
2. Target heading: the vehicle's heading; turned by 180° for doors 8/9 when the vehicle is upside down
   (up-axis z below −0.8) and for door 18. Mode 2 keeps the ped's own heading.
3. From the current animation, a **progress** p (how far the ped is moved from the door towards the
   seat) and a **height blend** b:
   - align and pick-up (351–354): p = 1; b depends on the anim group's *get in* timing T: 0 when
     |T| < 10; else with a = |T| − 11 and r = the animation's progress ratio, b = 0 until r reaches a then
     (r − a)/(1 − a) when T − 11 ≤ 0, or r/a until a then 1 when T − 11 > 0 (vehicle model 577: b = 1);
   - open door (355–358): p = 1, b = 1 when |T| ≥ 10 else 0;
   - get in (359–363): p = 1 − r, b as for align;
   - pull out (364–366) and close from outside (380–383): p = 1, b = 0;
   - close from inside, shuffle (367–372) and 386: p = 0, b = 1;
   - get out: p = r, b falling to 0;
   - locked door (389/390): p = 1, b = the anim group's special flag 32 (and its entry point is blended
     with group 0's by the animation's blend);
   - `CAR_crawloutRHS` (108/109): p = r.
4. Target point: the seat dummy moved outwards by the seat offset distance × p, minus the anim group's
   entry point for the door, in world space (bikes: their own transform). Its z is put on the ground
   below unless the ground is more than 0.5 m below a limit from the vehicle's height.
5. Modes 1 and 2: the ped falls: vertical speed −0.008 × time step per frame, stopped at the target z.
6. z = (ped z − target z) × b + target z (bikes and some animations: ground under the vehicle + 1.0).
7. Fade: while the fade time has not passed, f = (fade end − now) / 600 (not clamped); position =
   target − offset × f, and the heading turns from its old value towards the target by (1 − f), the short
   way round. After the fade the heading is the target heading.
8. During get-in (359–363) the ped's rotation is interpolated (quaternion slerp) to the vehicle's
   (turned 180° for 363) by r; get-out (373–377) the reverse. Otherwise: when p > 0.2, or the vehicle is
   upside down, or it is a bike or quad, position and heading are set; else the ped's whole matrix is
   the vehicle's matrix moved to the seat offset.

### The player gives up

While the player enters a vehicle, each frame tests whether he gives up **[V]**:

1. Yes when the vehicle is on fire.
2. Never while the pad is disabled for this purpose (a pad flag).
3. During the sub-tasks "leave car" (704), "open door" (802), "open locked door" (803),
   "pick up bike" (804), 817 and "slow drag ped out" (820): yes at once when the melee/attack button
   was just pressed, else the stick test at once. During any other sub-task: the stick test only after
   **500 ms** since the task started.
4. The stick test: yes when the left stick is pushed beyond 0.75 of its range (magnitude / 128) in a
   direction (relative to the camera) more than **45°** away from a reference heading. The reference is
   the direction into the vehicle from the side the ped is on (vehicle heading ± 90°, plus 180° when the
   vehicle is upside down) during the sub-tasks 203, 208, 704, 801–805, 807, 808, 812, 816, 817, 820
   and 829; during any other sub-task (for example "go to car door") the ped's own heading.

## Behaviour

### The enter-car sequence

The common task behind "enter car as driver" (701), "enter car as passenger" (700), "drag ped from
car" (703), "open driver door" (722) and "open passenger door" (728). It runs these steps; the
numbers are the sub-task IDs.

```mermaid
flowchart TD
  start([first sub-task]) --> chk{vehicle usable?}
  chk -- no --> fin([finish])
  chk -- ped already in a vehicle --> L[704 leave car / 719 if this vehicle]
  L --> G
  chk -- boat --> B[715 enter boat as driver] --> fin
  chk -- else --> G[800 go to car door]
  G -- not arrived --> fin
  G -- door in use --> W[810 wait for door] --> P
  G --> P[mark door, stop car, 801 align]
  P --> T{too fast?}
  T -- yes --> F[208 fall / player: finish]
  T -- door closed --> O[802 open door / 803 locked]
  T -- door open, seat taken --> D[820 drag occupant out]
  T -- door open, seat free --> I[807 get in]
  O --> T2{seat taken?}
  T2 -- by a stranger --> D
  T2 -- free/friend --> I
  D --> I
  I -- door open --> C[805 close door from inside]
  I -- driver via door 8 --> S[808 shuffle]
  C --> S
  S --> SD[812 set in as driver] --> fin
  C --> SP[811 set in as passenger] --> fin
  I --> SD
  I --> SP
```

(Details in the entries of 700/701 below.)

### The leave-car sequence

```mermaid
flowchart TD
  A[719 drive timed: the delay] --> Q{door in use?}
  Q -- someone getting out --> W[810 wait for door] --> S
  Q -- someone getting in --> E([end, still inside])
  Q -- free --> S[809 wait to slow down]
  S -- cannot step out --> J[814 jump out]
  S -- door blocked --> X{other side free?}
  X -- no --> F[815 force out] --> O
  X -- yes --> GO
  S --> GO[813 get out]
  GO --> C[806 close door from outside] --> O[816 set ped out] --> E2([finish / die])
  J --> U[206 get up / 816]
```

(Details in the entry of 704 below.)

## Task entries

(Entries are ordered by task type ID.)

### Hit ped with car (505)

Complex: the response of a ped struck by a vehicle. **[D]** (checked in the disassembly by the drafter)

**Parameters**: the vehicle; the impact (the collision's damage intensity; for the player the
collision response limits it to 20 **[?]**). Down time 1000 ms.

1. **First**: the **hit direction** d: the side of the ped (0 front, 1 left, 2 back, 3 right) that
   faces most against the vehicle's velocity (ties: the later side).
   - Impact above the kill limit (**20** for the player, **12** for others) → "kill ped with car" (506).
   - Else above the hurt limit (**10** / **6**), or the ped's last collision had a vertical impact speed
     below −0.8 and the impact is above 3.0 → "hurt ped with car" (507).
   - Else an evasive step (502) in the direction given by the vehicle's side the ped stands at (front:
     the vehicle's forward axis; left: −right; back: −forward; right: right).
2. **Next**: after 507, unless its damage killed the ped: "fall and get up" (208) with `KO_skid_back`
   (26) for d = 0, `KO_spin_R` (25) for 1, `KO_skid_front` (24) for 2, `KO_spin_L` (27) for 3, down
   1000 ms. Otherwise the task ends.

### Kill ped with car (506)

Simple, done in one frame. **[D]** (checked in the disassembly by the drafter; the reconstruction has
0.12 where the original has 0.1)

1. The ped's offset from the vehicle in the vehicle's axes (side, along, above); the vehicle's speed
   along its forward axis; its collision box (half width = max x, front = max y, rear = min y, roof =
   max z). Weapon "vehicle ram" (49).
2. **Side hit** (|side| ≥ 0.99 × width): hit piece "right/left" by the sign. When |along| is within
   0.85 × the front (moving forward) or rear (backwards) end: the ped is **run over**: weapon "run over
   by car" (50), ped velocity = 0.9 × the vehicle's (z = 0), a sound **[?]**, sideways hit directions
   become 0.
3. **Above** (above ≥ **0.1**): the ped is **thrown over the bonnet**: the top height and travel length
   by the vehicle's pitch (forward-axis z ≤ −0.2, > 0.1, or level), time = travel / vehicle speed, the
   ped's velocity = vehicle direction × (top − ped z) / time. An automobile's bonnet is torn off when it
   has one (random side ±0.1 along right, +0.5 along up, a spin of 10).
4. **Else**: low hit: as run over (weapon 50, 0.9 × velocity, z = 0).
5. A global "hit and run" event; a damage event of **1000** with the weapon, the piece and d is
   applied to the ped and added to its events.
6. The player's own vehicle: the pad rumbles with strength min(250, 80 + speed × 100 × 2000 / mass)
   for 40 000 / strength ms.
7. A force −(offset direction) × min(1, mass / 1400) × 100 pushes the vehicle back.

Abort: never.

### Hurt ped with car (507)

Simple, done in one frame. **[D]** (checked by the drafter)

A damage event of **30**, weapon 49, piece 3, from the vehicle, with d; when it kills, the event goes
to the ped (505 then ends). The ped's velocity = 0.75 × the vehicle's (z = 0), and a force
−(offset direction) × min(1, mass / 1400) × 60. Abort: never.


### Enter car as passenger (700), enter car as driver (701): the enter-car task

Complex. **[V]** (verified against the original) unless marked.

**Parameters**: the vehicle; *as driver*; *only open the door* (B); *only drag the occupant out*
(C); *try again after a fall* (D); a door asked for (0 = choose); the move state for walking to the
door (default 6, a fast on-foot move state **[?]** (name); callers may change it).

| Task | Driver | B | C | D | Door |
|---|---|---|---|---|---|
| 700 enter car as passenger | no | no | no | argument | argument |
| 701 enter car as driver | yes | no | no | no | 0 |
| 703 drag ped from car | from the dragged ped | no | yes | no | from the dragged ped |
| 722 open driver door | yes | yes | no | no | 10 |
| 728 open passenger door | no | yes | no | no | argument |

**First sub-task**:

1. Remember the start time (for the player's give-up test).
2. **Finish** at once when there is no vehicle, it is on fire, it is wrecked (status 5,
   [../core/entities.md](../core/entities.md)), the ped's health is 0 or less, or the ped enters as
   passenger a vehicle with no passenger seats. Also for a train with a certain train flag **[?]**.
3. As driver (not B, not C), a ped that leads a group gives its group the event "leader entered car
   as driver" (54) ([groups.md](groups.md)).
4. A ped already in a vehicle: "car drive timed" (719) with no delay when it is this vehicle, else
   "leave car" (704) first.
5. A boat: "enter boat as driver" (715).
6. Else "go to car door and stand still" (800) with: the move state, *as driver*, the door asked
   for, target radius **0.5 m**, a slow-down distance of **4.0 m** (not read by that task **[?]**), maximum distance **50 m**, maximum time **30 000 ms**.
   For vehicle models 460, 539, 447 and 417 (the vehicles that land on water), when the ped has a
   certain physical flag set (in water **[?]**) and is not standing, and the driver-door choice
   succeeds, the door is given to the go-to task, which then only pauses at the ped's spot (and refuses
   to be stopped by the events 33 and 66).

**Each frame** (control):

1. A **player** that is not dragging only (not C) and whose give-up test is true: as driver (not B
   or C) a group leader tells its group "leader quit entering car as driver" (57) (not during "get
   in" (807)). Then, if a door is chosen and its seat holds a ped marked as not to be dragged out,
   B is set (stop after the door); else C is set (stop after dragging the occupant out).
2. If the vehicle is gone or wrecked or the ped is dead, the task starts to **abort**: the sub-task
   is asked to stop leisurely and every following step is "finish".
3. Else for a player (or as driver) whose sub-task is "go to car door" (800), "none" (200), "enter
   boat" (715) or "wait for door" (810) and whose give-up test is true: the task ends now (a group
   leader entering as driver tells its group, here also during 807).
4. While the sub-task is "go to car door" and has chosen a door, its door position is copied (also on
   the frame the task starts to abort).

**Next sub-task**, after the sub-task that just finished:

- When aborting: after any boarding step → finish; after "set in as driver/passenger" (812/811) →
  "set ped out" (816).
- Vehicle gone or wrecked → finish. After 200, 203 → finish.
- After **"fall and get up" (208)**: the player forgets his last target vehicle. With D the whole
  task starts again (after the finish clean-up), else finish.
- After **"leave car" (704)**: still in a vehicle → finish; as driver of a boat → 715; else 800.
- After 715, 719, 806, 811, 812, 829 → finish.
- After **"go to car door" (800)**: not arrived → finish. Else take its door and position. As driver
  through door 8, door 10 is the second door (the ped will slide across). If either door is in use,
  the ped stops (move state "still"; a player's move blend ratio is set to 0) and "wait for door"
  (810) follows. Else, unless the door is *ready* or *half way*, finish. Else **prepare**:
  1. mark the door(s) as getting in and count the ped;
  2. remember the vehicle's autopilot cruise speed (when not 0) and set it to 0 — except for a
     player at a closed, locked door;
  3. clear the ped's *uses collision* flag and stop its duck task (urgent abort);
  4. start the **line-up**: the offset from the ped to the door position, blended out over
     **600 ms**;
  5. bikes and quads go straight to the *door choice after align* below; others "align" (801).
- After **"wait for door" (810)**: the same as after 800 from "unless ready or half way", but the task
  ends (without the finish clean-up) when the door is not ready.
- After **"align" (801)**: the *door choice after align*.
- After **"open door" (802) / "pick up bike" (804)**:
  1. too fast (see *Too fast to get in*): *uses collision* set; player → finish, others → "fall
     and get up" (208);
  2. B: clear B, finish;
  3. not C and the seat behind the door is empty → "get in" (807);
  4. the seat is taken: the *occupant rule* below; C with an empty seat: spring the door, finish.
- After **"open locked door" (803)**: the saved cruise speed is restored, "stand still" (203).
- After **"slow drag ped out" (820)**: with C: clear C; no occupant → finish, else "wait until ped is
  out of car" (829). Without C → "get in" (807).
- After **"get in" (807)**: every other occupant gets the event "ped entered my vehicle" (17) (except
  peds with a certain flag **[?]**). A **player** entering as driver an automobile (not a plane or
  helicopter) while holding accelerate or brake fully down: the door is left open (sprung when open
  and in damage status 0 or 2) and not closed. Then:
  1. door open and not left open → "close door from inside" (805);
  2. as passenger → "set in as passenger" (811);
  3. as driver through door 8 of an automobile without `TANDEM_SEATS`: a current driver gets the
     event "dragged out of car" (7) and the task "leave car and die" (705) when alive, else "leave
     car" (704) **[?]** (order of the test); then "shuffle" (808);
  4. else "set in as driver" (812).
- After **"close door from inside" (805)**: vehicle gone/wrecked or the ped dead → finish. As driver
  through door 8: the current driver (if any) gets "dragged out of car" (7) and "leave car" (704) when
  alive with health above 0, else "leave car and die" (705); then 812 with `TANDEM_SEATS`, else
  "shuffle" (808). Else 812 (driver) or 811 (passenger).
- After **"shuffle" (808)** → 812.

**Door choice after align**:

1. Too fast → as above (208 or finish).
2. B (open the door only): door *can be opened* → "open door" (802) when the ped can open the locks,
   else "open locked door" (803). Otherwise clear B, finish.
3. **Cars**:
   - Door *can be opened*: locked for the ped → 803. Not B/C, vehicle anim group 19, door 10, no
     driver → "get in" (807) at once. Else → "open door" (802).
   - Door open, seat empty → "get in" (807) (finish with C).
   - Seat taken → the *occupant rule*.
4. **Bikes and quads**:
   - Seat taken: an occupant who is a player while the game state is 2 **[?]** (meaning) → finish (and his group, if he
     leads one, gets "leader quit entering car as driver"). Else "get in" (807) when not C and the
     door is 18, else "slow drag ped out" (820). The rider gets "bike jacked" (826) as a primary task
     (door 11 when the door is 18 and there is no pillion passenger, else 10); a driver with a pillion
     passenger: the passenger also gets "bike jacked" through door 11 starting 200 ms later, and a
     driver leading a group tells it "leader exited car as driver" (55).
   - Seat empty: C → finish. An abandoned (status 4) bike: lying on its side (|right-axis z| ≥ 0.5 or
     up-axis z ≤ 0) → "pick up bike" (804); else "get in" (807) and the bike is flagged **[?]**.
     Else "get in" (807).
5. Unless the vehicle has a certain flag **[?]**, every occupant (passengers, then the driver) looks
   at the entering ped's head: for 2000 + ⌊r × 1000⌋ ms (**2000–2999**) when the occupant is friendly
   with or in the same group as the ped, else 6000 + ⌊r × 2000⌋ ms (**6000–7999**), r = (random & 0xFFFF)
   / 32768 ([../core/random.md](../core/random.md)); all 8 passenger slots, then the driver, with blend 350 ms, priority 3
   ([../peds/animation.md](../peds/animation.md) for look-at). This step is skipped after the bike
   "game state 2" exit of step 4.

**Occupant rule** (the seat behind the door is taken):

1. The occupant is a player while the game state is 2 **[?]** (meaning unknown): finish; his group is
   told "leader quit entering car as driver" (57) when he leads one. (After align this test comes
   first, also with C; after "open door" (802/804) it is made only on the drag path, step 3, so the
   group and friend shortcuts of step 2 win there.)
2. Not C and the occupant is in the ped's group or marked as not to be dragged out: as driver and the
   occupant is the driver → "close door from outside" (806) if the door is open, else finish. As
   passenger and the occupant sits in the passenger seat of this door → the same. Else "get in" (807).
3. Else **drag**: "slow drag ped out" (820) for the ped; the occupant gets "car slow be dragged out and
   stand up" (824) as primary task and the event "dragged out of car" (7) (marked as driver when it
   was the driver); a driver leading a group tells it "leader exited car as driver" (55). When the
   ped is the player, a help text `JCK_HLP` is shown once per game session.

**Finish clean-up**: a ped not in a vehicle whose *uses collision* is clear gets it back and its door is
reset **[?]**. A player entering as driver (not B/C) a law-enforcement vehicle whose doors he has marked
gives the global event "cop car being stolen" (16). A ped not in a vehicle that entered as driver
(not B/C) and leads a group tells it "leader quit entering car as driver" (57). The saved cruise speed
(when one was saved, truncated to an integer) is restored for a player who did **not** get in, when the
vehicle has a driver and B is clear, and for a non-player who did get in.

**Fall** (208 built by this task): animation `KO_spin_L` for doors 10/11, `KO_spin_R` otherwise,
lying for 2000 ms; the door marks and count are undone and an automobile's door is sprung.

**Abort** **[D]**: no vehicle → yes. Immediate: the sub-task is aborted at once, the ped is stopped,
set out at the chosen door ("set ped out" (816), done once) and, if that door is open, the
close-door-from-outside step is aborted at once; yes. Otherwise only a "go to car door" (800)
sub-task can agree; else no.

**Destroyed**: undoes its door marks and its count.

**Camera help** **[D]** (for [../game/camera.md](../game/camera.md)): while the sub-task is one of 802, 804,
807, 808 or 820 and the vehicle is not a helicopter, the camera asks the task for a turn. A camera
stick beyond 20 stops the help for the rest of the task; holding accelerate selects "follow the car
forwards", brake "look backwards". The camera turns towards the vehicle's heading − 90° (+ 180° when
backwards), offset by 0.7 × atan2(ped's side offset, distance) (±0.1396 rad (8°) when the ped is ahead
of the vehicle's rear), limited per frame by 0.1 (backwards) or 0.2, times the same step; the camera
pitch is lowered while it is above −10°.

### Steal car (702)

Complex. **[D]**

**Parameter**: the vehicle. Remembers the vehicle's driver at the start (the victim).

1. **First**: no vehicle → "pause" (202) for 0 ms, then finish. Else a **10 000 ms** timer starts and
   "enter car as driver" (701) follows.
2. **Each frame**: while the sub-task is 701 and 10 000 ms have passed, the sub-task is asked to stop
   urgently; when it agrees, a 0 ms pause replaces it (and the task then finishes).
3. **Next**: after 701: in a vehicle → "set ped as auto driver" (827); a criminal (ped type 20)
   says context 146; a remembered victim that is not the player says context 145. Not in a vehicle →
   finish. After 827 → "car drive mission flee scene" (726); for a criminal one ped flag and one
   vehicle flag are set **[?]**. After 726: still in a vehicle → autopilot mission 1, cruise speed 10;
   finish. After 202 → finish.


### Drag ped from car (703)

Complex; the enter-car task with C set. **[V]**

**Parameter**: the ped to drag out; a delay (ms) passed to "bike jacked" **[?]**.

**First sub-task**: the dragged ped must be in a vehicle as its driver or a passenger, else "none"
(200). The task takes the dragged ped's vehicle; *as driver* when the dragged ped is the driver;
B cleared, C set; the door is the dragged ped's seat door (0 = choose for `TANDEM_SEATS`, bikes and
quads). Then as the enter-car task.

**Each frame**: while nothing is counted in yet and the dragged ped has left the vehicle, the
sub-task is asked to stop urgently; when it agrees, a new "none" (200) replaces it. Else as the
enter-car task.

### Leave car (704)

Complex. **[V]** (verified against the original)

**Parameters**: the vehicle; the door (0 = the door of the ped's seat); a delay in ms before getting
out; *sensible* (wait for the vehicle to stop); *force* (get out even when the door is in use). The
die variant (705) also has a death animation (default `KO_shot_front` (15), blend 4.0, speed 1.0).

**First sub-task**:

1. A player in ped state 63 or with a certain ped flag **[?]** → "pause" (202) forever.
2. Not in a vehicle → "pause" forever.
3. The driver: a group leader tells its group "leader exited car as driver" (55); a non-player
   driver picks the vehicle's radio station (the model's first station when random < 16383, else its
   second; [../audio/radio.md](../audio/radio.md)); a player driver triggers the vehicle audio's "player about to exit
   as driver".
4. A boat → "leave boat" (716). Else "car drive timed" (719) for the delay.

**Next sub-task**:

- After **719**: no longer in a vehicle → end. Flagged in a vehicle but neither its driver nor a
  passenger → the in-vehicle flag is cleared, end. The door is chosen (seat → door). Unless *force*:
  someone getting **out** through it → "wait for door" (810); someone getting **in** → end (the ped
  stays inside). Else "wait to slow down" (809), mode 2 with *die* or not *sensible*, 0 for a player,
  1 otherwise.
- After **810** → 809.
- After **809**:
  1. The vehicle cannot be stepped out of (*Can step out*, speed counted) → mark the door as getting
     out, ped state 0, "jump out" (814).
  2. The door is not clear: the other door of the same row (8↔10, 9↔11) is tried when its seat is
     empty, nobody is getting in there (the seat and getting-in tests are skipped for 10→8 and 11→9 on bikes and `TANDEM_SEATS`
     vehicles) and it is clear. On a
     one-sided automobile (handling flag `0x8000`) without that door part → "force out" (815) through
     the first door. No other door → "force out" (815).
  3. Mark the door as getting out (see below), ped state 0. *Die* → "car slow be dragged out" (823);
     else "get out" (813).
- **Marking the door**: the getting-out bits of the door are set and the count increased; a
  non-player driver leaving *sensibly* stops the autopilot (cruise speed 0, mission 0); a player
  driver sets the vehicle's status to 9.
- After **"get out" (813)**: the line-up switches to mode 2 (following the ped). The door is closed
  from outside (806) when it is open — unless *force* is on and the lock state is 1; in that case an
  open automobile door is sprung instead. Then "set ped out" (816).
- After **806**: death animation set to `KO_shot_front` (15), then 816.
- After **815** → 816.
- After **816**: *die* → "die" (212), else finish.
- After **"jump out" (814)**: *die* → "die" with `KO_shot_front`, blend 1000, speed 0.5. Bikes and
  quads → end. When the jump was cut short by an "in air" event (33) or the ped has a certain flag **[?]**
  → 816. Else the door marks are undone and "get up and stand still" (206).
- After **823** → death animation `FLOOR_hit` (36), blend 1000, speed 0.5; a vehicle lock state 5
  becomes 1; "die" (212).
- After 202 or 212 → finish. After 716: *die* → 212, else finish. After 206: still in the vehicle → 816.

**Each frame**: when the ped is no longer in the vehicle and the sub-task is not 816, 814, 206 or 212,
the next sub-task is "set ped out" (816). Without *sensible*, a 809 sub-task is asked every frame to
stop leisurely (the ped does not wait for the car to stop).

**Abort**: no vehicle → yes. **Immediate**: the sub-task is aborted at once; a ped still inside is put
out at once at its door (the door closed from outside at once, "set ped out" done once); the door marks
are undone; yes. **Leisurely**: no. **Urgent**: a 212 sub-task agrees; 809 or 206 agree to a damage
event (9) that passes a test **[?]**; on success the marks are undone. During "jump out" (814) an
"in air" (33) or "in water" (66) event is refused, but when the jump-out agrees the ped blends to
`FALL_front` (125): with a parachute equipped on "in air" (delta 8) when the vehicle has no wheel on the
ground and (it is a plane faster than 0.2, or the ped is the player with no ground within 10 m below);
else on "in water" while falling faster than 0.3 (delta 16). A 719 sub-task decides for itself on any
event. Else no.

**Destroyed**: door marks and count undone.

### Leave car and die (705)

Complex: "leave car" (704) with *sensible* off, *force* on and *die* on. **[V]** (the differences;
the shared steps are **[D]**)

**Parameters**: vehicle, door, delay. The first sub-task first sets the ped's state to 54 (dying),
then does what 704 does. Through *die*: "wait to slow down" (809) always gets mode 2; a usable door
gives "car slow be dragged out" (823) instead of "get out"; the endings run "die" (212) (see 704).
Used by the in-car death response and for a driver pulled out by a car-jacker while dead or dying.

### Leave car and flee (706)

Complex. **[D]** (first sub-task and control **[V]**)

**Parameters**: vehicle, a point to flee from, door (0 = seat door), delay in ms, *sensible*.

1. **First**: in a vehicle → "leave car" (704) (vehicle, door, delay, *sensible*, *force* on). Else
   the flee sub-task.
2. **Next**: after 704: a boat → "go to point" (900), move state 6, radius 0.5, to the point two
   collision-sphere radii behind the boat (its forward axis × −2 × the bounding-sphere radius), then
   the flee sub-task; else the flee sub-task directly. After 900 → flee. After the flee (910) → the
   ped's default slot gets its wander task; finish.
3. **Flee sub-task**: "smart flee point" (910) from the vehicle's current position when *sensible*,
   else from the given point; no scream, safe distance **60 m**, time 1 000 000 ms.

A copy of the task always has *sensible* off **(original bug)**.

### Leave car and wander (707)

Complex. **[D]** In a vehicle → "leave car" (704) (vehicle, door, delay, *sensible*, *force* off),
else "none" (200). Then the default slot gets the wander task unless it already holds one (912); finish.

### Scream in car then leave (708)

Complex: a passenger or driver panics in a car. **[D]** (abort and first sub-task **[V]**)

**Parameters**: vehicle, door (stored, never used).

1. **First**: during a mission (the script's on-mission flag is 1) → the flee sub-task at once. Else a
   **5000 ms** timer and "car drive" (709).
2. **Each frame**: once the timer has run out (sub-task 709, vehicle present): no driver, or the
   vehicle can be stepped out of, or the ped could jump out (vehicle test) → the flee sub-task; else the
   ped says context 347. Before that, while the sub-task is 709, the ped says context 227 every frame
   (the speech system limits how often a line is really spoken).
3. **Next**: after 709 → flee; after 706 → the default slot gets the wander task; finish.
4. **Flee sub-task**: "leave car and flee" (706) from the vehicle's position, door 0, delay 0;
   *sensible* is off during a mission, else on when (random & 1023) ≤ 512 (513 in 1024).
5. When it ends the default slot gets the wander task.

**Abort**: immediate passes to the sub-task; leisurely and urgent: no.

### Car drive (709)

Simple: a ped sitting in a vehicle (driver or passenger). Every ped in a vehicle has it, usually as its
default task. **[D]** (abort and position **[V]**)

**Parameters**: vehicle; a line-up (handed over from the get-in); *follow the ped's vehicle*.

**Position, each frame** **[V]**: a line-up is taken over from another 709 when needed; while one of
the animations 359–363, 367–372 or 386 plays, the line-up places the ped; otherwise the ped sits in its
seat.

**Each frame** (done when there is no vehicle or the ped is no longer in it):

1. Upside down: a non-player in the player's vehicle says context 34; a ped not in a group (or its
   leader) gets the event "car upside down" after **2000 ms**.
2. A player in a law-enforcement vehicle: the global event "cop car being stolen" (16) every 2000 ms.
3. Player driver: with cheat 73 **[?]**, a weapon with ammo in slot 4 and a vehicle that allows it,
   a drive-by (1022) is started through a script-command event (range 100, style 8). A train whose
   door is open, or an automobile whose driver door is open and not in use: when the pad is idle the
   ped pulls the door shut (`CAR_rolldoor` (386)). Else the driving animations are updated (vehicle
   pages; the radio retune animation for automobiles).
4. Passenger: the ride animation 205 of the vehicle's group (blend 8.0) at the start; in a two-player
   game the second player can start a drive-by.
5. Idle behaviour (not for the player's passengers, cops, mission peds, non-automobiles): head bobbing
   to the radio (period 504–1000 ms), head turns (0.5 % per frame start, 3°–8°, within 8 m of the
   camera), `Tap_hand` / `tap_handP` (162/163), `Smoke_in_car` / `pass_Smoke_in_car` (169/170) with a
   held cigarette (1 in 61 per frame).
6. Look-at by autopilot mission (missions 2–6: 5 % per frame look at the player 3000 ms; 15/16: the
   target's driver) ([../paths/traffic.md](../paths/traffic.md)).
7. A random ped alone as front passenger of a car without driver leaves after **4000 ms** and drives
   off ("leave car", then "car drive wander" (711), style 0, speed 10).
8. Every 16 384 frames, when the driver is another player: says context 32 (2D speed > 0.7), 39
   (< 0.1), then 41.

**Abort** **[V]**: immediate: a ped in the vehicle is put out at once at its door; look-at ends; yes.
Leisurely and urgent: yes unless the door-pulling animation plays.

### Drive to point (710)

Complex, a "car drive" (725) variant. **[D]**

**Parameters**: vehicle, point, cruise speed, steering mode (0–3), desired model, radius (m), driving
style. Setup: cruise speed (when > 0) and style are given to the autopilot. No vehicle: "go to point any
means" (918), move state 6, radius 0.5.

Each frame while driving: reached (distance < radius) → autopilot mission 0, the task ends; also ends
within 3 m when the mission is already 0, or when the way is blocked (the ped's vehicle within 6 m of the
point and another ped or vehicle covers the point). Else the steering mode picks the autopilot mission
(0: 8/9 by whether a road route exists; 1: 9; 2: 12/13; 3: 33 or 9) ([../paths/routing.md](../paths/routing.md)).

### Car drive wander (711)

Complex, a 725 variant. **[V]** Setup: (unless a global switch **[?]**) the vehicle joins the road
network, status 3, autopilot mission 1 (cruise along roads), the cruise speed and the driving style; the
engine is switched on unless the vehicle cannot run it. No vehicle: the wander task of the ped type (912).

### Enter car as passenger timed (712)

Complex. **[D]** (first and next **[V]**)

**Parameters**: vehicle, door (0 = any), time limit in ms (negative = none), *try again after a fall*
(passed to 700), move state (default 6).

1. **First**: no vehicle → finish. A time limit ≥ 0 starts a timer. "Enter car as passenger" (700)
   with the same vehicle, door and flag, and this task's move state.
2. **Each frame**: no vehicle → finish. A paused timer restarts from now. When the time is up, the
   sub-task is asked to stop urgently; when it agrees, the ped is not in a vehicle and a seat is free,
   the ped is **warped** into the seat ("set in as passenger" (811), no line-up, warping). A seat is
   free when (door 0 and fewer passengers than the maximum) or the door's passenger seat (8 → 0,
   11 → 1, 9 → 2) is empty. Any other door (and door 0 with a full vehicle) tests the seat slot just
   before passenger 0, which is the driver's: the warp then happens when there is no driver
   **(original bug)**.
3. **Abort**: passed to the sub-task; when it agrees to an urgent or immediate request and the event
   is not one of the types 1–6, 12, 13, 33, 44, 46, 56, 59, 60, 67, 74, 93, the timer is paused (the
   elapsed time is taken off the limit). Being interrupted otherwise pauses it the same way.
4. **Next**: finish.

### Enter car as driver timed (713)

Complex. **[D]** As 712 with "enter car as driver" (701); when the time is up and the vehicle has no
driver, the ped is warped in as driver ("set in as driver" (812), warping). The urgent abort request is
made before the ped and driver checks.

### Leave any car (714)

Complex. **[V]** **Parameters**: delay in ms, *sensible*, *force*. In a vehicle → "leave car" (704)
(the ped's vehicle, door 0, the parameters); else "none" (200). Then finish.

### Enter boat as driver (715)

Complex. **[D]** (control **[V]**)

1. **First**: only when the ped stands on the boat (its standing-on or contact entity is the boat):
   "go to boat steering wheel" (830); else finish.
2. **Next**: after 830: reached the wheel → "get on boat seat" (831), else finish. After 831 → "set
   in as driver" (812), no line-up. After 812 → finish.

### Leave boat (716)

Complex. **[V]** One sub-task: "set ped out" (816) with door 0, *sensible* on. The delay parameter is
never used.

### Enter any car as driver (717)

Complex. **[D]**

**First**: the ped's vehicle scanner's closest vehicle when it is *usable*, else the nearest
(3D distance) usable one of the scanner's 16 entries → "enter car as driver" (701); none → "none" (200).
Then finish.

**Usable**: not a plane or helicopter; an automobile or a bike; created as random or parked traffic
(or the ped's own vehicle); not upside down; has a usable driver seat; not a law-enforcement
vehicle; a driver (if any) is not a mission ped, not a player, not friendly and not in the ped's group;
no member of the ped's group uses it; not on fire; health above **600**; not upside down or on its
side; and a line from the point half the vehicle's length + **1.5 m** ahead of its centre (along its
forward axis) back to the centre hits nothing but the vehicle.

### Enter car as passenger wait (718)

Complex: a passenger waits for someone (often the player) before getting in. **[D]**

**Parameters**: vehicle, a ped to wait for (may be none), *front seat* (use passenger seat 0's door),
move state.

1. **First**: already a passenger of this vehicle → "car drive timed" (719) for 0 ms (ends at once).
   No ped to wait for → "enter car as passenger timed" (712): door = the front passenger door (8; 11 on
   bikes and tandem) with *front seat*, else 0; no time limit; *try again after a fall* on; the move
   state. With a ped to wait for → "go to point and stand still" (903) towards the nearest point of the
   vehicle's outline (radius 1.5, 2.0; without one: the vehicle's centre, radius = bounding sphere + 1.5).
2. **Each frame**: once only, a ped who is told by the player (waiting for the player, or the
   player leads its group) says context 35 (resp. 40) when **its own** task manager has an active "get
   in" (807) **(original bug: it checks itself, not the player)**. While walking (903) the target is
   moved when the nearest outline point moved by more than √0.025 m.
3. **Next**: after 903 → "wait until ped is in car" (833) (with a ped to wait for); after 833 → 712;
   after 712: in a vehicle → finish, else up to **15** retries of: a sequence (turn to the vehicle,
   then stand still 1000 ms), then 712 again. After 719 → finish.

### Car drive timed (719)

Simple: "car drive" (709) for a time. **[D]** The timer starts on the first frame; when it has run out
the task is done without the 709 step of that frame. A time of −1 ends at once (unsigned wrap: the
end time is the start − 1) **(original behaviour)**.

### Shuffle seats (720)

Complex: slide to the other seat of the same row. **[D]** (abort and control **[V]**)

1. **First**: vehicle present and not wrecked, ped alive: the ped's door (driver 10, passenger 0 → 8,
   1 → 11, else 9), a line-up (offset to that door, 600 ms), "shuffle" (808). Else finish.
2. **Each frame**: vehicle gone/wrecked or ped dead → set *aborting*, ask the sub-task to stop
   leisurely.
3. **Next**: after 808 the target seat is across the row (8 ↔ 10, 9 ↔ 11): door 10 and no driver →
   the ped leaves its passenger seat and "set in as driver" (812); a passenger door whose seat is
   empty → the ped leaves its seat and "set in as passenger" (811). Otherwise (or after 811/812) finish;
   a ped not in a vehicle gets *uses collision* back. *Aborting*: after 808, 811 or 812 → "set ped out"
   (816) at the ped's door.
4. **Abort**: immediate passes down; else no.

### Drive point route (721)

Complex. **[D]** A list of up to 8 points with the settings of 710. "Drive to point" (710) to point 0 (an
empty list is not checked), then to each next point; ends after the last.

### Open driver door (722), open passenger door (728)

Complex: the enter-car task with *only open the door*. **[D]** 722: as driver, door 10. 728: as
passenger, the door is a parameter (and the task finishes at once for a vehicle without passenger
seats). The ped goes to the door, aligns, opens it (802; 803 when locked) and the task ends; it never
gets in. The group events of the driver case are not sent.

### Car set temp action (723)

Simple. **[D]** **Parameters**: vehicle (default: the ped's), an action code, a time in ms. Runs "car
drive" (709) and gives the vehicle's autopilot a *temporary action* (code) until now + time; done when
709 ends or the temporary action is over (it is then cleared). An agreed abort clears it.

### Car drive mission (724), car drive (725)

Complex. **[D]** (constructors and setup **[V]**)

**Car drive (725)**, the base: vehicle (may be none), cruise speed, desired model (−1 none), driving
style, *as driver*. The vehicle's style, mission and cruise speed are saved at setup and restored when
the task is destroyed.

- **First**: no vehicle: the ped's own vehicle (when in one) is driven ("car drive" (709)); else as
  driver "enter any car as driver" (717), as passenger nothing. With a vehicle: in it → 709; in another
  → "leave any car" (714, sensible); else enter it as driver (701) or passenger (700) (upside-down
  automobiles: 717 or nothing).
- **Next**: after 709 → as first. After 701/700: inside → 709; else 717 (driver) or end. After 714 →
  enter. After 717 / 832: inside → take that vehicle (the old reference is not released **(original
  bug)**) and drive; else with a desired model "create car and get in" (832), else the variant's "no
  vehicle" step. Otherwise end.
- **Each frame**: in a vehicle: 709 → the variant's drive step; "go to point any means" (918) → take the
  vehicle and drive.
- The setup runs again each time 709 is made, so the saved values are overwritten with already-changed
  ones **(original bug)**.

**Car drive mission (724)**: vehicle, target entity, autopilot mission code, driving style, speed;
setup as 711 with the given mission and target.

### Car drive mission flee scene (726)

Complex: 724 with mission 1 (cruise), style 2, speed 40, no target. **[V]**

### Car drive mission kill ped (729)

Complex: 724 with mission 54 (steer at the target entity), style 3, speed 40, the target ped. **[V]**

### Leave car as passenger wait (730)

Complex: passengers leave one at a time. **[D]**

1. **First**: no vehicle → finish. The **next passenger to leave** is the lowest occupied passenger
   seat. That is this ped → it is moved to the front passenger seat at once (set out through door 8,
   then set in as passenger through door 8 with warping), then "leave car" (704) (door 0, delay 0,
   *sensible* on, *force* off). Else "car drive" (709).
2. **Each frame**: during 709, once this ped is the next to leave and 709 agrees to stop urgently, the
   same move and 704.
3. **Next**: after 704 (vehicle present) → "go to point" (900), move state 4, radius 1.5, to the vehicle
   position + forward axis × (r1 × s) + right axis × r2, where r1 = 1 + random/32767, s = +1 when a
   second random/32767 > 0.5 else −1, r2 = 1 + random/32767 (drawn in this order). After 709 or 900 →
   finish.


### Go to car door and stand still (800)

Complex: walk to the chosen door. **[V]** (verified against the original)

**Parameters**: vehicle, move state, *as driver*, a door asked for (0 = choose), target radius (0.5 m
from the enter-car task), a slow-down distance (4.0; never read), maximum distance (50 m), maximum
time (30 000 ms; a timer is started but never tested). A *pause only* flag can be set by the enter-car
task (see 700/701 step 6). Result: *arrived* and the door with its position.

**First sub-task**:

1. The ped is farther than the maximum distance (3D) from the vehicle's centre → "stand still" (203)
   (the task ends without arriving).
2. *Pause only* → "pause" (202).
3. As driver: the door asked for, else the driver-door choice (else stand still).
4. As passenger, no door asked for: the passenger choice testing seats, use and clearance; else the
   choice ignoring use: then the ped walks near the door and waits for it ("go to point near door until
   door not in use" (828)) when the straight line to the door does not cross the vehicle, else it goes
   round the vehicle (step 6); nothing found → stand still.
5. As passenger with a door asked for: stand still when that seat's occupant is marked as not to be
   dragged out; else that door.
6. When the straight line from the ped to the door crosses the vehicle (a 2D test against the vehicle's
   collision spheres at the ped's height; never for model 577), a route round the vehicle is built:
   the ped's and the door's projections on the vehicle's outline box sides, with the corners between
   them (up to 8 points), followed by "follow point route" (905) (radii 0.5, 5.0). Else "go to point"
   (900) with the target radius.

**Each frame**:

1. A non-cop ped while the vehicle's driver is a player in ped state 63 → "stand still" (203).
2. Waiting sub-tasks (828, 202, 203, 810): the door position is refreshed (when a door is chosen).
3. Route (905): the door position is recomputed. Far (beyond the maximum distance) → stand still. The
   straight line is now clear → "go to point" (900). The door moved by more than 0.1 m → start again
   (with the current door as the asked door).
4. Walking (900): far → stand still. No door asked for: choose again (driver: the driver choice;
   passenger: with use, then without use → 828, else stand still) and retarget the walk. A door asked
   for: retarget to its current position. A ped flag is set on each of these frames **[?]**.

**Next sub-task**: after 810 → start again; after 828 → "wait for door" (810); after the pause: arrived
when the ped is within 0.5 m (2D) of the target; after 905 → "go to point" (900) to the refreshed door;
after 900: arrived when the walk reached its target and the height difference is under **3 m**; after
203 the task ends without arriving.

**Abort**: with *pause only*, a pause sub-task refuses events 33 and 66; otherwise the sub-task decides.


The simple steps 801–808 share these rules **[V]** unless marked: they play one animation of the
vehicle's anim group (a ped animation group chosen per animation by the anim group's choice word,
[../formats/handling.md](../formats/handling.md)); a finish callback marks them done; they are done when
the vehicle is gone; the line-up holds the ped every frame; only an **immediate** abort is accepted
(the animation blends out with delta −1000; 805 is the exception below). Animation IDs are those of
[../formats/anim-config.md](../formats/anim-config.md).

**Door follows the animation** **[V]**: the door (8 → front right, 10 → front left, …) is moved by the
animation time t and the anim group's door timing pair (start s, stop e) of the phase: *open from
outside*: ratio 0 before s, (t − s)/(e − s) between (only ever opening further; with sound), 1 after;
*close from inside*: 1 before s, 1 − (t − s)/(e − s) (only ever closing further), 0 after; *close from
outside*: the same without the "only further" rule. A missing door is not moved. Setting a door
(vehicle pages **[D]**): the first opening from shut plays the door-open sound and a quiet sound event
of radius 60 m; reaching 0 resets a swinging door's damage status (1 → 0, 3 → 2) and plays the
door-close sound and a sound event of radius 120 m.

### Car align (801)

Simple. **[V]** (animation choice and turn **[D]**, writer-read by the drafter)

**Parameters**: vehicle, door, the line-up.

First frame: automobiles only, a ped that faces almost along the car (0 < d < 0.1, d = its forward
axis · the car's right axis, negated for doors 10/11) is turned: new heading = the heading of
(forward − 2 d × right) (current and target heading both). Then the animation, blend 4.0:
`CAR_align_LHS` (351) for doors 10/11, `CAR_align_RHS` (352) for 8/9; the "high" versions
`CAR_alignHI_LHS`/`RHS` (353/354) when the door position is more than **4.4** above the ped
(z difference, negatives counted as 0) **[?]** (unit). Done when the animation ends.

### Open door from outside (802)

Simple. **[D]** (animation IDs **[V]**)

**Parameters**: vehicle, door, the line-up, *keep the player inside*.

1. Anim group special flag 64 ("do not open the door"): the door is set fully open; done.
2. First frame: remember the door's open ratio; play `CAR_open_LHS` (355) for door 10, 357 for 11,
   `CAR_open_RHS` (356) for 8, 358 for 9, blend 4.0. A cop (ped type 6) with *keep the player inside*
   opening a car driven by the player takes away the driver's permission to leave the car until this
   task ends or aborts.
3. Each frame: in an automobile, until t reaches the phase's start time s the door eases from the
   remembered ratio to closed: ratio = (1 − t/s) × remembered (no sound); then the door follows the
   animation (open from outside).
4. At the end (and on an immediate abort) the door is set fully open.

### Open locked door from outside (803)

Simple. **[V]** The ped tries the handle: `CAR_doorlocked_LHS` (389) for doors 10/11, else
`CAR_doorlocked_RHS` (390), blend 4.0. The door does not move. Done when the animation ends.

### Pick up bike (804)

Simple. **[D]** (writer-read by the drafter) **Parameters**: bike, door, the line-up.

Animation by the bike's lean (z of its right axis, rz): doors 10/11: 351 when rz > 0, else 353;
doors 8/9: 354 when rz ≥ 0, else 352; blend 8.0. When the animation time passes **0.4667 s** the bike
is marked as picked up (it stands up; bike pages). An immediate abort clears the mark again.

### Close door from inside (805)

Simple. **[V]** (per-frame **[D]**, near-matching)

1. Anim group special flag 2 ("do not close after getting in"): the door is set closed; done.
2. First frame: a ped in state 63 is done at once. Else `CAR_closedoor_LHS` (367) for 10, 369 for 11,
   `CAR_closedoor_RHS` (368) for 8, 370 for 9, blend 1000.
3. The door follows the animation (close from inside). At the end the door is set closed.

**Abort**: immediate: the animation blends out and the door is set closed, but the answer is **no**
(the original returns no even here).

### Close door from outside (806)

Simple. **[V]** (per-frame) / **[D]** (start, writer-read by the drafter)

1. Anim group special flag 1 ("do not close after getting out"): done.
2. First frame:
   1. The ground below the ped: when the ped is more than 1.0 m above it, done (no animation).
   2. The vehicle is woken: its rest counter reset and 0.001 added to each move and turn speed component.
   3. A player cancels the closing when the pad shows input (the target button, a left-stick axis or the
      d-pad; not while the pad is locked or the lock state is 6), or the vehicle is on fire, or an
      automobile's engine damage status is 225 or more. A cancelled close leaves the door swinging
      (automobile damage status 0 → 1, 2 → 3); done.
   4. Else `CAR_close_LHS` (380) for 10, 382 for 11, `CAR_close_RHS` (381) for 8, 383 for 9, started at
      full weight.
3. The door follows the animation (close from outside).

### Get in (807)

Simple. **[D]** (animation choice **[V]**)

Animation: `CAR_getin_LHS` (359) for 10, 361 for 11, `CAR_getin_RHS` (360) for 8, 362 for 9, 363 for 18,
blend 4.0. For convertibles (ped group `convcaranims`) at door 10 whose door is missing or open, the
standard car group (`stdcaramims`) is used instead. Each frame on a BMX, after 1/3 s of a get-in
animation of the right kind, a force mass × 0.01 × time step pushes the bike along its up axis.
When done, the ped chooses its weapon for sitting in a vehicle; a player with cheat 52 active **[?]**
gives the vehicle two physical flags and clears one other **[?]**.

### Shuffle (808)

Simple. **[V]** `CAR_shuffle_RHS` (372), blend 1000. While the ped is in a vehicle and the animation
is weaker than 0.9 the ped sits in its seat; else the line-up (p = 0, b = 1) moves it.


### Wait to slow down (809)

Simple. **[D]** (abort and position **[V]**)

**Parameters**: vehicle, mode (0: a player leaving sensibly; 1: a non-player leaving sensibly; 2:
do not wait).

Each frame: no vehicle or mode 2 → done. A non-player driver that is this ped stops its vehicle
(autopilot cruise speed 0, mission 0), every frame. Mode 0: done when the vehicle *can be stepped out
of* or the ped *could jump out* (below); mode 1: done when it can be stepped out of. The ped stays in
its seat.

**Abort**: immediate → yes. Urgent → yes only for a damage event (9) with two event properties set
**[?]**. Otherwise the mode becomes 2 (the task ends next frame) and the answer is no.

**Could jump out** (a vehicle test, vehicle pages) **[D]**, with s² = squared 2D speed: bikes: no when
there is a pillion passenger who is not this ped; else s² ≥ 0.07. Helicopters, planes, and
automobiles tipped over (up-axis z < 0.3) that collided within the last 1000 ms: yes when s² ≥ 0.1;
else no — and when the vehicle cannot be stepped out of, it is braked (turn speed × 0.9; velocity ×
0.9, or reduced by 0.016 × time step / speed). Others: 0.1 ≤ s² ≤ 0.5.

### Wait for door not to be in use (810)

Simple. **[D]** Done when the vehicle is gone or none of its two doors (the second may be none) is
*in use*. The ped sits in its seat while it is in that vehicle. Abort: always yes.

### Set ped in as passenger (811)

Simple, done in one frame. **[D]** (checked in the disassembly by the drafter)

**Parameters**: vehicle, door, the line-up; *warping*; the door marks and count to undo.

1. The ped's vehicle becomes this one; in-vehicle flag set; aim heading = heading.
2. A player: becomes "active" for gangs **[?]**, adrenaline mode ends. The first time a player enters
   a given vehicle a crime of type 6 (vehicle stolen **[?]**) is reported ([wanted.md](wanted.md)).
3. Seat from the door (none for vehicles with a certain flag, e.g. buses **[?]**). An occupant of that
   seat who is not itself leaving (704, 705), being jacked (824, 826) is put out at once ("set ped
   out" (816), done once).
4. *Warping*: the ped is put at the vehicle's position. The ped is added as a passenger.
5. Move state 0, *uses collision* cleared; a vehicle alarm value 65535 becomes 15 000; ped state 50
   (in a vehicle); the door marks and count are undone; the ped selects its in-vehicle weapon.
6. Animations: the sitting animation blends in at once (delta 1000): the vehicle's own ride animation
   when its model has one; else `CAR_sitp` (64) or `CAR_sitpLO` (65) by a vehicle flag.
7. Not warping: the line-up places the ped. Its default task becomes "car drive" (709) with the line-up.

Abort: never.

### Set ped in as driver (812)

Simple, done in one frame. **[D]** (checked in the disassembly by the drafter)

1. The ped's vehicle becomes this one. A current driver who is not leaving or being jacked is put out
   at once (816).
2. *Warping*: the ped is put at the vehicle's position.
3. A group leader whose group has no current event gives it "leader entered car as driver" (54).
4. The ped becomes the driver; the player steps as in 811 (crime report the first time).
5. As 811 step 5; the engine is switched on unless a vehicle flag says otherwise **[?]**.
6. Vehicle status ([../core/entities.md](../core/entities.md)): a player → 0; a non-player → 3 (7 for
   trains), except that a simple (2) vehicle stays 2 unless the ped is a mission ped.
7. Sitting animation (delta 1000): the model's ride animation, else for boats `CAR_sit` (60) or
   `DRIVE_BOAT` (81) by a handling flag, else `CAR_Lsit` (61) or `CAR_sit` (60) by a vehicle flag.
8. Default task "car drive" (709), with the line-up unless warping. A player entering a law-enforcement
   vehicle gives the global event "cop car being stolen" (16).

Abort: never.

### Get out (813)

Simple. **[V]** (animation choice **[D]**)

1. First frame: idle-type animations stop, idle blends in; the get-out animation starts (delta 1000);
   the ped is placed in its seat; its weapon is restored; the task notes whether the door is usable
   (not missing, not fully open).
2. Animation: `CAR_getout_LHS` (373) for 10, 375 for 11, `CAR_getout_RHS` (374) for 8, 376 for 9. An
   automobile that is **upside down** (up-axis z < 0.3 with fewer than 4 wheels on the ground, or up-axis z
   < 0, and it can be stepped out of — unless it lies on the side of the door: right-axis z < −0.5 for
   10/11, > 0.5 for 8/9) uses `CAR_crawloutRHS` (108) for 10/11 or 109 for 8/9 instead.
3. When the animation has fully blended in, a ped flag is set **[?]**; with a usable door on an upright
   vehicle the door follows the animation.
4. Done when the animation ends (cheat 52: the get-in effect of 807 is undone).

### Jump out (814)

Simple: rolling out of a moving vehicle. **[D]** (checked in the disassembly by the drafter)

**Parameters**: vehicle, door. Remembers the vehicle's 3D speed v when made.

Animation `CAR_rollout_LHS` (384) for doors 10/11, `CAR_rollout_RHS` (385) for 8/9, blend 8.0.

Each frame:

1. While there is no animation, or its time is below 0.7333 s (bikes, quads) or 0.45 s (automobiles):
   v ×= 0.96 ^ time step and the ped is pushed forward by v × time step.
2. Out of the vehicle: (automobile: two ped flags **[?]**) done when the animation is gone.
3. In the vehicle: start the animation; until its time passes k (0.07; 0.35 for bikes and quads, 0.15
   for planes) an automobile's door follows it. Then the ped is **set out** (816, sensible), blends to
   idle, takes the vehicle's heading (+180° when upside down) and its velocity, ignores collision with the
   vehicle for a while, and an automobile's door is sprung.

**Position**: in the seat while inside; during the roll animation a ped below the ground is lifted:
z += (t / k₂) × (ground − z), k₂ = 0.07 for cars, 0.27 for bikes and quads.

**Abort**: immediate yes. Urgent, on "in air" (33) or "in water" (66) once out of the vehicle with an
animation: the animation blends out (delta −2), yes. Else no.

### Force ped out (815)

Simple. **[D]** The driver is placed clear of the vehicle at the door at once. A passenger waits while
the door is marked as getting out **[?]** (bits differ from the in-use table: 8 → 1, 9 → 2, 10/18 → 4,
11 → 8) and there is a driver, or a passenger seat before its own is taken; then it is placed clear at the
door. The seat lists are not changed (816 does that). Abort: never.

### Set ped out (816)

Simple, done in one frame. **[D]** (checked in the disassembly by the drafter)

**Parameters**: vehicle, door, *sensible*; options: *keep speed* (thrown off a bike), *warp* (no
placement), the door marks and count to undo.

1. In-vehicle flag cleared, *uses collision* set.
2. Not *warp*: **placement** beside the vehicle: the ped takes the vehicle's heading. Boats: (with a
   handling flag) 0.5 m along the boat's up axis; when that collides, try 0.3 m lower (a boat flag) or
   0.3 m back down; free → the ped keeps 0.9 × the boat's speed, −0.1 vertical, and falls onto the
   boat; else placed clear. Others: two spheres of 0.4 m at z ± 0.2; when either hits something but the
   vehicle (or what it is attached to), or the line of sight from the vehicle to the ped is blocked, the
   ped is placed clear of the vehicle at the door.
3. Idle blends in; animations are freed. Not *warp*, not *keep speed*, not a boat: the ped's speed is 0.
4. The door marks and count are undone. The driver is removed (the engine stops unless not *sensible*
   or the driver is the player **[?]**), the vehicle becomes abandoned (status 4), a lock state 5 becomes
   1, a cop's law-enforcement vehicle stops being used as such. A passenger is removed from its seat. In
   a garage some vehicle flags (lights) are cleared.
5. A bike left almost still (|vx|, |vy| < 0.1) is marked as parked **[?]**.
6. The default task: the player "player on foot"; a mission ped "stand still" (999 999 ms); others the
   wander task of their ped type. Weapon restored; ped state 1; a physical flag copied from the vehicle.

Abort: never.

### Slow drag ped out (820)

Simple: the ped pulls the occupant out of the seat. **[D]**

**Parameters**: vehicle, door, the line-up.

**Each frame**:

1. Done when the animation has finished, the vehicle is gone, or the vehicle anim group is 15 or 24
   (ped groups `coachcaranims`, `tankcaranims`), or 16 (`buscaranims`) at door 8: these vehicles have
   no pull-out.
2. No animation yet: start the pull-out animation of the vehicle's anim group, blend delta 1000
   (instant): `CAR_pullout_RHS` (365) for doors 8/9, `CAR_pullout_LHS` (364) for doors 10/11, ID 366
   for door 18. The occupant behind the door (the driver for door 10, else the passenger of that seat)
   is looked up; if there is one, the pair says one line (the *jack speech rule* below).
3. The vehicle's door follows the animation's time (door animation; vehicle pages).
4. When the animation ends, the door is put to its end position, an automobile's door is sprung, and
   the task is done next frame.

**Position**: the line-up places the ped by the animation. **Abort**: only immediate: the animation
blends out (delta −1000), the door is put to its end; yes. Otherwise no. **[V]** (abort)

**Jack speech rule** **[D]**: draw (random & 1023). Above 512: the jacker speaks first (context by the
vehicle's sound category: 0x79 for category 1, 0x7a / 0x7b for category 0 by whether the victim's
voice is female / male, else 0x7c) and the victim only if the jacker said nothing (0x76 for category 0,
else 0x77); otherwise the victim first. (Speech contexts: [../audio/speech.md](../audio/speech.md).)

### Slow be dragged out (821)

Simple: the occupant's half of 820. **[V]**

**Parameters**: vehicle, door, the line-up, a flag "door follows" (0 from 824, 1 from 703).

**Each frame**:

1. Done when the vehicle is gone.
2. After the animation finished: done when the ped plays `FLOOR_hit_f` (39) or `FLOOR_hit` (36);
   else start one of them (39 when the jacked animation had a certain flag at its start, else 36), delta 1000.
3. No animation yet: the ped's idle-type animations stop, its idle (`idle_stance`) blends in, and the
   jacked animation starts, delta 1000: `CAR_jackedLHS` (378) for doors 10/11, `CAR_jackedRHS` (379)
   for 8/9.
4. In the vehicle: when the animation time passes **1.7 s** the line-up switches to following the ped.
   With "door follows" the door follows the animation.
5. Out of the vehicle: done.

**Position**: in the seat until the animation has blended in; then by the line-up. **Abort**: only
immediate (as 820).

### Set ped slow dragged out (822)

Simple, done in one frame. **[D]** (writer-read by the drafter)

1. Nothing when the ped or the task has no vehicle.
2. The driver is removed as driver (a lock state 5 becomes 1; a cop leaving a law-enforcement vehicle
   stops being its law enforcer); a passenger is removed from its seat.
3. The in-vehicle flag is cleared; the ped gets its default task (player: on foot; mission ped:
   stand still 999 999 ms; others: wander for its ped type); its weapon is restored.
4. Position: the vehicle anim group's landing offset (entry 6 for doors 8/9, else 5) minus a seat
   offset (from the start of a sitting animation), x and y only, rotated by the ped's matrix and added
   to its position, then moved clear of obstacles. The move speed becomes 0. Heading = the vehicle's
   heading. If the spot fails a test, the ped is placed clear of the vehicle.

Abort: never.

### Car slow be dragged out (823)

Complex. **[D]**

**Parameters**: vehicle, door, "door follows" (0 from 824, 1 from "leave car" with *die*).

- **First**: not in a vehicle → none. Door 10: the vehicle's status becomes 9 when its driver is a
  player, else 4. The ped's heading is kept, ped state 0, a new line-up (zero offset). Then "slow be
  dragged out" (821) without "door follows", or "car fall out" (834) with it.
- **Next**: not in a vehicle → none; after 821 → 822; after 834 → "set ped out" (816) (not sensible);
  else none.
- **Abort**: immediate: the sub-task aborts at once and the ped is set out (822 done once); yes. Else no.

### Car slow be dragged out and stand up (824)

Complex: the task the occupant gets when it is jacked. **[D]**

- **First**: a player: vehicle audio "player about to exit as driver"; a non-player driver runs the
  driver-exit helper. Coaches (group 15) → "leave car" (704) through door 8; tanks (24) → 704 through
  10; buses (16) at door 8 → 704 through 8. Else the ped says a line by anim group (0x45 for door 10,
  0x46 for door 8 in groups 0, 13, 14, 18, 19, 22, 23 and 28; 0x47 in group 1; 0x49 in group 17), then
  823 without "door follows".
- **Next**: after 823: alive with health above 0 → "get up and stand still" (206); else a death event
  for the ped, none. Else none.
- **Abort**: immediate only.

### Bike jacked (826)

Simple: the rider knocked off a bike. **[D]**

**Parameters**: the bike, door (10, 8 or 11), a delay in ms (for the fall event), the jacker, *was driver*.

**Each frame**:

1. Done when the vehicle is gone, or the ped is out and no animation runs.
2. After the jacked animation ended: done when the second animation is "none"; else blend it in
   (`BIKE_fall_off` (105) for doors 10/8, `BIKE_fallR` (106) for 11, delta 100), raise a "knocked off
   bike" event with the bike's speed, the delay, the jacker and *was driver*, then mark "none".
3. Before: a non-player driver runs the driver-exit helper; a player triggers the vehicle audio
   "about to exit". The jacked animation waits while the jacker's pull-out animation (365, 364 or 366)
   is at 0.3 s or less; then the *jack speech rule*, the bike anim group's hit animation (201) with
   delta 8, and the line 0x48. A line-up (zero offset) is made once.

**Position**: in the seat while in the vehicle. **Abort**: immediate (animation out at −1000), yes.

### Set ped as auto driver (827)

Simple, done at once. **[V]** (road helper **[D]**)

The vehicle joins the road network (nearest road node; [../paths/traffic.md](../paths/traffic.md)), its
status becomes 3 (physics), autopilot mission 1 and cruise speed 10, and one vehicle flag is set from
another. Abort: never.

### Go to point near door until door not in use (828)

Simple. **[D]**

**Parameters**: vehicle, door, move state.

Each frame the target is the vehicle's centre plus **twice** the vector from the centre to the door
position (a point well outside the door). The ped walks there (radius 0.5); on arrival it stands still
and the task is done. Otherwise the task is done as soon as the door is not in use. Abort: always yes.

### Wait until ped is out of car (829)

Simple. **[D]** Done when the watched ped is gone or no longer in a vehicle. On its first frame the
ped stops (stand still processed once) and aims along a given direction (from the enter-car task: away
from the car's side, i.e. the car's right axis, negated for doors 10/11). Abort: always yes.

### Go to boat steering wheel (830)

Complex. **[D]**

- **First**: "go to point and stand still" (903), move state 4 (run), target the boat's driver-seat
  dummy in world space, radius 0.5, slow-down 2.0.
- **Each frame**: a player whose give-up test is true → stand still. Else, while walking, the wheel
  position is recomputed; when it moved more than 0.2 m (squared 0.04) the walk is re-targeted.
- **Next**: none (after 903 the task records success).

### Get on boat seat (831)

Complex. **[V]** One sub-task: play `CAR_sit` (60) when the vehicle's handling flag bit 10 is set,
else `DRIVE_BOAT` (81) (group 0, blend 1.0); ends with it. Abort: immediate only.

### Create car and get in (832)

Simple: a ped without a car creates one off screen and drives off. **[D]**

**Parameters**: a position, a vehicle model.

1. Find the car path node nearest to the position and the road-side point beside it. None: done
   after **2000 ms** without one.
2. Before a car exists: give up (done) when the camera can see a 3 m sphere at the node or the ped,
   or the area within 3 m of the ped is not clear of vehicles, peds and objects.
3. The ped stands still. The model is requested and loaded first.
4. The car is created at the node and the ped is put in as driver at once (812, warping).
5. While the car has either of two vehicle flags **[?]** the task waits; then it releases the car
   (no longer a mission object) and is done.

Abort: always yes.

### Wait until ped is in car (833)

Simple. **[D]** The ped stands still (move state "still") until the watched ped is in a vehicle; also
done when the watched ped has started "get in" (807), or had been walking to the door (800) and no
longer is, or a certain flag is set on a non-player. Done at once when the watched ped is gone.
Abort: always yes.

### Car fall out (834)

Simple: a dead or dying ped falls out of the door. **[V]**

1. Done when the vehicle is gone or the animation finished.
2. Start: idle-type animations stop, idle blends in, then `CAR_fallout_LHS` (387) for doors 10/11,
   else `CAR_fallout_RHS` (388), delta 1000.
3. In the vehicle: the door follows the animation. Out: done.
4. At the end an automobile's door is sprung.

Position: in the seat until the animation is blended in, then the line-up. Abort: immediate only.

## Interactions

- **Task framework, slots, abort urgencies**: [tasks.md](tasks.md). "Set ped in" puts "car drive"
  (709) in the default slot; "set ped out" puts "player on foot", "stand still" or the wander task there.
- **Events** ([events.md](events.md)): raised here: dragged out of car (7), cop car being stolen (16),
  ped entered my vehicle (17), leader entered / exited / quit entering car as driver (54, 55, 57) through
  the group ([groups.md](groups.md)), hit and run, damage (9), knocked off bike, car upside down. Read here:
  damage (9), in air (33), in water (66).
- **Vehicles**: door states and door animation, damage status, locks, autopilot cruise speed and mission,
  vehicle status ([../core/entities.md](../core/entities.md)), seat lists, "can step out" / "could jump
  out", the bike "picked up" mark ([../vehicles/automobile.md](../vehicles/automobile.md),
  [../vehicles/damage.md](../vehicles/damage.md), [../vehicles/bike.md](../vehicles/bike.md),
  [../vehicles/boat.md](../vehicles/boat.md)).
- **Data**: vehicle anim groups, seat offset distance, `TANDEM_SEATS` and other handling flags
  ([../formats/handling.md](../formats/handling.md)); seat dummies ([../formats/dff.md](../formats/dff.md));
  animation IDs ([../formats/anim-config.md](../formats/anim-config.md)).
- **Driving AI**: missions, cruise speed, styles ([../paths/traffic.md](../paths/traffic.md),
  [../paths/routing.md](../paths/routing.md)).
- **Wanted level**: the first entry of a player into a vehicle reports a crime ([wanted.md](wanted.md)).
- **Speech**: contexts 34, 35, 40, 41, 32, 39, 145, 146, 227, 347 and the jack lines
  ([../audio/speech.md](../audio/speech.md)).
- **Random numbers** ([../core/random.md](../core/random.md)): look-at times, jack speech order, the
  "sensible" choice of 708, the walk-away point of 730, idle animations of 709.

## Fidelity notes

- **Door choice order matters**: a clear door that was asked for wins even when the driver is a friend;
  door 8 wins ties of distance; a passenger door must be *strictly* nearer to replace an earlier one.
- **Door 18** (jumping on a bike) is chosen when the ped is **in front of** the bike within 30° of its
  heading, as the original computes it.
- **The 0.1 / 0.2 speed limits** are 2D speeds in metres per 1/50 s. A non-player at a moving car falls
  (`KO_spin_L` / `KO_spin_R`), a player only gives up.
- **Leave car**: *sensible* off means the ped does not wait for the car to stop; a moving car means
  "jump out". Someone getting **in** at the same door makes a leaving ped stay inside (the task ends).
- **Original bugs to keep**: the dead "no seat offset for vans' rear doors" branch; one-sided vehicles
  return door 10's position for door 8; the passenger timed tasks test the driver slot for doors other
  than 8/9/11; "leave car and flee" copies lose *sensible*; "car drive timed" with −1 ends at once; the
  car-drive setup overwrites its saved autopilot values when re-run; the passenger-wait announcement
  checks the waiting ped's own tasks; "close door from inside" refuses even an immediate abort.
- The enter-car **finish** step restores the cruise speed for a player who did *not* get in (and the
  vehicle has a driver), not for one who did.
- Line-up fade factor (fade end − now) / 600 is not clamped.
- Float constants are single precision; several are compared after widening to double (0.95, 0.35,
  0.2, 0.6, 0.4667, 1.7).

## Open questions

- The meaning of the game state value 2 that stops jacking a player (a player in that state cannot be
  pulled out).
- The ped and vehicle flags marked **[?]** (not to be dragged out, the flag of the seaplane door case,
  the flags set for criminals in 702, the bike mark in 804/807 and 816, cheat 52 and 73 effects).
- The vehicle anim group entry points (where each door's standing spot lies relative to the seat) are
  not in the data files; their source (built into the exe or computed from the animations) is not
  described yet.
- Ped move state names (6 is assumed to be "run") belong to [../peds/ped.md](../peds/ped.md).
- The line-up, "set ped in/out" and the drive tasks 709–729 were checked by the drafters only; an
  independent verifier pass is still to do.
- Task 817 (a sub-task of the enter-car task that ends in "set in as driver") has no class of its own
  in the exe's type list **[?]**.
