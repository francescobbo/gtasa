# Rigid bodies

## Purpose

This page describes the physics of every **physical** entity (peds, vehicles, objects): its mass
data, how forces and impulses change its speeds, gravity and air resistance, how it moves and
rotates each frame, how it reacts to contacts (impulses against fixed things and against other
bodies, friction, soft wheel contacts), the shift step that pushes bodies out of each other, the
collision sub-steps, resting, and attachments. The narrow-phase tests that produce the contacts
are on [collision.md](collision.md). The order of the global passes in a frame is on
[world/world.md](../world/world.md) (*The per-frame update*). Vehicle-specific forces (suspension,
tyres, engine) are on the vehicle pages; water forces on [buoyancy.md](buoyancy.md).

## Concepts

- **Units.** Distances in metres. Time in **steps**: the frame's time step *t* is the frame length
  in units of 1/50 s ([core/timer.md](../core/timer.md)). Speeds are metres (or radians) per step.
  An **impulse** is mass × metres per step; applying impulse *J* changes the move speed by *J*/mass.
- **Move speed** *v* and **turn speed** *w*: world-space vectors. *w* is an angular speed vector
  (radians per step about its direction).
- **Push speeds** *pv*, *pw*: a second pair of speed vectors. Friction during the collision passes
  goes into them; the next control step adds them to *v*, *w* and clears them.
- **Centre of mass** *com*: a vector in model space. "*c*" below is *com* rotated by the
  entity's matrix (no translation), i.e. the centre of mass relative to the entity's position.
- **Offset** *r* of a world point *P*: *P* − entity position.
- **Effective mass** along unit direction *n* at offset *r*:
  *m*eff = 1 / ( |(*r* − *c*) × *n*|² / turnMass + 1 / mass ).
  Where a section says "factor *f*", turnMass and mass are both multiplied by *f*.
- **Speed at a point** with offset *r*: *pv* + (*v* + (*pw* + *w*) × (*r* − *c*)), with *c* = 0 for
  bodies with the *pivot at origin* flag.
- **Physical flags.** A 32-bit word of each physical entity. They are not named on
  [core/entities.md](../core/entities.md); this page names them by role:

  | Mask | Role on this page |
  |---|---|
  | `0x1` | **Heavy in contacts**: mass factor 2 against other bodies. |
  | `0x2` | **Gravity**: gravity is applied (on by default). |
  | `0x4` | **Infinite mass**: impulses on it are skipped; others treat it as fixed. |
  | `0x8` | **Pushable** (with `0x4`): not treated as fixed by others. |
  | `0x10` | **Point mass**: never rotates from impulses; contacts act at its centre. |
  | `0x20` | **No translation** (hinged/swinging): impulses do not move it; turn impulses ignore z. |
  | `0x40` | **Pivot at origin**: centre of mass treated as the origin, turn mass grown (see *Impulses*). |
  | `0x80` | **Confined** (table-top objects): move impulses lose their z part; extra floor friction. |
  | `0x100` | **Touching water** this frame. |
  | `0x200` | **Collided** this frame. |
  | `0x800` | **[?]** Forces a collision walk even when the body does not move. |
  | `0x1000` | Partial collision ignore (set by pair rules, climbing, shift step) **[?]** exact meaning. |
  | `0x2000` | **Frozen speeds**: move/turn speeds are zeroed by the position and rotation steps. |
  | `0x8000` | Set on vehicles during their shift walk. |
  | `0x10000` | **Test only**: the collision walk only reports contacts. |
  | `0x20000` | **No collision step**. |
  | `0x40000`–`0x200000`, `0x800000` | Damage immunities ([weapons pages](../weapons/)). |
  | `0x1000000` | **Passes through vegetation** (from the model: vegetation kinds, or IDE property `0x400` with object flag `0x8000`). |
  | `0x2000000` | Attached object kept awake (never goes to rest). |
  | `0x4000000` | **Has moving parts** (side material 65 adds their speed). |
  | `0x8000000` | **In water** (buoyancy; waves used for its water level). |
  | `0x10000000` | Keeps a list of up to 6 collided entities. |
  | `0x40000000` | A swinging part hit its angle limit this frame. |
  | `0x80000000` | Bike-related **[?]** (see *Push speeds*). |

- **Entity flags** used here ([core/entities.md](../core/entities.md)): *uses collision*,
  *static*, *friction applied this frame*, *unsettled*, *settled*, *hit fixed obstacle*,
  *frozen waiting for collision*, *postponed*.
- **Later-pass flags** ([world/world.md](../world/world.md) step 11): "pass-flag A" is set during
  the four later collision passes; "pass-flag B" during the second shift pass.

## Data

### Body data **[V]**

