# Vehicle extras: nitro, hydraulics, upgrades, bombs, doors

## Purpose

This page covers the vehicle features that sit on top of the driving physics: the nitro tank and
its boost, hydraulic suspension, what fitted upgrade parts change, car bombs, and how doors, bonnet
and boot swing open, bounce and fall off. Sirens and the horn are on [controls.md](controls.md);
damage stages of parts on [damage.md](damage.md).

## Concepts

- **Nitro state** *N*: one float per vehicle. 1.0 = ready; below 0 = burning (−1 … 0);
  0 … 1 = recharging. The same float is the tyre temperature of [tyres.md](tyres.md) for cars
  without nitro.
- **Nitro boosts**: a count of shots. 101 or more = unlimited (never counted down).
- **Hydraulic slot**: a per-vehicle row of 10 floats in a global table of 4 rows, assigned to the
  player's car and to mission cars using hydraulics. It holds the suspension heights the pump moves
  between and 4 script pump values.
- **Pump timer**: a 16-bit counter on the vehicle: 0 idle, 1 … 60 pumped, 500 … 504 raised.
- **Upgrade slot**: 0–17 from the part's model name ([../formats/vehicle-config.md](../formats/vehicle-config.md)).
- **Door**: a hinged part (bonnet, boot, 4 side doors) with an angle, an open angle, a closed
  angle, an angular speed, an axis and flags.
- **Bomb state**: 3 bits on the vehicle: 0 none, 1 timed bomb fitted, 2 ignition bomb fitted, 4
  timed bomb armed, 5 ignition bomb armed (3: remote bomb **[?]**).

## Data

### Hydraulic slot **[V]**

| Row value | Meaning |
|---|---|
| 0, 1 | normal upper / lower suspension limit |
| 2, 3 | raised upper / lower limit |
| 4, 5 | lowered (parked) upper / lower limit |
| 6–9 | script pump amounts for wheels 0–3 (reset to 0 every frame) |

Value 2 ≥ 100 marks a slot that is not set up yet (the slot is assigned with 100 there and 0 in
6–9).

### Door flags **[V]**

| Flag | Meaning |
|---|---|
| low 4 bits | axis: 0 +x, 1 −x, 2 +y, 3 −y, 4 +z, 5 −z (vehicle space) |
| 0x10 | can latch shut (a closing door stops) |
| 0x20 | stiff: light gravity term, strong bounce |
| 0x40 | swinging chassis part (bouncing body, e.g. a truck bed **[?]**) |
| 0x80 | keep the state value |
| 0x100 | slow door (max speed 0.05) |

## Behaviour

### Nitro **[V]**

*Nitro control(n)*, every frame from the automobile control step with *n* = 0, and from upgrades
and cheats with *n* ≠ 0:

1. *n* > 0: nitro flag (handling flag `NOS_INST` on this vehicle) on, *N* = 1.0, boosts = *n*.
   *n* < 0: flag off, *N* = 1.0, boosts = 0. Either way the exhaust effects are removed; stop.
2. **Ready** (*N* = 1.0 exactly and boosts > 0): the exhaust effects are removed. It fires when the
   vehicle is an AI car (status 3), or when the driver is the player (status 0) with a pad, the
   "fire nitro" button ([../core/input.md](../core/input.md): in pad modes 0–2 the fire button, or
   the alternative fire when the camera is not in look mode **[?]**; mode 3 its own button) is
   pressed and none of look left / look right / look behind is held. Firing: *N* = −0.000001;
   boosts −1 if boosts < 101.
3. **Burning** (*N* < 0): *N* −= 0.001 × time step (lasts 1000 time steps = 20 s). If *N* < −1:
   *N* = +0.000001 and, if boosts = 0, the flag goes off, the nitro part is removed (upgrade slot
   15) and *N* = 1.0. Effect strength = |gas| × 0.5 + 0.5 when gas > 0, else 0.5.
4. **Recharging** (*N* ≥ 0, including *N* = 1 with no boosts left): *N* += 0.001 × time step ×
   max(1 − gas, 0.25), capped at 1. Effect strength = (1 − *N*) × 0.5. (With full gas the
   recharge takes 4000 time steps = 80 s; with no gas 1000 time steps = 20 s.)
