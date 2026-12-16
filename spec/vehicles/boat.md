# Boats

## Purpose

Boats are vehicles that float, are pushed by a propeller under the hull and are steered by turning
that push. This page describes the boat's frame update: how it reads the pad, how it uses the
buoyancy result, the propeller thrust, the rudder, the water resistance and damping, planing
("aquaplaning"), wave slams, the wake trail and the hull splashes, fire and blowing up, and which
non-boat vehicles use the same water code. The buoyancy computation itself is on
[../physics/buoyancy.md](../physics/buoyancy.md); the water surface on `render/water.md` (later
phase).

## Concepts

- **Boat vehicles**: the vehicle models whose IDE type is `boat` ([../formats/ide.md](../formats/ide.md)):
  430 predator, 446 squalo, 452 speeder, 453 reefer, 454 tropic, 472 coastg, 473 dinghy,
  484 marquis, 493 jetmax, 595 launch. **[O]**
- **Boat record**: the `%` line of `handling.cfg` for the vehicle's handling ID
  ([../formats/handling.md](../formats/handling.md), *boat lines*). A boat also has a normal car
  line; the boat code reads several car fields under other meanings (table in *Data*).
- **Water code**: the boat's water step (described here) is shared with one non-boat vehicle,
  the **Skimmer** (model 460, a plane on floats). See *Other vehicles on the boat path*.
- **Body axes** R, F, U (right, forward, up) and the position P, as on
  [../core/conventions.md](../core/conventions.md). *v* is the move speed, *ω* the turn speed,
  *m* the mass, *J* the turn mass, *t* the time step ([../core/timer.md](../core/timer.md)).
