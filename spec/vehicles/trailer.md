# Trailers and towing

## Purpose

Some vehicles pull others: articulated trucks pull semi-trailers, the tow truck lifts cars by the
front, the tractor pulls a farm implement, the baggage tug pulls luggage carts and an aircraft
stair. This page describes the **trailer** vehicle kind (a four-wheeled automobile with two
support legs at the front corner when it stands alone) and the **tow link** that joins any
towing vehicle to the vehicle it pulls: where the two join points are, how a link is made, the
impulses that hold the two together every frame, and how the link breaks.

## Concepts

- **Tower** and **towed vehicle**: the two ends of a link. Each vehicle stores at most one tower
  (the vehicle that pulls it) and at most one towed vehicle (the vehicle it pulls), as entity
  references ([core/entities.md](../core/entities.md), *References*). A vehicle can be both at once
  (a chain of luggage carts).
- **Hitch point**: the point on the **towed** vehicle that is pulled (the front of a car, the
  kingpin of a semi-trailer).
- **Tow bar point**: the point on the **tower** that pulls (the fifth wheel of a truck, the hook of
  the tow truck).
- **Link step**: once per frame, impulses that drive the relative speed of the two points to zero
  and pull the points together.
- **Trailer**: the vehicle kind of the models with type `trailer` in `vehicles.ide`
  ([formats/ide.md](../formats/ide.md)). It is an automobile ([automobile.md](automobile.md)) with
  the differences on this page.
- **Legs** and **leg extension**: a trailer with legs has two extra suspension lines at its front
  corners. The *leg extension* E (0 = retracted, 1 = fully down) grows while the trailer stands
  alone and shrinks while it is towed.
- **Legless trailer**: the two luggage carts. Their leg extension holds a special value
  (*legless*, stored as −1000) and they behave as plain four-wheeled automobiles except where this
  page says so.
- **Tow arm angle**: an unsigned 16-bit value 0 … 20000 of the tow truck and the tractor. 20000 =
  hook fully **down**, 0 = fully up. (The same automobile value drives other moving parts on other
  models; see [extras.md](extras.md).)

Vector names follow [core/conventions.md](../core/conventions.md): R, F, U, P are the right,
forward and up axes and the position of an entity's matrix.

## Data

### Per-vehicle link state **[V]**

| Item | Meaning |
|---|---|
| Tower reference | The vehicle that pulls this one, or none. |
| Towed reference | The vehicle this one pulls, or none. |
| Status 10 | "Being towed" ([core/entities.md](../core/entities.md), *Status*). A towed vehicle has status 10 while linked. Status 11 is accepted wherever 10 is, but nothing on this page sets it **[?]**. |
| Tow arm angle | Tow truck and tractor only; see *Concepts*. |

### Trailer state **[V]**

| Item | Range | Meaning |
|---|---|---|
| Leg extension E | 0 … 1, or *legless* (−1000) | How far the legs are down. 1.0 at creation, *legless* for the luggage carts. |
| Effective extension E′ | 0 … 1 | The leg length the collision and spring use this frame (see *Leg extension per frame*). 1.0 at creation. |
| Leg ratios r₀, r₁ | 0 … 1 | Contact ratio along each leg line (1 = no contact), like a wheel's suspension ratio. 1.0 at creation. |
| Leg contact points | 2 collision points | The ground contact of each leg (point, normal, surfaces). |
| Leg frame top z | metres | The height of the `misc_a` frame, used to limit the drawn leg (see *Suspension lines and legs*). |
| Spinner angle | radians | Farm trailer only: the rotation of its `misc_b` part. Shares the automobile's propeller-angle value. |

### Trailer models **[O]**

All trailer models of `vehicles.ide`, with frame positions from their `.dff` files (vehicle space,
metres; a frame position is combined with its parent frames' transforms, except the root frame,
as the model loader does for dummy positions **[D]**):