| Item | Default at construction |
|---|---|
| Mass, turn mass | 1.0, 1.0 |
| Air resistance coefficient *k* | 0.1 |
| Elasticity *e* | 0 (set by the type) |
| Buoyancy constant | 0 (set by the type; [buoyancy.md](buoyancy.md)) |
| Centre of mass | (0, 0, 0) |
| Move, turn, push move, push turn speeds | 0 |
| Physical flags | `0x2` (gravity) |
| Entity flag *uses collision* | set |
| Collided-entity list | 6 places, empty |
| Strongest hit of the frame | impulse 0, piece 0, other entity none, position 0, direction 0 |
| Rest counter | 0 |
| Moved distance | 0 |
| A value 100.0 | **[?]** (no reader found on this page's paths) |
| Contact surface brightness | 1.0 |

Each type sets its own mass, turn mass, elasticity, air resistance and centre of mass from its
data ([formats/handling.md](../formats/handling.md), [formats/world-config.md](../formats/world-config.md),
ped pages).

## Behaviour

### Impulses **[D]** (point-mass and centre cases **[V]**)

- **Impulse at the centre** *J*: nothing if *no translation* or *pivot at origin*. *Confined*:
  *J*z = 0. *v* += *J* × (1/mass) (the reciprocal is computed first). The push variant adds to *pv*.
- **Turn impulse** *J* at world offset *r*: nothing if *point mass*. *c* = 0 if *pivot at
  origin*, else rotated *com*. *No translation*: *J*z = 0 and *r*z = 0. *w* += ((*r* − *c*) × *J*)
  × (1/turnMass). This form **does not** grow the turn mass.
- **Impulse at a point** *J*, *r*, with a "turn" switch:
  1. Move part: *J′* = *J* with z = 0 if *confined*; unless *no translation* or *pivot at
     origin*: *v* += *J′*/mass.
  2. Turn part, skipped for *point mass* or when "turn" is off: with *pivot at origin*: *c* = 0
     and the turn mass used is turnMass + mass × 0.5 × *com*z² (computed in double precision);
     else *c* = rotated *com*. *No translation*: *J*z = 0 and *r*z = 0. *w* += ((*r* − *c*) × *J*)
     / turn mass used.
- The push variants (turn only, and move + turn, always with turn) do the same into *pv*, *pw*,
  including the turn-mass growth.

### Gravity **[V]**

Nothing without the *gravity* flag, nothing with *no translation*. With *pivot at origin*: an
impulse (0, 0, −0.008 × *t* × mass) at the rotated centre of mass, with turn. Otherwise, only if
the entity *uses collision*: *v*z −= *t* × 0.008. (Gravity is **0.008 m per step²**; an entity
without *uses collision* and without *pivot at origin* gets none.)

### Air resistance **[V]** (writer-read)

With coefficient *k*:

- If *k* > 0.1 (the float 0.1 compared as a double) and the entity is **not a vehicle**:
  *f* = *k*^*t*; *v* ×= *f*; *w* ×= *f*.
- Otherwise: *s* = |*v*| × *k*. If the game option "extra air resistance" is on and the entity is a
  vehicle whose type is car (0) or bike (9) ([formats/ide.md](../formats/ide.md) type numbers):
  *s* ×= 2.5. *f* = (1 − *s*)^*t*; *v* ×= *f*; *w* ×= 0.99 (fixed, not scaled by *t*).

### Push speeds folded in **[D]**

At the start of the control step's physics part:

1. *Confined*: a friction contact against a floor point (position − (0, 0, bounding radius)),
   normal (0, 0, 1), limit *t* × 0.001 (single-body friction, below); then *w*z ×= 0.98^*t*.
2. *v* += *pv*; *w* += *pw*; *pv* = *pw* = 0.
3. A bike (vehicle type 9) without physical flag `0x80000000`, with status 4 (abandoned), whose
   up axis has |z| < 0.707: if |*v*|² < 0.05² and |*w*|² < 0.01²: *v* ×= 0.5^*t*.

### Control step (physics part) **[V]**

1. If not a ped: clear *touching water*. Clear entity flags *friction applied*, *settled*,
   *postponed* and *hit fixed obstacle*.
2. If status is 2 (*simple*, [core/entities.md](../core/entities.md)): stop here.
3. Clear *collided* and *swing hit limit*. Strongest-hit impulse = 0, collided count = 0,
   collision piece = 0, collision entity reference dropped.
4. Fold in the push speeds (above).
5. If not attached, or *pivot at origin*: gravity, then air resistance.

A "skip physics" variant used by some types clears the same flags (the *touching water* flag
only for objects and buildings, and of the high flags only *collided*), sets both push speeds to
zero instead of adding them, and applies no gravity or air resistance.

### Position and rotation steps **[V]** (position), **[D]** (rotation)

- **Position step**: *frozen speeds* or *no translation*: *v* = 0, position unchanged. Else
  position += *v* × *t*.
- **Rotation step**: *frozen speeds*: *w* = 0, stop. *a* = *w* × *t*. Right axis += *a* × right;
  forward += *a* × forward; up += *a* × up (each from its own old value). Unless *no translation*
  or *pivot at origin*: position += *a* × (−*com* rotated by the **updated** axes). The axes are
  not re-orthonormalised here (the collision step does it, below).
- **Full move**: position step then rotation step, then the time step is restored to its saved
  value (at least 0.00001). With *no translation*, for an object with a rest heading (> −1000):
  the **swing limit** applies: *h* = heading wrapped to within ±π of the rest heading; limit
  *L* = 1.8849558 rad (108°). If *w*z > 0 and *h* + *w*z × *t* > rest + *L*: *t*₁ = (rest + *L* −
  *h*)/*w*z; if *w*z < 0 and *h* + *w*z × *t* < rest − *L*: *t*₁ = (rest − *L* − *h*)/*w*z; else no
  limit. If limited (*t*₁ > −*t*): rotate for *t*₁, *w*z ×= −0.2, set *swing hit limit*, rotate
  for the rest *t* − *t*₁. An object with object flag `0x4000` that crossed its rest heading in
  this step (signs of old and new offset differ; offsets within 0.001 count as 0) gets *w*z = 0.
  **[D]**
- **Undo move**: negate *v* and *w*, full move, negate back, clear *settled*. Used on a body
  that already settled this frame before an impulse is applied to it.

The *confined* bounded-table path of the full move is not described here **[?]**.

### The collision step **[D]** (sub-step loop **[V]** writer-read)

Run once per collision pass for each unsettled moving entity
([world/world.md](../world/world.md) step 11).

1. Clear physical flags `0x1000` and `0x8000`; moved distance = 0. If the entity does not *use
   collision* or has *no collision step*: mark settled (clear *unsettled*, set *settled*), re-file
   in the grids ([world/sectors.md](../world/sectors.md)), stop.
2. Status 2 (*simple*): run the repeat-cell walk (below); if it found contacts and the status is
   still 2, it becomes 3 (vehicles also slow down at their path node). Settled, re-file, stop.
3. Status 12 (*waiting for collision*, vehicles): the wheels are placed on a computed ground
   height without collision tests (vehicle pages); *v*z = 0, *w*x = *w*y = 0; up axis = (0, 0, 1);
   settled; stop. **[D]**
4. Save elasticity, time step, move speed and matrix. *n* = the type's **sub-step count** (below)
   with a *small move* flag; sub-step = *t* / *n*.
5. *Small move* flag set: full move, re-orthonormalise, then a cell walk in *test only* mode with
   *uses collision* cleared. No contacts: the move is kept; go to 9. Contacts: restore *uses
   collision*, the matrix and *v*; a vehicle with a certain vehicle flag gets elasticity ×= 2.0;
   go on with 6.
6. For *i* = 1 .. *n* − 1: time step = max(*i* × sub-step, 0.00001); full move **from the saved
   matrix** (so the trial covers *i*/*n* of the frame); cell walk. A ped (with *v*z exactly 0 and
   a ped "on ground" bit set and another clear) keeps its new z in the saved matrix. Matrix =
   saved; time step restored. If the walk found contacts: restore elasticity and **stop**: the
   body does not move this pass and stays unsettled. After a sub-step without contacts a car (0),
   bike (9) or trailer (11; 3 wheels) resets its wheel compression values to 1.0.
