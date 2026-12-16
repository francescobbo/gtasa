# Tyres: the wheel friction model

## Purpose

The tyre model turns each touching wheel's slip into a change of the car's move and turn speed.
It decides how much grip a wheel has (handling traction, surface adhesion, wetness, suspension
load, front/rear bias), how much of the wheel's forward and sideways slip it cancels this step, how
the drive and brake impulses enter, when the limit is exceeded (the wheel spins, skids or locks),
and how burst tyres, the handbrake, burnouts and soft ground change this. A faithful engine must
reproduce these rules exactly: they decide the whole driving feel. The suspension, which supplies
the contact and the load, is on [suspension-and-wheels.md](suspension-and-wheels.md); the frame
order on [automobile.md](automobile.md).

## Concepts

- **Speed-change units.** The tyre model works in speed changes, not forces: a wheel "force" *X*
  (metres per step) becomes a move impulse mass × *X*, so it changes the car's move speed by
  exactly *X*, plus a turn impulse at the contact point. "Grip" *A* is the largest speed change
  one wheel may give in one step.
- **Wheel axes**: at each touching wheel, the **wheel forward** *w*f is the car's forward vector
  projected onto the ground plane (the contact normal) and normalised; the **wheel right** *w*r =
  *w*f × normal, normalised. Steered wheels rotate both about the normal by the steer angle.
- **Slip**: the contact speed *v* ([automobile.md](automobile.md), *Wheel contact points*) split
  into the forward part *v*f = *w*f · *v* and the side part *v*s = *w*r · *v*.
- **Wheel state** **[V]** (values): 0 **normal**, 1 **spinning** (drive exceeds grip), 2
  **skidding** (sideways or brake/rolling limit exceeded), 3 **locked** (brake above grip). The state
  of the previous step lowers this step's grip; the state is read by skidmarks, smoke and audio.
- **Driven wheels**: drive type `F` = 0 and 2, `R` = 1 and 3, `4` = all
  ([formats/handling.md](../formats/handling.md)).
- **Wheel pair**: the two wheels of one axle, processed together: front = wheels 0 and 2, rear =
  1 and 3.

## Data

