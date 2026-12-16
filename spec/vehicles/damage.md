# Vehicle damage

## Purpose

A four-wheeled vehicle keeps a **health** value and a **damage state** for its body parts. Hits
from collisions, weapons and explosions lower the health and move parts through their damage
stages: a door is dented, then hangs open and swings, then falls off; a bumper is dented, then
hangs loose and bounces, then falls off. Below a health of 250 the engine burns and the vehicle
explodes after about five seconds. This page describes the health rules, how an impact becomes
part damage, how each part's stage is shown, the engine fire and the explosion. It covers the
automobile family (cars, quad bikes, monster trucks, and the parts of helicopters and planes
that share the automobile code). Bikes, boats and trains have their own pages.

## Concepts

- **Health**: a float, **1000** for a new vehicle. 0 means destroyed. Values above 1000 are
  allowed (scripts set them).
- **Wrecked**: the entity status 5 ([../core/entities.md](../core/entities.md)). A wrecked vehicle
  takes no more damage.
- **Damage state**: per vehicle, a small record (table below): engine status, 4 wheel statuses,
  6 door statuses, 4 light statuses, 7 panel statuses.
- **Component**: a number 0–17 that names one damageable part. Collision code turns the *piece*
  of the collision shape that was hit into a component.
- **Piece**: a byte stored with each sphere and box of a vehicle's collision model
  ([../formats/col.md](../formats/col.md)). It says which body part the shape belongs to.
- **Damage group**: the kind of part a component is (bumper, wheel, door, bonnet, boot, panel,
  engine). Each group has a damage factor.
- **Flying part**: a part that falls off becomes a separate short-lived physical object. Its
  physics belongs to [physics/rigid-body.md](../physics/rigid-body.md); this page says when it
  is spawned.
- **Proof flags**: per-vehicle physical flags that make the vehicle immune to one class of
  damage (bullets, fire, explosions, collisions, melee).
- **Fire starter**: the entity remembered as the cause when the engine catches fire; it is
  credited with the explosion.
- **Frame time in ms**: trunc(time step ÷ 50 × 1000), an unsigned integer (33 at 30 fps). The
  burn timer adds this integer, not the exact time.

## Data

### Damage state **[V]**

| Item | Type | Values |
|---|---|---|
| Engine status | byte, 0–250 | 0 = intact. Set to 225 when the engine catches fire; ≥ 225 = burning. Setting a value above 250 stores 250. |
| Wheel status × 4 | byte | 0 intact, 1 burst, 2 missing. Index 0 front left, 1 rear left, 2 front right, 3 rear right (the wheel order of [suspension-and-wheels.md](suspension-and-wheels.md)). |
| Door status × 6 | byte | 0 intact and shut, 1 intact and swinging, 2 damaged and shut, 3 damaged and swinging, 4 missing. A door index outside 0–5 reads as 4. |
| Light status × 4 | 2 bits each, in one 32-bit word | 0 intact, 1 broken. Lights 0–3. |
| Panel status × 7 | 4 bits each, in one 32-bit word | 0 intact, 1 damaged, 2 damaged and loose, 3 missing. |
| Wheel damage effect | float | 0.5 for automobiles: the grip factor of a burst tyre ([tyres.md](tyres.md)). |

Door indices and their model frames (frame names from the vehicle's DFF,
[../formats/dff.md](../formats/dff.md)):

| Door | Frame | | Panel | Frame |
|---|---|---|---|---|
| 0 bonnet | `bonnet_dummy` | | 0 front left wing | `wing_lf_dummy` |
| 1 boot | `boot_dummy` | | 1 front right wing | `wing_rf_dummy` |
| 2 front left door | `door_lf_dummy` | | 2 rear left wing | (no frame) |
| 3 front right door | `door_rf_dummy` | | 3 rear right wing | (no frame) |
| 4 rear left door | `door_lr_dummy` | | 4 windscreen | `windscreen_dummy` |
| 5 rear right door | `door_rr_dummy` | | 5 front bumper | `bump_front_dummy` |
| | | | 6 rear bumper | `bump_rear_dummy` |