7. Final: full move with the whole *t*; re-orthonormalise.
8. If *v* and *w* are exactly 0, flag `0x800` is clear, the status is not 0, and the entity is not
   a vehicle with a certain flag nor a ped that is the player (or with certain ped flags): no walk.
   Otherwise a cell walk; on contacts: matrix = saved, elasticity restored, stop (unsettled).
9. Settled; clear `0x800`; moved distance = |position − saved position|; restore elasticity;
   re-file in the grids.

**Sub-step counts** **[D]** (*d* = |*v*| × *t*, the distance of this frame):

| Type | Count |
|---|---|
| Vehicle with *infinite mass* | 1 |
| Vehicle, *d*² < 0.16 | 1 |
| Vehicle, status 0 (player) | bike: ⌈*d*/0.15⌉, others ⌈*d*/0.2⌉ |
| Vehicle, other status | *d*² ≤ 0.32: ⌈*d*/0.4⌉, else ⌈*d*/0.3⌉ |
| Ped attached to something | 1 |
| Ped, not a player, *d*² < 0.09 | 1 |
| Ped, not a player | ⌈*d* × 1.5/0.3⌉, and its elasticity is **doubled** for this frame (restored by step 9) |
| Player ped | ⌈*d*/0.3⌉, at least 2; standing on an entity: ⌈2*d*/0.3⌉, at least 4 |
| Object, *confined* or special response 5 | *d* ≥ bounding radius *R*: ⌈*d*/*R*⌉, else 1 |
| Object, *no translation* | ⌈*s*/0.12⌉ when *s* > 0.12; *s* = |*w*z × *a*|, *a* = largest horizontal box extent |
| Object, *pivot at origin* | speed of the rotated centre of mass × *t* ≥ 0.15: ⌈·/0.15⌉ |
| Other objects | special response 1: largest speed of the box top/bottom × *t* ≥ 0.3: ⌈·/0.3⌉; plain objects: *d* ≥ 0.3: ⌈*d*/0.3⌉; others: *d* ≥ 0.5 × smallest box size *e*: ⌈*d*/(0.5*e*)⌉ |

A vehicle with *d*² ≥ 0.16 also computes *m* = the largest of |axis · *v*| × *t* / box size along
that axis (right/x, forward/y, up/z), × 1.5 for bikes: *m* < 1 sets the *small move* flag, 1 ≤ *m*
< 2 a second flag **[?]** (its use).