| ID | Model | Legs | `hookup` (hitch) | `misc_a` (drawn legs) | Collision box y (min … max) |
|---|---|---|---|---|---|
| 435 | `artict1` | yes | (0, 6.139, −0.096) | (0, 3.219, −0.944) | −4.044 … 6.766 |
| 450 | `artict2` | yes | (0, 6.139, −0.096) | (0, 3.219, −0.949) | −4.244 … 6.757 |
| 584 | `petrotr` | yes | (0, 6.818, −0.685) | (0, 3.217, −1.490) | −4.934 … 7.956 |
| 591 | `artict3` | yes | (0, 6.139, −0.096) | (0, 3.219, −0.951) | −3.832 … 6.816 |
| 606 | `bagboxa` | **legless** | (0, 2.248, −0.558) | (0, −1.640, −0.558) | −1.646 … 1.688 |
| 607 | `bagboxb` | **legless** | (0, 2.248, −0.559) | (0, −1.640, −0.559) | −1.548 … 1.628 |
| 608 | `tugstair` | yes | (0, 2.621, −0.966) | – | −1.747 … 2.327 |
| 610 | `farmtr1` | yes | (0, 0.532, 0.379) | – | −0.714 … 0.578 |
| 611 | `utiltr1` | yes | (0.004, 2.085, −0.252) | (0.099, 1.739, −0.420) | −1.000 … 1.579 |

Every trailer has a `hookup` frame, so the fallback hitch of *Hitch point* is never used by the
game's files. The trailer frame table maps `misc_a` and `misc_b` to the two movable parts used
below and `hookup` to the hitch dummy **[D]**.

### Towing models built into the exe **[V]**

The engine names these models by ID (names and frames **[O]**, from `vehicles.ide` and the `.dff`
files):

| ID | Model | Role | Has `misc_a` |
|---|---|---|---|
| 403 | `linerun` | truck: tows any trailer by its `misc_a` frame | yes (0, −2.882, −0.185) |
| 514 | `petro` | truck: same | yes (0, −3.549, −0.185) |
| 515 | `rdtrain` | truck: same | yes (0, −3.327, −0.596) |
| 552 | `utility` | tows `utiltr1` (611) only, by `misc_a` | yes (0.004, −3.218, −0.252) |
| 485 | `baggage` | tows `bagboxa`, `bagboxb`, `tugstair` by `misc_a` | yes (0, −1.704, −0.158) |
| 583 | `tug` | same list as `baggage`, but the model has **no** `misc_a` | no |
| 525 | `towtruck` | tow arm; tows automobiles, never trailers | – |
| 531 | `tractor` | tow arm; tows only `farmtr1` (610) | – |
| 606, 607 | `bagboxa`, `bagboxb` | luggage carts: each has a tow bar at its rear, so carts chain | – |

### Timing of leg movement (derived, not measured)

Leg extension speeds are per time-step unit ([core/timer.md](../core/timer.md): 1.0 = 20 ms):
fully up → fully down takes 0.1 / 0.0005 + 0.9 / 0.002 = 650 units = **13 s**; fully down →
fully up takes 1 / 0.002 = 500 units = **10 s**.

## Behaviour

### Creating a trailer **[V]**

A new trailer is an automobile built without its own suspension set-up, then:

1. E = 1.0, E′ = 1.0, r₀ = r₁ = 1.0.
2. The vehicle kind is *trailer*.
3. For models 606 and 607 (luggage carts) E = *legless*.
4. The suspension lines are set up (next section).
5. Status = 4 (abandoned).

### Suspension lines and legs **[V]**

A **legless** trailer uses the automobile's suspension set-up unchanged
([suspension-and-wheels.md](suspension-and-wheels.md)). A trailer with legs uses its own:

