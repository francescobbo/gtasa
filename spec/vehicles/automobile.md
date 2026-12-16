# The automobile: per-frame processing

## Purpose

This page describes what the engine does each frame for a four-wheeled road vehicle (the
"automobile"; monster trucks, quads, helicopters and planes are subtypes of it and share most of
this code). It gives the order of the control step (what runs before and after the general rigid
body step), how the car finds its wheel contacts in the collision step, the states the car can be
in (resting, on the ground, in the air, upside down), and where each `handling.cfg` value enters.
The formulas of the suspension are on [suspension-and-wheels.md](suspension-and-wheels.md); the
tyre friction model is on [tyres.md](tyres.md).

## Concepts

- **Car axes.** The car's matrix has three unit vectors: **right** (model +x), **forward**
  (model +y) and **up** (model +z). "Forward speed" is the dot product of the move speed and the
  forward vector.
- **Wheels.** Always four wheel slots, in this fixed order **[V]**:

  | Index | Wheel | Model frame that gives its position |
  |---|---|---|
  | 0 | front left | `wheel_lf_dummy` |
  | 1 | rear left | `wheel_lb_dummy` |
  | 2 | front right | `wheel_rf_dummy` |
  | 3 | rear right | `wheel_rb_dummy` |

  "Front" wheels are 0 and 2, "rear" wheels 1 and 3, "left" 0 and 1, "right" 2 and 3. Six-wheel
  models have middle wheel frames (`wheel_lm_dummy`, `wheel_rm_dummy`) that are only drawn; the
  physics has four wheels.
- **Units.** Distances in metres; time in **steps** of 1/50 s; the time step *t* is the length of
  the frame in steps ([core/timer.md](../core/timer.md)). Speeds are metres per step; an
  "impulse" is mass × metres per step. Gravity is 0.008 m per step per step
  ([physics/rigid-body.md](../physics/rigid-body.md)).
- **Suspension line.** One vertical line segment per wheel, in model space, from the top of the
  wheel's travel to below the bottom of the tyre. The collision step tests these lines against the
  world; the fraction along the line where the first hit is found gives the wheel contact. See
  [suspension-and-wheels.md](suspension-and-wheels.md).
- **Line fraction** *f* (per wheel): 0 at the top of the line, 1 at the bottom; exactly 1.0 means
  "no contact". **Extension** *e*: the same value converted to the spring's travel (0 = spring fully
  compressed, 1 = fully extended). The conversion is in [suspension-and-wheels.md](suspension-and-wheels.md).
- **Contact timer** (per wheel): 4.0 while the wheel touches; counts down by *t* after it leaves
  the ground. A wheel "counts as on the ground" for the tyre forces while its timer is above 0.