### Cell walks **[V]**

- **Collision walk**: clear entity flag bit 1; for a ped not attached and without *test only* or
  `0x1000`: its standing-on entity is cleared and its ground bits shifted (ped pages); a new scan
  code; the sector cells of the bounding rectangle ([world/sectors.md](../world/sectors.md):
  index ⌊coord/50 + 60⌋, clamped 0..119), rows (y) outer, columns (x) inner; stop at the first
  cell that returns "stop".
- **Repeat-cell walk** (status 2): new scan code; each repeat cell the entity is filed in; stop at
  the first that returns "stop".

### The cell step **[D]**

For entity A in cell (*x*, *y*), the lists in order: the sector's buildings, then the repeat
cell's vehicles, objects, peds. For each entity E:

1. Skip E if it does not *use collision*, is A, or has the current scan code. If the bounding
   spheres do not overlap (centre distance² < (*r*A + *r*E)², strict): if A ignores E (and A is
   not attached to E) the ignore is dropped; the same for E ignoring A. Next E.
2. Clear A's flag `0x1000`. Pair flags: **skip**, **skip but touched**, **E immovable**, **all
   soft**. For a building E: *all soft* if A has *pivot at origin* and is unsettled; *skip* if A
   has *infinite mass* (unless a vehicle whose vehicle subtype is not 6), or A is attached to a
   body with *infinite mass*, or A ignores E, or A is *confined* without *gravity*, or A *passes
   through vegetation*, its status is neither 0 nor 8, and E is a vegetation model. For other E:
   the **pair rules** of A's type give the four flags (vehicle, ped and object pages).
3. If A uses collision and neither skip flag is set:
   - **E is a moving body** (not a building, not *pushable*, not *E immovable*): mark E scanned;
     contacts = entity test (A vs E). None: next E.
     *Friction bookkeeping*: if both A and E already have *friction applied*: every contact
     whose pieces are not wheel pieces (13..16) and without *all soft* gets the **hard two-body
     response**, recorded on both; other contacts the **soft two-body response**. No friction.
     If only A has it: A's push speeds are saved and zeroed and the flag cleared; contacts with
     friction (below); if A's flag is still clear afterwards it is set again and the push speeds
     restored. Mirror for E. Otherwise: contacts with friction.
     *Contacts with friction*: per contact: if not *all soft* and side A piece is not 13..16
     (and, when one side had *friction applied*, side B piece is not 13..16; see *Fidelity
     notes*): hard two-body response; if it acted:
     track the largest impulses, record on both, limit *f* = adhesive limit / contact count; if
     both are vehicles and (|*v*A|² > 0.02 or |*w*A|² > 0.01): *f* = 1.0 × impulse × *f*; then
     friction against a static body if E is static or frozen, else friction between bodies (sets
     *friction applied* on both when it acts). Else: the soft two-body response.
     Then the hit effects: E a ped and A a vehicle (E not the player, or E *hit fixed obstacle*
     and |*v*A|² > 0.0025): E is hit by the vehicle with the largest impulse on E. A a ped and E a
     vehicle of subtype 6 with (E's speed · A's last impact direction > 0.2, or a ped flag and
     |*v*E|² > 0.0005): A is hit by the vehicle with 2 × the largest impulse on A. Otherwise object
     damage and crushing: damage threshold 20, crush damage 50 when the vehicle is not above the
     object's box. If E's status is 2 it becomes 3.
     Then: during the second shift pass the walk goes on (result "touched"); otherwise if any
     contact was hard, **stop** (return to the walk with "stop").
   - **E is fixed for A** (a building, or *pushable*, or *E immovable*): mark E scanned; contacts;
     none: next E. Deferred changes Δ*v* = Δ*w* = 0, hits = 0.
     If A already has *friction applied*: per contact not *all soft* and side A piece not 13..16:
     building response; if it acts: hits +1, record (unless a boat against side-B material 43).
     Other contacts: soft single-body response. No friction.
     Otherwise per contact: hard ones: building response (no effect → next contact); hits +1;
     *f* = adhesive limit / contact count; vehicles: a boat touching material 43: *f* = 0 and no
     record; vehicle model 441: *f* ×= 0.2; a boat: *f* = 0 unless normal z > 0.6, ×3 on LOOSE or
     SAND adhesion groups; other vehicles (subtype not 6): status 5: *f* ×= 3; else if up z > 0.3
     and |*v*|² < 0.02 and |*w*|² < 0.01: *f* = 0; else if status 4 or normal · up < 0.707:
     *f* = 150 × impulse / mass × *f*; subtype 6: *f* ×= 2. Non-vehicles: *f* = 150 × impulse ×
     *f*. Soft contacts: soft single-body response; skip if it did nothing or both side materials
     are 60; *f* = adhesive limit (not divided). Then friction against a static body with *f*; if
     it acts, *friction applied* is set.
     No hits: next E. Else *v* += Δ*v*/hits; *w* += Δ*w*/hits. Outside the later passes, a player
     vehicle (status 0) with |*v*x| > 0.2 and |*v*y| > 0.2 and not *touching water*: push move x, y
     −= Δ*v* × 0.3 / contacts; *pw* += Δ*w* × −0.3 / contacts. An object E with a damage effect
     and impulse > 20 takes damage. Outside the second shift pass: **stop**; else go on.
