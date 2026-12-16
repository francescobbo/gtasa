# Bikes: motorbikes, bicycles and the quad

## Purpose

This page describes how the engine drives two-wheeled vehicles: the motorbikes (`bike`
vehicle type) and the bicycles (a subtype of it), and what the quad bike adds to the automobile.
It gives the balance and lean model, how each value of a `handling.cfg` bike line (`!` line) is
used at run time, wheelies and stoppies, the rules that knock the rider off, pedalling and the
bunny hop, and where the bike wheel friction differs from the car tyre model. A faithful engine
must reproduce these rules exactly: they decide how a bike feels, when it falls over and when the
rider falls off.

The quad is an automobile with four wheels; it runs the automobile code
([automobile.md](automobile.md)) and only adds the parts in *The quad bike* below.

## Concepts

- **Bike axes.** As for the car ([automobile.md](automobile.md#concepts)): **right**, **forward**,
  **up** are the unit vectors of the bike's matrix. *forward*.z is the sine of the pitch (nose up >
  0); *right*.z is the sine of the roll (right side up > 0).
- **Units.** Distances in metres, time in steps of 1/50 s, *t* = the time step of the frame
  ([core/timer.md](../core/timer.md)). Speeds are metres per step.
- **Kinds.** A motorbike is vehicle type "bike" with subtype "bike". A bicycle is the same vehicle
  type with subtype "BMX": the models `bmx`, `bike` and `mtbike`. The quad (`quad`) is an
  automobile with subtype "quad". All three use a bike record of the handling file (handling ID
  minus 162, [formats/handling.md](../formats/handling.md#data-bike-lines--v)).
- **The body stays upright.** The physics body of a bike does not roll into a curve. Two things
  make it look and behave like a leaning bike:
  1. a **balance torque** that each step turns the body so that its right vector is level with
     the ground (it keeps the bike up on its two wheels);
  2. a **lean angle** that only the drawing, the rider animations and a few forces use. The
     chassis, rider and wheels are drawn rotated by the lean angle about the forward axis.
- **Lean target and lean angle.** The control step computes a lean target (radians) from the
  sideways acceleration the wheels give, smooths it, and copies it into the lean angle. Some
  later steps (wheelie steering, bicycle pedalling sway) add to the lean angle only.
- **Steer angle and fork angle.** The *steer angle* is the rider's request (radians, ±steering
  lock). The *fork angle* is the angle by which the front wheel really turns. At speed the fork
  angle is much smaller than the steer angle (*Front wheel angle* below).
- **Lean input** (−1 … 1): the second stick axis ("steer up/down", [core/input.md](../core/input.md)).
  Negative = lean back, positive = lean forward.
- **Suspension lines.** Four lines, two per wheel: lines 0 and 1 belong to the front wheel,
  lines 2 and 3 to the rear wheel. The two lines of a wheel stand 0.25 × wheel size ahead of and
  behind the wheel centre, so the wheel finds the ground on a slope or a kerb edge.
- **Contact timer** per line: 4.0 while the line touches, counts down by *t* after it leaves the
  ground, never below 0. A wheel "touches" while one of its two timers is above 0.
- **Rider skill** *k* (0 … 1): for a player rider, the bike skill statistic (an integer stat) /
  1000, at most 1. For another ped: 1 if a mission created the ped, else 0. **[D]**
- **Stat factors** (player only, *k* as above): **S11** = 1 + 0.5 × *k* (lean force),
  **S12** = 1 + 0.3 × *k* (wheelie and stoppie hold), **S13** = 1 + 0.25 × *k* (pitch damping).
  **[D]**
- **Rider knock-off setting** (a two-bit property of each ped, set by scripts and the ped's
  creator): *normal*, *never* (never knocked off), *no skill reduction*, *easily* (also falls off at
  smaller impacts). **[D]**
- **Rider collision state** (0, 1, 2): whether the rider's own body is tested in the bike's
  collision step (*Collision step*). **[D]**
- **Bike state bits** (per bike) **[D]**:
  - **stand**: the bike stands parked on its side stand. Car generators, garages, scripts, a cheat
    and a ped that leaves a bike at a speed below 0.1 per axis set it.
  - **held**: a ped holds the bike upright while it gets on or picks a fallen bike up (set by the
    get-on tasks, [ai/tasks-vehicle.md](../ai/tasks-vehicle.md)).
  - **script flag**: set and cleared by a script command; it keeps non-player riders on the bike
    in water.
  - **pushed**: a player in a wheelie or stoppie hold (used by statistics and audio).
  - **burning**: the fire timer runs (*Fire*).
  - **air push**: set in the step in which the rider's "lean forward" animation pushes the bike
    (*Control step*, step 11).

## Data

### Per bike **[D]**

| Item | Initial | Meaning |
|---|---|---|
| Lean target, lean angle | 0 | Radians, *Concepts* |
| Fork angle | 0 | Radians; angle of the forks and the front wheel |
| Steer angle | 0 | Radians; the request |
| Gas, brake | 0 | −1 … 1 / 0 … 1 (*Rider input*) |
| Burnout factor | 1.0 | 0 … 1; lowers the rear grip in a burnout |
| Grip factor | 1.0 | Multiplies all bike grip; nothing in the game changes it **[?]** |
| Line fraction, previous fraction, contact timer (4 lines) | 1.0, 1.0, 0 | As for the car |
| Wheel rotation, wheel spin, wheel state, burst status (2 wheels) | 0 | State 0 normal, 1 spinning, 2 skidding, 3 locked |
| Ground normal | (0, 0, 1) | Average contact normal of the touching lines |
| Rest counter | 0 | Frames in a row the bike was almost still |
| Fire timer | 0 | ms |
| Number of touching lines, rear-wheel touch (this and previous frame) | 0 | |
| Rider anim lean left/right, rider anim pitch | 0 | −1 … 1, smoothed |
| Bicycle only: jump charge, pedalling level, sway lean, crank angle, pedal angles, free-wheel flag | 0 | *Bicycles* |

### Fixed constants **[V]** (values read in the exe)

| Value | Use |
|---|---|
| (0.9995, 0.9, 0.95) | Pitch / roll / (unused) angular damping base |
| 0.004 | Bike grip scale (0.0004 × 10) |
| 0.97, 0.95 | Lean smoothing on the stand / without a rider, per step |
| 15° (0.2617994 rad) | Stand lean |
| 20° (0.34906587 rad) | Stand fork angle |
| 0.4363323 rad (25°) and 0.0087266462 rad (0.5°) per step | Steer drift of a bike without a rider |
| 0.0007 | Burnout turn |
| 0.07, 0.1 | Balance torque with / without a rider |
| 250, 5000 ms | Health at which a bike starts to burn, burn time to explosion |

### Use of the bike line values (`!` lines)

| Value (column of [formats/handling.md](../formats/handling.md#data-bike-lines--v)) | Used in |
|---|---|
| Lean forward / back: centre-of-mass shift | The centre of mass moves along *forward* by shift × lean input (*Lean torque*) **[D]** |
| Lean forward / back: force | Pitch torque from leaning (*Lean torque*) **[D]** |
| Maximum lean (sine) | Clamp of the sideways acceleration that sets the lean (*Lean*) **[V]** |
| Lean angle at full animation (radians) | Lean angle that gives the full lean animation (*Rider animation*) **[D]**; quad: lean target scale **[D]** |
| Desired lean | Smoothing base of the lean, per step (pow(desired lean, *t*)) **[V]** |
| Speed steer | How fast the fork angle falls with speed (*Front wheel angle*) **[V]** |
| Slip steer | Extra factor on loose and sand ground **[V]** |
| Centre-of-mass z without a rider | Centre-of-mass height while no one rides (*Control step*, step 4) **[V]** |
| Wheelie angle, stoppie angle (sines) | Target pitch of the wheelie and stoppie hold, pitch damping **[V]** |
| Wheelie steer | Steering and sideways push in a wheelie **[V]** |
| Wheelie / stoppie stability multiplier | Strength of the wheelie / stoppie hold **[V]** |

The car-line values of a bike are used as for a car where this page does not say otherwise:
mass, turn mass, drag (air resistance), traction multiplier, traction loss, traction bias, brake
deceleration and bias, steering lock, suspension values, collision damage multiplier, transmission
([engine-transmission.md](engine-transmission.md)). The bike's starting centre of mass is
(handling x, handling y, 0.1) **[D]**; the air resistance is drag × 0.5 / 1000 when drag > 0.01,
else drag itself **[D]**.

### Bike lines of the game's `handling.cfg` **[O]**

| Name | Fwd COM | Fwd force | Back COM | Back force | Max lean ° | Full-anim lean ° | Des. lean | Speed steer | Slip steer | No-rider COM z | Wheelie ° | Stoppie ° | Wheelie steer | Wheelie stab. | Stoppie stab. |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| BIKE | 0.35 | 0.15 | 0.34 | 0.10 | 45 | 38 | 0.93 | 0.70 | 0.5 | 0.1 | 35 | −40 | −0.009 | 0.7 | 0.6 |
| MOPED | 0.35 | 0.25 | 0.25 | 0.04 | 35 | 25 | 0.90 | 0.75 | 0.8 | 0.1 | 35 | −45 | −0.010 | 0.7 | 0.5 |
| DIRTBIKE | 0.40 | 0.40 | 0.30 | 0.08 | 48 | 43 | 0.92 | 0.60 | 1.0 | 0.1 | 45 | −35 | −0.010 | 0.5 | 0.5 |
| FCR900 | 0.33 | 0.15 | 0.28 | 0.15 | 45 | 38 | 0.93 | 0.70 | 0.5 | 0.1 | 35 | −40 | −0.009 | 0.7 | 0.6 |
| NRG500 | 0.25 | 0.10 | 0.30 | 0.10 | 55 | 38 | 0.95 | 0.60 | 0.5 | 0.1 | 30 | −35 | −0.012 | 0.7 | 0.6 |
| HPV1000 | 0.25 | 0.08 | 0.25 | 0.08 | 40 | 30 | 0.93 | 0.65 | 0.5 | 0.1 | 35 | −40 | −0.009 | 0.5 | 0.5 |
| BF400 | 0.35 | 0.10 | 0.35 | 0.10 | 40 | 30 | 0.92 | 0.65 | 0.6 | 0.1 | 40 | −40 | −0.013 | 0.6 | 0.5 |
| WAYFARER | 0.10 | 0.05 | 0.20 | 0.05 | 30 | 25 | 0.945 | 1.20 | 0.7 | 0.1 | 33 | −55 | −0.006 | 0.4 | 0.3 |
| QUADBIKE | 0.14 | 0.04 | 0.14 | 0.08 | 48 | 43 | 0.88 | 0.60 | 1.0 | 0.1 | 45 | −35 | −0.007 | 1.0 | 0.5 |
| BMX | 0.35 | 0.50 | 0.30 | 0.09 | 48 | 43 | 0.92 | 0.60 | 1.0 | 0.1 | 45 | −35 | −0.007 | 1.0 | 0.5 |
| CHOPPERB | 0.35 | 0.50 | 0.30 | 0.09 | 40 | 30 | 0.92 | 0.60 | 1.0 | 0.1 | 45 | −35 | −0.007 | 0.6 | 0.5 |
| MTB | 0.35 | 0.30 | 0.25 | 0.08 | 48 | 43 | 0.92 | 0.60 | 1.0 | 0.1 | 35 | −35 | −0.015 | 0.6 | 0.5 |
| FREEWAY | 0.10 | 0.05 | 0.30 | 0.062 | 30 | 25 | 0.945 | 1.20 | 0.7 | 0.1 | 33 | −55 | −0.006 | 0.5 | 0.3 |

All stoppie angles are negative (nose down) and all wheelie-steer values are negative.

### Rider animations **[D]**

Bike animation groups ([formats/anim-config.md](../formats/anim-config.md)): motorbikes use the
model's group when it is one of the five motorbike groups, else the first one; bicycles one of the
three bicycle groups, else the first one; the quad has its own group. Animations used (in each
group): still, lean left, lean right, lean back, lean forward, reverse push, three drive-by
animations; bicycles also: bunny hop, pedal, sprint.

## Behaviour

### Rider input (player) **[D]**

Each frame for a player-ridden motorbike, before the control step (pad = the rider's pad;
*v*f = forward speed = move speed · *forward*):

1. Handbrake = "exit vehicle" pressed ? on : the handbrake button.
2. **Mouse steering** only when the mouse-steering option is on and the control method allows
   it: if the mouse moved (x or y ≠ 0), or the steer value ≠ 0 and the last input source was the
   mouse and neither stick is used: the source is the mouse. Unless "vehicle mouse look" is held:
   steer −= mouse x × 0.0035, lean −= mouse y × 0.0035. If |steer| < 0.35 or mouse look is held,
   steer × pow(0.98, *t*); the same for lean (|lean| < 0.35). Go to step 4. If neither stick is
   used and the source was the mouse: go to step 4 unchanged. Else the source becomes the pad.
3. **Stick**: steer += (−stick x / 128 − steer) × 0.2 × *t*; lean += (−stick y / 128 − lean) × 0.2
   × *t*.
4. Clamp steer and lean to [−1, 1].
5. Pedals: *p* = (accelerate − brake) / 255.
   - |*v*f| < 0.01: if accelerate > 150 and brake > 150 and not a bicycle: **burnout**: gas =
     accelerate / 255, brake = brake / 255, the burnout request is set. Else gas = *p*, brake = 0.
   - Moving, and *p* is against the motion (*v*f < 0 and *p* ≥ 0, or *v*f ≥ 0 and *p* < 0):
     gas = 0, brake = |*p*|.
   - Else gas = *p*, brake = 0.
6. Steer angle = steering lock (degrees) × π/180 × steer × |steer| (squared, sign kept). Not while
   a vehicle recording drives the bike without car AI.
7. **Test drive flag** (a vehicle flag set by scripts): gas = 1 while (game time in ms AND 0x3c00)
   < 0x3000; brake = 0 while ((time >> 10) + 6) AND 15 < 12; handbrake off; steer angle += 0.08
   when time AND 0x800, else −= 0.03.
8. While the player's controls are disabled (and the game is not in the state that lets them
   drive): handbrake on, brake 1, gas 0, and if |move speed| > 0.28 it is scaled down to 0.28.

The quad's inputs are the automobile's ([controls.md](controls.md)) plus the lean input of steps
2–4 (and lean = 0 while controls are disabled).

### Lean torque from the rider (pitch control) **[D]**

For a player rider, after the inputs (motorbike; bicycle differences in *Bicycles*), with
*L* = lean input, *m*t = turn mass, *s* = min(|move speed|, 0.1):

- **Lean back** (*L* < 0): centre of mass *y* = lean-back COM shift × *L* + handling COM *y*. If
  (brake = 0 and no handbrake) or no line touches:
  *f* = (max(*s*/0.1, gas) × 0.5 + gas × 0.5) × *m*t × *L* × lean-back force × *s* × S11.
- **Lean forward** (*L* ≥ 0): centre of mass *y* = lean-forward COM shift × *L* + handling COM
  *y*. If brake < 0 **(original bug: brake is never negative, so this only works in the air)** or
  no line touches: the same with the brake in place of gas and the lean-forward force.
- Turn impulse −*f* × *t* along *up*, applied at *forward* + centre of mass (the centre of mass is
  not rotated into world axes here).

Leaning back lifts the front, leaning forward lowers it.

### Control step (motorbikes and bicycles) **[V]**

Runs once per frame for each bike, after the rider input. "Rider" below means the AI step said a
rider controls the bike (player, replay, physics AI, abandoned bike with a rider, the player's bike
while the player controls something else); **"rider or held"** = rider, or the bike is held or on
the stand.

1. Clear: the "a wheel touches an entity" flag, the danger-scan flag, the lean-matrix flag, the
   burnout request and the air-push bit. In replay playback, stop here.
2. Rider collision state: if the driver is a player (or passenger 0 is a player): state 0 → 1,
   1 → 2, 2 stays. Otherwise 0.
3. Run the AI step (*Other controllers*). A bike with status "simple" stops here.
4. Stand: if on the stand and (|*right*.z| > 0.35 or |*forward*.z| > 0.5), clear the stand bit.
   Without rider and not held and not on the stand: centre of mass = (handling x, handling y,
   no-rider COM z).
5. **Pitch and roll damping**, only "rider or held": *a* = turn speed in local axes. *d* =
   (0.9995, 0.9), *c* = 1.
   - Player (status 0) only:
     - if both front lines have no contact (fraction ≥ 1): *c* = 100; *g* = S13 × 0.2; if a rear
       line has contact (fraction < 1) and *forward*.z > 0: *d*.x −= min(0.05, *g* × |wheelie
       angle − *forward*.z|), else *d*.x = 0.98;
     - else, if both rear contact timers are ≤ 0: *c* = 100; if *forward*.z < 0: *d*.x =
       (min(S13 × 0.075, S13 × 0.25 × |stoppie angle − *forward*.z|) + 0.9) × *d*.x.
   - *d*.x ×= 1 / (*a*.x² × *c* + 1); *d*.y ×= 1 / (1000 × *a*.y² + 1); both raised to the power
     *t*. Turn impulse *m*t × (−*up* × (*a*.y × *d*.y − *a*.y)) at (centre of mass + *right*);
     turn impulse *m*t × (*up* × (*a*.x × *d*.x − *a*.x)) at (centre of mass + *forward*).
   - If not the player, the centre of mass is reset to the handling one.
6. **Rest test** (status abandoned or wrecked, not held, entity not frozen): as for the car
   ([automobile.md](automobile.md)) with thresholds speed 0.003, turn 0.0009, distance 0.005
   (wrecked: 0.006, 0.0015, 0.015); averages (old + new) / 2; "forced" rest when the collision
   step did not run, the move speed is exactly 0 and the previous fraction of line 3 is not 1
   **(original bug: the test reads line 3 four times instead of the four lines)**; after more than
   10 frames (or forced) the bike rests (counter held at 10) and its speeds are zeroed.
7. A line that touches an entity sets the "touches an entity" flag; if the world asks for a second
   collision pass and that entity has the "needs second pass" flag, the bike is marked for a second
   pass and the step ends. Any wheel contact cancels the rest and the counter.
8. Damage from this frame's collision: [*Collision damage*](#collision-damage-d) (impulse 0).
   "Side push" = (the collision impulse > 0 and |last impact velocity · *right*| > 0.5 and |move
   speed|² < 0.1) or held.
9. **Resting**: skip the physics; clear the collision-step bits; on the stand: fork angle +=
   *t* × 1° while < 20°, *w* = pow(0.97, *t*), lean target = *w* × lean target − (asin(*right*.z)
   + 15°) × (1 − *w*), lean angle = lean target. Go to step 21.
10. Not resting: if the collision step did not run, run the bike's collision check now. Without
    rider and not held and not on the stand: the steer angle drifts toward the low side: if
    *right*.z < 0 and steer angle > −25°: −0.5° × *t*; if *right*.z ≥ 0 and steer angle < 25°:
    +0.5° × *t*.
11. Air push: for the player with a rider anim "lean forward" playing (blend > 0.5, time 0.06 …
    0.14): air resistance × 0.85 in a zone with the "extra air resistance" attribute, else × 0.6,
    for this step; if gas > 0.5 and *v*f > 0.25: move impulse mass × 0.2 × 0.008 × *t* along
    *forward*; air-push bit set.
12. The general rigid-body step ([physics/rigid-body.md](../physics/rigid-body.md)); air
    resistance restored; buoyancy ([*Water*](#falling-off-d)); a rider that just entered water gets
    their breath reset.
13. Line fractions become extensions and the spring, damping and contact speeds are computed as
    for the car ([suspension-and-wheels.md](suspension-and-wheels.md)), with: suspension bias for
    lines 0, 1 and 1 − bias for lines 2, 3; the spring of a line whose contact normal has z ≤ 0.35
    is the plain spring, else the slope spring; the damping axis of a wheel uses the normal of a
    touching line of the same wheel when its z > 0.35. Skid marks: front wheel from lines 0/1,
    rear from 2/3; a sandy surface sets "more skid marks".
14. *v*f = move speed · *forward*. Drive = the transmission's acceleration for gas, gear and *v*f
    with the number of touching rear lines ([engine-transmission.md](engine-transmission.md)) /
    the velocity frequency. Brake = brake deceleration × brake × *t*.
    "Neutral" = not the player, not remote-controlled, and the handling flag NPC_NEUTRAL_HANDL.
    Front brake share = neutral ? 1 : 2 × brake bias; rear = neutral ? 1 : 2 × (1 − brake bias);
    front grip share = neutral ? 1 : 2 × traction bias; rear = neutral ? 1 : 2 − front share.
15. Contact timers: a touching line: 4.0; else max(0, timer − *t*). Lines with timer > 0 are
    counted and their normals summed; rear lines set "rear touches". Ground normal = sum / count
    (negated if its dot with *up* < −0.5), or (0, 0, 1) when none.
16. Axle points (relative to the bike): front = rotate(0, line 0 start *y*, line 0 start *z* −
    min-fraction-front × spring length 0 − 0.5 × front wheel size), with min-fraction-front = the
    smaller of lines 0 and 1; rear = rotate(0, line 3 start *y*, line 2 start *z* − (smaller of
    lines 2, 3) × spring length 2 − 0.5 × rear wheel size).
17. Grip *G* = grip factor × 0.004 × traction multiplier × 0.25.
18. [Front wheel angle](#front-wheel-angle-v), then [wheel forces](#wheel-forces-d) (front then
    rear, or rear first with PROC_REARWHEEL_1ST, which no game bike has **[O]**).
19. Burnout factor: burnout request and rear wheel state "spinning": −0.002 × *t*, at least 0;
    else if < 1: +0.005 × *t*.
20. [Lean](#lean-v), then wheel states (rear "spinning" with gas < 0 becomes normal); player:
    horn and siren; others: horn timer counts down.
21. [Fire](#fire-v), a pending explosion, pad shake ([*Pad shake*](#pad-shake-v)), clear the
    collision-step bits, scan for peds in the way. Stop: if the entity is stuck on two flags
    ("frozen in place"), all speeds 0; else if not resting and (gas = 0 or wrecked) and each move
    speed component < 0.005 and not just hit by the player: move speed 0 and turn speed z 0.
22. **Balance torque** (rider or held or on the stand): *c* = clamp(ground normal · *right*, −1,
    1); turn impulse *t* × *c* × −0.07 × *m*t × *up* at (centre of mass + *right*) with a rider
    (which also clears the stand bit), or with −0.1 without.
23. [Wheelie, then stoppie](#wheelies-and-stoppies-v), player only.

### Front wheel angle **[V]**

- Not the player, on the stand and not held: fork angle += 1.5° × *t* while < 20°.
- Else, |move x| < 0.01 and |move y| < 0.01 and steer angle = 0: fork angle × pow(0.96, *t*).
- Else: *q* = 1. Player, *v*f > 0.01 and a front line timer > 0: *q* = speed steer × 4 × *G* ×
  (adhesion of tyre on surface type 1 (tarmac)); if the rear contact surface is in the LOOSE or
  SAND adhesion group: *q* ×= slip steer; *q* = asin(min(1, *q* / *v*f²)) / (steering lock in
  radians); if steer angle and lean angle have the same sign (both < 0 or both > 0): *q* × 2;
  *q* = min(*q*, 1). Fork angle = steer angle × *q*.

So the player's front wheel turns at most by the angle whose sine is the grip over the forward
speed squared: at speed the forks barely move (derived, not measured).

### Wheel forces **[D]**

For each wheel with a timer > 0 (front: lines 0/1, rear: lines 2/3):

1. Front direction: (−sin(fork angle), cos(fork angle), 0) rotated to world, projected on the plane
   of the contact normal of the front line with the smaller fraction, normalised. Rear: *forward*
   projected the same way. Side = direction × normal, normalised; z set to 0 when "side push".
2. Rear only: handbrake: rear brake = 20000 and burnout factor = 1. Else with the burnout request:
   rear brake 0, rear grip 0, and a turn impulse (see *Fidelity notes*) from steer × *m*t ×
   −0.0007; else if burnout factor < 1 and gas > 0.75: rear grip × burnout factor and the same turn
   impulse with (1 − burnout factor) × steer × *m*t × −0.0007.
3. Grip *A* = tyre adhesion (surface of the line, [tyres.md](tyres.md)) × *G*; side grip 1, but
   while the bike slides after braking: 0.9 on HARD and LOOSE ground, 0.7 on ROAD; player: × wet
   factor; burst tyre: front × 0.4.
4. Bike wheel friction (below) with *n* = 2 contact lines' share: front drive 0, front brake =
   brake × front brake share, grip *A* × front grip share; rear drive = drive, brake × rear share,
   grip × rear share. If the soft-ground step marked the bike "bogged down" (*Soft ground*), a
   front state "spinning" or "skidding" is set back to normal.
5. Wheel in the air: front: spin × 0.95, rotation += spin (no *t*); rear: handbrake: spin 0; drive
   > 0 and spin < 1: spin −= 0.1; drive < 0 and spin > −1: spin += 0.05; rotation += spin × *t*.

**Bike wheel friction** (differs from the car's [per-wheel friction](tyres.md#per-wheel-friction-d)):

1. *v*f = direction · contact speed. Brake ≠ 0: "braking"; else drive ≠ 0: "driving" (and
   "reversing" if drive < 0).
2. If the previous state is not normal, an engine-wide **sticky flag** is set **(original bug: it
   is never cleared, as for cars, see tyres.md)**. State = normal. *A* ×= *t*; with the sticky flag:
   *A* ×= traction loss.
3. Side: *X*s = −(side · speed) / 2 when not 0; a burst tyre (status 1) adds (rand()/32767 × 0.1 −
   0.05) × min(*v*f, 0.12).
4. Driving: *X*f = drive; *X*s clamped to ±*A*. Else if *v*f ≠ 0: *X*f = −*v*f / 2; when not
   braking and |gas| < 0.01 the brake becomes the rolling resistance: bicycle: 0.9 × 0.5 / (mass +
   200), only while −0.05 < *X*f < 0.05; motorbike: 0.9 × 0.6 / (mass + 200). If brake > *A*: state
   **locked** when |*v*f| > 0.005 (*X*f not clamped); else *X*f clamped to ±brake.
5. **Friction circle**: if *X*f² + *X*s² > *A*²: unless locked, state = (driving and *v*f < 0.1) ?
   **spinning** : **skidding**; both × *A* / √(*X*f² + *X*s²) × (sticky ? 1 : traction loss); then
   *X*s × side grip if < 1. Else if side grip < 1: side grip × traction loss (if not sticky); if
   (side grip × *A*)² < *X*f² + *X*s²: *X*s × side grip × *A* / √(…).
6. Force **X** = direction × *X*f + side × *X*s; move impulse mass × **X**; turn impulse as for the
   car, but split: the part along *right* (the wheel's pitch torque about the side axis) is applied
   at the *forward* component of the contact point; the rest, × 2.0, at the contact point minus its
   *right* component, except while braking or reversing on the rear wheel, where the rest is not
   applied.

Compared with the car: no anti-dive, no load factor, the spin/skid threshold is a speed (0.1) not a
force ratio, every wheel cancels half the slip, and the yaw part of the tyre force is doubled.

### Soft ground and burst tyres **[D]**

**Soft ground drag** (player, from the AI step): if a touching line stands on a surface of the
SAND adhesion group ([formats/surface-data.md](../formats/surface-data.md)): *v*h = move speed
without its *up* part; if gas > 0.3: if |*v*h|² < 0.09 the bike is "bogged down" for this step;
*v*h minus its *forward* part; move impulse *v*h × mass × −0.02 × *t*. Stop. Else if a touching
line stands on surface type 178 (`RAILTRACK`): move impulse *v*h × −0.003 × mass × *t*.

**Line fraction changes** (before the springs, and before drawing), per wheel (lines 2*w*, 2*w* + 1),
with *v* = |move speed · *forward*|:

1. Burst status 2 (tyre gone): both fractions = 1 (the wheel never touches).
2. Burst status 1: *r* = (rand() AND 0xffff) / 32768; if (int)(*r* × ((16-bit)(int)(*v* × 40) +
   98)) < 100: both fractions += (line length − spring length) × 0.2 / line length, at most 1 (the
   flat tyre bounces).
3. Else a touching line on `RAILTRACK`: *c* = 1.5 / (wheel size × 0.5), × *v* / 0.3 when *v* > 0.3;
   when the wheel rotation passes a multiple of *c* this step (in its spin direction): both
   fractions −= (line length − spring length) × 0.3 / line length, at least 0.2 (sleeper bumps).
4. Other touching lines on SAND, except the `rhino`: rate 0.25 (0.15 with OFFROAD_ABILITY, 0.1
   with OFFROAD_ABILITY2); strength = max(0.4, 1 − *v* × 0.7 / 0.3 − wetness × 0.7); fraction +=
   (line length − spring length) × rate × strength / line length, at most 1 (the wheel sinks).

### Lean **[V]**

*a*d = the blend of the rider's "still" animation × 10° (0 without a rider). With "side push",
the ground normal is replaced by the vector perpendicular to *forward* in the vertical plane
(normalise(normalise(*forward* × (0,0,1)) × *forward*)).

- No rider, not held: on the stand: *w* = pow(0.97, *t*), lean target = *w* × target − (asin(*right*.z)
  + 15° + *a*d) × (1 − *w*); else target × pow(0.95, *t*).
- Rider or held: lean axis = normalise(*forward* × ground normal). Lateral = 0 while the bike rests
  on another entity; no line touching: steer angle / lock (radians) × −0.5 × 0.008 × *t*; while the
  bike is in the "collided this step" physics state: lateral = lean axis · (speed before the wheel
  forces − the saved speed) and that speed is saved; else lean axis · (speed after − before the wheel
  forces). Lateral /= max(0.01, *t*) × 0.008 (in units of gravity), clamped to ±maximum lean
  (±0.4 × maximum lean with a burst front tyre). *w* = pow(desired lean, *t*); target = *w* × target
  + (1 − *w*) × (asin(lateral) − *a*d).
- Lean angle = lean target.

The lean is the angle at which gravity balances the sideways acceleration of the wheels: tan is
not used, so the lean is asin(sideways g), smoothed by the desired-lean value (derived).

### Wheelies and stoppies **[V]**

Player only (status 0), after the balance torque; *c* = centre of mass in world axes.

- **Wheelie**: both front timers ≤ 0, *forward*.z > 0, a rear timer > 0. *e* = wheelie angle −
  *forward*.z. If *e* > 0.15: *e* = max(0, 0.3 − *e*); else if *e* < −0.08: *e* = min(0, −0.14 −
  *e*). *e* ×= wheelie stability × min(|move|, 0.1) × S12. Turn impulse *t* × 0.5 × *e* × *m*t
  × *up* at *c* + *forward*; turn impulse *t* × 0.5 × fork angle × wheelie steer × *m*t × *right* at
  *c* + *forward*; move impulse |move| × (|move| × 0.01 × *t* × fork angle × wheelie steer × mass)
  × *right*; lean angle += *t* × −0.1 × fork angle. The stoppie test is skipped.
- **Stoppie**: both rear timers ≤ 0, *forward*.z < 0, a front timer > 0. *e* = stoppie angle −
  *forward*.z. If *e* > 0.15: max(0, 0.3 − *e*); else if *e* < −0.15: min(0, −0.3 − *e*). *e* ×=
  stoppie stability × min(|move|, 0.1) × S12. Turn impulse *t* × 0.5 × *e* × *m*t × *up* at *c* +
  *forward*; *d* = 0.05 × *m*t × *t* × (move · *right*); turn impulse −*d* × *right* at
  −normalise((0,0,1) × *right*) (not offset by *c*).

The hold pushes the pitch toward the wheelie angle while it is within 0.15 of it, and fades to
nothing at 0.3 past it (derived, not measured). Leaning back (or forward) is what lifts the wheel.

### Pad shake **[V]**

Per line: *Δ* = previous fraction − fraction. Impact = the largest *Δ* of lines 0 and 2 with *Δ* > 0.3
and |move|² > 0.04, for status player or physics AI. Roughness = the largest surface roughness ×
0.1 of the touching lines (player only). Then previous fraction = fraction, fraction = 1. If (time in
ms AND 0x7ff) > 800: impact = 0 when roughness ≥ 0.29, and roughness = 0. If the player and
|move|² > 0.01 and impact or roughness > 0: impact: frequency min(250, impact × 200 × |move| ×
2000 / mass + 100), duration (16-bit) *t* × 20000 / frequency; else min(150, roughness × 200 ×
|move| × 2000 / mass + 40), duration *t* × 5000 / frequency. Shake pad 0.

### Fire **[V]**

When health < 250 and not wrecked: a motorbike (not a bicycle) without a fire effect gets the
`fire_bike` effect at its engine dummy, and a "vehicle on fire" event
([ai/events.md](../ai/events.md)). Fire timer += (ms of this step); above 5000 ms the bike blows up
(credited to the entity that set it on fire). Health ≥ 250 or wrecked: timer 0, effect stopped.
Bicycles burn without the effect and also explode after 5 s (derived).

### Collision damage **[D]**

Runs from the control step with this frame's strongest collision, only if the impulse is ≥ 1 and the
bike can be damaged:

1. *I* = collision impulse, × 0.5 for the player when the player's (bike skill) percentage stat is
   100. *I* > 20 clears the stand bit.
2. **Knock-off check** with the unhalved impulse ([*Falling off*](#falling-off-d)).
3. Hit a vehicle: damage type "collision", damager = that vehicle. Stop if the bike is
   collision-proof, or it hit a building with (impact velocity · *up*) > 0.6.
4. *I* > 25 and not wrecked: a wanted-level rule for hitting the player's vehicle (as cars);
   damage = (*I* − 25) × collision damage multiplier; if > 0: if damage > 5 and the bike hit a
   vehicle with a driver (not a mission vehicle hit by the player's bike), the rider says the
   "crash" line; damage: player's bike: / 6 with the "strong" vehicle flag, else × 0.5; others: / 12
   with the flag; hit by the player's vehicle: / 1.5; else × 0.25. Health −= damage, stopping at 1
   when it crosses 1.
5. Health < 250 and not burning: fire timer 0, burning, fire damager = the hit entity.

### Falling off **[D]**

The rider (and passenger 0) leave the bike through a "knocked off bike" event
([ai/events.md](../ai/events.md)) that carries a damage type and a direction; the ped reacts as on
[peds/ped.md](../peds/ped.md).

**Impact knock-off** (motorbikes, bicycles and quads; inputs: impulse *I*, impact direction
**d**):

1. *x* = *I* × 800 / mass. Player: *x* × 0.75, and with a rider × (1 − *k* × 0.5). Not the player:
   with a rider whose setting is not "no skill reduction": × (1 − *k* × 0.6).
2. Nothing unless the rider is in the "driving" state and *x* > 10; nothing if the rider's first
   task is the drive-by aim task and the rider is not a ped of type 6.
3. Factors: if |*forward* · **d**| > 0.85: *z* = **d**.z, 0 if < 0.85; *f*a = 7 × *z*² + 0.6;
   else *f*a = 0.6. Back = 1.5. Upside down (*up*.z < 0): *f*a = 5. Front = 0.05. Model `sanchez`
   or a quad: *f*a × 0.65, front = 0.0375, and a quad (not `sanchez`): back = 3. With a rider and
   *forward* · **d** > 0: *f*a × (1 − *k* × 0.6).
4. *x* ×= |*right* · **d**| × 0.45 + |*forward* · **d**| × *f*a + max(0, *up* · **d**) × front −
   min(0, *up* · **d**) × back.
5. A player rider in a zone with the "no fall-off" attribute: never. Else knocked off when *x* > 75,
   or when *x* > 20 for a rider with the setting "easily".
6. Never if the rider's or passenger 0's setting is "never".
7. Event to the rider: damage type "collision", strength *x* × 0.05, direction = the quadrant of
   (−**d**.x, −**d**.y) seen from the rider; passenger 0 gets the same with the rider's quadrant.

**Spin**: during the rider animation step: if |turn speed|² > ((*k* + 1) × 0.3)²: event with damage
type "fall" (direction 2) to the rider and passenger 0.

**Rolling backwards**: if *v*f < 0 and *v*f < (*k* + 1) × 3.5 (× 2 for the quad) × maximum reverse
speed (handling) **[?]** (the sign of this comparison), and a line touches or (upside down, *up*.z <
−0.5, and the last collision < 100 ms ago): the same "fall" event.

**Burst front tyre**: when a tyre bursts on a bike with a rider and that wheel touches, at speed >
0.3 (player: > 0.55): front tyre: "collision" event to the rider and passenger 0; rear tyre: no
event, turn impulse 0.04 × *m*t × *right* at *forward*. A burst also gives a random push in
±0.02 × mass along *right* and ±0.02 × *m*t turn when requested. Tyres burst only on bikes whose
"tyres can burst" flag allows it.

**Water**: when the bike floats with submerged ratio > 0.8 (or > 0.4 with one line in the air):
each occupant (except non-player riders while the script flag is set): player breath; then the
"water" event with strength = mass. **[?]** whether a drowning branch for non-players can run.

**Bicycles only**: an explosion near a bicycle knocks its rider off ("explosion" damage type,
[weapons/explosions.md](../weapons/explosions.md)).

**Quad in water**: when all four wheel extensions are 1 while in water, the occupants get the water
event (automobile code).

### Rider animation **[D]**

Each frame for the rider (motorbike, bicycle, quad):

1. Spin and reverse fall-off (above).
2. Standing (|*v*f| < 0.02, no drive-by): blend in "still" at 2.0. Reversing with gas < 0 and
   *v*f slower than 1.5 × maximum reverse speed: "reverse push" at 4.0; player reversing: pitch
   target −1.
3. Lean side: *s* = clamp(lean angle / full-anim lean, −1, 1) (0 with pitch target −1); anim lean =
   *s* × (1 − *w*) + anim lean × *w*, *w* = pow(0.86, *t*).
4. Pitch target (player without passenger): lean input; in a wheelie with (wheelie angle −
   *forward*.z) < 0.15: at least 0.25; else braking (> 0.5, *v*f > 0.01): at least 0.1; else gas >
   0.5, target ≤ 0 and *v*f < maximum speed × 0.3: at most −0.3. If |*s*| > 0.3: target × max(0,
   1 − (|*s*| − 0.3) / 0.26). The "pushed" bit is set in a wheelie when wheelie angle × 0.5 >
   (wheelie angle − *forward*.z), in a stoppie when stoppie angle × 0.6 < (stoppie angle −
   *forward*.z).
5. Anim pitch = (1 − *w*) × target + *w* × pitch, *w* = pow(0.89, *t*) (player; else 0). Blend:
   |anim lean| > 0.56 (or not the player): lean only; |anim pitch| > 0.56: pitch only; else the two
   normalised. Anim times = total × |value|.
6. *v*f > 0.3: one rider bone frame is rotated about x and about y by two random angles, each
   uniform in [−6 × *v*f, 6 × *v*f] **degrees** (a shake at speed).

### Suspension lines and collision step **[D]**

- **Set-up**: line *i* belongs to wheel *i* / 2. On the first build the start of a line is the
  wheel frame position (relative to the root) moved along *y* by +0.25 × wheel size (even lines)
  or −0.25 × wheel size (odd lines); start z += suspension upper limit; end z = start z + (lower −
  upper limit) − wheel size × 0.5; spring length = upper − lower limit; line length = start z − end
  z. Ride height = front wheel size × 0.5 + (1 − 1 / (suspension force × 4)) × spring length 0 −
  line 0 start z. The collision box bottom is lowered to line 0's end if lower. With the
  FORCE_GROUND_CLEARANCE model flag (first set-up): clearance = 0.25 − ride height; each collision
  sphere whose bottom is below the clearance: if its radius > 0.4 it shrinks to max(0.4, centre z −
  clearance); its centre z = radius + clearance.
- **Collision step**: as for the car, the four lines are tested with the body; a line keeps a hit
  only when its new fraction is < 1 and below the fraction found so far. If the rider collision
  state is not 0, the rider's own collision model, placed at the bike's seat dummy, is also tested
  against the other entity: in state 1 any hit sets the state to 0 (the rider starts inside
  something, so it is ignored); in state 2 the hits are added to the bike's (up to 31).
- **Place on road**: vertical probes from z + 5 to z − 5 at the front and rear ends of the
  collision box; pitch = atan((front z − rear z) / length); right vector level; position = the
  midpoint at ride height.

### Drawing **[D]**

- Lean matrix (once per frame): the bike matrix × rotate about x by −0.05 × |lean| × rotate about
  y by lean; position += *up* × collision-box min z × (1 − cos lean).
- Wheel heights: per wheel *e*w = 1 − spring / line length; *f* = (smaller fraction of its two lines
  − *e*w) / (1 − *e*w); target = line start z − spring × *f*; height += (target − height) × 0.75.
- Front wheel spin while a front timer > 0: −(steered direction · front axle speed) / radius
  (steered by the **steer** angle, not the fork angle); rear: the car rule with the rear state.
- Forks: rotated by −fork angle about the steering axis (the model's bike steer angle from
  [formats/vehicle-config.md](../formats/vehicle-config.md)); swing arm pitched by −asin((rear
  height − rest height) / swing-arm length); a burst wheel wobbles (front 0.05, rear 0.07 × sin of
  its rotation).
- Wheel effects (dust, splash) at the contact point moved by collision min z × 0.8 × sin(lean)
  along *right*. Exhaust only below 130 km/h.

### Other controllers (AI step) **[D]**

- Player: as above; while the player ped is getting on or off, inputs are not read.
- Physics AI (status 3, and 12): AI driving; an immobilised bike: handbrake, gas 0, brake 1.
- Simple (status 2): moves on its path without physics; contact count 2; wheels spin from the
  forward speed.
- Abandoned: handbrake when |move|² < 0.01 or on the stand; with a rider (or immobilised) and not
  on the stand it still counts as ridden.
- Wrecked: handbrake, brake 0.05, steer and gas 0.

### Bicycles **[D]**

Bicycles (`bmx`, `bike`, `mtbike`) run all of the above, with:

- **No burnout**, no fire effect, a rolling resistance of 0.9 × 0.5 / (mass + 200) only near
  standstill, the bicycle animations.
- **Lean torque**: no S11; lean back *f* = (gas × 0.5 + 0.5) × *L* × *m*t × lean-back force × *s*;
  lean forward *f* = *m*t × *L* × lean-forward force × *s* (same brake < 0 bug).
- **Air control**: with all four lines free: *r* = turn speed · *up*; if (*r* < 0.04 and stick x <
  0) or (*r* > −0.04 and stick x > 0): turn impulse stick x / 128 × *t* × 0.002 × *m*t × *right* at
  *forward*.
- **Pedalling level** (player): sprint button strength > 1.2 (or > 1.0 while the sprint animation
  plays): sprinting, level = the player's run value. Else the level comes from the "accelerate"
  tapping: on a new press 4.9, else −0.4 per frame down to 0. Above 5 and with the rear wheel on
  the ground: *s* = clamp((2.4 − *v*f / maximum speed) × 1.5, 0, 2) × S5 (player, a stat factor
  **[?]**); move impulse *s* × 0.3 × mass × 0.008 × *t* along *forward*. AI bicycles lose 0.02 or
  0.01 × *t* per step.
- **Free wheel**: no gas while braking animations play; free-wheel sound when coasting.
- **Bunny hop** (player): the jump button starts a charge (+*t* per frame, max 25) and the bunny hop
  animation at 8.0, its time = charge × 0.2 / 25. On release the animation plays from there
  (speed 1.5). When it ends and a front and a rear line timer are > 0: *h* = (min(1, charge / 25) +
  1) × S6 (a stat factor **[?]**), × 5 with the "mega jump" cheat; move impulse *h* × 0.06 × mass
  along *up*; turn impulse *h* × 0.01 × *m*t along *up* at *forward* (the front rises first).
- **Sway**: sprinting: sway lean = blend × 0.3 (`mtbike` 0.087) × sin(2π × time / total + π/2);
  pedalling: lean angle += blend × 0.07 (`mtbike` 0.02) × sin(2π × time / total + *φ*); else
  sway × 0.95. *φ* is a value that is never written in the exe, so 0 **[?]**.
- **Crank**: follows the pedal animation; the pedal speed is *v*f × 3 (limit 2.5), `mtbike`
  *v*f × 5 / (gear × maximum speed − 0.25) (limit 2.0).

### The quad bike **[D]**

The quad is an automobile ([automobile.md](automobile.md)) with the bike record of its handling ID
and these additions:

1. **Pitch damping** (player): *c* = 0.5, *d* = (0.995, 0.995). If both front extensions are 1:
   *c* = 0.995; if a rear wheel touches and *forward*.z > 0: *d*.x −= min(0.07, |wheelie angle −
   *forward*.z| × 0.25). Else if both rear contact timers are **exactly 1.0**: *c* = 0.995; if
   *forward*.z < 0: *d*.x = (min(0.1, |stoppie angle − *forward*.z| × 0.3) + 0.9) × *d*.x. Then
   as step 5 of the bike (with *a*.y² × 1, not × 1000).
2. **Lean torque**: the bike record's COM-shift values are used as pitch-rate limits; in the air
   *f* = *m*t × *L* × 0.0015; on the ground with the brake/gas rule of the motorbike.
3. **Air control** with all four wheels free (stick or mouse, limit 1.5): turn impulse *r* × *t* ×
   0.0015 × *m*t along *right*.
4. **Rider lean**: lean = *w* × lean − (full-anim lean × steer angle / lock) × (1 − *w*), *w* =
   pow(desired lean, *t*); the handlebars turn by anim lean × −0.4.
5. The rider can be knocked off by impacts (rule above with the quad factors) and in water.

## Interactions

- [automobile.md](automobile.md), [suspension-and-wheels.md](suspension-and-wheels.md),
  [tyres.md](tyres.md): the shared suspension, spring and tyre adhesion rules.
- [engine-transmission.md](engine-transmission.md): drive acceleration and gears.
- [controls.md](controls.md): the quad's inputs; [core/input.md](../core/input.md): pad queries.
- [damage.md](damage.md): vehicle health and wrecking; [weapons/explosions.md](../weapons/explosions.md).
- [physics/rigid-body.md](../physics/rigid-body.md), [physics/collision.md](../physics/collision.md):
  impulses, the collision step that fills the line fractions.
- [core/entities.md](../core/entities.md): status values, flags.
- [peds/ped.md](../peds/ped.md), [peds/animation.md](../peds/animation.md),
  [ai/events.md](../ai/events.md): the rider, the bike animations, the knock-off event.
- [formats/handling.md](../formats/handling.md): the bike line format.

## Fidelity notes

- **Burnout turn (original bug)**: the burnout and the slow burnout recovery call the turn-impulse
  rule with its two arguments swapped: the "force" is the rear contact point and the "point" is *t* ×
  steer × *m*t × −0.0007 × *right*. Reproduce it as is. **[V]**
- **Air spin without time step (original bug)**: a front wheel in the air adds its spin to the
  rotation without × *t* (the rear-first order, unused, does × *t*). The rear wheel spin in the air
  is not bounded by the drive: −0.1 per step down to < 1, +0.05 up to > −1. **[V]**
- **Rest test** reads line 3 four times (step 6). **[V]**
- **Sticky skid flag** never cleared (bike friction step 2). **[D]**
- **Lean forward torque** needs brake < 0: on the ground it never acts. **[D]**
- **Quad stoppie damping** needs the rear contact timers to be exactly 1.0 (the timer starts at 4.0
  and falls by *t*): it runs only when *t* sums exactly to 3 (e.g. *t* = 1.0). **[D]**
- **Front wheel visual spin** uses the steer angle, not the fork angle. **[D]**
- A static "drive" shared by all bikes carries the previous bike's rear drive into the next bike's
  rear brake test; with the normal front-first order it has no effect. **[V]**
- The bicycle pedalling-sway phase reads a value never written: 0 in practice. **[?]**

## Open questions

- Stat factors S5 and S6 (bicycle pedalling and bunny hop) and the bike skill stat: exact
  formulas and stat IDs ([peds/ped.md](../peds/ped.md) owner).
- The rolling-backwards fall-off comparison sign and the 100 ms collision window.
- The water knock-off branch for non-player riders.
- The rider bone shaken at speed (which bone).
- The vehicle flag that makes the "test drive" input (step 7 of *Rider input*): who sets it.
- Whether the grip factor (1.0) is ever changed.