5. In states 3 and 4 the exhaust effect is updated with the strength (created when missing;
   effect `nitro` at the exhaust position, a second one mirrored in x for the handling model flag
   `DOUBLE_EXHAUST`; removed under water **[D]** — render pages).

While burning, the drive force uses mode 2 (power × 2, [engine-transmission.md](engine-transmission.md)).
The player's status test for the pad has no driver null check **(original bug, crash risk)**.

### Hydraulics **[V]**

*Hydraulic control*, every frame for vehicles with handling flag `HYDRAULIC_INST`:

1. Runs for the player's car (status 0) when it has a hydraulic slot (assigned on demand), and for
   AI cars (status 3) created by a mission with a slot. Not with handling flag `HYDRAULIC_NONE`.
   For status 0 the pad is the driver's (only when the driver is a player); a global "hydraulics
   disabled" flag **[?]** stops the player's case.
2. *r* = wheel radius = model wheel scale × 0.5. *U*, *L* = handling suspension upper / lower limit.
3. **Set-up** (value 2 ≥ 100): *m* = min(0, min over the collision spheres of (z − radius)) − z of
   wheel 0's position. len = (*U* − *L*) × 1.5 with handling flag `HYDRAULIC_GEOM`, else
   (*U* − *L*). *d* = 0.4 (`HYDRAULIC_GEOM`) or 0.2.
   - row0 = *L* + len, row1 = *L*;
   - row2 = max(row0 − *d*, *m*), row3 = *L* − *d*;
   - *x* = *L* + 0.15 × len; *e* = *x* − (*m* + *r* − 0.1) when positive, else 0;
     row4 = row0 − 0.15 × len − *e*, row5 = *x* − *e*.
   Normal length *ln* = row0 − row1, raised length *lr* = row2 − row3.
4. **Pump timer**: if timer < 20, previous speed > 0.02 and gas ≠ 0: timer 0 → 20 with the "pump
   up" sound and the "moved" flag; else timer + 1. Otherwise, if 0 < timer < 61 and the previous
   speed < 0.01: timer − 1, "pump down" sound when it reaches 0. (While moving, a timer of 1–60
   stays.)
5. **Horn just pressed** (player): timer < 500 → timer = 500, all wheels to the raised values
   (line start = wheel position + row2 on z, line end z = start z − *lr* − *r*), "raise" sound;
   else timer = 60, normal values (row0, *ln*), "lower" sound. For each wheel the current contact
   height (start z − line length × fraction) is kept: if the old fraction < 1 it becomes
   min(1, (new start z − old height) ÷ new line length). The previous-compression values are then
   renormalised ((fraction − *k*) ÷ (1 − *k*), *k* = 1 − suspension length ÷ line length) — in the
   lower case only if "moved" is set. ([suspension-and-wheels.md](suspension-and-wheels.md) owns
   the wheel lines.)
6. Otherwise, **pump amounts** *p*₀…*p*₃: default 1.0 (also when the player holds the "hydraulics
   off" button **[?]** or has no pad); AI: rows 6–9; player: right stick *x*, *y* (or the d-pad
   halves in pad mode 3): *m* = √(*x*² + *y*²) × 1.5 ÷ 128, *a* = atan2(*x*, *y*) − π/4;
   *p*₀ = max(−*m* cos *a*, 0), *p*₁ = max(−*m* sin *a*, 0), *p*₂ = max(*m* sin *a*, 0),
   *p*₃ = max(*m* cos *a*, 0). Each *p* ≤ 1.
   - Timer ≥ 500 (raised): upper = *p* × (row0 − row2) + row2, length = *p* × (*ln* − *lr*) + *lr*
     (*p* = 0 raised, *p* = 1 normal). The timer saturates at 504.
   - Timer < 500: base = (row0, *ln*), or (row4, row4 − row5) when timer = 0 and all *p* = 0 (the
     parked "lowered" stance); upper = base + *p* × (row2 − base), length = base length + *p* ×
     (*lr* − base length). If any *p* ≠ 0: when timer = 0 all *p* are zeroed this frame
     **(original quirk: one-frame delay)**; timer = 60.
   - Line start = wheel position + upper on z; line end z = start z − (length + *r*).