4. With a skip flag: mark E scanned; unless *skip*: contacts. A *test only* body with contacts
   and without *skip but touched*: **stop**. No contacts and A is the player ped ignoring E: the
   ignore is dropped.

The **repeat-cell step** (simple entities) uses only the repeat cell's objects, then vehicles;
objects with object flag `0x100` whose up z < 0.66 are skipped. Every contact gets the hard
response (no soft test), records on both, friction is between bodies only; E with status 2 → 3;
it stops at the first entity with contacts.

### Single-body responses **[D]** (soft response **[V]** writer-read)

The other side is fixed. The response returns whether it acted and an impulse value used by the
cell step (friction limit, damage, sound). Every acting response reports a collision sound
([audio pages](../audio/)) with speed impulse ÷ effective mass and a volume.

- **Static response** (contact normal *n*):
  - *Point mass*: *vn* = *v* · *n*; if *vn* < 0: *J* = mass × (−*vn*), impulse at the centre
    *n* × *J*; acted. Else not.
  - Otherwise *r* = offset of the point; *vn* = speed at *r* · *n*; if *vn* < 0: *m*eff (with the
    rotated *com*, even for *pivot at origin*); *J* = −(1 + *e*) × *vn* × *m*eff; force = *n* × *J*;
    a vehicle with *n*z < 0.7 gets force z ×= 0.3; unless *infinite mass*: impulse at *r* with
    turn = not (vehicle during the later collision passes).
- **Soft response** (wheel and soft contacts):
  1. *Point mass*: first the static response (its result ignored), then go on.
  2. *r*, *v*r = speed at *r*, damping *D* = 0.95, *n* = normal. A monster truck (vehicle subtype
     1): *u* = up axis · *n*; *u* < −0.9: no effect; *u* < 0: *n* −= up × *u*, normalised;
     *u* > 0.5: *D* = 1.05. *vn* = *v*r · *n*. *m*eff with *c* = 0 for *pivot at origin*.
  3. A car (subtype 0) with side-A piece 13..16: *J* = depth × 2.0 × *m*eff × 0.008 × *t*; if
     *vn* < 0: *J* −= *vn* × 0.4 × *m*eff. Then *n* −= right × (right · *n* × 0.9).
  4. Others: *J* = min(depth, 0.5) × 2.0 × *m*eff × 0.008 × *t*; if *vn* < 0: *J* −= *vn* × *D* ×
     *m*eff; else no effect.
  5. *J* = 0: no effect. Else impulse at *r* of *n* × *J* with turn; the reported impulse is |*J*|.
- **Building response** (deferred):
  1. If A is attached to a vehicle or object, that carrier first gets a soft response at the same
     point (result ignored).
  2. *Point mass*: as the static response's point-mass case.
  3. *r*, *v*r = speed at *r* (+ the moving-part speed for a vehicle with *has moving parts*
     when side-A material is 65); *vn* = *v*r · *n*; *vn* ≥ 0: no effect. *m*eff (*c* = 0 for
     *pivot at origin*).
  4. *ℓ* = *t* × 0.008. Mode: object → 1, *ℓ* ×= 1.3. Vehicle not *touching water*: bike
     (type 9) with status 4 or 5 → 3, *ℓ* ×= 1.7; boat (type 5) → 4, *ℓ* ×= 1.5; up z < −0.3
     → 2, *ℓ* ×= 1.4.
  5. "Slow": |*v*x| < *ℓ* and |*v*y| < *ℓ* and |*v*z| < 2*ℓ*. Mode 1, *friction applied* clear,
     slow: *J* = −0.98 × *vn* × *m*eff and volume 0, **then overwritten by 6** (original bug: only
     the volume 0 remains). Modes 2, 3, 4 and slow: *J* = −0.95 × *vn* × *m*eff, volume 0, skip 6.
  6. *J* = −(1 + *e*′) × *vn* × *m*eff, *e*′ = elasticity, doubled for a boat when side-B material
     is 43 or *n*z < 0.5.
  7. Force *F* = *n* × *J*. Unless A has *no translation*, *pivot at origin* or *confined*:
     Δ*v* += *F*/mass for
     non-vehicles; for a vehicle: Δ*v* += *F*/mass if it has *hit fixed obstacle* and (|*v*|² >
     0.1 or E is not a building and lacks *infinite mass*), else 1.2 × *F*/mass; then *F* ×= 0.8.
     Δ*w* += ((*r* − rotated *com*) × *F*) / turnMass. With those flags: an immediate impulse at
     *r* with turn.
  8. Sound; acted.
