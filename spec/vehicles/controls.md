# Vehicle controls

## Purpose

Every four-wheeled vehicle is driven through four values: **steer angle**, **gas pedal**,
**brake pedal** and **handbrake**. This page says how the player's pad and mouse set them, how the
pedals switch between braking and reversing, how the steer angle follows from the steering lock,
how the AI's temporary actions set them, and the horn and siren. What the physics does with them is
on [engine-transmission.md](engine-transmission.md) (gas), [tyres.md](tyres.md) (brake, handbrake,
grip-based steering limit, burnout) and [automobile.md](automobile.md) (pedals for the other
statuses, in-air control).

## Concepts

- **Raw steer** *ρ*: −1 … 1, a smoothed steering input (positive = left). Kept between frames.
- **Steer angle** *δ*: radians, the front wheel angle. Positive turns left.
- **Second steer angle**: rear-wheel angle for handling flag `HB_REARWHEEL_STEER`.
- **Gas pedal** *g*: −1 … 1. Negative = reverse.
- **Brake pedal** *b*: 0 … 1.
- **Handbrake**: a vehicle flag.
- **Pad values** (from [../core/input.md](../core/input.md), *Pad queries*): steer stick
  *S* (−128 … 127, positive = right), accelerate *A* and brake *B* (0 … 255), handbrake, horn.
- **Mouse steering**: the menu option "steer with mouse" ([../core/input.md](../core/input.md)).
- **Status**: the entity status ([../core/entities.md](../core/entities.md)). This page's player
  rules run for status 0 and for the player's remote-controlled car (status 8).

## Data

### Constants **[V]**

| Value | Use |
|---|---|
| 1/128 (0.0078125) | stick to −1 … 1 |
| 0.2 (float 0.20000000298023224) | stick smoothing per time step |
| 0.0035 (float) | mouse x to raw steer |
| 0.7 | raw steer limit below which mouse steering returns to centre |
| 0.975 (float 0.9750000238418579) | return-to-centre factor per time step |
| 255.0 | pedal scale |
| 0.01 | "moving" speed threshold for the pedal rule |
| 0.5, −0.15 | reverse hold rule |
| 150 | burnout threshold on both pedals |
| 0.9 | second steer angle blend |
| 0.05 | "comedy controls" steer offset |
| 0.28 | speed cap with "apply brakes" |

## Behaviour

### Player input to raw steer **[V]**

Run once per frame for the player's car (status 0 with a driver; the control step,
[automobile.md](automobile.md) *Control by status*). Pad = the driver's pad.

1. **Handbrake**: if the driver has no driver ped, or has the "leave car and die" task **[?]**
   (task 814, [../ai/tasks.md](../ai/tasks.md)): handbrake = pad handbrake held. Otherwise, when
   the driver is dying (ped state 63) or runs one of the tasks 823, 825, 809 (getting out, being
   dragged out **[?]**) or the pad's exit-vehicle button is pressed: handbrake on and **force
   brake**. Else handbrake = pad handbrake held.
2. **Steering**, without mouse steering (option off, or the second mouse option off **[?]**):
   *ρ* = *ρ* + (−*S* ÷ 128 − *ρ*) × 0.2 × time step (one float rounding at the end). The mouse-mode
   memory is set to 0.
3. With mouse steering:
   - If the mouse x movement *mx* ≠ 0, or (mode memory = 2, the stick is 0 and *ρ* ≠ 0): mouse mode.
     *ρ* = *ρ* − *mx* × 0.0035 unless the pad's "mouse look in vehicle" word is set; mode memory = 2;
     then, if |*ρ*| < 0.7 or that word is set: *ρ* = *ρ* × 0.975^(time step) (it drifts back to
     the centre; above 0.7 it stays).
   - Else, if the stick is not 0 or the mode memory is not 2: the stick rule of step 2.
   - Else (no mouse, no stick, *ρ* = 0 in mouse mode): unchanged.