7. **Bounce sound**: *mv* = the line end change of largest size (signed); *D* = row3 − base lower.
   If *D* ≠ 0 and |*mv* ÷ *D*| > 0.01: *v* = clamp(0.5 × (*mv* + *D*) ÷ *D*, 0, 1); "moved" =
   *v* < 0.4 or *v* > 0.6; *v* < 0.5 − 0.05 × time step → "lower" sound; *v* > 0.5 + 0.05 ×
   time step → "raise" sound; else *v* > 0.5 + 0.025 × time step → "lower" sound. With "moved"
   the previous compressions are renormalised as in step 5.
8. Rows 6–9 are zeroed.

The roll-damping push for slow hydraulic cars: [automobile.md](automobile.md) step 17.

### Upgrades **[V]**

*Add upgrade(model)* with slot *s* of the part:

1. **Special slots** (no model attached, return early):
   - 16 hydraulics: handling flag `HYDRAULIC_INST` on; vertical speed = 0; the vehicle is woken.
     If it was already set, the part replaces itself in the list.
   - 17 stereo: unless the vehicle already has a built-in bass or the stereo flag: the bass state
     0 → 1, 2 → 0 (1 stays) and the audio is told; the stereo flag is set. Audio: phase 5.
   - 15 nitro, automobiles only: shots = 2, 5 for the second nitro model, 10 for the third
     (`nto_b_s`, `nto_b_l`, `nto_b_tw` in `veh_mods.ide` order **[?]**); if nitro was already
     fitted, the first nitro model is reported as replaced (whatever was fitted **(original
     quirk)**); *Nitro control*(shots). The part is attached only when the vehicle has a nitro
     position.
2. A part may have a **linked part** (both sides of a pair, [../formats/vehicle-config.md](../formats/vehicle-config.md)).
3. **Replacement parts** (model flag "replaces a component"): the current part of the slot is
   removed and the new one replaces the frame's atomic. **Wheels** (slot 2): the vehicle's wheel
   scale = the part model's wheel size; the same wheel replaces slots 2, 5, 4 and 7 (all wheel
   frames). For automobiles: the `wheel_or1` wheel sets `OFFROAD_ABILITY` on the vehicle's
   handling flags; any other wheel clears it unless the handling record has it.
4. **Attached parts**: the current part of the slot is removed, the new one is attached.
5. The linked part is added the same way.
6. The vehicle's list of 15 fitted parts: the removed part's entry is replaced with the new one, or
   the new one goes into the first free entry.

No other upgrade changes the physics: spoilers, skirts, exhausts and so on are visual
([../formats/vehicle-config.md](../formats/vehicle-config.md) for their handling effects, if any).

### Bombs **[V]**

- **Arming**: when the player's vehicle's fire button is pressed: state 1 (timed) → 4 with the
  bomb timer 7000 ms and the player as detonator; state 2 (ignition) → 5. Both show the text
  `GA_12` for 3000 ms (text pages).
- **Ignition bomb**: each frame, when a driver is present and was not last frame and the state is
  5: bomb timer = 1000 ms, detonator = the ped who fitted it.
- The bomb timer counts down in the fire step and blows the vehicle up at 0
  ([damage.md](damage.md), *Engine fire* step 6). Fitting a bomb: garages pages.

### Doors **[D]** set-up

At vehicle creation each door gets its angles (radians) and axis **[D]**:

| Door | Axis | Open angle | Notes |
|---|---|---|---|
| Bonnet | x | +0.94247788 (0.3π) | −0.3π with `REVERSE_BONNET` |
| Boot | x | −0.3π | `HANGING_BOOT`: −0.4π; `TAILGATE_BOOT`: +0.5π |
| Front doors | z | left −0.4π, right +0.4π | buses ∓0.5π |
| Rear doors | z | like front doors | vans: ∓0.5π (rear doors open wide) |

With `NO_DOORS` the four side doors are missing. Closed angle 0 for all.

### Door swing **[V]**

*Process door*, for door statuses 1 and 3 (intact or damaged, swinging):

1. *v* = the velocity of the vehicle at the door's hinge point − (previous turn speed × point +
   previous move speed); *v*.z += time step × (0.0016 with flag 0x20, else 0.008) (gravity);
   rotate *v* into vehicle space.
2. The axis vector from the door axis, rotated by the current angle; torque τ = the x (x axis) or z
   (z axis) component of *v* × axis. For axis 1 nothing is computed and τ is left as cos(angle)
   **(original bug)**.