- **Move force** and **turn force**: the two impulse operations of the rigid body
  ([../physics/rigid-body.md](../physics/rigid-body.md)): a move force *f* changes *v* by *f*/*m*;
  a turn force *f* at an offset *r* from the centre changes *ω* through *r* × *f*. All water
  forces below are impulses of this kind; "× *t*" is written where the original multiplies by the
  time step.
- **On water**: a per-frame result of the water step: the buoyancy lifted the hull by more than a
  tenth of its weight this frame.
- **Propeller in water**: a per-frame result: the propeller point is no more than 0.5 above the
  water surface.
- **Anchored**: a boat that holds its position in x/y and its heading.

## Data

### Boat state **[V]**

| State | Type | Start value | Meaning |
|---|---|---|---|
| Boat flags | 3 bits | all set | bit 0 *on water*, bit 1 *propeller in water*, bit 2 *anchored* |
| Propeller speed | float | 0 | radians per 20 ms; drives the propeller animation and the engine sound |
| Propeller angle | float | 0 | 0 … 2π |
| Radar angle | float | 0 | the rotating part of some boats |
| Previous immersion | float | **7.0** | the immersion fraction of the last in-water frame (wave slams) |
| Splash force | 3 floats | 0 | the buoyancy force of the last in-water frame |
| Locked heading | float | **−9999.99** (= none) | the heading an anchored boat holds |
| Blow-up timer | float, ms | 0 | time spent burning |
| Killer | entity reference | none | who gets the blame when it blows up |
| Speech timer | unsigned ms | creation time | police boat crew chatter (*Police boat timer*) |
| Wake trail | up to 32 points | count 0 | (x, y), remaining life, a speed byte per point |
| Pad number | byte | 0 | the pad index used, at most 3 |
| Two propeller effect handles | – | none | the `boat_prop` particle effects |

### Values set at creation **[V]**

The boat takes the car record, the flying record ([aircraft.md](aircraft.md)) and the boat record
of its model's handling ID, and picks its colours from the model's colour list. Then:

- mass = handling mass; turn mass = handling turn mass × **0.5**; centre of mass = handling centre of mass;
- elasticity = **0.1**; buoyancy constant = the handling buoyancy constant;
- air resistance: *d* = handling drag multiplier; if *d* > 0.01 it is float(*d* × 0.5 / 1000), else *d*;
- steering, gas, brake and the raw steering input = 0;
- the physical flags "in water" and "water level query counts any depth" are set (see *Flags*);
- the boat door (only the Marquis animates it): rotation axis Z, open angle 0.31415927,
  closed angle −0.31415927, direction code 4 for model 484; ±0.62831855 and direction code 3 for
  every other boat (see [damage.md](damage.md) for doors);
- the vehicle's ammunition counter = 20.

### Boat frames **[V]** (read from the exe's data)

The boat model's frames are found by name ([../formats/dff.md](../formats/dff.md)):

| Index | Frame name | Use on this page |
|---|---|---|
| 1 | `boat_moving_hi` | the rotating part (radar) of models 430, 453, 454; thrown off when the boat blows up |
| 2 | `windscreen_hi_ok` | – |
| 3 | `boat_rudder_hi` | rudder: rotated about Z by −steering angle |
| 4 | `boat_flap_left` | Marquis: the door |
| 5 | `boat_flap_right` | – |
| 6 | `boat_rearflap_left` | rotated about Z by −steering angle |
| 7 | `boat_rearflap_right` | rotated about Z by −steering angle |
| 8 | `static_prop` | propeller 1, still version |
| 9 | `moving_prop` | propeller 1, blurred version |
| 10 | `static_prop2` | propeller 2, still version |
| 11 | `moving_prop2` | propeller 2, blurred version |

### Handling fields used by boats **[V]** (use) / **[O]** (names from the file's comment)

The boat record ([../formats/handling.md](../formats/handling.md)): thrust Y, thrust Z, thrust
application Z, aquaplane force, limit and offset, wave audio multiplier, move resistance x/y/z,
turn resistance x/y/z, camera height. The camera height is read by the camera
(`game/camera.md`), not by the boat physics.

Car-line columns the boat reads. The file's own comment for boats gives the "boat name"; the
letters it uses are shifted against the car header, so the column number here is the one that the
code reads. All conversions of [../formats/handling.md](../formats/handling.md) (*Derived car
values*) have been applied.

| Car column | Boat meaning (file comment) | Used in |
|---|---|---|
| 1, 2 | mass, turn mass (turn mass halved) | everywhere |
| 7 | buoyancy (percent submerged) | [../physics/buoyancy.md](../physics/buoyancy.md) |
| 8 traction multiplier | bank force multiplier | *Thrust*, step 4 |
| 9 traction loss | rudder turn force | *Rudder* |
| 10 traction bias | speed steer fall-off | *Rudder effectiveness* |
| 13 engine acceleration | thrust | *Thrust* |
| 17 brake deceleration | vertical wave hit limit | *Wave slam* |
| 18 brake bias | forward wave hit brake | *Wave slam* |
| 20 steering lock | rudder angle (degrees) | *Pad input* |
| 21 suspension force level | water resistance volume multiplier | *Water resistance* |
| 22 suspension damping level | water damping multiplier | [../physics/buoyancy.md](../physics/buoyancy.md) |
| 25 suspension lower limit | handbrake drag multiplier | *Handbrake drag* |
| 26 suspension bias | sideslip force | *Sideslip* |
| 29 collision damage multiplier | as for cars | *Damage* |

The game's values are listed by
`docs/spec-provenance/scripts/vehicle-kinds/boat/boat_handling.py` (not exported). **[O]**
RIO has a boat line but no model uses it; SEAPLANE's boat line serves the Skimmer.

### Flags

Runtime flags are named by role ([../core/entities.md](../core/entities.md) owns the entity flags;
the physical flags belong to [../physics/rigid-body.md](../physics/rigid-body.md)):

- entity flag 12, *hit a fixed obstacle this frame*: called **C** below;
- physical flag *in water* (also used to refill the player's breath);
- physical flag *water query counts any depth*: a water level query without it treats water
  more than 3 above the query point as no water;
- physical flag *sinking*: set when the boat blows up;
- vehicle flags *can be blown up*, *takes less damage* and *upside down in water*
  ([damage.md](damage.md), [controls.md](controls.md)).

## Behaviour

### Frame update of a boat **[V]**

Each frame, in this order:

1. Service the vehicle's audio entity. Age the wake trail (*Wake trail*). Process a delayed
   explosion ([damage.md](damage.md)).
2. **Sinking**: if the *sinking* flag is set and buoyancy constant > *m* × 0.008 × 100 / 125
   (double precision, float constants), then buoyancy constant −= *m* × 0.001 × 0.008. Not scaled by
   the time step. The boat loses lift each frame until it floats like a vehicle that is 125 %
   submerged, which sinks.
3. *Police boat timer* (below).
4. Update the model alpha (fading) and the car alarm ([extras.md](extras.md)).
5. By status ([../core/entities.md](../core/entities.md), *Status*):

   | Status | Action |
   |---|---|
   | 0 player | Clear *anchored*; locked heading = none. If there is a driver: *Pad input* with the driver's player number. Model 430: the vehicle-weapon fire step ([../weapons/firing.md](../weapons/firing.md)). Drive-by shooting. Continue. |
   | 2 simple | Clear *anchored*; locked heading = none. The simple AI step, then the generic physical step only; set *on water*, *propeller in water* and the *in water* flag. **Stop here** (no water forces, no damage, no fire, no anchor). |
   | 3 physics | Clear *anchored*; locked heading = none. The AI steering step and the AI driving step ([../paths/traffic.md](../paths/traffic.md)). Continue. |
   | 4 abandoned, 5 wrecked | Set *on water* and *propeller in water*; steering angle 0; set *in water*; clear one vehicle flag (bit 5 of the first vehicle flag byte, meaning **[?]**, see [damage.md](damage.md)); brake 0.5; gas 0. If the 3D distance to the player's position is more than **150**: move speed and turn speed = 0, **stop here**. Otherwise continue (a nearby empty boat gets full physics). |
   | 1, 6 and above | Nothing. Continue. |

6. *Propeller speed*.
7. *Damage*, then *Fire*.
8. Remember **C** (entity flag 12) and **H** = (collision impulse > 0 and the z of the last
   collision impact velocity > 0.1). Both are taken **before** the next step.
9. The generic physical step ([../physics/rigid-body.md](../physics/rigid-body.md),
   [../physics/collision.md](../physics/collision.md)).
10. The *water step* with the boat record, the *previous immersion*, C and H.
11. If the boats-fly cheat ([../game/cheats.md](../game/cheats.md)) is active: the aircraft
    aerodynamics step in mode 5 ([aircraft.md](aircraft.md)).
12. *Anchor*.

H is true after a collision that pushed the boat upwards: the boat hit the shore, a ramp or a
vehicle from above. The water step treats such a frame as "beached" and skips most water forces.

### Pad input **[V]**

Runs for the player's boat (status 0) with a driver.

1. Pad number = the driver's player number, stored as at most 3 (the pad read uses the
   unclamped number).
2. Brake: *b* = *b* + (pad brake / 255 − *b*) × 0.1 (no time step), clamped to 0 … 1.
3. If *b* < 0.05: *b* = 0 and gas = pad accelerate / 255. Otherwise gas = −*b* × 0.3. So the
   brake button is reverse at 30 % at most, and it wins over the accelerator once it passes 0.05.
4. Raw steering *s* (−1 … 1):
   - Normal: *s* += (−stick × 0.0078125 − *s*) × 0.2 × *t* (stick −128 … 128; left is negative
     stick, positive *s*).
   - With mouse steering switched on ([../core/input.md](../core/input.md)): when the mouse moved
     in x, or (when it did not move) while a mouse steering is still active, the stick is 0 and
     *s* ≠ 0: *s* −= mouse x × 0.0035 (unless the pad's look-around field is set), the mode is
     marked "mouse", and if |*s*| < 0.5 or that pad field is set, *s* ×= 0.985^*t*. When the
     mouse did not move, the stick is 0 and the mode is "mouse", *s* is left as it is. Otherwise
     the normal formula runs and the mode is cleared.
5. Clamp *s* to −1 … 1. Steering angle = (steering lock × 3.1415927 / 180) × *s* × |*s*|
   (radians, quadratic in the input).

### Propeller speed **[V]**

For status 0, 3 and 8 (player, AI, remote control):

- target = 0, rate = 0.01;
- if gas ≠ 0: rate = 0.05 (0.01 × 5);
- gas > 0: target = 0.18 + (0.34 − 0.18) × gas; gas < 0: target = 0.18 + (0.18 − 0.05) × gas;
- propeller speed += (target − propeller speed) × rate × *t*.

So an idling boat (gas 0) spins down towards 0 at rate 0.01. For all other statuses, if the speed
is above 0 it is multiplied by 0.95 each frame (no time step).

### Damage **[V]**

*dmg* = handling collision damage multiplier × the frame's collision impulse
([../physics/collision.md](../physics/collision.md)). If *dmg* > 25, status ≠ 5 and health ≥ 250:

1. Status 0 and the game's progress percentage (float statistic 0 × 100 / float statistic 1,
   0 when statistic 1 is 0, at most 100) ≥ 100: *dmg* ×= 0.5.
2. The player's own vehicle: health −= (*dmg* − 25) × 0.5, or (*dmg* − 25) / 6 with *takes less
   damage*.
3. Any other boat: if *dmg* > 60 and there is a driver, the driver says speech context 68
   (`audio/speech.md`); health −= (*dmg* − 25) × 0.25, or / 12 with *takes less damage*.
4. If health ≤ 0 now and was > 0 before: health = 1 and the killer = the entity of this
   collision. A collision cannot destroy a boat directly; fire does.

### Fire **[V]**

If health ≤ 460 and status ≠ 5:

1. Only when |x − camera x| < 200 and |y − camera y| < 200 (else nothing happens this frame; the
   timer is kept).
2. Fire offset (body space): model 452 (0.4, −2.4, 1.8), model 453 (2, −1, 1.5), others
   (−1.5, −0.5, 2.2) (the values include a final +1 on z).
3. If health < 250: if the boat has no fire effect and has a render object, create the
   `fire_car` particle effect at that offset on the boat's frame and play it; when created, a
   "vehicle on fire" event goes to the global event group ([../ai/events.md](../ai/events.md)).
   Then blow-up timer += the frame's milliseconds (trunc(*t* / 50 × 1000)); if the timer
   > 5000: blow up, blaming the killer.

Otherwise (health > 460, or wrecked): blow-up timer = 0 and the fire effect is removed.

A boat between 250 and 460 health neither burns nor resets: it keeps its timer.

### Blowing up **[V]**

Only if the boat *can be blown up*:

1. vertical speed += 0.13; status = 5 (wrecked); set the *sinking* flag; set one render-visibility
   flag on every atomic of the model (its meaning belongs to the render pages **[?]**); health = 0;
   bomb timer = 0.
2. Camera shake 0.4 at the boat; the general wreck clean-up of a vehicle ([damage.md](damage.md));
   the bomb bits and two vehicle flags are cleared; the boat stops being a law enforcer.
3. Explosion of type 6 at the boat's position, no delay, with sound, camera shake −1 (default),
   invisible when the caller asked for no effect ([../weapons/explosions.md](../weapons/explosions.md));
   the kill is counted for the player's kill-frenzy statistics.
4. If frame 1 (`boat_moving_hi`) has a visible atomic: a temporary object (model 379) is created
   with a copy of that atomic at the frame's world matrix: mass 10, turn mass 25, air resistance
   0.99, elasticity 0.1, buoyancy constant 0.10666668, the "flying part" entity flag (19) set,
   removed after 20 000 ms. Its move speed is the boat's x and y; z = 0.3 if the boat's U.z > 0,
   else 0. Its turn speed is (0.5, 2 × boat ω.y, 2 × boat ω.z). Its position is pushed by the unit
   vector from the boat's position to its own, plus (when the boat's U.z > 0) the boat's U
   (not normalised again). It is added to the world, and the original atomic is hidden.

A wrecked boat then sinks (*Frame update*, step 2).

### Water step **[V]**

Inputs: the boat record *B*, the previous immersion (by reference), C, H. Used by boats and the
Skimmer. All "× *t*" products and comparisons are computed in extended precision with the
constants as written; intermediate vectors are stored as single floats.

#### 1. Buoyancy and the on-water test

1. Call the boat buoyancy of [../physics/buoyancy.md](../physics/buoyancy.md) with the
   buoyancy constant and C (with C set, the buoyancy does not apply its own per-point turn
   forces). It returns a force **N** (an impulse for this frame) and a turn point **T** (world
   offset), and leaves the **immersion fraction I**.
2. If it reports no water: clear *in water*, *on water* = false, and go to step 9 (nothing else).
3. If N.z ≤ *m* × 0.1 × 0.008 × *t* (a tenth of the weight's impulse): clear *in water*,
   *on water* = false, clear *upside down in water*.
4. Else set *in water*, *on water* = true. If U.z < −0.6 and |v.x| < 0.05 and |v.y| < 0.05: set
   *upside down in water*; if there is a driver, the driver's *in water* flag is set and: a player
   driver runs the under-water breath update at rate 1.0 (breath, then drowning damage,
   [../peds/player.md](../peds/player.md)); another
   driver gets a damage event of weapon type 53 (drowning) on body part 3
   ([../weapons/damage.md](../weapons/damage.md)). Otherwise clear *upside down in water*.

#### 2. Buoyancy force

1. Skimmer only: if U.z < −0.5 and |v.x| < 0.2 and |v.y| < 0.2, the move force is N × 0.03
   (an upside-down Skimmer barely floats).
2. Move force N (or the scaled one).
3. If C: turn force N × 0.4 at T (the unscaled N).

#### 3. Skimmer flip recovery

Skimmer only. Runs while the recovery timer is set, or when the plane is nose-down in water:
F.z < −0.5, U.z > −0.5, v.z < −0.15, and
*m* × 0.01 × 0.008 × *t* < N.z < *m* × 0.4 × 0.008 × *t*.

1. Turn force F × (F.z × −0.00017 × N.z × *J* × *t*) at offset U.
2. *on water* = false (so no planing this frame).
3. Move force F × (−0.5 × *m* × (v · F)): removes half the forward speed.
4. Timer: if 0, it becomes the game time in ms + 300 (as float); else, when it is below the game
   time, it becomes 0.

#### 4. Planing (aquaplane)

If not H, *on water* and U.z > 0:

1. *f* = |v|² × (*B* aquaplane force × N.z) × *t* × 0.5.
2. Lift = (gas + 1) × *f* for the Skimmer; for boats gas × *f* when gas > 0.05, else 0.
3. Lift = min(lift, *B* aquaplane limit × 0.008 × *m* × *t*).
4. Move force U × lift; turn force U × lift at T − F × *B* aquaplane offset.

The lift grows with the square of the speed and with how deep the hull sits; the offset puts it
ahead of (negative offsets: behind) the turn point, so it pitches the bow up.

#### 5. Propeller, thrust and rudder

The player's pad is taken when status is 0 and the driver is a player.

Only when U.z > −0.6 (not capsized):

1. *s* = 1; if |gas| ≤ 0.05: *s* = √(v.x² + v.y²); if *s* ≤ 0.01 skip to step 6 (a boat at rest
   with no gas gets no propeller or rudder forces).
2. **Wake**: a boat that is *on water* with *s* > 0.05 adds a wake point at its position (*Wake
   trail*).
3. **Rudder effectiveness** *k* = 1. For status 0: *k* = (v · F) × speed steer fall-off (car
   column 10); halved while the handbrake is pressed; *k* = clamp(1 − *k*, 0, 1). Faster forward
   speed means a smaller rudder angle.
4. **Propeller point**: Q = rotate((0, *B* thrust Y × collision box min y, *B* thrust Z ×
   collision box min z)) (body offset towards the stern and keel; collision box of the model,
   [../formats/col.md](../formats/col.md)). W = P + Q. Angle *a* = −steering angle × *k*;
   σ = sin *a*, γ = cos *a* (single precision).
5. Query the water level L at W (with waves, any depth). If L ≤ W.z − 0.5: clear *propeller in
   water* and skip to step 6. Else *d* = L − W.z + 0.5; depth factor *w* = *d*² if *d* ≤ 1, else 1;
   set *propeller in water*.
6. **Thrust** (when |gas| > 0.01 and not the Skimmer):
   1. Direction D = rotate((−σ, γ, −|steering angle|)).
   2. Thrust **Th** = D × *w* × gas × 40 × engine acceleration × *m* (in this order).
   3. If Th.z > 0.2: Th.z = 0.2 + (Th.z − 1.2)².
   4. Not H: move force Th × *t*; turn force Th × *t* at Q − U × *B* thrust application Z; then
      the **bank** turn force R × (−(R · Th) × bank force multiplier) × *t* at offset U.
   5. H (beached): if gas < 0, Th.x and Th.y ×= 5; Th.z = max(Th.z, 0); only the move force
      Th × *t*. (Reversing off a beach is five times stronger; there is no turning.)
7. **Rudder** (when not H, and |gas| ≤ 0.01, or the Skimmer, or |gas| < 0.5):
   1. *r* = (v · F) × rudder turn force (car column 9); *r* = min(*r*, *J* × 0.01).
   2. If |gas| > 0.01: *r* ×= (0.55 − |gas|) × 2.6 for status 0, × 5.0 otherwise.
   3. If gas < 0 and *r* > 0, or gas > 0 and *r* < 0: *r* = −*r*.
   4. *x* = −σ × *r* (kept in double precision). Side force S = rotate((*x*, 0, 0)) × *w*. Move force
      S × *t*; turn force S × *t* at Q.
   5. Turn force R × (*x* × 0.75 / *k* × max(*t*, 0.01)) at offset U.

   So with the throttle above half, the rudder gives no side force and the boat turns only
   through the angled thrust; at low throttle or when coasting the rudder works and its force
   grows with forward speed.

#### 6. Sideslip and handbrake drag

1. **Sideslip** (when car column 26 ≠ 0): c = F × (0, 0, 1) (the horizontal right direction);
   *vd* = c · v; c′ = (c.x − 0.3 c.y, c.y + 0.3 c.x, c.z); move force
   c′ × −(sideslip force × 0.1 × *m* × I × *vd* × *t*). It opposes sideways drift; c′ is c plus
   0.3 × c turned 90° counter-clockwise about Z, so the push also has a component along F (not
   normalised).
2. **Handbrake drag** (status 0 and the handbrake pressed): *vf* = v · F; if *vf* > 0: move force
   F × (−handbrake drag × *vf* × 0.1 × *m* × I × *t*).

#### 7. Water resistance and turn damping

1. If *on water*, not H and not C: **water resistance**:
   1. *q* = water resistance volume multiplier (car column 21) × 0.001 × I² × *m*; × 30 for the Skimmer.
   2. *K* = ((v · F)² + 0.05) × *q*; *n* = 1 / |*K* + 1|; *e* = *t* × 0.5.
   3. Factors f = (( *B* move resistance x × *n*)^*e*, (… y × *n*)^*e*, (… z × *n*)^*e*).
   4. Take v into body space, multiply each component by its factor, take it back to world space.
   5. Turn force F × (*m* × (f.y − 1) × body v.y after scaling) at offset −U: the forward drag acts
      below the centre and pitches the bow down when slowing.
   6. World v.z: if > 0, ×= f.z; else ×= (f.z + (1 − f.z) × 0.5). Rising is damped twice as
      strongly as sinking.
2. If not C, and (not the Skimmer, or its recovery timer is 0): **turn damping**:
   1. g = (*B* turn resistance x^*t*, y^*t*, z^*t*).
   2. ω into body space. g.x ×= 1 / (1000 × ω.x² + 1). ω.y ×= g.y; ω.z ×= g.z; ω.x is not changed
      directly. ω back to world space.
   3. Turn force U × (*J* × (g.x × ω.x − ω.x)) at offset F + rotate(centre of mass): pitch is
      damped through an impulse, so pitch damping strengthens with the pitch rate.

#### 8. Wave slam

*d* = (I − previous immersion) × 10000, truncated to a signed 16-bit integer.

If not H, *on water* and U.z > 0:

1. *a* = *d* × *B* wave audio multiplier; if *a* > 200 the vehicle's audio gets a wave-hit event
   (event 99) with volume *a* (`audio/entities/` vehicle page).
2. If *d* > 200: *up* = 0.001 × *d* × |v|²; if *up* + v.z > vertical wave hit limit (car
   column 17): *up* = limit − v.z; *up* = max(*up*, 0). Brake = F × (*d* × −0.01 × forward wave hit
   brake (car column 18)) × (v · F). Force = *m* × (Brake + (0, 0, *up*)): move force, and turn
   force at T.

A wave slam happens when the hull suddenly sinks deeper: the boat is thrown up (at most to the
vertical speed limit) and braked along its heading.

#### 9. End

- Boat: splash force = N; previous immersion = I.
- Other vehicle (Skimmer): if it is an automobile-based vehicle, store |N| for its splashes;
  previous immersion = I.
- When step 1.2 ended the step early, the previous immersion and the splash force are **not**
  updated.
- Boat: *on water* flag = the result.

### Anchor **[V]**

If *anchored*: v.x = v.y = 0 (v.z kept). Heading *h* = atan2(−F.x, F.y). If the locked heading is
none, lock *h* and end the frame. Else rotate the matrix about world Z by (locked − *h*) and put the
position back where it was.

Because statuses 0, 2 and 3 clear *anchored* every frame, an anchor holds only an empty or wrecked
boat (or another status). A new boat starts anchored. Script command 803 (`0x323`) sets or clears
the anchor ([../script/commands.md](../script/commands.md)); replay playback clears it.

### Wake trail **[V]**

**Ageing** (every frame, before anything else): walk the points from 0 up: a point with life ≤ 0
ends the trail there (count = its index); a point with life ≤ *t* gets life 0 and ends the trail;
otherwise its life −= *t*. After 32 points the count is not changed.

**Adding** (from the water step, with the boat's position):

1. Speed byte = low 8 bits of trunc(|v| × 100) (3D speed).
2. If point 0 has life ≤ 0 (no trail): point 0 = (x, y), the byte, life **150**; count = 1.
3. Else, only if the squared horizontal distance from the boat's **current** position to point 0
   is more than **4** (2 × 2): shift points up by one, up to index *n* = min(count, 31) for the
   player's boat (status 0), min(count, 20) for a mission vehicle, min(count, 15) for others; put
   the new point at 0 with life 150; if count < 32, count += 1.

**(original behaviour)** For AI and mission boats the count keeps growing to 32 although only the
first 16 or 21 entries are shifted: the extra entries are stale points that age away. A faithful
renderer draws them as the original does. The trail is drawn by the water renderer for up to four
boats near the camera (`render/water.md`).

### Splashes **[V]**

Run from the boat's pre-render with *S* = |splash force|, and for the Skimmer (in water) with its
stored |N|.

1. Only if |v|² > 0.0025, U.z > 0, the camera is not in first-person forward view, the vehicle is
   on screen, and (its AI mission is not 1, or bit 1 of the frame counter is 0); and the
   horizontal distance *dist* to the camera is < 80.
2. *S*′ = |v| × 0.075 × *S*. Skimmer: *S*′ ×= 3, cap 0.5; boats: cap 1.0. If *S*′ > cap use the
   cap; else continue only when *S*′ > 0.15.
3. *a* = *S*′ × 0.75; AI mission 1: *a* = min(2*a*, 1).
4. Alpha = trunc(128 × *a*), at most 64. Speed scale = 10*a*. Size = 10*a* + 0.75.
   Life = rand(0.8, 1.2) × (2*a* + 0.3) (random call 1). If *dist* > 50: alpha =
   trunc(alpha × float((80 − *dist*) / 30)).
5. Particle multipliers: colour 1, 1, 1; alpha min(alpha / 255, 1); size min(size × 0.1, 1);
   life min(life × 0.2, 1).
6. Two particles of the boat splash particle system (`render/` effects page), each with the
   extra values (0, −1, 1.2, 0.6, no flag):
   - left at P + rotate((box min x × 0.7, box max y × 0.5, 0)), velocity
     10*a* × (−F × r₁ − R × r₂ + U × r₃);
   - right at P + rotate((box max x × 0.7, box max y × 0.5, 0)), velocity
     10*a* × (−F × r₄ + R × r₅ + U × r₆);
   - r₁, r₃, r₄, r₆ = rand(0.8, 1.2), r₂, r₅ = rand(0.3, 0.7), called in the order r₁ … r₆ after
     the life call; the right side's calls come after the left particle is added.
   - Skimmer: the x factor is 0.25 and z = box min z × 0.85.

The random function is the float range helper of [../core/random.md](../core/random.md). Early
exits consume no random numbers.

### Pre-render animation **[V]**

1. The general vehicle pre-render ([automobile.md](automobile.md)). The ground-contact brightness
   is set to 0.5.
2. Frames 3, 6, 7 are rotated about Z by −steering angle.
3. Propeller: blur alpha *A* = trunc((1 − min(propeller speed × 2 / (π/8), 1)) × 255). Propeller
   angle += propeller speed × *t*, then 2π is subtracted while it is above 2π (extended
   precision; stored once). Pair 1 (frames 8, 9) has direction +1, pair 2 (10, 11) −1: the still
   frame is rotated about Y by 2 × direction × angle and drawn with alpha *A*; the blurred frame is
   rotated by −direction × angle with alpha max(150 − *A*, 0).
4. Marquis (484): its door frame (4) is moved by the door logic ([damage.md](damage.md)) with the
   previous frame's speeds.
5. Models 430, 453, 454: frame 1 is rotated about Z by the radar angle; the radar angle +=
   *t* × 0.02 (also without the frame).
6. Two speed values for the door logic of the next frame: move speed + friction move speed, turn
   speed + friction turn speed.
7. `boat_prop` effects at frames 8 and 10: created once (played, local particles). While *in
   water*: played again if they were stopped, moved to the frame, and their time scale set to
   min(2 |v|, 1). While not in water: stopped if playing.
8. *Splashes* with *S* = |splash force|.

### Drawing **[D]**

After drawing the boat model, the renderer draws a quad inside the hull that writes depth only
(no colour), so the water surface is not drawn inside the boat. Its corners are per model. The
details belong to `render/water.md`.

### Police boat timer **[V]**

If the player has a wanted level, this boat is model 430, the player's vehicle is a boat (its
model flags' type is IS_BOAT), the boat's AI mission is 2 … 5 or 21, and the game time is past its
speech timer: speech timer = game time + 4500 + (rand() & 4095). Nothing else uses the timer here.

### Other vehicles on the boat path **[V]**

- **Skimmer** (model 460, a plane, handling SEAPLANE): in the automobile control step
  ([automobile.md](automobile.md), [aircraft.md](aircraft.md)) it runs the *water step* with
  SEAPLANE's boat record, its own previous-immersion value, C and H (same definitions), instead of
  the generic buoyancy. Afterwards its *water query counts any depth* flag follows its *in water*
  flag. Its plane pre-render calls *Splashes* while it is *in water*. Its special cases are marked
  "Skimmer" above (no propeller thrust, rudder always available, planing with gas + 1, flip
  recovery, 30 × water resistance, splash factors).
- **Vortex** (model 539, the hovercraft) is a plane-type vehicle and does **not** use the boat
  path: its water behaviour is in [automobile.md](automobile.md).
- No other vehicle calls the water step. The boat code contains Skimmer branches that boats never
  reach (propeller idle speed, flight in mode 3).

### Other boat behaviour **[V]**

- Height above road: −(collision box min z).
- Moving the boat by script (teleport): removed from the world, placed, optionally its rotation
  reset, move and turn speed set to 0, added again.

## Interactions

- Reads: pad ([../core/input.md](../core/input.md), [controls.md](controls.md)), handling
  ([../formats/handling.md](../formats/handling.md)), water level (`render/water.md`), collision
  box ([../formats/col.md](../formats/col.md)), the camera position, the player's position and wanted level.
- Calls: buoyancy ([../physics/buoyancy.md](../physics/buoyancy.md)), impulses
  ([../physics/rigid-body.md](../physics/rigid-body.md)), AI driving
  ([../paths/traffic.md](../paths/traffic.md)), explosions
  ([../weapons/explosions.md](../weapons/explosions.md)), events ([../ai/events.md](../ai/events.md)),
  particles (`render/`), audio (`audio/`).
- Written for others: *on water* and *propeller in water* (engine and water sounds), the wake
  trail (water renderer), propeller speed (engine sound).
- Related vehicle pages: [automobile.md](automobile.md), [engine-transmission.md](engine-transmission.md),
  [controls.md](controls.md), [damage.md](damage.md), [aircraft.md](aircraft.md).
- Maths helpers: [../core/math.md](../core/math.md) (rotate, transpose, pow, atan2).

## Fidelity notes

- The on-water threshold, the sideslip and handbrake drag, the brake smoothing and the splash size
  factor all use **0.1** (single-precision 0.1 widened to double).
- Thresholds are compared in extended precision against double constants; two different "0.05"
  constants exist: the exact double 0.05 (upside-down speed test, wake test) and float 0.05
  (gas tests, the 0.05 inside the water resistance). The difference matters only at the boundary.
- The water step takes C and H **before** the physical step of the same frame.
- **(original bug)** The player's pad is fetched only when the driver is a player, but for status
  0 the rudder-effectiveness and handbrake reads use it unconditionally: a status-0 boat whose
  driver is not a player (or that has no driver) reads through a missing pad and crashes the
  original. A faithful engine treats that pad as "handbrake not pressed".
- **(original bug)** *k* can be 0 (fast forward on the player's boat, *k* clamped): the last rudder
  turn force divides by it and gives an infinite (or NaN, when *x* = 0) impulse. Reproduce only
  if NaN propagation is wanted; the case needs (v · F) × fall-off ≥ 1, which the game's values
  reach only at very high speed.
- If the water level query at the propeller fails, L keeps the value of *s* from step 5.1
  **(original behaviour)**.
- Wave slam *d* is truncated to 16 bits; a fall into water from height gives a large *d*.
- The first in-water frame after creation has previous immersion 7.0, so *d* is negative: no slam.
- The anchor works only for non-driven boats.
- Sinking uses no time step: a wrecked boat sinks faster at higher frame rates.
- Propeller speed decay × 0.95 also uses no time step.
- A boat in status 2 (simple) does no water physics at all; it is kept afloat by its path code.
- Boats far (> 150) from the player when empty are frozen in place each frame.
- The splash alpha and fade use truncation, not rounding.

## Open questions

- The initial value of the Skimmer's previous-immersion field is not established on this page
  ([aircraft.md](aircraft.md)). **[?]**
- Two wake-distance helper functions exist in the exe (a wake "hit" test near a point and a wake
  strength at a point) but nothing calls them. **[?]**
- The exact meaning of the depth-only hull quad's per-model corners (left to `render/water.md`). **[?]**
