# Engine and transmission

## Purpose

The engine and transmission turn the gas pedal into a forward acceleration for the drive wheels.
The model is simple: there is no engine speed (rpm) state. The current gear is picked from the
vehicle's forward speed, each gear has a torque multiplier (low gears pull harder), a short damping
after a shift imitates engine inertia, and a limiter cuts the force near the gear's top speed. This
page covers the gear choice, the drive acceleration per frame, the drive type split, the engine-on
flag and the values the vehicle audio reads. Nitro boosts the same calculation; its tank and
timing are on [extras.md](extras.md).

## Concepts

- **Gas** *g*: the gas pedal, −1 … 1 (negative = reverse or brake, see [controls.md](controls.md)).
- **Forward speed** *s*: the vehicle's velocity · its forward vector, in metres per 20 ms
  ([../core/conventions.md](../core/conventions.md)).
- **Gear**: 0 = reverse, 1 … *n* = forward gears. Each gear has a maximum velocity, a change-up
  velocity and a change-down velocity: the **gear table**, built from the handling record
  ([../formats/handling.md](../formats/handling.md), *Gear table*).
- **Shift progress** *p*: how far the speed is through the current gear, 0 … about 1.
- **Shift damping** *k*: a factor 0.1 … 1 on the drive force, low right after a shift.
- **Engine inertia** *I*: from the handling file.
- **Drive wheels**: the wheels that get the drive force, by the handling drive type
  (`F` front, `R` rear, `4` all).
- **Boost mode**: 0 normal, 1 "fast AI" (×1.2 gear speeds and more force), 2 nitro (×2 force).
- **Engine on**: a vehicle flag. No drive force without it.

## Data

### Inputs from the handling record **[V]**

All from [../formats/handling.md](../formats/handling.md) after the load-time conversion:

| Value | Use |
|---|---|
| Engine acceleration *A* | Already × 0.0004 and × 0.5 (`F`/`R`) or × 0.25 (`4`). |
| Engine inertia *I* | Damping after a shift. |
| Number of gears *n* | Gear table, gear multiplier. |
| Maximum velocity *M*, max reverse velocity | Range of the gear search. |
| Drive type | Which wheels are driven. |
| Handling flags `1G_BOOST`, `2G_BOOST` | Low-gear multiplier base. |
| Brake deceleration | Brake force ([controls.md](controls.md)). |

### Per-vehicle state **[V]**

| Item | Meaning |
|---|---|
| Gear | Current gear, byte. |
| Shift progress *p*, damping *k* | Floats, kept between frames. |
| Last speed | The transmission stores the last forward speed it was given (for audio). |
| Wheel timers × 4 | Contact memory per wheel, 4.0 when touching (below). |
| Touching wheel count, driving wheel count, previous driving wheel count | Bytes, rebuilt each frame. |
| Wheel spin | Float for the audio (below). |

## Behaviour

### Gear choice when the drive force is computed **[V]**

The gear changes only inside the drive calculation (below), before the force. While
max reverse velocity ≤ *s* ≤ *M* (both inclusive), repeat:

1. If *s* > change-up(gear): from gear 0, change to gear 1 only when *g* > 0, else stop; from any
   other gear, gear + 1.
2. Else if *s* < change-down(gear): from gear 0 stop; from gear 1, change to gear 0 only when
   *g* < 0, else stop; from a higher gear, gear − 1.
3. Else stop.

Several gears can change in one call. After **any** change the call forgets the shift state for
this frame: no shift-progress update, no damping, and boost mode is treated as 0 (so the ×1.2
speed and ×2 power factors do not apply in a frame with a gear change). The stored *p* and *k* are
not touched. An upward change from the last gear cannot happen: its change-up velocity is *M*, and a
speed above *M* ends the loop.

If *s* is outside [max reverse velocity, *M*] on entry, the result is **0**: no drive force at all
above the top speed or beyond the reverse limit. Nothing else changes then (the last speed is not
stored either).

### Gear choice for simplified vehicles **[V]**