- **Friction against a static body** with limit *L*:
  1. *Infinite mass*: none.
  2. *Point mass*: tangential *T* = *v* − (*v*·*n*)*n*, *s* = |*T*|; if *s* > 0: *J* = max(−*s*,
     −(*t*/mass × *L*)); *pv*x, *pv*y += *J* × *T*/*s* (z unchanged); acted.
  3. Otherwise *v*r = speed at *r* (push speeds included); *T*, *s*; if *s* > 0: *m*eff along
     *T*/*s* (rotated *com*); *J* = max(−*s* × *m*eff, −*L*); push impulse at *r* of *J* × *T*/*s*.
     **Sparks** if *s* > 0.1 and side-B surface's friction effect is not NONE and (side-A
     surface's is SPARKS or A is a vehicle), except a BMX (subtype 10) with a driver and
     |*n* · right| < 0.8667: 8 particles at the point + perpendicular × *k*, *k* =
     random/32767 × 0.4 − 0.2 per particle, perpendicular = normalise(*n* × *v*), velocity
     *T*/*s* + 0.1 *n*, size *s* × 12.5, spread 0.25 × *s* × *T*/*s* ([core/random.md](../core/random.md)).
     Acted.

### Two-body responses **[D]**

Bodies A (this) and B; contact normal *n* towards A. Results: impulse on A, impulse on B (both
positive along their own normal). **Speed at a point** below includes the moving-part speed for a
vehicle with *has moving parts* when its own side's material is 65.

**Mass factors.** *f*A: 10 if B is a *point mass* and A lacks *no translation* (and "B stands on
A" if B is a ped standing on A), else 2 if A is *heavy*, else 1. *f*B = 1; if A is a *point
mass*: if A is the player ped and (B is a vehicle with status 4 or 5, or A *hit fixed obstacle*):
*f*B = 1 / (max(0, *m*B − 2000) × 0.0002 + 1); else if B lacks *no translation*: *f*B = 10; then
if A is a ped standing on B: "A stands on B", *f*B = 10. If A is not a point mass: a vehicle
towing another gets *f*B = (towed mass + *m*A)/*m*A; else B *heavy*: *f*B = 2. "B immovable" if
(B has *infinite mass* without *pushable*) or (B is attached and lacks *pivot at origin*); then
"A stands on B" is cleared. A vehicle against an object with object flag `0x100`: the contact
normal's z is set to 0.

**B static or frozen** (and not immovable): A *point mass*: *vn* = *v*A · *n*; else speed at
the point. If *vn* < 0:
- B not an object: if B has *infinite mass*, the static response of A; else B becomes non-static
  (with "havoc" statistics +2 and a random statistic 30..59).
- B an object: *J*A = *J*B = −*vn* × mass (point mass) or −(1 + *e*A) × *vn* × *m*eff (−*vn* ×
  *m*eff if A *hit fixed obstacle*). Object damage when its damage effect is non-zero and 20 <
  *J* × (3 for a bike, else 1); if that removed B's collision: impulse on A of *n* × *J* / (2 ×
  B's collision damage multiplier) (not for *infinite mass*), no further effect. If B has
  *infinite mass*, or its uproot limit ≥ 9999, or ≥ *J* (and not A both unsettled and *hit fixed
  obstacle*): glass gets a hit, then the static response of A. Otherwise glass breaks or B becomes
  non-static; some models react (money models spawn a money pickup with random(100); objects that
  cause explosions get object flag `0x40`); if A lacks *infinite mass* and the uproot limit > 200:
  impulse on A of *n* × 0.2 × *J*.
- If B is still static or frozen: no effect. Else B (unless *infinite mass*) joins the moving list
  and the cases below apply.

Common: *u*A, *u*B = normal speeds; *v* = common speed; no effect if *u*A − *v* ≥ 0. *e* =
(*e*A + *e*B) × 0.5. New speeds: *u*A′ = *v* if A *hit fixed obstacle*, else *v* − *e*(*u*A − *v*);
the same for B. *J*A = (*u*A′ − *u*A) × *m*A; *J*B = −(*u*B′ − *u*B) × *m*B. Forces *F*A = *n* ×
(*J*A/*f*A), *F*B = −*n* × (*J*B/*f*B). Before an impulse on B, B is moved back first (undo move)
if it already settled this frame. Each acting body reports a sound.

1. **Both point masses**: *m* = plain masses. If A is neither *infinite mass* nor *frozen
   speeds*: *v* = *u*B; and if B is neither: if a ped flag of A is set: both move, *v* = (*u*A × 4*m*A
   + *m*B *u*B)/(*m*B + 4*m*A); else if *u*B ≥ 0: *v* = 0. Else both move with *v* = *u*A. Impulses
   at the centres, A unless *infinite mass*/*frozen speeds*; B only when "both move", unless its
   flags forbid.
2. **A point mass, B rotates**: *m*A = mass × *f*A; *m*B = *m*eff of B at its offset with factor
   *f*B; *v* = *u*B if B immovable, else weighted. *F*A z = max(*F*A z, 0); "A stands on B":
   *F*A x, y ×= 2; impulse at A's centre. B (unless *infinite mass* or "A stands on B"): impulse
   at its offset with turn.