A model has a damaged version of a frame when the frame holds an atomic for the damaged state
(the `_dam` atomics of [../formats/dff.md](../formats/dff.md)); the model keeps one bit per frame
for this ("has damaged atomic"). **[D]** (bit set up by the model loader, phase 2 model page)

### Components and damage groups **[V]**

| Component | Part | Group | Index in group |
|---|---|---|---|
| 0 | (engine) | 6 | 0 |
| 1–4 | wheels 0–3 | 1 | 0–3 |
| 5 | bonnet (door 0) | 3 | 0 |
| 6 | boot (door 1) | 4 | 1 |
| 7–10 | doors 2–5 | 2 | 2–5 |
| 11–15 | panels 0–4 (wings, windscreen) | 5 | 0–4 |
| 16, 17 | panels 5, 6 (bumpers) | 0 | 5, 6 |

Group damage factors:

| Group | 0 bumpers | 1 wheels | 2 doors | 3 bonnet | 4 boot | 5 wings, windscreen | 6 engine |
|---|---|---|---|---|---|---|---|
| Factor | 2.5 | 1.25 | 3.2 | 1.4 | 2.5 | 2.8 | 0.5 |

### Collision pieces **[V]**

The piece byte of the collision shape that was hit selects the component(s) of a collision:

| Piece | Component | Extra components (see *Part damage from a collision*) |
|---|---|---|
| 1 | 5 bonnet | – |
| 2 | 6 boot | – |
| 3 | 16 front bumper | 11 / 12 front wings, 5 bonnet, 15 windscreen |
| 4 | 17 rear bumper | 6 boot, 9 / 10 rear doors (vans) |
| 5 | 7 front left door | – |
| 6 | 8 front right door | – |
| 7 | 9 rear left door | – |
| 8 | 10 rear right door | – |
| 9 | 11 front left wing | – |
| 10 | 12 front right wing | – |
| 19 | 15 windscreen | – |
| 0, 11–18, ≥ 20 | none | – |

Pieces 13–16 are the wheels (13 front left, 14 front right, 15 rear left, 16 rear right); tyre bursting uses them as tyre numbers (*Burst tyres*). **[V]**

### Proof flags **[V]**

Each hit has a **damage type**: a weapon type 0–48 ([../formats/weapon-config.md](../formats/weapon-config.md))
or a damage source above 48 (49 vehicle collision, 51 explosion, 53 drowning; the others are
named on [../weapons/damage.md](../weapons/damage.md)). A vehicle (any physical entity) ignores a
hit when the flag for its class is set:

| Damage types | Blocked by | Hit flag |
|---|---|---|
| 0–15 (melee weapons) | melee-proof | no |
| 22–34, 38, 52 (guns) | bullet-proof | yes |
| 37 (flame thrower) | fire-proof | no |
| 16, 19, 20, 21, 35, 36, 39, 40, 51 (explosives) | explosion-proof | yes |
| 18 (molotov) | explosion-proof **or** fire-proof | yes |
| 49, 50, 54 | collision-proof | no |
| all others (17, 41–48, 53, …) | nothing | no |

The **hit flag** is an output of the test. It is used twice: a player-controlled vehicle whose
health is below 250 ignores every hit with the flag set (a burning player car is not shot or
blown up further), and it enables the fuel-cap shot (*Weapon damage*).

The full vehicle test, in order: (1) the vehicle's "can be damaged" flag must be set; (2) a
vehicle not controlled by the player that has the "only the player can damage it" flag ignores
hits from anyone but the player ped and the player's vehicle; (3) the player ped does not damage
a vehicle he is attached to; (4) the proof flags above; (5) the burning-player-car rule.

## Behaviour

### When damage is processed **[V]**

1. **Collisions**: every frame, early in the automobile's control step
   ([automobile.md](automobile.md)), the damage function runs with "impulse 0", which means "use
   the strongest collision of the last physics step" (its impulse, piece, other entity, point
   and normal, recorded by [../physics/collision.md](../physics/collision.md)). Damage type 49.
2. **Explicit hits** call the same function with an impulse: melee hits on vehicles (impulse 1,
   the weapon's type), monster-truck wheels crushing a car ((1 − compression) × the truck's mass,
   type 49) and other callers on their pages.