A vehicle in the "simple" status (2, far from the player, driven on rails by the path follower,
[../paths/traffic.md](../paths/traffic.md)) has no physics. Each frame its gear moves **one step**
from its path speed *s* = autopilot speed ÷ 50: the last speed is stored; if *s* > change-up(gear),
gear = min(gear + 1, *n*); else if *s* < change-down(gear), gear = max(gear − 1, 0). Its counts are
forced to 4 touching / 4 driving wheels, and its wheels spin from the speed with radius 0.35.

### Drive acceleration **[V]**

Inputs: *g*, gear, *s*, *p*, *k*, number of driving wheels on the ground *w*, mode. With a
vehicle in range and after the gear choice:

1. **Gear multiplier** *m*:
   - *n* = 1: *m* = 1.0;
   - gear 0 (reverse): *m* = 4.5;
   - else *u* = float(1 − (gear − 1) ÷ (*n* − 1)), *m* = float(*b* × *u*² + 1) with *b* = 5.0 for
     `1G_BOOST`, else 4.0 for `2G_BOOST`, else 3.0.

   With *n* = 5 and no flag: gear 1 → 4.0, 2 → 2.6875, 3 → 1.75, 4 → 1.1875, 5 → 1.0.
2. Speed factor *f* = 1.2 in mode 1, else 1.0. Power factor *P* = 2.0 in mode 2, else 1.0.
3. *q* = float(*A* × *P* × *m* × *f* ÷ 2.5); acceleration *a* = float(*q* × *g* × time step).
4. **Inertia** (only when no gear changed this call):
   - *w* = 0 (no driving wheel on the ground): *p* = min(*p* + time step × |*g*| × 0.1 ÷ *I*, 1);
     *k* = 0.1; *a* is not changed. (In the air the engine "revs up"; on landing *k* starts from 0.1.)
   - *w* > 0: the gear's span:
     - step *t* = float(*M* ÷ *n* × 0.3333);
     - gear 0: progress value *x* = *t* − *s*, span *L* = *t* − change-down(0);
     - gear 1: *x* = *s* + *t*, *L* = *t* + change-up(1);
     - higher gears: *x* = *s* − change-down(gear), *L* = change-up(gear) − change-down(gear).

     *r* = *x* ÷ *L*; *c* = *r* − *p*; *c* × 0.75 in mode 1, × 0.5 in mode 2;
     *d* = clamp(1 − *I* × *c*, 0.1, 1); *k* = 0.85 × *k* + 0.15 × *d*; *a* = *a* × *k*; *p* = *r*.

     A fast rise of the progress (hard acceleration, a gear change on the previous frame) lowers
     the force, more for a high inertia.
5. **Limiter**, with the gear after step 0: *G* = max velocity of the gear, *Λ* = *G* × *f*.
   *G* = 0: nothing. *G* < 0 (reverse): *e* = *Λ* − *s* if *Λ* > *s*. *G* > 0: *e* = *s* − *Λ* if
   *s* > *Λ*. *a* = *a* × (1 − min(*e* ÷ 0.05, 1)). The force fades to 0 over the last 0.05 above
   the gear's maximum (with *f* = 1.2 the AI can go 20 % faster per gear).
6. The result is *a* (metres per 20 ms² × time step).

Precision: 5.0/4.0/3.0, 2.5 and 0.3333 are doubles (0.3333 is the float 0.33329999446868896
widened); the other constants are floats (1.2, 2.0, 4.5, 0.75, 0.5, 0.85, 0.1, 0.05). *q*, *m*,
*u*, *r*, *d* and *k* are rounded to float; *x* ÷ *L* has no guard against *L* = 0.

### The automobile's use of it **[V]**

Each physics frame of a four-wheeled vehicle ([automobile.md](automobile.md)):

1. Brake force = brake deceleration × brake pedal × time step.
2. **Wheel contact**: the previous driving wheel count is saved, both counts set to 0. For each
   wheel: if its suspension is at full length (not touching), its timer = max(timer − time step, 0)
   and the wheel counts only while the timer > 0; if touching, timer = 4.0 and it counts. A counted
   wheel adds 1 to the touching count, and to the driving count when it is driven: drive type `4`
   all, `F` wheels 0 and 2 (front), `R` wheels 1 and 3 (rear). So a wheel "touches" for 4 time
   steps (80 ms) after it leaves the ground.