3. **Both rotate**: *m*A, *m*B = effective masses with factors. For a vehicle without *hit fixed
   obstacle* and without *infinite mass*: if *n*z < 0.7 (for B: −*n*z < 0.7): force z ×= 0.3; a
   player vehicle (status 0) applies its impulse at 0.8 × offset; during the later collision
   passes also a push impulse of *F* × −0.3 at that point. Cheat 54: a player vehicle hitting a
   vehicle not created by a script removes that vehicle's *gravity* flag (and the mirror case).
4. **A rotates, B point mass**: *m*A = *m*eff with *f*A, *m*B = mass × *f*B. A (unless *infinite
   mass* or "B stands on A"): *F*A z = max(*F*A z, 0), impulse at its offset. B: if *F*B z < 0:
   *F*B z = 0 and, if |*u*A| < 0.01, *F*B x, y ×= 0.5; "B stands on A": *F*B x, y ×= 2; impulse at
   its centre.

The **soft two-body response** (contacts with wheel pieces) has the same structure with these
known differences: both mass factors start at 2 for *heavy* bodies; against a static object the
damage threshold is 20 without the bike factor; the uproot comparison ignores *J* when A is
unsettled; any B whose model is not a plain atomic model gets object flag `0x40`; for two point
masses the "both move" rule tests a ped state 11 and weights A by 2 (else *v* = min(*u*B, 0)),
and B gets its impulse only when *u*B − *v* < 0. **[?]** for further differences.

### Friction between two bodies **[D]** (point-mass case **[V]** writer-read)

Limit *A* (the adhesive limit, possibly scaled by the cell step).