3. **Weapons and explosions** lower the health directly (*Weapon damage*).

### Collision damage **[V]**

Inputs: impulse *J*, piece, other entity *E*, point *P*, normal *N*, damage type. The working
values are floats; "float(…)" rounding happens at each stored step.

1. If the vehicle's "can be damaged" flag is clear, stop.
2. **Collision case** (*J* = 0 on entry): take *J*, piece, *E*, *P*, *N* from the last collision.
   scale = 1.0; threshold *J₀* = float(mass ÷ 1500 × 25) (double arithmetic).
   **Explicit case**: scale = 0.333; *J₀* = 25.0; if the vehicle test of *Proof flags* fails, stop;
   go to step 7.
3. (Collision case only.) **Upside down** (the up vector's z < 0) and not the player's vehicle:
   stop if the vehicle is a remote-controlled one (status 8), is in water, or has the automobile
   flag "not damaged upside down" **[?]** (no writer found); otherwise, unless wrecked, health =
   max(health − 4 × time step, 0). An AI car lying on its roof therefore burns out by itself.
4. Stop if *J* = 0, if the vehicle is collision-proof, or if the vehicle is a quad bike whose
   rider-impact handling takes the hit (see [bike.md](bike.md)).
5. *d* = *N* · forward. An AI car (status 3) not created by a mission with *d* < −0.4 and
   *J* ÷ mass > 0.1 (a hard frontal hit) starts the AI temporary action 19 for 4000 ms
   ([../paths/traffic.md](../paths/traffic.md)). Inside an interior (area ≠ 0), when |*d*| > 0.4:
   with no *E* go to step 8; if *E* is a vehicle, *J* = *J* × 0.333.
6. With no *E*, go to step 8. If *E* is a ped with the ped flag "pushing" **[?]** (ped flag bit 0;
   name not proven): *v* = (the ped's animated forward speed) × its forward vector; if
   *v* · *N* < 0, *J* = max(*J* + (*v* · *N*) × ped mass, 0).
7. If *E* is a **building** and *N* · up > 0.6 (the car rests on it), stop: landing on a building
   never damages.
8. A vehicle not controlled by the player with "only the player can damage it", hit by an
   *E* that is not the player ped or the player's vehicle: stop. The player's own vehicle
   (status 0): if the game progress percentage is ≥ 100, *J* = *J* × 0.5. If *E* is the vehicle
   towing this one or the one it tows, stop.
9. If *J* ≤ *J₀* or the vehicle is wrecked, skip to step 16.
10. **Wanted level**: a law-enforcement vehicle hit by the player's vehicle (and not abandoned,
    status 4) raises the player's wanted level by 1 when |own speed| ≤ |player vehicle speed| and
    the player's speed > 0.1.
11. Player's vehicle and *J* > 50: controller shake with frequency f = min(*J* × 0.4 × 2000 ÷ mass
    + 100, 250) (truncated to a byte), duration 40000 ÷ f ms, time 2000
    ([../core/input.md](../core/input.md), *Vibration*).
12. If *E* is a vehicle: the last damage type becomes 49 and the last damager *E*. The four light
    statuses are remembered. The player's info records the time of the last vehicle damage
    (player's vehicle only). If speed² > 0.0004: collision particles (sparks unless the damage type
    is 0 or 14, smoke, paint chips) with strength scale × *J* (render pages).
13. **Part damage** (next section) only when the up vector's z > 0 or speed² > 0.3.
14. **Health damage**: *D* = (*J* − *J₀*), then × collision damage multiplier (handling,
    [../formats/handling.md](../formats/handling.md)), × 0.6, × scale, each step rounded to float.
    Then, by model ([../formats/ide.md](../formats/ide.md) IDs): 428 (`securica`) hit by an entity
    whose status is 0 (player): × 7; 465, 501, 564 (`rcraider`, `rcgoblin`, `rctiger`): × 30; hit
    by model 432 (`rhino`): × 15. "Hit by" here is always the last collision's entity, even in
    the explicit case.