1. If the collision model has no line list yet, it gets **6** lines (the line count becomes 6).
2. Lines 0–3 (the wheels, in the automobile's wheel order) are built as for an automobile, with
   two differences: the wheel radius term uses the **front** wheel size for all four wheels
   (0.5 × front wheel size), and there is no quad-bike widening. For wheel *i* at model position
   w: line start = w + (0, 0, upper limit); line end z = start z + (lower limit − upper limit) −
   0.5 × front wheel size. Spring length = upper − lower; line length = start z − end z. (Upper and
   lower limits from [formats/handling.md](../formats/handling.md).)
3. The collision box minimum z is lowered to line 0's end z if that is lower. The bounding sphere
   radius is raised to max(|box min|, |box max|) if that is larger (|·| = the Euclidean length
   √(x² + y² + z²) of the corner vector).
4. If the model has a `misc_a` frame: *leg frame top z* = the z of that frame's matrix combined
   with **all** its ancestors (root included).
5. **Leg lines** (box = the collision bounding box after step 3):
   - line 4: from (min x, max y, max z) to (min x, max y, min z);
   - line 5: the same with x = −(min x).
   The legs therefore stand at the **front corners** of the box.
6. Weight share: f = |line 4 start y| / (½ × |line 0 start y + line 1 start y| + |line 4 start y|).
   (Lines 0 and 1 are the two left wheels, so the denominator is the distance from the axle
   centre plus the leg distance.)
7. Height above road (front and rear set to the same value):
   H = spring length₀ × (1 − f / (4 × suspension force level)) − line 0 start z + 0.5 × front
   wheel size.
   (An automobile uses 1/(4 × force level) here: a trailer's wheels carry only the share f.)
8. Leg length: L = (H + line 4 start z) / (1 − (1 − f) / (1.5 + 1.5)). The numerator is rounded
   to single precision, the denominator is kept in extended precision. Line 4 end z = line 4
   start z − L; line 5 end z = line 4 end z.
9. Each wheel's rest position z = 0.5 × front wheel size − H.

Worked example (derived, not measured): `artict1` with handling `ARTICT1` (force level 1.5,
upper 0.30, lower −0.15, front wheel size 1.1), left wheels at y = −1.438 and −2.731, wheel
z = −0.954, box max y = 6.766, max z = 2.387: f = 0.7644, H = 1.597, L = 4.323, leg line from
z = 2.387 down to z = −1.936. On flat ground (road at z = −H) a fully extended leg touches at
ratio (2.387 + 1.597) / 4.323 = 0.92.

### Leg extension per frame **[V]**

A trailer's control step first runs the whole automobile control step (which includes the tow
link step below). Then, unless the entity is *postponed* ([core/entities.md](../core/entities.md),
flag 6) or legless:

1. **Towed** (has a tower): if E > 0: E = max(0, E − 0.002 × *t*). If E ≤ 0 nothing changes.
2. **Not towed** and E < 1:
   - if E ≤ 0.1: E = E + 0.0005 × *t* (no upper clamp in this branch);
   - else E = min(1, E + 0.002 × *t*).
   In both cases the rest-frame counter is cleared ([physics/rigid-body.md](../physics/rigid-body.md)),
   so a trailer whose legs move never goes to rest.
3. E′ = max(0.9, E) if the status is 10 or 11, else E′ = E. (Each value is rounded to single
   precision.)
4. r₀ = r₁ = E′ (the leg ratios are reset; collision can only lower them).

The constants are single-precision values read in double precision: 0.002 is 0.0020000000949949026,
0.0005 is 0.0005000000237487257, 0.1 is 0.10000000149011612.

Note step 3: **while towed the legs still act at 0.9 of their length** although the drawn legs
retract; they touch only when the trailer pitches or the ground rises (with the example above,
0.9 × 4.323 reaches 0.07 m above flat road).

### Control inputs **[V]**

The automobile's per-frame input step ([automobile.md](automobile.md)) runs first; for status 10
it sets gas, brake and steering to 0, clears the same vehicle flag that status 4 clears and, if
the vehicle has no tower,
**breaks the link** (see *Detaching*). Status 4 gives the parked brake of an abandoned automobile.
Then a trailer adds:

- **Status 4** and (E > 0.5 or legless): the **hitch scan** (see *Attaching*).
- **Status 10** with a tower:
  - with legs: brake pedal = the tower's brake pedal;
  - legless: steering angle = tower heading − own heading (headings as in
    [core/conventions.md](../core/conventions.md)), wrapped once: if tower > own + π the result is
    (tower − 2π) − own; else if tower < own − π it is (tower + 2π) − own; else tower − own. π and
    2π are the single-precision values 3.1415927 and 6.2831855 read as doubles; the shifted
    heading is rounded to single precision before the subtraction.

### Leg forces **[V]**

After the automobile's wheel spring and damping step, a trailer with legs:

1. For each leg *i* (0, 1) that **touches**: r*ᵢ* < E′ and E′ > 0.1.
   Spring: the suspension spring step of [suspension-and-wheels.md](suspension-and-wheels.md) with
   force level **1.5**, direction −U, the leg's contact point relative to the vehicle position,
   compression input r*ᵢ* / E′, bias **1.0** and the contact normal. Both legs' springs are applied
   first.
2. For each touching leg: its speed at the contact point (own speed only; unlike a wheel, the speed
   of the entity under the leg is not subtracted).
3. For each touching leg: the suspension damping step with damping level **0.1**, the spring force
   from step 1, and direction −U, or −normal when the contact normal's z > 0.35. (No "nearly
   uncompressed" exemption as for wheels.)
4. If the status is 10 or 11, stop here.
5. Otherwise the legs act as braked wheels: for legs 0 and 1 the wheel states of wheels 0 and 1
   are saved; each is set to *intact* if its leg touches (and that leg's point speed is computed
   again) or to *missing* if not. One wheel-pair friction step runs on wheels 0 and 1
   ([tyres.md](tyres.md)) with steering 0, the leg contact points and speeds, traction = handling
   traction multiplier × 0.004 × 0.25, acceleration 0, brake 1000.0, and the pair flag set (the
   value the automobile passes for its front pair).
   Then both wheel states are restored. (0.004 is single 0.0004 multiplied by double 10.0 and
   rounded to single.)

A parked trailer therefore resists sliding on its legs; a towed one does not.

### Collision differences **[V]**

A **legless** trailer collides exactly as an automobile. A trailer with legs has its own entity
collision step ([physics/collision.md](../physics/collision.md)):

1. Unless its status is 2, the same vehicle flag the automobile sets at this point is set
   (meaning on [automobile.md](automobile.md)).
2. Six line ratios go into the collision-model test: the four wheel ratios, then r₀, r₁.
3. The suspension lines are switched off for the test (line count 0) when either of the trailer's
   physical flag bits 12 and 15 is set ([physics/rigid-body.md](../physics/rigid-body.md)), or the
   other entity is a **ped or a vehicle**. So a trailer's wheels and legs never stand on another
   vehicle; the body collision still happens. (The automobile switches its lines off for peds; for
   vehicles only under a model-ID test that no real model passes, so in practice never.)
4. Between a tower and its towed vehicle the triangle counts of both collision models are set to 0
   for the test and restored after it (spheres and boxes still collide).
5. The test runs in every status (the automobile skips it in status 12).
6. If the line count was switched off it is set back to **6**. Otherwise, for each wheel *i* whose
   new ratio < 1 and < its current ratio: the ratio, the contact point and its lighting are stored,
   a contact count is increased, the entity under the wheel and the contact position relative to
   it are stored if the other entity is a vehicle or an object, the contact surface is stored, and
   on a building the building becomes the ground entity and the two location-group flags (bits 30
   and 31, [core/entities.md](../core/entities.md)) are copied from it. Then for each leg with new
   ratio < 1 and < its current ratio: the ratio and the contact point are stored, the count is
   increased.
7. If the test found body contact points or the count is positive, the usual collided-entity
   bookkeeping runs (as for automobiles). Then, if the test found body contact points and the other
   entity is a building, or an object whose physical flag bit 2 is set, the trailer sets entity
   flag bit 12 ([core/entities.md](../core/entities.md)), as the automobile does.
8. The result is the number of body contact points.

(If the other entity has no matrix, one is made for it before the test.)

Unlike the automobile, the other vehicle's lighting is never copied and the extra "hard
compression" contact points are not made.

### Hitch point **[V]**

The hitch point is asked for with a *force* flag and the other vehicle of the link; the answer is a
world point or "none". Positions are transformed by the vehicle's current matrix.

| Vehicle | Result |
|---|---|
| Trailer | The model's `hookup` position, transformed. **None** if the other vehicle is the tow truck (525). If the model has no `hookup` (position exactly (0, 0, 0)): none without *force*, else local (0, box max y + 1.0, 0.5 − H). |
| Other automobile (incl. helicopter, plane, monster truck, quad) | Without *force*: none. With *force*: local (0, box max y − 0.5, 0.5 − H). |
| Bike, BMX, boat, train | Without *force*: none. With *force*: local (0, box max y + 1.0, 0). |

H is the vehicle's front height above road; box is the model's collision bounding box.

### Tow bar point **[V]**

Asked for in the same way (*force* flag, other vehicle = the one to be towed).

**Tow truck (525) and tractor (531)**, *force* ignored:

1. Tow truck: none if the other vehicle is a trailer. Tractor: none if the other vehicle is a
   trailer other than `farmtr1` (610).
2. Local point (0, box min y + d, z) with d = −1.05 (tow truck) or −0.6 (tractor) and
   z = 0.5 + (1 − arm angle / 20000) × 0.5 − H (the angle and 20000 converted exactly).
   So the hook is 0.5 m above the road plane at angle 20000 and 1.0 m at angle 0.

**Other automobiles**:

1. The model uses its `misc_a` frame ("frame bar") when:
   - it is 514, 515 or 403 (any other vehicle);
   - it is 552 and the other vehicle is 611;
   - it is 485 or 583 and the other vehicle is 606, 607 or 608.
   (The exe's lists also name 591 and 606/607 as towers; those models are trailers, which use the
   trailer rule below, so these entries never act **(dead in the original)**.)
2. Frame bar and the vehicle has a `misc_a` part: the result is the **world** position of that
   frame as last placed for rendering (its parent chain to the root, including the vehicle's
   render matrix), not transformed again.
3. Otherwise: none without *force*; with *force*, local (0, box min y − 0.5, 0.5 − H).

**Trailer**: none if *force* is off and the model is not 606/607. Otherwise local
(0, box min y + 0.05, 0.5 − H). So the luggage carts always have a tow bar at their rear.

**Bike, BMX, boat, train**: none without *force*; with *force* local (0, box min y − 1.0, 0).

### Attaching **[V]**

A link is made in four ways. All use the *set link* step below.

**1. Hitch scan by a parked trailer.** Runs in the trailer's input step (status 4, E > 0.5 or
legless; see *Control inputs*):