3. **Mode**: 2 when the nitro is burning ([extras.md](extras.md)); else 1 when the vehicle's
   "fast AI" flag is set (a script flag, or set by the AI each frame for chases; see
   [controls.md](controls.md)) or cheat 28 is active (all traffic drives fast,
   [../game/cheats.md](../game/cheats.md)); else 0.
4. If the engine is on and the vehicle is not a helicopter or plane (handling model flags
   `IS_HELI`, `IS_PLANE`): *a* = drive acceleration (above) with *g* the gas pedal, the forward
   speed, the driving wheel count and the mode, divided by the vehicle's acceleration scale
   (1.0 for every automobile; a physical-entity value, [../physics/rigid-body.md](../physics/rigid-body.md)).
   Else *a* = 0.
5. Traction and handicaps (multipliers on *a* and on the tyre grip): see *AI handicaps* below
   and [tyres.md](tyres.md).
6. Each touching driven wheel gets the full *a* as forward thrust (the force is **not** divided by
   the number of drive wheels: the drive type's ×0.5 / ×0.25 is already in *A*). The tyre model
   turns thrust, brake and grip into forces: [tyres.md](tyres.md).

### AI handicaps **[V]**

After step 4, for a vehicle that is not the player's vehicle and that has the fast-AI flag (or
cheat 28): grip × 1.2, *a* × 1.4; if it also has the "far / blocked" AI flag (or cheat 28): grip ×
1.3 and *a* × 1.4 again. Cheat 28 or the model `vortex` (539) when its hover value is 0: grip × 4
(applied before the handicaps). The grip base value is in [tyres.md](tyres.md).

### Engine on and off **[D]**

There is no starting, stalling or rpm state. The engine-on flag is set when a ped gets in as driver
(enter-vehicle tasks, [../peds/](../peds/)) or by script, unless the vehicle flag "engine broken"
is set (then any attempt sets it off). It is cleared when the driver leaves (except a player, or
when the caller keeps it), when the vehicle explodes, when a sinking vehicle's buoyancy falls below
its weight, and by scripts. Engine sounds for start and stop are audio (phase 5).

### Values the audio reads **[D]**

The vehicle audio entity (`../audio/entities/`, phase 5) reads: the gear, the last speed of the
transmission, the gas pedal, the engine-on flag, the driving wheel counts (current and previous: a
change means landing or take-off) and the **wheel spin** value:

1. For each wheel whose timer is ≤ 0 (in the air for over 80 ms): if |*g*| > 0.5 and the wheel is
   driven (front wheels: drive type is not `R`; rear wheels: not `F`), spin += 10; else if the wheel's
   skid state is 1 (spinning, [tyres.md](tyres.md)), spin += 1. A wheel with timer > 0 may also add 1
   through the second test.
2. spin × 0.25 for drive type `4`, else × 0.5.
3. The stored value eases to it: *r* = 0.7^(time step) when the new value is lower, else
   0.95^(time step); stored = (1 − *r*) × spin + *r* × stored.

## Interactions

- [../formats/handling.md](../formats/handling.md): every input constant and the gear table.
- [controls.md](controls.md): gas and brake pedals.
- [tyres.md](tyres.md) and [suspension-and-wheels.md](suspension-and-wheels.md): wheel contact,
  thrust to force.
- [extras.md](extras.md): nitro sets mode 2.
- [automobile.md](automobile.md), [bike.md](bike.md): the callers.
- Audio entities (phase 5): gear, speed, spin.

## Fidelity notes

- Drive force is 0 above the top speed *M* and below the max reverse velocity: the vehicle keeps
  its speed only through momentum there.
- A gear change frame drops boost mode to 0 for that frame and skips the inertia step.
- The reverse multiplier is 4.5: reversing is strong.
- The airborne branch caps progress at 1, the ground branch does not cap it.
- The force is per driven wheel, so a vehicle with one driven wheel on the ground gets half the
  push of one with two.

## Open questions

- Which script commands set the fast-AI flag and the "engine broken" flag (phase 4 script pages).