4. Clamp *ρ* to −1 … 1.

### Pedals **[V]**

1. *G* = (*A* − *B*) ÷ 255.
2. If *G* = 0 and the driver's current simplest task is 1022 (drive-by / car weapon aiming **[?]**)
   and the camera mode is 55 **[?]**: *G* = (right shoulder 2 − left shoulder 2) ÷ 255 from the raw
   pad state.
3. (A model −2 test, never true: dead code.)
4. Engine off and the vehicle in water: *G* = 0.
5. Forward speed *v* = velocity · forward.
   - **Force brake** (step 1): *b* = 1, *g* = 0.
   - |*v*| ≥ 0.01 and *v* < 0 (rolling backward): if *G* < 0, or (the previous *g* > 0.5 and
     *v* > −0.15): *g* = *G*, *b* = 0. Else *g* = 0, *b* = *G*.
   - |*v*| ≥ 0.01 and *v* ≥ 0 (rolling forward): *G* > 0 → *g* = *G*, *b* = 0; else *g* = 0,
     *b* = −*G*.
   - |*v*| < 0.01 (stopped): if *A* > 150 and *B* > 150: **burnout**: *g* = *A* ÷ 255, *b* = *B* ÷ 255
     and the burnout flag is set ([tyres.md](tyres.md)). Else *g* = *G*, *b* = 0.

   So the brake button brakes while moving forward and reverses once nearly stopped; accelerate
   while rolling back brakes unless already accelerating forward at low reverse speed. Note that
   with *v* < 0 and 0 ≤ *G*, *b* = *G* (accelerate brakes a backward-rolling car) — and *b* can be
   0 when *G* = 0.
6. **Two-player leash**: if *g* > 0 and the car has a driver, a two-player check with the forward
   direction; if *g* < 0, with the backward direction. If it fails, *g* = 0. In single player the
   check always passes. In two-player mode it fails when the players are farther apart than the
   allowed distance and the direction leads away from the other player ([../peds/player.md](../peds/player.md)).

### Steer angle **[V]**

1. *c* = *ρ*² with the sign of *ρ* (a squared response: small inputs steer gently).
2. *δ* = steering lock (degrees, [../formats/handling.md](../formats/handling.md)) × π ÷ 180 × *c*.
3. With handling flag `HB_REARWHEEL_STEER`: handbrake off → second angle × 0.9; handbrake on →
   second angle = 0.9 × second angle − 0.1 × *δ* (the rear wheels steer against the front, eased).
4. **Comedy controls** (vehicle flag, set by script): each frame *r* = rand() % 10. State 0: *r* < 2 →
   state 1, else *r* < 4 → state 2. State 1: *δ* += 0.05, back to 0 when *r* < 2. State 2: *δ* −= 0.05,
   back to 0 when *r* < 2. Without the flag the state is 0.
5. **Script brake**: if the player pad is disabled by a script (and the game is not in state 2 **[?]**),
   or the pad's "apply brakes" byte (set by script, [../core/input.md](../core/input.md)) is set:
   handbrake on, *b* = 1, *g* = 0, the player ped is told to stop **[?]**, and the speed is capped:
   if |velocity| > 0.28, velocity × 0.28 ÷ |velocity|. There is no test that the car is the player's.
6. **Engine-broken flag** **[?]** (the vehicle flag that keeps the engine off): handbrake off,
   *b* = 0.05, *g* = 0. This runs last.

The physics then limits *δ* by grip ([tyres.md](tyres.md), *Steering limit*) and decides which wheel
pair steers (`STEER_REARWHEELS`: rear wheels −*δ*, front none).

### In-air control **[V]**