1. Stop if the trailer already has a tower, if a vehicle recording is playing it back
   ([formats/vehicle-recordings.md](../formats/vehicle-recordings.md)), or if it is the farm
   trailer (610).
2. Hitch H = own hitch point without *force*; stop if none.
3. Find up to **16 vehicles** whose positions lie within **10.0** of H, measured **flat** (x, y)
   ([world/queries.md](../world/queries.md), *Entities in range*, by position), in the order that
   query returns them.
4. For each vehicle V other than itself: B = V's tow bar point without *force*, with this trailer
   as the other vehicle; skip if none. With d = H − B: if √(d.x² + d.y²) < **0.4** and
   |d.z| < **1.0**, run *set link* (trailer version, *snap* off) with V as tower and stop.

Any vehicle in range can be the tower: parked, AI-driven or the player's. With the frame-bar rule
this hitches trailers to the trucks 403/514/515, `utiltr1` to the `utility`, carts and stair to
the `baggage`, and carts to carts. The `tug` cannot pick anything up this way (no `misc_a`)
**[O]**.

**2. Tow arm (tow truck and tractor).** Runs in the automobile control step of models 525 and 531,
before the physics step, only when the status is 0 (player) and the driver is a player with a pad:

1. a = the pad's *vehicle gun up/down* value ([core/input.md](../core/input.md), signed 16-bit;
   positive = stick up).
