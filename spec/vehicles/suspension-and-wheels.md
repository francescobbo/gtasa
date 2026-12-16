# Suspension and wheels

## Purpose

A car in this engine has no wheel bodies. Each wheel is a vertical **suspension line** fixed to the
car body. The collision step finds where each line first hits the ground; that hit fixes how far
the spring is compressed, where the tyre touches and on what surface. From it the control step
applies a spring impulse and a damping impulse at the contact point, and the renderer places and
spins the wheel model. This page gives how the lines are built from the model and the handling
data, the spring and damper formulas, the bump stop, the righting push, the effects of burst
tyres, sand and rail tracks on the wheel contact, and the drawn wheel (height, spin, steer,
camber). The tyre forces are on [tyres.md](tyres.md); the order of the frame is on
[automobile.md](automobile.md).

## Concepts

- **Suspension line**: a segment in model space, from the **top** of the wheel's travel (where the
  wheel centre is when the spring is fully compressed) to the **bottom** of the tyre when the spring
  is fully extended. No file holds these lines: the engine builds them at run time from the wheel
  dummy frames of the model and the handling values (this answers the open question of
  [formats/col.md](../formats/col.md): the "lines" array of a collision record is empty in the
  game's files and is filled here).
- **Spring length** *S*: the wheel's travel = upper limit − lower limit (handling columns 24–25).
- **Line length** *L*: travel plus the tyre radius.
- **Line fraction** *f*: where on the line the first hit is (0 = top, 1 = bottom, 1.0 exactly =
  no hit).
- **Extension** *e*: the spring state, 0 = fully compressed, 1 = fully extended; *e* = 1 also
  means "no contact". The spring pushes in proportion to **1 − e**.
- **Wheel size**: the IDE values `wheelScaleFront` / `wheelScaleRear` ([formats/ide.md](../formats/ide.md)),
  used as the wheel **diameter** in metres; the radius is size × 0.5.
- Axes, wheel order (0 front left, 1 rear left, 2 front right, 3 rear right), units: see
  [automobile.md](automobile.md#concepts).

## Data

Per car (in addition to [automobile.md](automobile.md#data)):

| Item | Type | Meaning |
|---|---|---|
| Line start, line end, per wheel | 2 points, model space | The suspension line (stored in the car model's collision data, shared by all cars of that model) |
| Spring length *S*, per wheel | float, m | upper limit − lower limit |
| Line length *L*, per wheel | float, m | start z − end z |
| Front ride height, rear ride height | float, m | Height of the model origin above flat ground at rest |
| Wheel height, per wheel | float, m, model z | The drawn wheel centre |

## Behaviour

### Building the suspension lines **[V]**

Runs when a car is created (and again when hydraulics change the ride, [extras.md](extras.md)).

1. If the model's collision data has no line array yet, create one with **4** lines (**12** for
   `rhino`, see *Tank tracks*). The array belongs to the model's collision data, so it is created
   once per model and later cars of the same model rewrite the same lines. All later steps run on
   every call (step 7 only when this call created the array).
2. For each wheel *i* = 0 … 3:
   1. *P* = the translation of the wheel's dummy frame relative to its parent
      ([automobile.md](automobile.md#concepts) for the frame names).
   2. Quads only (vehicle type 2): *P*.x is moved 0.15 m outward (+0.15 if *P*.x > 0, else −0.15).
   3. The drawn wheel height ← *P*.z (overwritten in step 4).
   4. Line start = (*P*.x, *P*.y, *P*.z + **upper limit**).
   5. Line end = (*P*.x, *P*.y, start z + (lower limit − upper limit) − size × 0.5), with the front
      wheel size for wheels 0 and 2, the rear size for 1 and 3. So end z = *P*.z + lower limit − radius.
   6. *S* = upper limit − lower limit; *L* = start z − end z = *S* + radius.
3. **Ride heights**: front = (1 − 1/(4 × force level)) × *S*₀ − start z of line 0 + front size × 0.5;
   rear = the same with *S*₃, line 3 and the rear size. (1 − 1/(4 × force)) is the rest extension
   (*Spring*, worked example.)
4. Drawn wheel height of **every** wheel ← its own size × 0.5 − **front** ride height (the rear
   wheels also use the front ride height **(original behaviour)**; the pre-render step corrects the
   heights within a few frames).
5. **Bounds**: if the collision box's min z is above the end z of line 0, it is lowered to it. The
   bounding sphere radius is raised to the larger of |box min| and |box max| (both as distances from
   the model origin) when that is larger.
6. `rcbandit`: bounding sphere radius 2.0; every collision sphere's radius 0.3.
7. Model flag **FORCE_GROUND_CLEARANCE**, only when this call created the line array: with
   *c* = 0.25 (`kart`: 0.12) and *d* = *c* − front ride height (the model z that is *c* above the
   ground at rest), every collision sphere whose bottom (centre z − radius) is below *d*: if its
   radius is above 0.4, radius = max(centre z − *d*, 0.4); then centre z = *d* + radius.
8. `rhino`: the tank-track lines (*Tank tracks*).

### Tank tracks (`rhino`) **[V]**

Lines 4–11 are spread along each side: for side *b* = 0 (lines 0→1, left) and *b* = 2 (lines
2→3, right) and *n* = 1 … 4, line 3 + 4*b*/2 + *n* (that is 4–7 left, 8–11 right) = line *b* ×
(1 − 0.2*n*) + line *b*+1 × 0.2*n* (start and end separately). The suspension runs three passes
for the tank (*Spring*, last paragraph).

### Converting the line fraction **[V]**

With *k* = 1 − *S*/*L* (= radius/*L*), at the start of the suspension part of the control step
([automobile.md](automobile.md), step 12.5):

  *e* = (*f* − *k*) / (1 − *k*)

*f* = 1 gives *e* = 1 (no contact). *f* = *k* (ground at one radius below the line start) gives
*e* = 0. A hit above that (*f* < *k*, the ground is above the fully compressed tyre) gives
**negative** *e*: the spring force grows beyond its full-compression value (no clamp).

### Spring **[V]**

For each wheel with *e* < 1, with *m* = mass, *F* = suspension force level, *t* = time step:

1. Bias *b* = suspension front/rear bias for wheels 0 and 2, 1 − bias for wheels 1 and 3. If the
   car has handling flags HYDRAULIC_GEOM, HYDRAULIC_INST and NPC_NEUTRAL_HANDL and is AI-driven
   (status 3), *b* = 0.5.
2. Force level: *F* = handling force level; × 1.5 for HYDRAULIC_INST + HYDRAULIC_GEOM cars whose
   |forward speed| < 0.15; `vortex`: × (1 + |throttle| × 0.25) (hovercraft, [aircraft.md](aircraft.md)).
3. Spring impulse size *J* = 2 × (*m* × 0.008) × *F* × (1 − *e*) × min(*t*, 3) × *b*. If one body
   flag **[?]** is set, *J* × 0.75. (0.008 is gravity per step²: *J* is the impulse that holds
   *F* × (1 − *e*) × 2*b* × the car's weight for this step.)
4. Direction: the **ground normal at the contact** (pointing away from the ground). The engine
   compares it with the car's down vector (−up); if their dot product is > 0 (the normal points
   the "wrong" way), the stored contact normal itself is negated first (the damping below and the
   tyres then see the negated normal).
5. The impulse *J* × normal is applied at the contact point (offset from the car position), moving
   and turning the body ([physics/rigid-body.md](../physics/rigid-body.md), impulse at a point).
   *J* is kept for the damping limit.

With the drive-on-water cheat on, and always for `vortex`, the spring pushes along the car's **up**
vector instead of the ground normal (same *J*, no flag factor).

**Worked example** (derived, not measured): `admiral`, wheel dummy z = −0.46 **[O]**, wheel size
0.68, upper limit 0.27, lower limit −0.19, force 1.0, bias 0.5, mass 1650. Line start z = −0.19,
end z = −0.99, *S* = 0.46, *L* = 0.80, *k* = 0.425. Ride height = 0.75 × 0.46 + 0.19 + 0.34 = 0.875.
On flat ground 0.875 below the origin, *f* = (−0.19 + 0.875)/0.80 = 0.85625, *e* = 0.75,
*J* = 2 × 13.2 × 1.0 × 0.25 × 1 × 0.5 = 3.3 per wheel, a speed change of 0.002 per wheel and 0.008
for four wheels: exactly gravity. In general the rest extension is 1 − 1/(4*F*) when the biases
sum to 2, and 1 − *e* is the load share; a force level of 0.25 or less has no rest point within
the travel.

### Damping **[V]**

After the springs of all four wheels, for each wheel:

1. Contact speed *v*ᵢ = speed of the body at the contact point minus the speed of the entity under
   the wheel at its contact offset (if that is a vehicle or object).
2. Damping direction *n*ᵢ = −ground normal if the wheel touches and the normal's z > 0.35; else the
   car's down vector (−up).

(Step 2 tests the extension as it is now, step 3 the copy taken at the start of the suspension
step; they differ only in the tank's extra passes.) The spring impulses are kept across passes.

Then for each wheel with *e* < 0.99999 (monster trucks: never), with *D* = handling damping level
(for HYDRAULIC_INST cars with |forward speed| < 0.15, *D* = min(*D*, 0.1)):

3. *d* = *v*ᵢ · *n*ᵢ (positive when the contact moves toward the ground: compressing).
4. *u* = own body speed at the contact point · *n*ᵢ (without subtracting the ground entity).
5. *k* = min(*t*, 3) × *D*; × 2 if the body flag of step 3 above is set; clamped to [−0.25, 0.25].
6. *a* = −*d* × *k*. Do not reverse the body: if *a* > 0 and *a* + *u* > 0, *a* = −*u* when *u* < 0,
   else 0; if *a* < 0 and *a* + *u* < 0, *a* = −*u* when *u* > 0, else 0.
7. Effective mass at the point: *M* = 1 / (|*r* × *n*ᵢ|² / turn mass + 1/mass), with *r* = contact
   offset − centre of mass (world orientation). *a* = *a* × *M*.
8. Limit: if *a* > 0.999 × |*J*ᵢ| (this wheel's spring impulse of this frame, 0 if it had none),
   *a* = 0.999 × |*J*ᵢ|. There is **no** limit for negative *a*.
9. Apply *a* × *n*ᵢ at the contact point.

So: compression (*d* > 0) gives *a* < 0, an impulse along −*n* = up the ground normal, unlimited;
rebound gives *a* > 0, an impulse toward the ground, at most 99.9 % of this wheel's spring
impulse. The damping level is the same in both directions; the handling's high-speed compression
damping is **not** used here (see *Bump stop*).

### Righting push on two wheels of one side **[V]**

After damping. *lim* = 0.02 and *k* = 0.0025 for player and remote cars; *lim* = 0.04 and *k* =
0.005 for all others. If |forward speed| < *lim* and

- both left wheels (0, 1) have *e* = 1 and a right wheel touches: *s* = +1;
- else both right wheels (2, 3) have *e* = 1 and a left wheel touches: *s* = −1;

and |right · (forward × (0,0,1))| < 0.6 (the car is rolled by more than about 53°): a turn
impulse *k* × *s* × turn mass × up is applied at the point right × (collision box max x), and a move
impulse mass × *k* × *s* × ((0,0,1) × forward). It rolls the car back onto all four wheels and
pushes it sideways.

### Bump stop (high-speed compression damping) **[V]**

During the collision step against a **building**, after the wheel contacts were stored
([automobile.md](automobile.md), *Wheel contact detection*), if the handling's high-speed
compression damping *H* > 0, for each wheel:

1. *k* = 1 − *S*/*L*; the previous frame's extension as a line fraction:
   *p* = (1 − *k*) × previous extension + *k*; *p* = min(*p*, the fraction this wheel had before
   this entity was tested).
2. Compression gained, in metres: *g* = (*p* − new fraction) × *L*. Continue only if *g* > 0.1,
   the wheel is not burst or missing, the ground is not in the SAND adhesion group and not
   `RAILTRACK`.
3. Add a **body collision point**: a copy of the wheel contact, with depth =
   |up · normal| × min(|forward speed|, 0.3) / 0.3 × min(*g*, 0.2) × *H*, both surfaces set to
   `WHEELBASE`, and the car piece of the wheel (13 front left, 15 rear left, 14 front right,
   16 rear right). At most 32 collision points in total.

The body collision response then pushes the car out of the ground by that depth
([physics/collision.md](../physics/collision.md)). So *H* turns a hard, fast landing or kerb hit
into a body collision at the tyre. The 0.1 threshold has a second term subtracted in the depth
formula that is always 0 in the original (a never-written global) **(original behaviour)**.

### Wheel contact changes in the pre-render step **[V]**

These run only for drawn cars whose collision step ran this frame (monster trucks excluded), on
the **line fractions** *f*, before the drawn wheel heights. They change the contact the next
control step uses. Per wheel, with *sp* = |forward speed|:

- **Wheel missing** (damage status 2): *f* = 1 (no contact).
- **Burst tyre** (status 1): *r* = (`rand()` AND 0xFFFF) / 32768; if (integer)(*r* ×
  (integer(*sp* × 40) truncated to 16 bits + 98)) < 100: *f* = min(*f* + 0.25 × *k*, 1). (One
  `rand()` call per burst wheel per frame, touching or not.) It lowers the contact at random: the
  wheel drops by a quarter radius more often at low speed.
- **Sand** (touching, ground in the SAND adhesion group, not `rhino`): *c* = 0.3 (0.15 with
  OFFROAD_ABILITY2, 0.2 with OFFROAD_ABILITY); *w* = max(1 − *sp* × 0.7 / 0.3 − wetness × 0.7, 0.4);
  *f* = min(*f* + *k* × *c* × *w*, 1). The wheel sinks.
- **Rail track** (touching, surface `RAILTRACK`): period *P* = 1.5 / (size × 0.5) radians of wheel
  angle; if *sp* > 0.3, *P* = *P* × *sp* / 0.3. With the wheel angle α and angular speed ω:
  *a* = frac(α/*P*), *c* = frac((α + *t* × ω)/*P*). If a period boundary is crossed (ω > 0 and
  *c* < *a*, or ω < 0 and *a* < *c*): *f* = max(*f* − 0.3 × *k*, 0.2). A bump each sleeper.

*k* = 1 − *S*/*L* as above; wetness is the weather's road wetness (0–1).

### Drawn wheel height **[V]**

Pre-render step, same condition as above, per wheel: *e* = (*f* − *k*)/(1 − *k*); target z =
line start z − *S* × *e* if *e* > 0, else line start z. If the wheel touches and its drawn height
is below the target, the height jumps to the target; otherwise height += (target − height) × 0.75.
(Per rendered frame, not scaled by the time step **(original behaviour)**.) A free wheel hangs at
line start z − *S* = dummy z + lower limit.

### Wheel spin **[V]**

- **Touching wheels** (contact timer > 0; pre-render step, drawn cars only): the rolling direction
  is forward rotated by the steer angle for the front wheels (−sin, cos in model x, y), and
  forward for the rear wheels (rotated by −steer angle with STEER_REARWHEELS, by the second steer
  angle with HB_REARWHEEL_STEER when it is not 0). Angular speed ω = −(direction · body speed at
  the contact point) / radius for states normal and skidding; **−1.1** for spinning; **0** for
  locked. Angle α += ω × *t*.
- **Wheels in the air** (contact timer 0; control step, wheel-pair processing; not for
  helicopters): if the wheel is not driven or the drive acceleration is 0, ω × 0.95; else if the
  acceleration is < 0 (reverse) and ω > −1: ω + 0.05; else (acceleration > 0) if ω < 1: ω − 0.1.
  Then α += *t* × ω. **[V]** There is no bound in the direction of change: under throttle ω keeps
  falling by 0.1 per frame (forward rolling is negative ω), in reverse it keeps rising by 0.05,
  until the wheel touches again **(original behaviour)**. Per frame, not scaled by *t*.
- **Simple cars** (status 2): every wheel α += −(forward · move speed)/0.35 per frame.

### Drawn wheel matrix **[V]**

For each wheel frame (front left, front right, rear left, rear right, and the middle wheels of
six-wheelers, which use the rear wheel of their side):

1. **Steer**: front wheels use the steer angle (none with STEER_REARWHEELS); rear wheels use
   −steer angle with STEER_REARWHEELS, the second steer angle with HB_REARWHEEL_STEER, else none.
   The **outer** wheel of a turn is drawn at 0.6 × the angle (front: the right wheel when steer >
   0; rear: the mirror). Left wheels add π (the mirrored model).
2. Position: the dummy's x and y, z = drawn wheel height.
3. Scale: wheels from a separate wheel model are scaled by their size (front or rear); the
   handling WHEEL_* flags scale the width: NARROW2 × 0.65, NARROW × 0.8, WIDE × 1.1, WIDE2 × 1.25
   (front flags for front wheels, rear for rear; the first flag set in that order wins; not for
   monster trucks and quads); `kart` × 3 width. `combine` rear wheels and `stunt`'s front-left
   wheel have special cases (render pages). Details of the scale for built-in wheels: render pages.
4. Rotation: about x by α (× −1 on the left side), about z by the steer angle; a burst tyre wobbles:
   steer + 0.3 × sin(α × side).
5. **Tilt**: with a solid axle (model flags AXLE_F_SOLID / AXLE_R_SOLID), hydraulics or a monster
   truck: rotate about y by atan2((this height − other side's height) × −side, 2 × |dummy y|)
   (the dummy's **y**, its distance along the car, where the track width would be expected
   **(original bug)**: the tilt is smaller than the real axle angle). Else, unless AXLE_F_NOTILT / AXLE_R_NOTILT: **camber** = asin(clamp(−side ×
   (front ride height + drawn height − size/2), −1, 1)) about y (the front ride height also for
   rear wheels; size = front or rear wheel size), negated with AXLE_F_REVERSE /
   AXLE_R_REVERSE. At the rest height the camber is 0; a compressed wheel leans in.
   With the drive-on-water cheat (or `vortex`) a touching wheel is laid flat (−side × π/2) and
   sprays water or sand.

The wheel width used by skidmarks and effects is size / 0.7 × 0.25 with the same WHEEL_* factors,
× 1.5 for `kart` **[V]**.

### Contact point and surface

The contact point, normal and surface come from the line test ([automobile.md](automobile.md),
*Wheel contact detection*). The surface is the material of the hit primitive of the other entity
([formats/col.md](../formats/col.md), [formats/surface-data.md](../formats/surface-data.md)); the
car's side of the contact is always surface `WHEELBASE` (adhesion group RUBBER) for the tyre
model. For simple cars (status 2), the pre-render step instead places each wheel's contact point
under the wheel frame (z = drawn height × 1.5) with surface 0 (`DEFAULT`), for skidmarks only.

## Interactions

- [automobile.md](automobile.md): frame order, contact detection, contact timers.
- [tyres.md](tyres.md): uses *e*, the contact normal and surface, and force level and bias for
  grip.
- [physics/rigid-body.md](../physics/rigid-body.md): impulse at a point, speed at a point.
  [physics/collision.md](../physics/collision.md): line tests, body collision points.
- [damage.md](damage.md): wheel status (burst, missing). [extras.md](extras.md): hydraulics,
  which rebuild the lines with other limits.
- [formats/handling.md](../formats/handling.md): the suspension columns and flags.
  [formats/ide.md](../formats/ide.md): wheel sizes. [formats/dff.md](../formats/dff.md): wheel
  dummy frames.

## Fidelity notes

- The spring pushes along the **ground normal**, not along the car's up vector; damping uses the
  ground normal only when it is steeper than z = 0.35.
- *e* below 0 is not clamped: a wheel hitting a step above its full compression gets a larger
  spring impulse.
- Rebound damping is limited by the same frame's spring impulse of the wheel; compression damping
  is not limited (only by the "do not reverse" rule, which uses the body's own speed, not the
  relative speed).
- The line array is shared per model: the last car of a model to rebuild its lines (for example
  with hydraulics) changes them for every car of that model **[?]** (whether hydraulics keep a
  private copy: extras page).
- The drawn wheel height eases per rendered frame; at a different frame rate the wheels move at a
  different speed.
- The tank uses 12 lines; its extra 8 lines' "extension" values are kept in the door slots of the
  car and reset when it moves.

## Open questions

- The body flag that makes springs 0.75 × and damping 2 ×.
- Monster trucks: wheel discs instead of lines (vehicle-kinds pages).