When to run it and the strength *c* (turn mass × min(1, 3000 ÷ turn mass) × *k*) are on
[automobile.md](automobile.md) (*States*). Inputs *sx* = stick x ÷ 128, *sy* = stick y ÷ 128 of
the driver's pad, not negated (or the mouse replacement given there). Each push is a **turn
impulse** of (axis × input × time step × *c*) applied at the point (centre of mass + offset),
[../physics/rigid-body.md](../physics/rigid-body.md). A push about an axis runs only when
(input < 0 and the turn speed about that axis < 0.02) or (input > 0 and that turn speed > −0.02).

| Case | Push | Turn speed measured about | Impulse direction | Point offset |
|---|---|---|---|---|
| Handbrake held | yaw, *sx* | up | right | forward |
| Handbrake not held, accelerate not held | roll, *sx* | forward | right | up |
| Accelerate not held (after either row above) | pitch, *sy* | right | up | forward |

With the handbrake released and accelerate held nothing is pushed. ("Turn speed about an axis" =
the turn speed vector · that axis vector.) The soft-ground step follows
([tyres.md](tyres.md)).

### AI drivers **[V]**

A physics-driven AI car (status 3 or 12) sets the same four values through its autopilot. The path
follower computes steer, gas and brake (the "mission inputs") toward its target; how it picks the
target and speed belongs to [../paths/routing.md](../paths/routing.md) and the traffic page
(phase 4). The autopilot steer is written directly as an angle (radians), limited each frame by the
**AI steer limit** *L* = min(0.7, 0.2 if forward speed > 0.7, else 0.9 − forward speed).

Before the mission inputs, the autopilot's **temporary action** (with an end time) overrides them.
When the time now > end time, the action becomes 0 first. By action:

| Action | Steer | Gas | Brake | Handbrake | Notes |
|---|---|---|---|---|---|
| 0, 2, 12, > 24 | mission | mission | mission | mission | normal driving |
| 1 (wait) | 0 | 0 | 0.2 | off | |
| 24 (stop) | 0 | 0 | 1.0 | off | |
| 3 (reverse) | −mission steer | forward speed ≤ 0.04: −0.5, else 0 | 0 or 0.5 | off | |
| 22 (reverse) | −steer | forward speed ≤ 0.1: −0.5, else 0 | 0 or 0.5 | off | no path update |
| 4, 5, 6 (handbrake turns) | +1, −1, 0 | 0 | 0 | on | |
| 7, 8, 9 | +1, −1, 0 | 1, 1, 0.5 | 0 | off | |
| 10, 20 | −0.25 | 0 | 0.001 | off | steer flips sign in the last 1250 ms |
| 11, 21 | +0.25 | 0 | 0.001 | off | as above; 20 and 21 become action 1 for 4000 ms at their end |
| 13 | AI steer limit *L* | −0.75 | 0 | off | |
| 14 | −*L* | −0.75 | 0 | off | |
| 19 (after a crash, see [damage.md](damage.md)) | steer → ±0.5 by 0.05 × time step, away from 0 (positive keeps growing, ≤ 0 goes negative) | 0 | 1.0 only once the end time passed | off | |
| 23 (boost) | kept | 1 | 0 | off | velocity += forward × 0.012 × time step |
| 15–18 | mission | mission | mission | mission | after the end check |

Two autopilot flags act first: "stuck" (flag 1): all zero, brake 0.2, until the path nodes within
270 m are loaded, then it rejoins the road; "blocked" (flag 2, with a mission other than 0 and 11):
action 22 for 2000 ms. The `vortex` (539) copies gas and steer to its hover controls.

Physics AI cars also get the sand drag ([tyres.md](tyres.md), *Soft ground*) and the handbrake/brake
of the "engine broken" flag (handbrake on, gas 0, brake 1) **[?]**.

### Fast-AI and chase flags **[V]**