2. If |a| > **10**:
   - a > 0 (raise): lower limit = 10000 if something is towed, else 0. Δ = a × 2.0 × *t*,
     truncated to an integer and sign-extended from 16 bits. New angle = angle − Δ, or the lower
     limit if angle − Δ (as an integer) is below it.
   - a < 0 (lower), only while angle < 20000: Δ = a × 6.0 × *t*, truncated, 16-bit sign-extended;
     new angle = angle − Δ, or 20000 if angle − Δ is above it.
3. If the angle is **exactly 20000** and nothing is towed:
   - B = own tow bar point without *force*;
   - find up to 16 vehicles within **10.0** of B, flat (as above);
   - for each V other than itself: H = V's hitch point **with** *force* (this vehicle as other);
     skip if none, or if V has the *script-created* vehicle flag **[D]** (the flag the script's
     car creation sets);
   - with d = H − B: if √(d.x² + d.y²) < **0.5** and |d.z| < **1.0**: run *set link* on V (its own
     version, *snap* off) with this vehicle as tower; then arm angle = angle − 100 (16-bit wrap);
     stop.

Since a trailer refuses the tow truck as tower and the tractor's tow bar refuses trailers other
than 610, a tractor that hooks another trailer loses it in the next link step (derived).

**3. Script** **[D]**: command 2195 (0x893) takes two vehicles A and B and, when both exist, runs
A's *set link* with B as tower and *snap* **on**. See [script/commands.md](../script/commands.md).

**4. Cheat** **[D]**: the tanker cheat creates a `petro` (514) by the vehicle cheat, then loads
`petrotr` (584), creates it at the cab's position with heading 200° (3.4906585 rad), status 4,
adds it to the world and runs its *set link* with the cab as tower and *snap* on
([game/cheats.md](../game/cheats.md)).

### Set link **[V]**

Called on the vehicle to be towed (T) with the tower W and the *snap* flag.

**Automobile version** (also helicopter, plane, monster truck, quad):

1. Fail if W is none or T already has a tower.
2. Status 3, 4 or 10: accepted. Status 2 (simple): first switched to full physics
   ([core/entities.md](../core/entities.md), *Status*). Any other status: fail.