3. Normal doors: angular speed ω += τ when |τ| > 0.001 or |ω| > 0.001; then ω × 0.98 for vehicle
   type 5 **[?]**; ω × 0.92 and then ω −= angle × 0.01 × time step for model `firela` (544); else
   ω × 0.97.
4. Flag 0x40 (swinging chassis): *P* = (a global "no bounce" flag **[?]** clear and (not an
   automobile or wheels on the ground)); ω += τ × 0.025 if *P*; ω × (0.98 if *P* else 0.95)^(time
   step); ω −= angle × 0.06 × time step.
5. Clamp ω to ±0.5 (±0.02 with flag 0x40, ±0.05 with flag 0x100).
6. angle += ω. Unless flag 0x80, the state = 0.
7. Past the open angle: angle = open, ω × −0.8, state 1. Past the closed angle: angle = closed; with
   flag 0x10 (and not 0x80) and |ω| > 0.1: ω = 0, state 4, **shut** (returns true); else
   ω × (−0.9 with flag 0x20, else −0.4), state 2.

*Swinging door step* (each frame per door):

1. No frame → stop. Status ≥ 4 → stop.
2. Status 0 or 2 (shut): if the last collision impulse > 100, the door is not the bonnet (index ≥ 1),
   the vehicle status is 0 or 3, the doors can be damaged, and the **impact test** passes: status + 1
   (starts swinging).
   Impact test: τ from the hinge-point velocity as in step 1–2 but in world space and without
   gravity (axis 1: τ = *v*.x); threshold *h* = (0.75 + 0.75 × rand() ÷ 32767) × 0.1; passes when
   τ > *h* (closed ≤ open) or τ < −*h* (closed > open).
3. Status 1 or 3: bonnet (door 0 with axis 1): ω += (sin(angle) + 0.1) × 0.05 × (move speed ·
   forward) (wind presses it). Then *Process door*; if it shut: status − 1 and the door's "shut"
   sound. The frame is rotated to the angle about its axis (position kept).
4. **Bonnet flies off**: door 0 in state 1 (fully open) and forward speed > 0.4: a flying part of
   kind 2 from the bonnet, the "part falls off" sound, the frame hidden, status 4; the part's speed
   = move speed × 0.4 ± right × 0.1 (sign from rand() & 1: odd +) + up × 0.5, and a turn impulse
   up × 10 at the point forward.

### Bus doors, bouncing panels **[D]**

Buses with automatic doors open and close them at stops (paths pages). A bouncing panel
(*Show bumper state*, [damage.md](damage.md)) swings its frame around its axis toward the stored
rest angle each frame; its exact motion is open.

## Interactions

- [engine-transmission.md](engine-transmission.md): nitro mode 2.
- [suspension-and-wheels.md](suspension-and-wheels.md): the wheel lines hydraulics move.
- [tyres.md](tyres.md): the shared tyre temperature / nitro float.
- [damage.md](damage.md): door and panel statuses, flying parts, bomb timer.
- [../formats/vehicle-config.md](../formats/vehicle-config.md), [../formats/handling.md](../formats/handling.md):
  upgrade slots, flags.
- [controls.md](controls.md): horn (hydraulic toggle), pads.
- Audio entities (phase 5): pump, door, nitro sounds.

## Fidelity notes

- Nitro: 20 s burn, recharge 20–80 s depending on gas; the boost doubles the engine force, not the
  top speed (the limiter still uses the gear maxima).
- The nitro float doubles as the tyre temperature: burnouts and nitro interfere.
- Hydraulics keep each wheel's ground contact height when the geometry changes, so the body moves,
  not the wheels.
- Doors latch shut only above an angular speed of 0.1; slow doors bounce off the frame.

## Open questions

- Remote bomb state 3, garage fitting (garages pages).
- Bouncing panel motion (functions not read).
- Door angle set-up table: from the reconstruction only, not verified.
- Water cannon, tank turret, moving parts (`packer`, `dozer`, `dumper`, `cement`, `androm`,
  `forklift`), tow arms and `combine` named by [automobile.md](automobile.md) step 10: not covered
  here yet.
- Vehicle light logic (headlights on at night, broken lights) belongs to the render pages.
