# Buoyancy

## Purpose

This page describes how the engine computes the upward water force on a physical entity: where it
looks up the water level, how it samples the entity's box against the water surface, how the
force and its point of application follow from the samples, and how peds, objects and cars apply
the result (including damping in water). Boats use their own sampling with wave normals; it is
summarised here and specified on [vehicles/boat.md](../vehicles/boat.md). The water surface itself
(the water level lookup, waves) belongs to the water page (render pages, phase 5).

## Concepts

- **Buoyancy constant** *k*: a force scale per entity, passed in by the caller. For vehicles and
  objects it comes from the data files: *k* = mass × 0.008 × 100 / percent submerged
  ([formats/handling.md](../formats/handling.md), [formats/world-config.md](../formats/world-config.md)).
  Peds compute it each time (below). With *k* = mass × 0.008 the force exactly cancels gravity
  (0.008 per step², [rigid-body.md](rigid-body.md)) when the immersion is 1.
- **Water level**: the height of the water surface at an (x, y) position, from the water lookup
  (with or without waves). The lookup can also say "no water here".
- **Box**: the entity's collision bounding box (model space), adjusted per model (below).
- **Immersion**: a number, normally 0..1: how much of the box is under water.
- **Turn point**: the point (relative to the entity's position, world axes) where the force acts.
- **In-water** flag: set when at least one sample touches the water.

## Data

### Box adjustments **[D]**

Before sampling, the collision box (min, max) is changed for some models. Model IDs are the
vehicle model numbers of [formats/ide.md](../formats/ide.md).

| Entity | Change |
|---|---|
| Model 417 (not a boat) | max.y ×= 1.15; min.y ×= 0.4 |
| Model 460 (not a boat) | min.y = max.y × −0.6; max.y ×= 1.4; max.x ×= 0.3; min.x ×= 0.3; min.z −= 0.1 |
| Helicopter (vehicle subtype 3) | min.y = −max.y; max.z = min.z × −1.1; min.z ×= 0.85 |
| Boat 446 | max.y ×= 0.9; min.y ×= 0.9 |
| Boat 452 | max.y ×= 1.25; min.y ×= 0.83 |
| Boats 453, 493 | min.y ×= 0.9 |
| Boat 454 | max.y ×= 1.3; min.y ×= 0.82; min.z −= 0.2 |
| Boat 472 | max.y ×= 1.1; min.y ×= 0.9; min.z −= 0.3 |
| Boat 473 | max.y ×= 1.3; min.y ×= 0.9; min.z −= 0.2 |
| Boat 484 | max.y ×= 1.1; min.y ×= 0.9 |
| Boat 595 | max.y ×= 1.25; min.y ×= 0.8; min.z −= 0.1 |
| Any other boat | max.y ×= 1.05; min.y ×= 0.9 |

"Boat" = a vehicle of type 5.

### Derived box values **[D]**

- Half sizes *h* = (max − min) × 0.5 per axis (the sample step).
- Normalised half sizes *ĥ*: each half size divided by the largest one (z is the largest only when
  strictly larger than x and y; else y when strictly larger than x and z; else x); the largest
  becomes exactly 1.0.

## Behaviour

### Main computation **[V]** (writer-read)

Inputs: the entity and *k*. Outputs: a turn point, a force, and a result.

1. Water lookup at the entity position, **with waves only if the entity has the *in water*
   physical flag** ([rigid-body.md](rigid-body.md)). If there is no water: result false, outputs
   untouched.
2. A copy of the entity's matrix is kept for this computation.
3. **Setup**: the box (with the adjustments above), half sizes; sample count = 1.0, in-water =
   false, immersion = 0, turn point = 0; reference position = entity position, reference height
   = entity z; the stored constant = *k*. A value from an unused field is added to the water
   level; that field is never written, so it adds 0.
4. **Peds** (entity type ped): *ped rule* below. **Others**: *simple sampling* below.
5. **Force** (below).
6. Result: **true for a boat**; otherwise the force step's result (true when in water).

### Water level per sample **[V]**

For a sample offset (*x*, *y*, 0) in model space: rotate it by the matrix copy; look up the water
level at (position x + rotated x, position y + rotated y, position z) **with waves**;
*z*s = level − (reference height + rotated offset z). Then:

| Condition | *z*s | State |
|---|---|---|
| *z*s > box max z | box max z | completely under water |
| *z*s < box min z | box min z | completely above water |
| otherwise | unchanged | touching the surface |

If the lookup finds no water at that sample, *z*s starts from 0 instead of a level **[?]**
(whether this can happen next to water that was found at the centre).

### Simple sampling **[D]** (sum per sample **[V]** writer-read)

3 × 3 samples: *x* = min.x, min.x + *h*x, min.x + 2*h*x (outer loop); *y* likewise (inner loop).
For each sample: its water level and state as above; a per-sample scale *q* = 1.0; if the state is
"completely above", the sample point is kept with z = box min z (for splashes only); otherwise the
sample is summed:

1. depth = |*z*s − min z| − (1 − *q*) (with *q* = 1: the height of water over the box bottom). If
   depth < 0: nothing.
2. For a boat (only reached through the boat path): depth = (depth × *q*)².
3. Immersion += depth.
4. Contribution *u* = (*x* × *ĥ*x, *y* × *ĥ*y, (min z + *z*s) × 0.5 × *ĥ*z); negated when a
   "flip" switch is set **[?]** (who sets it).
5. With *w* = 1 / sample count: turn point = turn point × (1 − *w*) + *u* × depth × *w*. In-water =
   true; sample count += 1.

After the 9 samples: immersion ÷= (box height × 9). So a box fully under water gives immersion 1.

**Splashes**: with mid = min z + height × 0.5: along each box edge of the 3 × 3 grid whose two end
samples both have mid < *z*s < max z (strict), a splash is made along that edge, thrown outwards
(−y for the min-y edges, +y for the max-y edges, −x for the min-x edges, +x for the max-x edges)
(effects pages).

### Ped rule **[V]** (writer-read)

In-water = true. Immersion = (level − ped z + 1.0) / 1.9; if > 1: 1; if < 0: 0 and in-water =
false. Turn point = 0. If 0 < immersion < 1: a small splash at the water surface above the ped
(offset (0, 0, level − ped z)), thrown opposite to a direction of the ped.

### Force **[V]** (writer-read)

If not in water: result false (outputs: turn point and force not written). Otherwise:

1. Turn point out = the turn point rotated by the matrix copy.
2. *F* = immersion × *k* × max(*t*, 0.7), *t* = the frame's time step.
3. If mass × *v*z > 4*F* (*v* = move speed): *F* = *F* − mass × *v*z, and 0 if that is negative.
   (A body rising fast gets less lift.)
4. Force out = (0, 0, *F*). Result true.

*F* is already an impulse for this frame (it contains *t*).

### Users

- **Peds** **[D]**: *k* = mass × 0.008 × 1.1, or × 1.8 in two swimming-related ped states. Not in
  water: the *in water* physical flag is cleared (and the swim task's stop timer set; ped pages).
  In water, unless the ped stands on a boat or (player) is above a boat within 3 m below: physical
  flags *in water* and *touching water* are set and the force is applied as an impulse at the
  centre (no turn). Splash and swim handling: [peds/ped.md](../peds/ped.md).
- **Objects** **[D]**: in the object's control step, with the object's buoyancy constant: if the
  result is true: *in water* and *touching water* set, the object becomes non-static, the force is
  applied as an impulse at the centre and as a turn impulse at the turn point, then *v* ×= 0.97^*t*
  and *w* ×= 0.97^*t*. Otherwise (except one special model) *in water* is cleared.
- **Cars and other vehicles**: [vehicles/automobile.md](../vehicles/automobile.md) and the other
  vehicle pages call the main computation with their handling constant and apply force and turn
  force themselves.
- **Boats** **[D]** (overview; [vehicles/boat.md](../vehicles/boat.md)): 3 × 3 samples with the
  water normal; a per-sample scale from one of four 9-entry tables chosen by model; the force sum
  z += max(0, 1 − damping × (normal · speed at the sample)) × *k* × (depth × scale / (height × 9))
  × *t*; unless under water, a turn impulse at each sample.

## Interactions

- [rigid-body.md](rigid-body.md): impulses, the *in water* and *touching water* flags, the
  control step that clears *touching water*.
- Water lookup: render water page (phase 5).
- [vehicles/boat.md](../vehicles/boat.md), [vehicles/automobile.md](../vehicles/automobile.md),
  [peds/ped.md](../peds/ped.md): the callers.
- [formats/handling.md](../formats/handling.md), [formats/world-config.md](../formats/world-config.md):
  the percent-submerged values.

## Fidelity notes

- The force contains max(*t*, 0.7): at very high frame rates (*t* < 0.7) the lift per frame does
  not shrink below the 0.7 value, so bodies float higher than at 30 fps (original behaviour).
- Immersion is not clamped for non-peds; samples are clamped to the box, so it stays within 0..1
  except for rounding.
- The per-sample scale *q* is a global that the simple sampling sets to 1.0 before each sample;
  the boat path sets other values.
- The main computation returns true for boats even when no sample touches the water.
- Peds get no turn force.

## Open questions

- **[?]** Water lookup failure at a sample (*z*s starting from 0).
- **[?]** Who sets the "flip" switch of the sample contribution (not set by the paths on this
  page).
- **[?]** The special object model that keeps its *in water* flag, and the two ped states with
  factor 1.8 (ped pages).