3. Status = 10. T's tower = W, W's towed = T (references both ways).
4. T and W are taken off the moving list and put back, in the order T, W
   ([world/world.md](../world/world.md); head insertion puts W first).
5. *Snap* off: one **trailer link step** on T with the "hook-up" flag (see below); success.
6. *Snap* on:
   - if W is 525 or 531: W's arm angle = 10000;
   - T's heading = W's heading (heading from W's matrix, or W's stored heading if W has no matrix);
     T's rotation becomes a pure rotation about Z ([core/conventions.md](../core/conventions.md));
   - H = T's hitch point with *force*, B = W's tow bar point with *force*; if either is none:
     **fail** (status and references stay set);
   - T's position = B − (H − T's position);
   - T is set down on its wheels (the automobile's "place on road" set-up, [automobile.md](automobile.md));
   - success.

No sound is played.

**Trailer version**:

1. Fail if W is none. (It does **not** check for an existing tower.)
2. Status 3, 4 or 10 accepted, else fail (no status-2 case).
3. Status, references and moving list as steps 3–4 above.
4. *Snap* off: one **tractor link step** on W with the "hook-up" flag.
5. *Snap* on: if E > −1000 (has legs) E = 0 (legs up at once); heading as above; H and B with
   *force* (fail if either is none); T's position = B − (H − T's position); T's move speed =
   W's move speed; T is set down on its wheels.
6. W's vehicle audio gets event **113** (hitch; volume from entry 113 of `EventVol.dat`,
   [formats/audio-config.md](../formats/audio-config.md)). Success.

### The link step each frame **[V]**

Runs inside the **towed** vehicle's automobile control step, after the physics step, the
buoyancy step, the suspension spring/damping step (with the trailer leg forces) and the wheel
friction steps, after the fire/explosion step, and before the "stop when nearly still" step
([automobile.md](automobile.md)). For a towed automobile T with tower W:

1. If T's status is not 10: **break the link** (T's own *break*). Done.
2. *Moving* = W's move speed is not exactly (0, 0, 0), or |T's move speed|² > **0.01**.
3. If moving: **tractor link step** on W (flags: hook-up off, pull off).
4. **Trailer link step** on T (hook-up off, pull off).
5. If T still has a tower and status 10: if moving, tractor link step on W (pull **on**); then
   trailer link step on T (pull **on**).

A vehicle **without** a tower that has a towed vehicle: if the towed vehicle's status is not 10,
its reference is dropped; else, if the towed vehicle's tower is this vehicle, this vehicle is taken
off the moving list and put back (to the head; [world/world.md](../world/world.md)).

**Trailer link step** (on T, tower W; flags *hook-up*, *pull*):

1. Fail → *break* (T's own) if: W is none; T's status is not 10 or 11; T's hitch point H (with
   *force*, other = W) is none; W's tow bar point B (with *force*, other = T) is none.
2. D = B − H; *dist* = |D| (single precision). Break if *dist* > max(**0.7**, *t*).
3. Break if F_W · F_T < **−0.3** or U_W · U_T < **0** (the trucks fold past about 107°, or one is
   upside down relative to the other).
4. If W is 525 or 531 and its arm angle > **19900**: return (no impulse, no break).
5. h = H − P_T, b = B − P_W. V = (W's speed at b) − (T's speed at h)
   ([physics/rigid-body.md](../physics/rigid-body.md), speed at a point).
6. If *hook-up* is off and *pull* is on: V = D × **0.3** / max(*t*, 1.0) (replaces the speed
   difference).
7. If T is a legless trailer: V = V − (V · U_T) U_T (no vertical pull on luggage carts).
8. c = T's rotation applied to T's centre of mass; r = h − c; n = V normalised
   ([core/math.md](../core/math.md): a zero V gives (1, 0, 0)).
   k = 1 / (|r × n|² / T's turn mass + 1 / T's mass).
9. Apply the impulse k × V to T at h, changing move and turn speed
   ([physics/rigid-body.md](../physics/rigid-body.md)).

**Tractor link step** (on W, towed T; flags *hook-up*, *pull*):

1. Return (no break) if T is none, or T's hitch point H (with *force*, other = W) or W's tow bar
   point B (with *force*, other = T) is none.