Each frame before the status switch the control step builds two flags for the drive force
([engine-transmission.md](engine-transmission.md)): "fast AI" starts as a per-vehicle script flag;
it is also set when the player has a vehicle that is not this one, the player's wanted level
is > 3, this car's mission is 2–5 (chase and ram missions), and the player's speed > 0.3. Then
"far / blocked": set when the player's speed > 0.4 and this car's speed < 0.3, or the distance to
the player > 50. If any of these fails, `rcbandit` (441) not in status 8 gets "fast AI".
With "fast AI" or cheat 28, the centre of mass z = 0.3 × (the bounding box height value **[?]**) −
(a second box value): the car sits lower **[?]**.

### Horn and siren **[V]**

For the player (status 0, each frame, [automobile.md](automobile.md) step 12.15):

- **Siren models** `firetruk` 407, `ambulan` 416, `mrwhoop` 423, `enforcer` 427, `predator` 430,
  `barracks` 433, `fbiranch` 490, `copbike` 523, `fbitruck` 528, `copcarla`–`copcarru` 596–599,
  `swatvan` 601: a horn **tap** (the horn history of [../core/input.md](../core/input.md): pressed
  briefly) toggles the siren flag; the horn counter = 0. (`rhino` 432 has no siren.) The models
  with a siren are exactly this list (`mrwhoop` plays its jingle as the siren).
- **Other models**: when the argument "player controls" is set: the horn counter = 1 while the
  horn is held, else 0 — only when no car alarm is running or the car is wrecked. Without the
  argument nothing changes.
- **AI horn**: for an AI car whose autopilot has one of the two "honk" control flags **[?]** (and a
  further road test **[?]** passes), when no alarm runs (or the car is wrecked) and the horn counter
  is 0: a byte wait counter counts down by 1 per frame; at 0 it restarts from
  *w* = ((rand() & 127) − 106) as an unsigned byte (0 … 21 or 150 … 255 frames) and *k* = *w* & 7:
  *k* < 2 → horn counter = 45; *k* < 4 → the driver says the "honk" line (only when the first
  flag is set) and horn counter = 45; else the driver only says the line.
- The horn counter counts down by 1 per frame elsewhere ([automobile.md](automobile.md)).
- **Car alarm**: while the alarm time is not 0 and not 65535, it counts down by
  trunc(time step ÷ 50 × 1000) ms each frame; when the remaining time is smaller than that step,
  alarm time = 0 and horn counter = 0. The alarm sound itself is audio (phase 5); while it runs the
  player's horn is ignored (above).

### Boost jump **[V]**

Cheat-only (or a flag from the status step): for the player, when the horn has just been pressed
and wheel 0 is compressed (the code tests the same wheel four times — **(original bug)**: only
wheel 0 counts), move impulse 0.15 × mass upward and turn impulse 0.01 × turn mass. Owner of the
trigger rules: [automobile.md](automobile.md).

## Interactions

- [../core/input.md](../core/input.md): pad queries, horn history, apply-brakes byte, mouse.
- [automobile.md](automobile.md): which status runs which input step; in-air control.
- [engine-transmission.md](engine-transmission.md): gas pedal and the fast-AI flags.
- [tyres.md](tyres.md): brake, handbrake, burnout, steering limit.
- [damage.md](damage.md): action 19 after a crash.
- [extras.md](extras.md): nitro and hydraulics also read the pad.
- [../ai/tasks-vehicle.md](../ai/tasks-vehicle.md): tasks that set temporary actions.

## Fidelity notes

- The steering response is squared: half stick gives a quarter of the lock.
- Mouse steering keeps a steer above |0.7| until the mouse moves back; below it the wheels return
  with 0.975 per 20 ms.
- Stick smoothing: 20 % of the difference per 20 ms, so full lock is reached in about 0.3 s.
- The burnout needs both pedals above 150 at a speed below 0.01 (0.5 m/s).
- The script brake caps speed at 0.28 (14 m/s, 50 km/h) instead of stopping at once.

## Open questions

- Names of the tasks 809, 814, 823, 825 and 1022 used by the handbrake and gas rules (ai pages).
- The "engine broken" flag's writers (scripts).
- The two box values used for the fast-AI centre of mass.