Read from the handling record ([formats/handling.md](../formats/handling.md)): traction multiplier,
traction loss, traction bias, brake deceleration (converted), brake bias, suspension force level,
suspension front/rear bias, anti-dive multiplier, drive type, handling flags. Per car: wheel
states, tyre temperature, car traction factor ([automobile.md](automobile.md#data)). Per surface:
adhesion group and wet grip ([formats/surface-data.md](../formats/surface-data.md)).

Three engine-wide one-bit flags, set by every call of the per-wheel step (*Per-wheel friction*):
"driving", "braking" and the **sticky "already lowered"** flag (see *Fidelity notes*).

Constants (single precision):

| Value | Use |
|---|---|
| 0.0039999997 (= float(0.0004 × 10)) | traction scale |
| 0.2 | grip loss per unit of gas pedal while spinning |
| 0.3 | spin/skid threshold share |
| 0.13, 0.3 | burst tyre random side slip (range, speed cap) |
| 0.1, 0.6, 200, 500 | rolling resistance factors and mass threshold |
| 0.9 | rolling resistance base (the second of the five handling constants of [formats/handling.md](../formats/handling.md)) |
| 4.0 | steering limit grip factor |
| 20000 | handbrake brake value |

## Behaviour

### Traction value **[V]**

Once per control step, before the wheel pairs ([automobile.md](automobile.md), step 12.12):

1. *T* = traction multiplier × 0.0039999997 × 0.25. For physics-AI cars (status 3) also × the
   car traction factor (1.0 unless a script changes it, script page).
2. *T* = *T* / velocity divisor (1.0, see [automobile.md](automobile.md#fidelity-notes)).
3. *T* × 4 with the perfect-handling cheat; else `vortex` with zero throttle: × 4.
4. If the car is **not** the player's vehicle and (chase flag 1 or the perfect-handling cheat):
   *T* × 1.2 and the drive acceleration × 1.4; if moreover (chase flag 2 or the cheat): *T* × 1.3
   and acceleration × 1.4 again.

**Chase flags** (set by the status step for AI cars, [automobile.md](automobile.md#control-by-status)):
flag 1 when the player is in a vehicle, has a wanted level above 3, this car's mission is one of
the four chase/ram missions (AI page) and the player moves faster than 0.3; flag 2 in addition when
the player is faster than 0.4 and this car slower than 0.3, or this car is more than 50 m from the
player. `rcbandit` (not towed) always has flag 1.

### Steering limit **[V]**

Before the wheel pairs. If forward speed *v* > 0.01, wheel 0 or wheel 1 has its contact timer
above 0 (the two **left** wheels **(original behaviour)**) and the car is player-controlled:

1. *q* = 4.0 × 4.0 × *T* × 4.5 / *v*² (4.5 is the adhesion of `WHEELBASE` against `TARMAC`,
   i.e. RUBBER against ROAD, read from the table every time).
2. factor = asin(min(*q*, 1)) / (steering lock × π / 180), π as a float.
3. factor = 1 if counter-steering (steer < 0 and side speed > 0.05, or steer > 0 and side speed
   < −0.05; side speed = right · move speed) or the handbrake is on.
4. factor = min(factor, 1).

Otherwise factor = 1. The steer angle is multiplied by the factor (it stays reduced: the next frame
starts from the controls' new value, [controls.md](controls.md)).

Worked example (derived, not measured): `admiral`, traction multiplier 0.65, steering lock 30°:
*T* = 0.00065, *q* = 0.0468 / *v*². At *v* = 0.5 (25 m/s, 90 km/h) *q* = 0.187, asin = 0.188 rad =
10.8°, factor 0.36: at most 10.8° of steer. Below *v* ≈ 0.216 the full lock is allowed.

### Wheel pair **[V]**

Front pair (0, 2) with the steer angle (no steer with STEER_REARWHEELS); rear pair (1, 3) with
−steer angle for STEER_REARWHEELS, the second steer angle for HB_REARWHEEL_STEER, else no steer.
Order: front then rear; rear then front with PROC_REARWHEEL_1ST. Every pair gets the same
contact speeds (computed once before both pairs), the traction value *T*, the drive acceleration
*a* and the brake impulse *B*. For one pair:

1. **Driven**: front pair when drive type ≠ `R`; rear pair when drive type ≠ `F`.
2. Suspension bias *sb* = 2 × suspension front/rear bias (front), 2 − 2 × bias (rear).
3. **Rear pair only**:
   - handbrake on and no HB_REARWHEEL_STEER: *B* = 20000 (the rear wheels lock);
   - else driven and **burnout** ([controls.md](controls.md)): *B* = 0, *T* = 0 (the wheels spin
     with no grip), and a yaw push (*Burnout*, below);
   - else without NOS_INST and drive type ≠ `F`: *T* × tyre temperature.
4. If at least one wheel of the pair has its contact timer above 0:
   1. Steer given: sin and cos of it.
   2. "Neutral" = handling flag NPC_NEUTRAL_HANDL and the car is neither player- nor
      remote-controlled. Brake bias *bb* and traction bias *tb*: 1.0 each if neutral, else front:
      2 × brake bias, 2 × traction bias; rear: 2 − 2 × brake bias, 2 − 2 × traction bias.
   3. For each wheel of the pair with contact timer above 0 (first wheel first):
      1. Wheel axes from the stored contact normal (*Concepts*). If steered, rotate: *w*f' =
         cos × *w*f − sin × *w*r, *w*r' = sin × *w*f + cos × *w*r. (`hydra`: the second wheel of
         the front pair only.)
      2. **Grip** *A* = adhesion(`WHEELBASE`, ground surface) × *T*
         ([formats/surface-data.md](../formats/surface-data.md), *Adhesive limit*). For the
         **player's** car (status 0) only:
         *A* × wet multiplier of the ground surface;
         *A* × min((1 − *e*) × 4 × suspension force level × *sb*, 2.0) (the **load factor**: 1.0 at
         the rest extension, 0 for a wheel off the ground, at most 2);
         *A* × 1.4 with OFFROAD_ABILITY2, else × 1.15 with OFFROAD_ABILITY, when the ground's
         adhesion group is above ROAD (LOOSE, SAND or WET).
      3. Burst tyre (damage status 1): *A* × the car's wheel damage factor (damage page) and the
         burst flag on.
      4. Per-wheel friction (next section) with: thrust = *a* if the pair is driven, else 0;
         brake = *B* × *bb*; grip = *A* × *tb*; the number of wheels on the ground *n*.
      5. Store the new state; but a driven wheel that would be "spinning" while the gas pedal is
         negative (reversing) is stored as normal.
5. **Tyre temperature** (rear pair, without NOS_INST): during a burnout of a driven pair with
   wheel 1 or 3 spinning: temperature + 0.001 × *t*, at most 3.0. Otherwise, when above 1:
   temperature = 1 + 0.995^*t* × (temperature − 1).
6. Wheels of the pair with contact timer 0 spin freely
   ([suspension-and-wheels.md](suspension-and-wheels.md#wheel-spin)).

The AI and remote cars thus get grip without wetness, load or off-road factors, and keep it for
up to 4 steps after the wheel leaves the ground (the contact timer); the player's grip falls to 0
as soon as the wheel's extension is 1.

### Per-wheel friction **[V]**

Inputs: *w*f, *w*r, contact speed *v*, contact offset *p* (from the car position), *n*, thrust,
brake, grip *A*, wheel index, state *s* (previous), burst flag.

1. *v*f = *w*f · *v*. **Mode**: brake ≠ 0 → "braking"; else thrust ≠ 0 → "driving"; else
   "rolling". (Two engine-wide flags record braking and driving.)
2. *A* = *A* × *t*.
3. If *s* ≠ normal: set the sticky flag; *A* × traction loss; if *s* = spinning and the car is
   player- or remote-controlled: *A* × (1 − |gas pedal| × 0.2).
4. *s* ← normal.
5. Side force *X*s: *v*s = *w*r · *v*. If *v*s ≠ 0: *X*s = −*v*s / *n*; for a burst tyre add
   *r* × min(*v*f, 0.3) with *r* = −0.13 + 0.26 × (`rand()` / 32767) (one `rand()` call, only
   when *v*s ≠ 0). Else *X*s = 0.
6. Forward force *X*f:
   - **driving**: *X*f = thrust; clamp *X*s to [−*A*, *A*].
   - **braking or rolling**, if *v*f ≠ 0: *X*f = −*v*f / *n*. Rolling with |gas| < 0.01: brake ←
     the **rolling resistance**: 0 for planes; 0.9 × 0.1 / mass when the handling mass < 500;
     else 0.9 / mass (× 0.2 for `rcbandit`, which cannot occur with its mass) (and
     0.9 × 0.6 / (mass + 200) for one vehicle type value that cars never have **[?]**). With
     |gas| ≥ 0.01 a rolling wheel keeps brake = 0. Then if brake > *A* (strict): *X*f stays
     unclamped, and if |*v*f| > 0.005 (strict) *s* = **locked**; otherwise (brake ≤ *A*) clamp
     *X*f to [−brake, brake]. So a non-driven, unbraked wheel under gas rolls freely (*X*f = 0).
   - rolling or braking with *v*f = 0: *X*f = 0.
7. **Friction circle**: if *X*f² + *X*s² > *A*²:
   1. If *s* is not locked: threshold *h* = 0.3, × 2 for a front wheel (0 or 2) when *v*f > 0.15.
      Driving: *s* = **spinning** if |*X*f| > *h* × *A*, else **skidding**. Braking/rolling:
      *s* = skidding.
   2. Factor λ = traction loss; but 1.0 if the sticky flag is set; else if *s* = spinning and
      the car is player- or remote-controlled, λ = traction loss × (1 − |gas| × 0.2).
   3. Scale both by float((*A* / √(*X*f² + *X*s²)) × λ) (the squares and the sum are rounded
      to float before the test; the test is strict).
8. If both are 0, stop. Force **X** = *w*r × *X*s + *w*f × *X*f.
9. **Anti-dive**: if the anti-dive multiplier *d* > 0: braking: **X**t = **X** − *w*f × *d* × *X*f;
   driving: the same with *d* × 0.5; rolling: **X**t = **X**. (Only the turning part changes.)
10. Move impulse: mass × |**X**| along **X** (the move speed changes by **X**). If |**X**| is 0 the
    direction defaults to (1, 0, 0).
11. Turn impulse: *M* × |**X**t| along **X**t, applied at *p*, with *M* = 1 / (|*p* × dir(**X**t)|²
    / turn mass + 1/mass) (*p* here is the offset from the car **position**, while the turn
    impulse is applied about the centre of mass, [physics/rigid-body.md](../physics/rigid-body.md)).

Each wheel removes 1/*n* of its contact's sideways slip per step (all of it with *n* = 1), as
long as the grip allows; the drive acceleration is added in full by every driven wheel.

### Burnout **[V]**

While the controls signal a burnout ([controls.md](controls.md)) and the rear pair is driven: the
rear wheels get no grip and no brake (step 3 of the wheel pair), so they report "spinning" without
any force, and a turn impulse is applied with **the force vector = the contact offset of wheel 1**
and **the point = steer angle × min(1, float(3000/turn mass)) × (−0.002 × turn mass) × right**
(the car's own steer angle, not the pair's steer argument). Force and point have these roles in the
original call **[V]**: the turn speed changes by (point − centre of mass) × (contact offset of
wheel 1) / turn mass, which mostly yaws the car with the steering. The tyre temperature rises (wheel pair step 5).

### Handbrake **[V]**

Rear wheels only, unless HB_REARWHEEL_STEER (then the handbrake steers the rear wheels instead,
[controls.md](controls.md)). Brake 20000 is far above any grip, so a rear wheel that rolls
(|*v*f| > 0.005) locks: *X*f = −*v*f/*n* unclamped, then the friction circle scales the pair
(*X*f, *X*s) to λ × *A*. A locked wheel thus gives its full (traction-loss reduced) grip against the
direction of slip; the sideways grip shrinks as the forward slip grows: the rear slides out.

### Burst tyres **[V]**

A burst wheel (damage status 1) changes the model in three ways: the grip is multiplied by the
car's wheel damage factor (damage page); a random side slip of ±0.13 × min(forward slip, 0.3) is
added each step; and in the pre-render step the contact drops at random
([suspension-and-wheels.md](suspension-and-wheels.md)). A missing wheel (status 2) has no contact.
The visual wobble is on the suspension page. Bursting a tyre also gives the car a random push
(damage page).

### Soft ground **[V]**

- **Player and remote cars** (after the controls, each control step): if any wheel touches a
  surface of the SAND adhesion group (not `rcbandit`, not `rhino`): let **h** = move speed minus
  its component along up. If |**h**|² > 0.09: *k* = max(1 − 2|**h**|, 0.2) × 0.005 and **h** is
  scaled to length 0.3; else the car is "bogged down", *k* = 0.005 and **h** is not rescaled. *k* × 0.3 with
  OFFROAD_ABILITY2, else × 0.6 with OFFROAD_ABILITY; if wetness > 0.2, *k* × (1.2 − wetness).
  Move impulse −*k* × mass × *t* × **h**. The pad shake from the ground is suppressed this frame.
  Else, if any wheel touches `RAILTRACK` (same exclusions): move impulse −0.003 × mass × *t* × **h**
  (**h** not rescaled).
- **AI cars** (status 3 and 12): if any wheel touches the SAND group and the model is not
  `rcbandit`, `sandking` or `bfinject`: the car is bogged down; move impulse −0.005 × mass × *t* ×
  (1 − wetness if wetness > 0) × the **whole** move speed.

### Drift behaviour (derived, not measured)

There is no separate drift rule. Drifting comes from: the friction circle sharing *A* between
forward and side slip; traction loss (< 1 in most handling lines) lowering the grip from the next
step on once a wheel spins or skids; the rear tyre temperature raising rear grip after a burnout;
the traction bias splitting grip front/rear; and, for the player only, the load factor moving grip
to the loaded wheels. Counter-steering lifts the steering limit.

### Worked example (derived, not measured)

`admiral` (traction multiplier 0.65, traction bias 0.51, suspension force 1.0, bias 0.5), player,
dry `TARMAC` (RUBBER/ROAD 4.5, wet multiplier 1.0), front wheel at the rest extension 0.75, *t* = 1:
*T* = 0.00065; *A* = 4.5 × 0.00065 × 1 × min(0.25 × 4 × 1 × 1, 2) × (2 × 0.51) = 0.0029835 per step
(7.46 m/s²). With four wheels on the ground and a sideways contact speed of 0.01, *X*s = −0.0025,
within the grip: that wheel removes a quarter of the slip. With a traction loss of 0.9 a wheel
that skidded in the previous step starts with *A* = 0.00268.

## Interactions

- [automobile.md](automobile.md): contact speeds, contact timers, brake impulse, order.
- [suspension-and-wheels.md](suspension-and-wheels.md): extension *e*, contact normal, wheel spin.
- [engine-transmission.md](engine-transmission.md): drive acceleration *a* and burnout state.
  [controls.md](controls.md): pedals, handbrake, steer angle. [damage.md](damage.md): wheel status,
  wheel damage factor, bursting. [extras.md](extras.md): nitro (NOS_INST changes the temperature
  rules).
- [formats/surface-data.md](../formats/surface-data.md): adhesion, wet multiplier, skidmark type,
  roughness. Weather (phase 5): road wetness.
- Skidmarks, tyre smoke and tyre audio read the wheel states (render and audio pages).

## Fidelity notes

- **The sticky flag (original bug).** The flag set in step 3 of *Per-wheel friction* is never
  cleared anywhere in the engine. Before the first wheel of the session enters a step in a
  non-normal state, the friction circle scales by the traction loss (and the gas factor); from
  then on it scales by 1.0, so traction loss only acts through step 3, one step later. An engine
  must keep this flag global (shared by all cars) and never reset it, including on loading a save.
- Grip is a speed change, scaled by *t*: the model is consistent across frame rates only to first
  order; *n* (wheels on the ground) divides the slip, not the grip.
- The load, wetness and off-road factors apply only to the player's car (status 0), not to remote
  cars.
- The steering limit tests the two left wheels, not the front wheels.
- The load factor is computed differently for the two wheels of a pair: for the first wheel the
  product is rounded to float before the min with 2.0; for the second the comparison and product
  stay in extended precision. Results can differ in the last bit.
- The traction scale, the steering-limit factor 4.0 and the rail drag 0.003 are global variables
  of the original, not literals (nothing in the game changes them).
- The burst-tyre random slip calls `rand()`, which shifts every later random number.
- The rear grip factor of the tyre temperature is not used by front-wheel-drive cars or cars with
  nitro (for those the same value is the nitro state).

## Open questions

- The vehicle type value with the 0.6 / (mass + 200) rolling resistance.