2. D = H − B.
3. If W is 525 or 531 and its arm angle > 19900: return.
4. h = H − P_T, b = B − P_W. V = (T's speed at h) − (W's speed at b).
5. If *hook-up* is off: V = V × (1 − m_W / (m_T + m_W)) × 0.5, i.e. half of T's mass share; then,
   if *pull* is on: V = D × **0.1** / max(*t*, 1.0) (replaces it; no mass factor).
6. If T is a legless trailer: V = V − (V · U_T) U_T (T's up axis).
7. c = W's rotation applied to W's centre of mass; r = b − c; n = V normalised;
   k = 1 / (|r × n|² / W's turn mass + 1 / W's mass).
8. Apply k × V to W at b. Clear W's rest-frame counter.

So each frame (while moving) the tower first gets half its mass-weighted share of the relative
speed, the towed vehicle then gets the full remaining relative speed, then both get a position
pull: 10 % (tower) and 30 % (towed) of the gap per time step. A stationary pair (tower still,
towed speed² ≤ 0.01) only gets the two towed-side steps.

In the hook-up call (from *set link*, *snap* off) only the hook-up flag is set, so it is a plain
speed match: the trailer link step applies the full relative speed to T; the tractor link step
applies the full (not halved) relative speed to W.

Precision: positions, D and the speeds are single precision; *dist* is a single-precision square
root; k is computed in x87 extended precision and rounded to single; 0.3 and 0.1 are single values
read as doubles (0.30000001192092896, 0.10000000149011612); 0.7, −0.3, 0.01 are single
([core/math.md](../core/math.md), *x87 precision mode*). In the pull step D × 0.3 (or D × 0.1) is
rounded to single first; the division by max(*t*, 1.0) is a multiplication by its reciprocal,
rounded to single before use.

### Detaching **[V]**

There is no break force. A link ends when:

- the trailer link step fails (no hitch or tow bar point, gap > max(0.7, *t*), folded or flipped
  over, wrong status);
- the towed vehicle's status is no longer 10 (checked each frame), or it has lost its tower (the
  tower was removed: [core/entities.md](../core/entities.md), *References*);
- a script asks (below).

A tow truck releases a car by lowering the arm to 20000: above 19900 neither link step pushes,
so the car stays behind and the link breaks when the gap exceeds max(0.7, *t*) (derived).

***Break* on an automobile**: clears both references (T's tower, the tower's towed). If T's
status was not 10 or 11 nothing else happens. Else the status becomes 0 if T's driver is a
player, 3 if it has another driver, else 5 if its health < 1.0, else 4. No sound.

***Break* on a trailer**: if it has a tower, the tower's vehicle audio gets event **114**
(unhitch). References cleared; if the status was 10 or 11 it becomes **4** (always). After this the
legs start to come down (*Leg extension per frame*) and the hitch scan resumes once E > 0.5
(at least 0.1 / 0.0005 + 0.4 / 0.002 = 400 time-step units, 8 s, after a full retraction; derived),
so a trailer left standing next to its truck re-hitches by itself when the two are still aligned.

***Break* on a bike, BMX, boat or train**: does nothing (these kinds can never be towed).

**Script** **[D]** ([script/commands.md](../script/commands.md)): command 1964 (0x7ac) takes
vehicles A and B (−1 = none): A's *break* if A exists, else the *break* of B's towed vehicle if
any. Command 1963 (0x7ab) is a condition: if A exists, true when A's tower is B (or, B = −1, when
A has any tower); if A is −1, true when B has a towed vehicle. With both −1 the original reads
through a missing vehicle **(original bug)**: treat it as false.

### Drawing **[V]**

After the automobile's own drawing preparation:

- **Legs**: if the trailer has a `misc_a` part, its collision model has more than 4 lines, and it
  moves or turns (any move or turn speed component ≠ 0) or its rest-frame counter is 0:
  e = min(½ (r₀ + r₁), E); t = (`misc_a` local y) / (line 4 start y);
  z = (line 4 start z + (line 4 end z − line 4 start z) × e) × t − (1 − t) × H;
  z = min(z, leg frame top z). The `misc_a` part's local matrix becomes a pure translation: its
  rotation is replaced by the identity, it keeps its local x and y and gets this z. (So the drawn
  leg follows the ground contact while the leg touches.)
- **Farm trailer (610)**: if the spinner angle > 2π it is reduced by 2π. s = move speed · F,
  clamped to [0, 0.1] (0.1 as a single read as a double for the test, the single 0.1 as the
  value). Spinner angle = angle − s × *t*; the `misc_b` part is rotated about its x axis to that
  angle. The part is used without checking that it exists **(original behaviour: a model 610
  without `misc_b` crashes)**; the game's `farmtr1` has it **[O]**.