- **Status**: who controls the car (player, physics AI, simple, abandoned, wrecked, remote, …),
  see [core/entities.md](../core/entities.md#status). Several steps depend on it.

## Data

Per car, the chassis code keeps (logical model):

| Item | Type | Initial | Meaning |
|---|---|---|---|
| Line fraction / extension, per wheel | float | 1.0 | Contact found by this frame's collision step (fraction), converted to extension during the control step |
| Previous extension, per wheel | float | 1.0 | The extension of the previous frame |
| Wheel contact point, per wheel | point, normal, surface type, lighting | – | The hit of the suspension line ([formats/surface-data.md](../formats/surface-data.md) for the surface) |
| Entity under the wheel, per wheel | entity or none | none | Set only when the hit entity is a vehicle or an object |
| Contact offset on that entity, per wheel | vector | 0 | Hit point minus that entity's position |
| Contact timer, per wheel | float | 0.0 | See *Concepts* |
| Wheel state, per wheel | 0–3 | 0 | normal, spinning, skidding, locked ([tyres.md](tyres.md)) |
| Wheel rotation, per wheel | float (radians) | 0 | Visual and audio wheel angle |
| Wheel angular speed, per wheel | float (radians per step) | 0 | |
| Wheel height, per wheel | float (m, model z) | see suspension page | The drawn wheel centre height |
| Number of wheels on the ground | 0–4 | 0 | Wheels whose contact timer is above 0 |
| Number of driven wheels on the ground | 0–4 | 0 | Same, only driven wheels; also the value of the previous frame |
| Spring line length, line length, per wheel | float (m) | from set-up | [suspension-and-wheels.md](suspension-and-wheels.md) |
| Front / rear ride height | float (m) | from set-up | Height of the car origin above the ground at rest |
| Tyre temperature | float | 1.0 | Rear grip factor after a burnout ([tyres.md](tyres.md)); for cars with nitro the same value is the nitro state (extras page) |
| Car traction factor | float | 1.0 | Extra grip factor for physics-AI cars (status 3) |
| Rest counter | integer | 0 | Frames in a row the car was almost still |
| "Collision step ran" flag | bit | – | Set by the car's collision step, cleared at the end of the control step |

## Behaviour

### Order of one frame **[V]**

Within one frame of the world update ([world/world.md](../world/world.md), *The per-frame
update*):

1. **Control step** (below): reads the wheel contacts that the **previous** frame's collision
   step found, applies spring, damping and tyre forces as speed changes, then marks every wheel
   as "no contact" (fraction 1.0) for the next collision step.
2. **Collision step** ([physics/collision.md](../physics/collision.md)): moves the car by its
   speeds, resolves body collisions, and tests the suspension lines against every entity it
   touches (*Wheel contact detection* below). This fills the line fractions and contact points.
3. **Pre-render step** (only for cars that are drawn this frame, [core/frame.md](../core/frame.md),
   *The world render*): wheel bumps from burst tyres, sand and rail tracks change the fractions
   (they act on the **next** control step), the drawn wheel heights and wheel spin are updated
   ([suspension-and-wheels.md](suspension-and-wheels.md)).

So the forces of frame *n* come from the contacts found in frame *n − 1*. A car that is not drawn
gets no pre-render step: no tyre-burst bumps, no sand sinking, no rail bumps and no wheel spin
update for its wheels on the ground. **(original behaviour)**

### Control step **[V]** (order, conditions) / **[D]** (the called subsystems)

In this order:

1. Clear the per-frame flags (sand bog-down, burnout, and two more). The vehicle audio is serviced.
2. **Extra handbrake for burning cars** (helicopter and plane subtypes only): note whether the car
   is on fire in a way that later makes it explode (damage page,
   [damage.md](damage.md)).
3. Cheats: the taxi-nitro cheat (models `taxi` and `cabbie`, player-driven) and the all-cars-nitro
   cheat set the NOS_INST handling flag and 101 nitro boosts.
4. Bus doors, car alarm, model alpha, passenger list. Bomb arming when a driver is present
   ([extras.md](extras.md)).
5. If the car has passengers and is upside down (*States*), the passengers react (ped pages).
6. **Control by status** (*Control by status* below). It sets the pedals and the steer angle, and
   can end the step early (the "simple" status: the car does not use the physics described here).
7. **Rest test** for abandoned (4) and wrecked (5) cars (*Resting* below).
8. If any wheel stands on a vehicle or object, the car is "on a moving thing": it never rests. If
   that entity has entity flag 5 **set** ([core/entities.md](../core/entities.md), "settled")
   and no forced pass is active, this car's control step is **postponed**
   ([world/world.md](../world/world.md)) and stops here.
9. Damage processing with no impact (it ticks continuous damage; [damage.md](damage.md)).
10. Model-specific controls: fire truck and SWAT van water cannon (player only), tank turret
    (`rhino`, `rctiger`), moving parts (`packer`, `dozer`, `dumper`, `cement`, `androm`,
    `forklift`), tow truck and tractor arms, hydraulics (handling flag HYDRAULIC_INST), or the
    boost jump (cheat, or a flag from the status step, player only, speed above 0.2); then nitro
    ([extras.md](extras.md)). A moving part that moved keeps the car awake.
11. Car bomb triggered by the player's fire button ([extras.md](extras.md)).
12. If the car **rests**: no physics this frame: the rigid-body bookkeeping is reset
    ([physics/rigid-body.md](../physics/rigid-body.md), "skip physics"), the "collision step
    ran" flag and one more flag are cleared and the tyre temperature is reset to 1.0. Go to 13.
    Otherwise:
    1. If the collision step did **not** run since the last control step: run the **collision
       check** now (*Collision check without a collision step* below).
    2. The general rigid-body control step: gravity, air resistance, friction speeds
       ([physics/rigid-body.md](../physics/rigid-body.md)).
    3. Buoyancy ([physics/buoyancy.md](../physics/buoyancy.md)); the `skimmer` uses the boat code
       instead ([boat.md](boat.md)). If the car just entered water, every player inside gets his
       breath reset.
    4. `rcbaron` only: its special control (aircraft page).
    5. Convert each wheel's line fraction to the extension *e*
       ([suspension-and-wheels.md](suspension-and-wheels.md)). (Monster trucks skip this: their
       wheels are discs.)
    6. **Suspension** ([suspension-and-wheels.md](suspension-and-wheels.md)): springs, damping,
       the side-standing righting push.
    7. Wheel contact offsets and their speeds (*Wheel contact points* below).
    8. A pitch-down push for one flagged state **[?]** (*Nose push*, below).
    9. Brake impulse *B* = brake deceleration (converted, [formats/handling.md](../formats/handling.md))
       × brake pedal × *t*.
    10. Count the wheels on the ground (*Contact timers*).
    11. Drive acceleration from the transmission (only when the engine runs and the model is not a
        helicopter or plane): [engine-transmission.md](engine-transmission.md). It is divided by
        the body's velocity divisor (*Fidelity notes*).
    12. Traction value and its multipliers ([tyres.md](tyres.md), *Traction value*).
    13. The **grip-based steering limit** ([tyres.md](tyres.md), *Steering limit*).
    14. **Wheel pairs**: front pair, then rear pair; with handling flag PROC_REARWHEEL_1ST the rear
        pair first ([tyres.md](tyres.md)).
    15. Siren and horn (player) or horn countdown; then the `rcbaron`-excluded special control of
        other aircraft subtypes (aircraft page).
13. Fire and explosion processing ([damage.md](damage.md)).
14. Siren-specific police radio for the player (audio page).
15. **Per-wheel end of frame**, for each wheel 0–3 in order:
    1. The compression jump *d* = previous extension − extension. If *d* ≥ 0.3, no sand flag,
       speed² ≥ 0.04: candidate for a pad shake (largest *d* kept).
    2. If touching and the car is player-controlled: roughness candidate = surface roughness
       × 0.1 (largest kept).
    3. Wheel-spin value for the audio: a driven wheel (by drive type) whose contact timer is 0
       while the gas pedal is beyond ±0.5 adds 10.0; else a wheel in state "spinning" adds 1.0.
    4. Previous extension ← extension; extension ← **1.0** (no contact) for the next collision step.

    Then the audio wheel spin: the sum × 0.25 (drive `4`) or × 0.5, eased toward with factor
    0.7^*t* when it falls and 0.95^*t* when it rises. The pad shake for the player's car follows
    from the two candidates (only every other ~1 s window: when the ms clock modulo 2048 is above
    800 the roughness candidate is dropped, and the compression candidate too unless the roughness
    was at least 0.29) (input page).
16. Clear the "collision step ran" flag. Ped danger scan (ped AI) unless a flag is set.
17. Hydraulic cars (HYDRAULIC_INST) slower than 0.2: a roll-damping push when the hydraulics or
    the player's turret stick ask for it ([extras.md](extras.md)).
18. Tow links: update trailer and tractor links, or break them ([trailer.md](trailer.md)).
19. **Final stop rule** (*Resting*, rule B).
20. Earthquake shake: if the global shake level *q* > 0, the car is lifted by a random amount in
    [0, *q*/2) (one `rand()` call) (weather/camera page).
21. `combine`: harvester processing. `rhino` that moves: its two "door" values (used as the
    track suspension, below) are reset to 1.0.

### Control by status **[V]** (statuses 2, 4, chase flags, centre of mass) / **[D]** (others)

The status step runs first in the control step (step 6). By status ([core/entities.md](../core/entities.md#status)):

- **8 (remote)**: fire button blows the car up; `rcbandit` blows up when it touches a car wheel or
  water. If this is the player's remote car, it is controlled like a player car.
- **0 (player)**: no control without a driver, or while the driver is in one of three states
  (getting out, dying, dead: ped page). The pad drives the inputs ([controls.md](controls.md)),
  drive-by shooting, the in-air control (*States*), the centre of mass height shift after a long
  time in the air, and the sand drag ([tyres.md](tyres.md), *Soft ground*).
- **2 (simple)**: the car follows its path without this physics: the step ends here. Its four
  wheels count as on the ground, the gear follows the path speed, all four wheel rotations
  advance by −(forward · move speed)/0.35 each frame.
- **3 and 12 (physics AI)**: AI driving ([paths/traffic.md](../paths/traffic.md)). A sand drag
  applies (*Soft ground* on [tyres.md](tyres.md)).
- **4 (abandoned)**: steer 0, gas 0, handbrake off; brake 0.5 if a wheel stands on a vehicle or
  object, else 0.2 when speed² ≤ 0.01, else 0 (a first assignment of 1.0 for helicopters and slow
  planes is always overwritten **(original behaviour)**). The horn stops unless an alarm runs. If
  one car flag **[?]** is set: gas 0, handbrake on, brake 1.0 (the same override exists for
  statuses 3 and 12).
- **9 (player disabled)**: full brake and handbrake when slow (speed² < 0.01) or the driver is a
  player who is being arrested or in three driver tasks **[?]**; else no brake.
- **5 (wrecked)**: brake 0.05, handbrake on, steer and gas 0.
- **10 (towed)**: no brake, no handbrake, steer and gas 0.

Before this switch, the status step also sets two "chase" flags for AI cars (bit 1 and bit 2) that
raise their grip and acceleration ([tyres.md](tyres.md), *Traction value*), and moves the centre of
mass. Unless chase flag 1 or the perfect-handling cheat: for AI cars (status 3) with
HYDRAULIC_GEOM, if the car has a mission and suspension lines, handling flag NPC_NEUTRAL_HANDL is
set and the centre of mass y = the mean of the line starts of wheels 0 and 1, else that flag is
cleared and the handling centre of mass restored; then NPC_ANTI_ROLL moves the centre of mass z 40 %
of the way from the handling value down to the bottom of the bounding box. Other statuses use the
handling centre of mass. With chase flag 1 or the cheat: centre of mass z = spring length of
wheel 0 × 0.3 − front ride height.

### Resting **[V]**

Rule A (step 7, statuses 4 and 5 only):

1. "Force stop" if no collision step ran since the last control step, the move speed is exactly
   zero and one wheel touches (the original tests wheel 3's previous extension four times
   **(original bug)**: only wheel 3 counts).
2. Limits (move, turn, distance): planes: (0.003 if it touches a vehicle, else 0.009), 0.003, 0.1;
   wrecked: 0.006, 0.0015, 0.015; abandoned: 0.003, 0.0009, 0.005.
3. Average move speed and the accumulated force, and turn speed and torque: *a* = (speed +
   force)/2 (these averages are stored back as the accumulated values).
4. "Still" if |*a*move|² ≤ (*t* × move limit)², |*a*turn|² ≤ (*t* × turn limit)², the distance
   moved in the last collision step < the distance limit, and the car is not touching a ped. A car
   in water within 50 m of the camera is not still (but a force stop still counts).
5. If still or force stop: rest counter + 1. If the counter is above 10 or force stop, the car
   **rests** this frame (the original also asks a position test here that always answers "no
   objection" **[V]** (writer-read)): move and turn speeds set to 0, the counter set to 10 (unless it was a force stop
   with counter ≤ 10). Otherwise the counter is reset to 0.
6. Never rest: a helicopter whose rotor spins (wheel-speed slot 1 > 0, used as rotor speed);
   `seaspar` and `leviathn` with no wheel on the ground and no collision; `vortex`; any car with a
   wheel on shallow water (surface `WATER_SHALLOW`) while the drive-on-water cheat is on.

Rule B (step 19, every status): if the car is not resting this frame, the gas pedal is 0 (or the
car is wrecked), |x| and |z| of the move speed are below 0.005 and |y| at most 0.005, it is not touching the
player ped, it is not a plane or helicopter with throttle, its moving part is at angle 0 or did not move, it is
not in water, it is not towed by a moving vehicle, and at least one wheel touched (previous
extension < 1): the move speed is set to 0 and the turn speed **z** to 0 (x and y are kept).
Exceptions as in rule A step 6 (`vortex`, water cheat): only the rest counter is reset. Cars with
the "frozen" pair of physical flags (both set) have all four speed vectors zeroed instead.

### Collision check without a collision step **[V]** (writer-read)

When the control step finds that no collision step ran since the last control step (a resting
car, or a car the world did not process): copy the matrix; reset the rigid-body bookkeeping;
clear two collision flags; distance moved = 0; all four line fractions = 1.0; move and turn the
car by its speeds; run the collision test against the world; while it reports a collision, at most
5 more times: restore the matrix, move and turn again by the (now changed) speeds, test again.
Then mark the collision as settled. The car stays where the last move put it.

### Wheel contact detection (collision step) **[V]**

Whenever the collision step tests this car against another entity
([physics/collision.md](../physics/collision.md)):

1. If the car is not "simple" (status 2), set the "collision step ran" flag.
2. The four suspension lines (model space, see [suspension-and-wheels.md](suspension-and-wheels.md))
   take part in the test unless: two body flags are set **[?]**, the other entity is a ped, or the
   car's own model ID is −2 (never a real model: dead) and the other entity is a vehicle. Peds
   therefore never hold a car up by its wheels. When the lines are switched off, steps 5 and 6
   (wheel contacts, bump stop) are skipped for this entity.
3. While the car tows or is towed by the other entity, the triangles of both collision models
   are hidden for this test (body spheres and boxes still collide).
4. Each line is tested against the other model's spheres, boxes and triangles
   ([physics/collision.md](../physics/collision.md)); for each line the closest hit (smallest
   fraction) over all of them is kept, and only if it is closer than the fraction the line already
   has from earlier entities this frame. So the wheel touches the **highest** surface under it
   among all entities.
5. For each wheel whose new fraction is < 1 and smaller than its current one: store the fraction,
   the contact point (in world space), the normal, the surface type of the other side and its
   lighting. If the other entity is a vehicle or an object, remember it and the contact offset
   (point − its position); for a vehicle the lighting is copied from that vehicle's wheel of the
   same index. The car's "contact surface" becomes this surface. If the other entity is a building,
   the car remembers it as the entity it stands on and copies its two location-group flags
   ([core/entities.md](../core/entities.md), flags 30 and 31).
6. Body collision points are added as usual. If the line test produced any wheel hit, the other
   entity is a building, and the handling's **high-speed compression damping** is above 0, the
   **bump stop** runs (*Bump stop* on [suspension-and-wheels.md](suspension-and-wheels.md)).
7. Model `forklift` against an object, while its fork does not move: body collision points of the
   fork's own surface (`CAR_MOVINGCOMPONENT`) are dropped.

For `rhino` the eight extra track lines are also tested (*Tank tracks* on the suspension page).

### Wheel contact points **[V]**

After the suspension (control step 12.7), for each wheel:

- If it touches (*e* < 1): the skidmark type of the ground surface is stored; the "muddy" marker
  is set when that type is SANDY **(original behaviour: the marker named muddy follows SANDY,
  type value 2)**. The contact offset *p* = contact point − car position.
- Otherwise *p* = the end (bottom) point of the suspension line, rotated into world orientation
  (monster trucks: the bottom of the wheel disc).

The wheel speed *v* = speed of the car body at *p* ([physics/rigid-body.md](../physics/rigid-body.md));
if the wheel stands on a vehicle or object, minus that entity's speed at its contact offset. The
"entity under the wheel" is then forgotten (the collision step sets it again).

### Contact timers **[V]**

Before counting, the previous count of driven wheels on the ground is saved and both counts are
set to 0. For each wheel:

- touching (*e* < 1): timer = 4.0;
- not touching: timer = max(timer − *t*, 0); if it is now 0 the wheel is not counted.

Every counted wheel adds 1 to "wheels on the ground"; it also adds 1 to "driven wheels on the
ground" if it is driven: drive type `4` all four; `F` wheels 0 and 2; `R` wheels 1 and 3.

So a wheel keeps counting for up to 4 steps (80 ms at 50 fps) after it leaves the ground, and the
tyre code still applies grip for it, using its last contact normal (see [tyres.md](tyres.md) for
why only AI cars feel this).

### Nose push **[?]**

When one car flag **[?]** is set, gas > 0.4, brake < 0.1, forward speed > 0.15, the car is the
player's and the camera is not in one mode **[?]**: for a player car without handling model
flag IS_BUS, a 1000 ms timer is cycled; if at least one front and one rear wheel touch, a turn
impulse of −0.008 × min(turn mass, 2500) along **up** is applied at the point −forward (relative to
the car position): it pitches the nose. The meaning of the flag is open.

### States **[V]** (tests) / **[D]** (uses)

- **On the ground**: at least one wheel has extension < 1.
- **In air**: true if one body flag (set by some special code **[?]**) is set; false if the car is in
  water; false if any wheel touches; otherwise true unless all three move speed components are
  exactly zero (a car at total rest without contacts is not "in air").
- **Upside down**: the up vector's z ≤ −0.9.
- **On its side**: the right vector's z ≥ 0.8 or ≤ −0.8.
- **Number of wheels on the ground**: the contact-timer count above (not the raw contacts).

**In-air control** (player status, no wheel counted on the ground, not a helicopter or plane,
pad present) **[D]**: strength *c* = turn mass × min(1, 3000/turn mass) × *k*, *k* = 0.0025 for
monster trucks, else the driving-skill modifier × 0.0007 (player stats page). Steer input *sx* and
pitch input *sy* (pad, ÷128; with mouse steering on and both under 0.05, the mouse movement × 0.02
clamped to ±1.5 replaces them). Turn impulses of *s* × *t* × *c*, each only while the turn speed
about that axis is below 0.02 in the pushed direction: handbrake held → **yaw** (impulse along
right, applied at forward); neither handbrake nor accelerate held → **roll** (along right, at up);
accelerate not held → also **pitch** (along up, at forward, with *sy*). Accelerate held without
handbrake → nothing. The table with the exact points is on [controls.md](controls.md#in-air-control).

**Centre of mass shift in the air** (player and remote status, not helicopter or plane) **[D]**:
when the player's "less than 3 wheels" counter is above 500 ms, *u* = min(counter − 500, 1000)
/ 500; if up.z > −0.4 and a pad exists: centre of mass z = handling z + steer/128 × (*k* × *u*,
sign of right.z) × bounding box max z, else handling z − *k* × 0.5 × max z, with *k* = 0.08
(float). Otherwise the handling's centre of mass z.

### How the handling values feed each step **[D]**

| `handling.cfg` column | Used in |
|---|---|
| Mass, turn mass | every impulse ([physics/rigid-body.md](../physics/rigid-body.md)); spring and damping scale; rest and in-air control limits |
| Drag | air resistance ([physics/rigid-body.md](../physics/rigid-body.md)), top speed ([formats/handling.md](../formats/handling.md)) |
| Centre of mass | the body's centre of mass, changed by the status step and in the air (above) |
| Percent submerged | [physics/buoyancy.md](../physics/buoyancy.md) |
| Traction multiplier, loss, bias | [tyres.md](tyres.md) |
| Gears, max velocity, engine acceleration, inertia, drive type, engine type | [engine-transmission.md](engine-transmission.md); drive type also selects driven wheels (contact count, wheel pairs, audio spin) |
| Brake deceleration, brake bias, ABS | brake impulse (step 12.9), per-wheel split ([tyres.md](tyres.md)); ABS: [controls.md](controls.md) |
| Steering lock | [controls.md](controls.md); the grip-based steering limit ([tyres.md](tyres.md)) |
| Suspension force, damping, high-speed compression damping, upper and lower limits, front/rear bias, anti-dive | [suspension-and-wheels.md](suspension-and-wheels.md); force and bias also scale tyre grip, anti-dive acts in the tyre force ([tyres.md](tyres.md)) |
| Seat offset, damage multiplier, value | ped and damage pages |
| Model flags AXLE_*, IS_BUS, IS_HELI, IS_PLANE, FORCE_GROUND_CLEARANCE | [suspension-and-wheels.md](suspension-and-wheels.md), this page |
| Handling flags WHEEL_*, OFFROAD_*, NPC_*, STEER_REARWHEELS, HB_REARWHEEL_STEER, PROC_REARWHEEL_1ST, NOS_INST, HYDRAULIC_* | [tyres.md](tyres.md), [suspension-and-wheels.md](suspension-and-wheels.md), [extras.md](extras.md) |

## Interactions

- [physics/rigid-body.md](../physics/rigid-body.md): impulses, speed at a point, gravity, the
  rigid-body control step, skipping physics. [physics/collision.md](../physics/collision.md): the
  collision step, line tests. [physics/buoyancy.md](../physics/buoyancy.md).
- [suspension-and-wheels.md](suspension-and-wheels.md), [tyres.md](tyres.md): the two halves of the
  wheel model.
- [engine-transmission.md](engine-transmission.md), [controls.md](controls.md): pedals, steer
  angle, drive acceleration. [damage.md](damage.md): wheel status (burst, missing), fire,
  explosion. [extras.md](extras.md): nitro, hydraulics, bombs, special models.
- [bike.md](bike.md), [boat.md](boat.md), [aircraft.md](aircraft.md), [trailer.md](trailer.md):
  vehicle kinds that reuse or replace parts of this step.
- [core/entities.md](../core/entities.md): status values, entity flags.
  [world/world.md](../world/world.md): moving list, postponed control steps.

## Fidelity notes

- Forces of a frame use the **previous** frame's contacts; the fractions are reset to 1.0 at the
  **end** of the control step, not at the start of the collision step.
- The wheel bumps on burst tyres, sand and rail tracks and the wheel spin of touching wheels run in
  the pre-render step, so they happen only for **drawn** cars, once per rendered frame.
- A wheel standing on a vehicle or object postpones this car's control step until that entity has
  run its own.
- The rest test (rule A) tests wheel 3 four times **(original bug)**.
- Rule B zeroes only the **z** of the turn speed: a car that stops on a slope keeps any roll or
  pitch rate.
- Peds are never under a wheel: suspension lines are switched off against peds.
- The drive acceleration and the traction value are divided by a per-body velocity divisor that
  is 1.0 from construction **[?]** (no writer for cars found yet).
- Model-specific rules use the model IDs of the game's `vehicles.ide` (names given here).

## Open questions

- Names of the flags used by step 1, the nose push, and the two body flags that switch off the
  suspension lines.
- Monster trucks (wheel discs instead of lines), quads and the `rhino` tracks are only outlined
  here.