- **Both point masses**: tangential *T*a, *T*b, *s*a, *s*b; direction *T*a/*s*a; *v*c = (*s*b *m*b
  + *s*a *m*a)/(*m*a + *m*b); if *s*a − *v*c > 0: *J*a = (*v*c − *s*a) *m*a, *J*b = (*v*c − *s*b)
  *m*b; *J*a = max(*J*a, −*t* × *A*) (applied twice; ***J*b is never clamped**, original bug);
  push impulses at the centres along the direction. Acted.
- **Only A point mass**: no effect if B is a vehicle. B's speed at its offset, A's move speed;
  *m*a = mass, *m*b = *m*eff of B along the direction; same common speed; *J*a ≥ −*t* × *A*, *J*b ≤
  *t* × *A*; A at its centre; B (unless *infinite mass*) at the point.
- **Only B point mass**: no effect if A is a vehicle; the mirror.
- **Neither**: both speeds at the point; if A's normal speed |*vn*| < 0.2 × 0.707: *A* ×= 0.05.
  Effective masses; *J*a ≥ −*A*, *J*b ≤ *A* (no *t* factor); push impulses at the point unless
  *infinite mass*.

### Recording hits **[D]**

The strongest hit: when an impulse exceeds the stored one: piece = side-A piece, impulse, other
entity, position, direction = *n* (−*n* when recording on the other side). An object recorded
against side-B material 65 gets object flag `0x80000` (else the other, if an object, against
side-A material 65). Adding a collided entity sets *collided*, the last collision time; two
vehicles set each other's alarm-like timer from 65535 to 15000; with flag `0x10000000` the other is
appended to the 6-place list unless present.

### The shift step **[D]** (shift cell **[V]** writer-read for the push-out)

1. Bounding rectangle taken **before** moving; moved distance = 0. Status 2, *no translation*,
   *pivot at origin* or *confined*: (*w* = 0 for the three flags) settled, re-file, stop.
2. If *hit fixed obstacle*: if (a ped not standing on an entity, or lacking *infinite mass*, or
   *pushable*) or during the second shift pass: *v* ×= 0.707^*t* and *w* ×= 0.707^*t*.
3. Save the matrix; full move; re-orthonormalise; new scan code; vehicles get flag `0x8000`;
   shift cells over the old rectangle (rows outer); clear `0x8000`.
4. If a shift cell pushed, or the entity is a vehicle: new scan code; collision cells over the
   old rectangle; a cell that says "stop": outside the second shift pass the matrix is restored
   and the step ends (unsettled); during it, remembered, and the matrix restored at the end.
5. Settled; moved distance = |position − saved position|; re-file.

**Shift cell**: lists: the repeat cell's objects, peds, vehicles, then the sector's buildings.
E is **solid** if a building, an object with *infinite mass*, or (A a ped and E a static or
frozen object without object flag `0x40`). Skip E if it is A, scanned, without collision, (A *hit
fixed obstacle* and E not solid), or bounding spheres apart; buildings use the skip rule of the
cell step; others the pair rules in quiet mode; a ped A gets flag `0x1000`. Mark scanned; contacts.
Each contact with depth > 0 and side-B piece not 13..16: hits +1; a vehicle A against a ped with
*n*z < 0 adds (*n*x, *n*y, 0); a ped against an object with *no translation* and |*n*z| > 0.1
adds nothing; else adds *n*; max depth tracked. If hits > 0: *s* = sum; if |*s*| > 1 normalise;
*s*z < −0.5: Δ = *s* × max depth × 0.75; a ped: Δ = *s* × clamp(1.5 × max depth, 0.005, 0.3);
else Δ = *s* × max depth × 1.5. Position += Δ. A vehicle: *s*z = max(*s*z, 0), *v* += *s* × 0.008 ×
*t*. Pushed.

### Trial test **[V]**

Used by other code: save the matrix; clear *uses collision*; set `0x11000`; a ped with a certain
flag has it cleared; optionally a full move; collision walk; clear `0x11000`; restore everything
including the matrix; return whether contacts were found.

### Resting (objects) **[D]**

In an object's control step, when it is not unsettled, not static/frozen and has none of
`0x20`/`0x40`/`0x80`: average move = (*v* + average)/2, the same for *w*; *ℓ* = *t* × 0.003; if
|average move|² < *ℓ*² and |average turn|² < *ℓ*²: rest counter +1; when it exceeds 10 and the
object is not *kept awake*: counter = 10 and the object becomes **static** (unless animated), its
speeds reset. Otherwise the counter = 0. Water: [buoyancy.md](buoyancy.md).

### Attachments **[D]** (attach **[V]**)

- **Attach** to entity T with offset and rotation angles: T is referenced; the offset and
  angles are stored (with *pivot at origin* the current position instead of the angles); the
  rotation quaternion is zeroed; A ignores collisions with T. If A has *infinite mass*: clear
  *pushable*; else if T is a physical with *infinite mass* and A an object without *pivot at
  origin*: A gets *infinite mass* and mass = turn mass = 99999.9. Then A is placed.
- **Place attached**: T's matrix (a bike's lean matrix; an object on vehicle model 530: a frame
  of the vehicle). With a zero quaternion: rotation = T × rotation from the angles (kept as is
  with *pivot at origin*); position = T × offset. Otherwise the quaternion is turned into a matrix
  and multiplied by T. Objects stay non-static, get *kept awake*, rest counter 0. Vehicles attached
  to vehicles detach with a push when the carrier's right or forward axis has |z| > 0.707. Other
  drop rules for objects on vehicles of models 406 and 530 **[?]** (thresholds not verified).
  With *pivot at origin* (towed by forces): Δ = position − previous position, clamped to length
  2; *u* = Δ / max(*t*, 1); impulse −(*u* − *v*) × mass at the centre of mass; *v* = *u*; T (a
  vehicle or object that uses collision and lacks *infinite mass*) gets the opposite impulse;
  *w*z += clamp(heading difference, ±0.5) × mass × 0.00001. Without it: *v* = T's speed at the
  offset, *w* = T's turn speed.
- **Detach**: the reference is dropped and the ignore set to T (so they do not collide at once);
  the push variant gives an impulse away from T. [world/world.md](../world/world.md) step 14
  says when attached entities are placed.

## Interactions

- [collision.md](collision.md): the model test and contact records.
- [world/world.md](../world/world.md): order of control, collision and shift passes;
  [world/sectors.md](../world/sectors.md): cells, repeat cells, scan codes, re-filing.
- [buoyancy.md](buoyancy.md): water forces in the control steps.
- Vehicle pages ([vehicles/automobile.md](../vehicles/automobile.md),
  [vehicles/suspension-and-wheels.md](../vehicles/suspension-and-wheels.md),
  [vehicles/tyres.md](../vehicles/tyres.md), [vehicles/damage.md](../vehicles/damage.md),
  [vehicles/bike.md](../vehicles/bike.md), [vehicles/boat.md](../vehicles/boat.md),
  [vehicles/trailer.md](../vehicles/trailer.md)), [peds/ped.md](../peds/ped.md),
  [peds/player.md](../peds/player.md): their pair rules, control steps and response overrides.
- [formats/surface-data.md](../formats/surface-data.md): adhesion table, friction effects.
- [core/random.md](../core/random.md): random numbers for sparks and statistics.

## Fidelity notes

- **Friction between two point masses** clamps A's impulse twice and never clamps B's (original
  bug).
- **Building response, slow object**: the inelastic impulse is computed and then overwritten by
  the elastic one; only the zero sound volume remains (original bug).
- **Wheel-piece test** in the cell step: when neither body had *friction applied*, the test for
  "soft contact" checks side A's piece twice and never side B's (original bug, **[V]**
  writer-read). A contact where only B's piece is a wheel piece therefore gets the hard response
  and friction in that case, but the soft response in the two bookkeeping cases.
- Gravity and many constants are single-precision values widened to double for the multiply
  (0.008 is 0.00800000037997961). Compare with the float value.
- The sub-steps in the collision step are trial moves from the saved matrix; only the final
  move is kept, and any contact cancels the whole move for this pass.
- *w* × 0.99 in air resistance is per call, not per time unit: frame-rate dependent in the
  original.

## Open questions

- **[?]** The *confined* (table) bounded-move path and flag `0x80` floor friction details.
- **[?]** Meanings of physical flags `0x800`, `0x1000`, `0x80000000`, and of the value 100.0 set
  at construction.
- **[?]** The second sub-step flag of vehicles (1 ≤ *m* < 2).
- **[?]** Full list of differences between the hard and soft two-body responses.
- **[?]** Attachment drop rules for objects on vehicle models 406 and 530.
- **[?]** Pair rules per type (vehicle, ped, object): owned by the vehicle and ped pages; the
  object rules are not yet on a page.