15. If *D* > 0:
    1. If *E* is a vehicle with a driver, this vehicle has a driver and *D* > 5: one driver gets a
       "vehicle damaged by collision" event ([../ai/events.md](../ai/events.md)) — the other
       driver when *N* · (*v*ₑ − *v*) ≥ 0, else this vehicle's driver — and the vehicle reacts
       (its occupants may flee or fight, [../ai/events.md](../ai/events.md)).
    2. If *D* > 5: (a) when this vehicle has a driver and *E* is a vehicle with a driver, and not
       (this is the player's vehicle and *E* was created by a mission): *E*'s driver says one of
       three "crash" lines, picked by a ped-audio state, at volume 0.66; (b) when this is the
       player's vehicle and *E* exists: a random passenger says the "crash" line for hitting a ped
       (*E* is a ped) or the general one; (c) a global audio event 17 with this vehicle
       ([../audio/speech.md](../audio/speech.md), phase 5).
    3. Old health *h₀* = health truncated to a 16-bit integer.
    4. Health loss: player's vehicle: *D* ÷ 6 with the vehicle flag "takes less damage", else
       *D* × 0.5. Other vehicles: *D* ÷ 12 with "takes less damage"; else *D* ÷ 1.5 if *E* is the
       player's vehicle; else *D* × 0.25. **(the player's car takes twice the damage of a
       stranger's car in the same crash; cars rammed by the player take 2.67 times as much)**
    5. If the cheat "cars explode on contact" (cheat 52) is active and *E* is the player's
       vehicle: blow up (*Explosion*) with *E* as the damager.
    6. Else, if health ≤ 0 and *h₀* > 0: health = 1.0, and if *E* is model 432 and this is not
       the player's vehicle, blow up. **A collision alone never takes the health below 1**
       (except the rhino ram); the fire below does the rest.
    7. If any light changed from not-1 to 1 in this call, audio event "light broken".
16. **Engine fire check**: if health < 250 and engine status < 225: engine status = 225,
    burn timer = 0, fire starter = the last collision entity, and a random passenger says the
    "car on fire" line. Otherwise, for model 424 (`bfinject`) with health < 600: engine status
    = 200 if health < 400, else 100 (cosmetic smoke stages, render pages).

Steps 1–8 can stop the function; then step 16 does not run either.

### Part damage from a collision **[V]**

With intensity *I* = float(*J* × 4.0):

1. The component of the piece table is damaged with *I*.
2. **Piece 3 (front bumper)** also: *q* = ((*P* − position) · right) ÷ (collision box max x);
   *n* = *N* · right.
   - right wing (12) if *q* > 0.7, or *q* > 0.5 and *n* < −0.5 and *J* > 0.35 × mass;
   - else left wing (11) if *q* < −0.7, or *q* < −0.5 and *n* > 0.5 and *J* > 0.35 × mass;
   - bonnet (5) if the front bumper's status ≥ 1 and (*J* > 0.3 × mass, or the damage type is
     below 47 and rand() & 3 = 0) — collisions use type 49, so only the impulse test matters;
   - windscreen (15) if the front bumper's status ≥ 2 and *J* > 0.2 × mass.
   Applied in the order 5, 11, 12, 15.
   The bumper status is read **after** step 1 damaged it.
3. **Piece 4 (rear bumper)** also: for vans (handling model flag `IS_VAN`): rear right door (10) if
   *q* > 0.1 and *J* > 0.35 × mass, else rear left door (9) if *q* < −0.1 and *J* > 0.35 × mass;
   for every car: the boot (6) if the rear bumper's status < 2. Applied in the order 6, 9, 10.

"rand()" is the C runtime generator ([../core/random.md](../core/random.md)).

### Applying damage to a component **[V]**

*Damage(component, I)*:

1. Only for automobiles whose automobile flag "parts can be damaged" **[D]** is set (set at
   construction; scripts can clear it).
2. *x* = float(group factor × *I*). For component 15 (windscreen): *x* = float(*x* × 0.6).
   If *x* ≤ 150 (or not a number): nothing.