## Interactions

- [automobile.md](automobile.md): the trailer is an automobile; the link step and the tow arm run
  inside the automobile control step; "place on road" set-up; abandoned-vehicle brake.
- [suspension-and-wheels.md](suspension-and-wheels.md): spring and damping steps used by the legs;
  front height above road H. [tyres.md](tyres.md): the wheel-pair friction step the legs use.
- [physics/rigid-body.md](../physics/rigid-body.md): speed at a point, impulse at a point, rest
  frames. [physics/collision.md](../physics/collision.md): the collision step the trailer modifies.
  **[D]** In the collision response, a vehicle that tows another uses the mass ratio
  (m_towed + m_own) / m_own for the other body.
- [extras.md](extras.md): the drawn tow arm, hook and other moving parts driven by the arm angle.
- [controls.md](controls.md): player input of the tow truck and tractor.
- [world/world.md](../world/world.md): moving list order; [world/queries.md](../world/queries.md):
  the 10 m vehicle search.
- [core/entities.md](../core/entities.md): status 10, references, the postponed flag.
- [paths/traffic.md](../paths/traffic.md): traffic never creates links; any truck that passes
  within 0.4 m (flat) and 1 m (height) of a parked trailer's hitch with its frame bar picks it up
  (*Hitch scan*).
- **[D]** Entering vehicles: a player who tries to enter a trailer that has a tower enters the
  tower instead; a vehicle's towed vehicle is tested as an obstacle when a ped picks the door to
  use (ped pages).
- **[D]** AI driving tasks that wait for a vehicle multiply their time limit by 4 when that
  vehicle tows or is towed ([ai/tasks.md](../ai/tasks.md)).
- Audio events 113 and 114 ([formats/audio-config.md](../formats/audio-config.md); audio pages).
- [script/commands.md](../script/commands.md): commands 1963, 1964, 2195. [game/cheats.md](../game/cheats.md):
  the tanker cheat.

## Fidelity notes

- **Teleporting a legless trailer gives it legs (original bug).** **[V]** A trailer's "reset
  suspension" step (run when a vehicle is teleported, after the automobile's own reset) sets
  r₀ = r₁ = 1.0, and E = 0.0 if the vehicle has a tower and E > −1000, else E = **1.0**. A luggage
  cart thus loses its *legless* value: from then on it steers no longer by the tower's heading, its
  link pull keeps its vertical part, and it uses the legged collision step although its collision
  model has only 4 lines. Its leg ratios stay at E′, so its legs never touch, until a collision with
  a ped or vehicle sets the line count to 6 **(original behaviour: later tests and the leg drawing
  read two lines past the cart's 4-line list)**. A faithful engine reproduces the lost *legless*
  value, keeps the cart's line count at 4 and treats the missing leg lines as "no contact".
- The trailer's *set link* does not check for an existing tower; the automobile's does.
- A failed *snap* (no hitch or no tow bar) leaves status 10 and both references set; the next frame
  breaks the link.
- The trailer link step's "−0.3" and "0" tests and the distance test use strict comparisons as
  written; a NaN distance does **not** break the link.
- The frame-bar tow bar point uses the render frame's world matrix, which is the vehicle's matrix as
  of its last render update, not the current physics matrix **[?]** (exact lag, see
  [extras.md](extras.md) / render pages).
- The leg ratios are reset to E′ at the **end** of the trailer control step and lowered by the
  collision passes that follow; the leg forces of the next control step use them.
- While towed, E′ ≥ 0.9: the legs still push when the trailer pitches nose-down, although they are
  drawn retracted.
- The tow arm step truncates to an integer and keeps only the low 16 bits (sign-extended) of the
  step; the arm angle itself is unsigned 16-bit (the −100 on hook-up wraps).
- The automobile *break* gives status 5 only to driverless vehicles with health < 1.0; a trailer's
  *break* always gives 4.

## Open questions

- Status 11: tested with 10 everywhere here; what sets it **[?]**.
- The initial tow arm angle of a new tow truck or tractor (an automobile value; see
  [extras.md](extras.md)) **[?]**.
- The exact meaning of the *script-created* vehicle flag tested by the tow arm **[D]**.
- How the frame-bar point lags the physics position (render update order) **[?]**.
- Script commands 1963, 1964 and 2195: their names and the full parameter checks belong to
  [script/commands.md](../script/commands.md) **[D]** here.