3. By group:
   - **Wheels (1)**: wheel status + 1, unless it is already 2. (So a hard enough wheel hit
     bursts the tyre, a second one removes the wheel **[D]** (the removal's visual: render pages).)
   - **Doors, bonnet, boot (2, 3, 4)**: *Door progress*; if it changed, *Show door state*.
   - **Wings, windscreen (5)**: the light with the same index is set to 1 (broken) — index 4
     (windscreen) writes bits that belong to no light — then as group 0, but showing with
     *Show panel state*.
   - **Bumpers (0)**: *Panel progress*; if it changed, *Show bumper state*.
   - **Engine (6)**: nothing.

**Door progress**: status 0 or 1 → the door is set to its closed angle (opening ratio 0) and
becomes 2; 2 → 3; 3 → 4 only when rand() & 7 = 0 (1 in 8); 4 stays.

**Panel progress**: 0 → 1; 1 → 2; 2 → 3 only when rand() & 1 = 0 for the windscreen (panel 4),
rand() & 7 = 0 for the others; 3 stays.

So every part needs several hits above the threshold: a door goes intact → damaged → swinging,
and only then falls off with probability 1/8 per further hit.

### Showing a part's state **[V]**

Each part's frame shows its normal atomic, its damaged atomic (shown "damaged"), or nothing
(hidden). "Has a damaged version" is the model's per-frame bit (*Damage state*).

**Show door state** (door *k*, optional "no flying part"):

1. If the vehicle has no frame for the door, stop.
2. If the doors cannot be damaged (the vehicle's door lock state is not 0, 1 or 7, see
   [../peds/](../peds/) door locks), the status is > 2 and *k* is a side door (2–5): the door is set
   to its closed angle, its status becomes 2, stop.
3. Boot (*k* = 1) with the handling model flag `NOSWING_BOOT`: status 1 becomes 4 when the model
   has no damaged boot, else 2; status 3 becomes 4. The result is stored.
4. By status:
   - **2**: shown damaged (if the model has a damaged version). If the door was not shut, its
     angle, previous angle and angular speed become 0, its frame rotation is reset (position kept)
     and the "door shut" sound of that door plays.
   - **4**: unless "no flying part": a flying part spawns from the frame — the bonnet as kind 3 with
     the "part falls off" sound, the boot as kind 4, a side door as kind 2. The frame is hidden.
   - **1 or 3**: every atomic of the frame gets the render flag "swinging part" **[?]** (render
     flag 0x400, render pages); the bonnet (*k* = 0) gets angular speed 0.2.
   - **0**: nothing.

**Show bumper state** (front or rear bumper, optional "no flying part"), only when the frame exists
and the model has a damaged version of it:

- **1**: shown damaged.
- **2**: unless the handling model flag `BOUNCE_PANELS` is set: if none of the vehicle's 4
  **bouncing panel** slots already holds this frame, the first free slot starts it with the
  bounce axis 0 and a random rest angle −0.2 − 0.3 × *r*, *r* = rand() ÷ 32767 (in −0.5 … −0.2).
  The bouncing motion is on [extras.md](extras.md) (*Bouncing panels*). The atomic is not changed.
- **3**: unless "no flying part", a flying part of kind 0; the frame is hidden.

**Show panel state** (wings, windscreen), the same frame and damaged-version test:

- **1**: shown damaged; the windscreen also plays the "glass cracked" sound.
- **2**: unless `BOUNCE_PANELS`, a free bouncing slot is looked up as for bumpers, but the only
  panels with frames (front wings and windscreen) are excluded, so no panel ever bounces; shown
  damaged.
- **3**: unless "no flying part", a flying part of kind 5; with "no flying part", the windscreen
  shatters into glass pieces instead (glass page). The frame is hidden.

### Engine fire **[V]**

Each frame, after the physics ([automobile.md](automobile.md) step 13), with *e* = the engine status
read at the start and *T* = frame time in ms (*Concepts*):

1. **Burning** when health < 250, the vehicle is not wrecked and not in water (the vehicle flag set
   when it enters deep water). Otherwise: burn timer = 0 and the fire effect, if any, is removed.
2. Burning **cars** (not helicopters or planes): if the vehicle has no fire effect, it wants
   `fire_car`. Burn timer (a float) += *T*. If burn timer > **5000**: blow up, damager = the fire
   starter.
3. Burning **helicopters and planes**:
   1. A crash state is set once (while it is 0): 2 if the aircraft is in the air, else 1.
   2. If the "explode now" argument is set (below), blow up at once.
   3. Burn timer += *T* for the small models (`rcbaron` 464, `rcraider` 465, `rcgoblin` 501,
      `rcbandit` 441, `rctiger` 564) or crash state 1; else += *T* × 0.2 (in double, then stored
      as float). Above 5000: blow up.
   4. Otherwise, on frames with an even frame counter: black smoke at the vehicle position plus
      a random offset: small models offset ±0.7 (x, y, z), velocity x, y in ±0.5, z in 0 … 0.4;
      others offset ±2.0, velocity ±1.5, z 0 … 1.0 (render pages own the particle). For a vehicle
      whose status is not 0 or 8, a non-small model explodes a little (explosion kind 2,
      [../weapons/explosions.md](../weapons/explosions.md)) when RandomRange(0, 250) < 3.
   5. Status 0 or 8 (player or remote): with no fire effect and burn timer > 2500, it wants
      `fire_large`.
4. A wanted fire effect is created at the model's **engine** position (vehicle dummy 7,
   [../formats/vehicle-config.md](../formats/vehicle-config.md)), attached to the vehicle's root
   frame, only when the vehicle has a model. When created it starts playing and a "vehicle on
   fire" event goes to the global event group ([../ai/events.md](../ai/events.md)). An existing
   effect gets the velocity move speed × 50 each frame.
5. Then, independent of 1: if *e* > 225 and health > 250: health −= 2.0. (An engine status of
   exactly 225 — what a new fire sets — does not drain; values 226–250 do.)
6. Then the **bomb timer** (*Bombs* on [extras.md](extras.md)) counts down: when it is not 0, it
   loses trunc(time step × 16.666666) ms (as an unsigned 16-bit value, floored at 0); when it
   reaches 0 in this step, the vehicle blows up with the detonating entity as damager.

**"Explode now"** for helicopters and planes is computed by the control step before the physics:
((the car mission is 57 or 58, crash missions, [../paths/traffic.md](../paths/traffic.md)) or
(status 0, health < 250 and crash state 2)) and not wrecked and ((the last collision impulse > 0
with a normal z > 0) or not in the air) and (vertical speed ≥ 0 or in water). A burning player
aircraft that took off thus explodes when it touches the ground.

**Overheat smoke** **[D]** (writer-read of the start only): while 250 ≤ health < 650, not in
water, not a plane and the vehicle is not hidden: an `overheat_car` effect (`overheat_car_electric`
for handling engine type `E`) at the engine position with strength 1 − (health − 250) ÷ 400 and
velocity = move speed × 50.

### Blowing up **[V]**

*Blow up(damager, no effect)*, for automobiles:

1. If the vehicle's "can be damaged" flag is clear, stop.
2. If the damager is the player ped or the player's vehicle: the player's havoc counter += 20,
   the chaos value += 10, stat 125 ([../game/stats.md](../game/stats.md)) += rand() % 6000 + 4000.
3. Vertical speed += 0.13; the physical flag "renders as wrecked" **[?]** is set; status = 5
   (wrecked); the time of the explosion = now.
4. The damage state is **wrecked completely**:
   1. *f* = (rand() & 0xffff) × 2⁻¹⁵, *n* = trunc(*f* × 3). With rand() ≤ 32767, *f* < 1 and *n*
      is 0, 1 or 2: wheel *n* becomes 2 (missing). One of wheels 0–2 is always missing after an
      explosion; wheel 3 never. (The scaling suggests an intended range of 0–5 or 0–3.)
   2. All 6 door statuses = 4 (missing).
   3. The two bumpers progress up to three times with the *Panel progress* rule (rand() & 7 for
      the step 2 → 3), but then lights and **all panels are reset to 0** (intact). **(original
      bug: the bumper loop has no effect)**
   4. Engine status = 250.
5. The clump's atomics get render flag 0x4000 **[?]** (render pages). For model `vcnmav` (488) a
   global flag (the news-chopper camera, [../game/camera.md](../game/camera.md)) is cleared.
   Except for `rctiger` and `rcbandit`: *Show bumper state* for both bumpers (status 0 now: no
   effect) and *Show door state* for doors 0–5 with flying parts allowed (status 4: every door with
   a frame falls off as a flying part, except side doors of a vehicle whose doors cannot be damaged,
   which are shut instead), then a flying part of kind 1 (a wheel) from frame `wheel_lf` and that
   frame's first atomic is hidden.
6. Health = 0; bomb state cleared, bomb timer 0; camera shake 0.4 at the vehicle position
   ([../game/camera.md](../game/camera.md)); occupants who are getting in are killed or thrown
   out **[?]**; the vehicle stops its siren and horn, engine off, handbrake flag off, the
   law-enforcer and "police car" counters are released (two global counters decremented when the
   flags were set).
7. A fire is started on the vehicle: strength 0.8, 7000 ms, by the damager
   ([../weapons/fire.md](../weapons/fire.md)).
8. **Explosion position**: *s* = 0.75 for automobiles and quads (subtypes 0 and 2), else 0.1.
   With three rand() calls in this order, *r*ᵢ = rand() ÷ 32767:
   position + ((−*s* + 2*s* × *r*₁) × colmax.x) × right + ((−*s* + 2*s* × *r*₂) × colmax.y) ×
   forward − (*r*₃ + 0.5) × colmax.z on the world z (colmax = the collision box maximum). The
   point is below the vehicle's centre.
9. Explosion kind 5 (small) for `rctiger` and `rcbandit`, else kind 4 (car), from the damager,
   "no effect" passed through ([../weapons/explosions.md](../weapons/explosions.md)).
10. The kill is reported for the player's statistics **[?]**.

### Weapon damage **[V]**

*Inflict damage(damager, damage type, damage D, hit point P)*:

1. If the vehicle test (*Proof flags*) fails, stop.
2. Player's vehicle (status 0) and game progress ≥ 100 %: *D* × 0.5.
3. *D* > 10, damager is the player ped or the player's vehicle, the vehicle not wrecked: havoc
   += 2, chaos += 1, stat 125 += rand() % 20 + 5.
4. **Tyre shots**: when the damager is a ped and the vehicle is an automobile or a bike. Chance
   *c* by damage type: 22, 23, 25, 28, 29, 32, 52 → 5; 24 (desert eagle) → 64; 30, 31 → 10; all
   others (26, 27, 33, 34 …) → 0. A player damager: *c* = 0 (the player never bursts tyres
   with this random rule; aimed tyre shots go through the piece of the hit, [../weapons/damage.md](../weapons/damage.md)).
   If the damager sits in a BMX/bike-subtype vehicle (subtype 9): *c* = min(*c*, 1); else, for
   `copbike` (523) whose driver is a cop (ped type 6), no burst. If the vehicle's "tyres can't
   burst" flag is clear and (rand() & 127) < *c*: the tyre nearest to *P* bursts — bikes without
   a side push, automobiles (not bike, heli, plane or boat by model flags) with the push.
5. **Fuel cap**: vehicles with the flag "explodes at fuel cap" **[?]**, when the test of step 1
   set the hit flag, the damager is a player ped and the model has a fuel cap (dummy 8,
   `petrolcap`): if the hit point is within 0.25 of the cap offset rotated by the vehicle's
   matrix (the vehicle position is **not** added; whether callers pass the hit point relative to
   the vehicle is **[?]**: if they pass a world point the test can only pass near the world origin), *D* =
   min(health, 1100).
6. Helicopters and planes without the flag "full weapon damage" **[?]**: *D* × 0.4, except damage
   types 51 (explosion), 16 (grenade), 19, 20 (rockets).
7. If health > 0:
   1. Last damage type and last damager are stored.
   2. If health ≤ *D*: health = 0; a player-ped damager commits a crime (12 for helicopters,
      16 for planes — both only without the flag of step 6 — else 20, [../ai/wanted.md](../ai/wanted.md));
      then damage type 51 (explosion): the bomb timer = (rand() & 2047) + 1000 ms with the damager
      as detonator (the wreck goes off 1–3 s later); any other type: blow up now.
   3. Else health −= *D*. For status 0, 2 or 3 and a ped damager: a "vehicle damaged by weapon"
      event to the driver and every passenger. If health went from ≥ 250 to < 250 and the vehicle
      is an automobile: engine status 225, fire starter = damager.
8. A law-enforcement vehicle hit by the player ped: wanted level +1.

### Burst tyres **[V]**

*Burst tyre(n, push)*, *n* = a wheel (0–3) or a tyre piece: 13 → wheel 0, 14 → 2, 15 → 1, 16 → 3.

1. Not for `rhino`, vehicles with the "tyres can't burst" flag, or vehicles rendering as wrecked.
2. If the wheel status is not 0, return false.
3. Wheel status = 1; stat "tyres popped" (129) + 1; the "tyre burst" sound; an AI car in the
   simple status (2) is told it slowed down at its path node ([../paths/traffic.md](../paths/traffic.md)).
4. With push: *k* = 0.03; a move impulse RandomRange(−*k*, *k*) × mass along right; a turn impulse
   RandomRange(−*k*, *k*) × turn mass along right at the point forward (the vehicle's forward
   vector, relative to the centre of mass). The vehicle is woken.
5. Return true.

The grip of a burst tyre: [tyres.md](tyres.md).

### Repair **[V]**

*Fix* (garages, scripts): the damage state is reset (all zero); for models with the handling model
flag `NO_DOORS` the four side doors are set to 4 (missing) again; the "damaged" render flag of the
vehicle is cleared; every component frame (frames 8–24) gets its rotation reset (its position
kept); all wheels 0; the four bouncing-panel slots freed. Health is set by the caller.

*Extinguish* (fire extinguisher, scripts): unless wrecked, health = max(health, 300); the fire on
the vehicle is removed; for automobiles an engine status ≥ 225 becomes 215 and the burn timer 0.

## Interactions

- [automobile.md](automobile.md): calls the collision damage every frame and the fire step after
  the physics.
- [../physics/collision.md](../physics/collision.md): records the impulse, piece, entity, point and
  normal of the strongest collision.
- [../formats/col.md](../formats/col.md): the piece byte of vehicle collision shapes.
- [../formats/handling.md](../formats/handling.md): collision damage multiplier, model flags.
- [../formats/dff.md](../formats/dff.md): the component frames and their damaged atomics.
- [../weapons/damage.md](../weapons/damage.md), [../weapons/explosions.md](../weapons/explosions.md),
  [../weapons/fire.md](../weapons/fire.md): weapon hits, explosions and fires.
- [tyres.md](tyres.md): burst and missing wheels change grip.
- [engine-transmission.md](engine-transmission.md): the engine-on flag.
- [../ai/events.md](../ai/events.md), [../ai/wanted.md](../ai/wanted.md): events and crimes.
- Audio entities (`../audio/entities/`, phase 5): part, light and tyre sounds.

## Fidelity notes

- The impulse threshold for collisions scales with mass (mass ÷ 1500 × 25); explicit hits use 25.
- The collision damage multiplier in the handling record is already scaled by 2000 ÷ mass at load
  time ([../formats/handling.md](../formats/handling.md)), so heavy vehicles take less health
  damage per impulse.
- The divisors of step 15.4 make crashes much more dangerous for the player than for traffic.
- Collisions stop at health 1; only fire, weapons and explosions finish a car.
- The front-bumper extras read the bumper status after it was updated in the same call.
- Burn and bomb timers add truncated integer milliseconds; at a high frame rate a car burns
  slightly longer than 5 s of real time.
- The upside-down health loss (4 per 20 ms) runs only for vehicles that are not the player's.

## Open questions

- Which code sets the automobile flags "not damaged upside down" and "parts can be damaged" off;
  the vehicle flags "takes less damage" and "only the player can damage it" (script commands,
  phase 4).
- The ped flag tested in step 6 (pushing peds).
