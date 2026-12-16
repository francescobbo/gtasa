# World queries

## Purpose

Other systems ask the world questions: "what does this line hit first", "is the line between these
points clear", "which entities are within this radius", "what is the ground height here", "does this
sphere touch anything". All of them walk the grids of [sectors.md](sectors.md) and test the entities
of chosen kinds. This page lists every such query, which entity kinds it can test, its filters, the
order in which it visits cells and lists (which decides "first found" results and ties), and what it
returns. The geometric tests (line against a collision model, model against model) belong to the
collision pages ([physics/collision.md](../physics/collision.md)); here they are named by what they
return.

## Concepts

- **Kind flags**: most queries take five on/off flags: **buildings**, **vehicles**, **peds**,
  **objects**, **dummies**. A cell is tested list by list **in that order**, each list only if its
  flag is on. Buildings and dummies come from the sector (index clamped to 0 … 119), vehicles, peds and
  objects from the repeat sector (index wrapped mod 16).
- **Uses collision**: an entity flag. Most line and sphere tests skip entities without it.
- **New scan code**: every query below starts by advancing the scan code ([sectors.md](sectors.md),
  *The scan code*), so each entity is tested at most once per query, unless noted.
- **Fraction**: line tests measure a hit as a fraction of the line from start (0) to end (1). A query
  keeps the **nearest** hit; a later hit replaces it only if **strictly** nearer, so on equal
  fractions the entity tested **first** wins.
- **Ignored entity**: a world-wide setting (one entity or none). Line tests skip it. Callers set it
  around a query (the camera sets it to the player, for example) and clear it themselves.
- **Time rule** (objects only): some objects exist only by day or by night. When a query asks for the
  time rule, an object is tested according to a byte of its object data **[?]** (the meaning of the
  values from its use: a "camera avoid" / time class), against "game hour < 10" **[?]** (a global byte
  compared with 10):

  | Value | Tested when |
  |---|---|
  | 0 | never |
  | 1 | the byte is < 10 |
  | 2 | always |
  | 3 | the byte is ≥ 10 |
  | 4 or more | never |

  Garage-door models are always tested. **[V]**
- **Matrix side effect**: a line or sphere test on an entity that has only a simple position
  (no full matrix) gives it a full matrix first. This has no visible effect except memory use.

## Data

| Setting | Type | Used by |
|---|---|---|
| Ignored entity | entity or none | line tests (process, vertical, clear) |
| Line-test grow factor | float, metres per metre of distance | process line of sight |
| Option "include dead peds" | on/off | process line of sight, peds list |
| Option "include flagged peds" **[?]** | on/off | process line of sight, peds list |
| Option "vehicle wheels" | on/off | process line of sight, vehicles list |
| Line-test counter | integer | statistics only |
| Multi-hit store | 32 hit points and a count | multi-hit vertical line |

A reset call clears the grow factor, the three options and the ignored entity. **[V]**

## Behaviour

### The line walk **[V]**

Process line of sight and line-of-sight-clear walk the cells a line crosses (2D, ignoring z) in a
fixed order. With *cell*(*v*) the sector formula of [sectors.md](sectors.md):

1. *x0* = *cell*(start.x), *y0* = *cell*(start.y), *x1* = *cell*(end.x), *y1* = *cell*(end.y).
2. If *x0* = *x1*: if also *y0* = *y1*, visit that one cell; else visit column *x0* from *y0* to *y1*.
3. Else if *y0* = *y1*: visit row *y0* from *x0* to *x1* (ascending if *x0* < *x1*, else descending).
4. Else: *slope* = (end.y − start.y) ÷ (end.x − start.x), single precision (numerator rounded to
   single first). For a column *x* define
   *yAt*(*b*) = *cell*( float32( (*b* × 50 − start.x) × *slope* + start.y ) ), where the product and sum
   are computed in extended precision and rounded to single once.
   - If end.x ≤ start.x (walking towards −x): *yEnd* = *yAt*(*x0* − 60); visit column *x0* from *y0*
     to *yEnd*; then for *x* = *x0* − 1 down to *x1* + 1: *yFrom* = *yEnd*, *yEnd* = *yAt*(*x* − 60),
     visit column *x* from *yFrom* to *yEnd*.
   - Else (towards +x): the same with *yAt*(*x0* − 59) and *yAt*(*x* − 59), *x* from *x0* + 1 up to
     *x1* − 1.
   - Finally visit column *x1* from *yEnd* to *y1*.

"Visit column *x* from *a* to *b*" visits rows *a* … *b* inclusive, ascending if *a* < *b*, else
descending (*a* = *b* visits one cell). The boundary column of each step is visited both at the end of
one column and the start of the next; the scan code prevents double tests.

### Process line of sight **[V]**

Inputs: start, end, kind flags, and three options: two **surface options** passed on to the line
versus model test (which surfaces a line passes through: see-through and shoot-through surfaces,
[physics/collision.md](../physics/collision.md) **[D]**), and the **time rule** for objects.
Output: hit or not, the nearest hit point (position, normal, surfaces, …), the hit entity.

1. New scan code; line-test counter = 0; hit entity = none; best fraction = 1.
2. Walk the line (above). In **every** cell (the walk does not stop at a hit), test the enabled lists.
   - **Buildings**: the grow factor is **not** applied.
   - **Vehicles, peds, objects, dummies**: the grow factor is applied if it is > 0. (A negative grow
     factor is set to 0 by this step and stays 0 **(original behaviour)**.)
   - **Peds** only: the two ped options apply.
   - **Objects** only: the time rule.
3. Return true if best fraction < 1. The hit point is only written when a hit is found; on "no
   hit" it keeps whatever it held.

**Per-list test** (in list order):

1. If the list is empty, nothing happens. The ped options apply to this list only if its first
   entity is a ped; the wheel option only if its first entity is a vehicle.
2. Skip the entity if it already has the current scan code, or it is the ignored entity, or it does
   not use collision and neither ped option is on, or the time rule rejects it. A skipped entity is
   **not** marked: it can be tested again from another cell of the same query.
3. Mark it with the scan code.
4. Collision model:
   - a **ped** uses its **animated** collision model (spheres following its current pose; ped
     pages), if it uses collision, or it is attached to something, or "include dead peds" is on and it
     is dead or dying, or "include flagged peds" is on and it carries that ped flag **[?]**;
   - any other entity uses its collision model if it uses collision;
   - otherwise (or if the model has no collision data) the main test is skipped.
5. **Grow** (if the grow factor *k* > 0): *g* = *k* × distance(entity position, line start). The
   model's box min −= *g*, box max += *g*, bounding radius += *g*, every collision sphere radius += *g*
   (triangles and box primitives are not grown). After the test the same amounts are subtracted again
   (the floats are not restored bit for bit). Weapons use this to make far targets easier to hit.
6. Line versus model test from the current best fraction: a hit nearer than the best replaces it
   (point and entity).
7. **Wheels** (option on, vehicles list): the vehicle builds a temporary model of **6 spheres** (its
   wheels; vehicle pages). If it has none, stop. The line is tested against it starting from the best
   fraction **as it was before step 6**, with the first surface option forced off. On a hit at
   fraction *d*:
   - if *d* < the current best: it becomes the best hit;
   - else: with *a* = (end − start) · right axis of the vehicle and *b* = (hit point − vehicle
     position) · right axis, if *a* and *b* have strictly opposite signs and |*a*| ÷ |end − start| >
     0.5, the wheel hit **replaces** the best hit although it is farther **(original behaviour)**: a
     line crossing the vehicle sideways hits the far-side wheel rather than the body.
8. The list reports "nearer" when its best is strictly below the best it was given.

### Is line of sight clear **[V]**

Inputs: start, end, kind flags, one surface option, the time rule. Output: true if nothing blocks.

1. New scan code.
2. Walk the line; in each cell test the enabled lists in order; **stop at the first blocking
   entity** and return false.
3. Per entity: skip if already scanned or not using collision; mark it; skip if it is the ignored
   entity; skip by the time rule (objects list only). Then the line versus model test (yes/no) on its
   ordinary collision model (no animated ped models, no ped options, no grow, no wheels).
4. Return true if nothing blocked.

Here a skipped (ignored or time-rejected) entity **is** marked and not retried; in *Process line of
sight* it is not.

### Vertical line **[V]**

Inputs: position, end height, kind flags, a surface option, an optional store for the hit triangle.
Output: hit or not, hit point, hit entity.

1. New scan code; line-test counter = 0.
2. Only **one cell**: the cell of (pos.x, pos.y). The line runs from pos to (pos.x, pos.y, end z).
3. Lists in the usual order; per entity: skip if scanned, not using collision, or the ignored
   entity; mark; line versus model test with the ordinary model; keep the nearest.
4. Return true if a hit was found (fraction < 1). The hit entity is **not** cleared first: on no hit it
   keeps the caller's value.

An entity that overlaps the column but is filed only in a neighbouring cell is **not** found. (Every
entity is filed in all cells its rectangle covers, so this only matters for collision geometry that
sticks out of the entity's bounding rectangle.)

### Ground and ceiling height **[V]**

| Query | Line | Kinds | Result if nothing is hit |
|---|---|---|---|
| Ground z at (x, y) | from z = 1000 down to −1000 | buildings, dummies | **20** |
| Ground z below (x, y, z) | from z down to −1000 | buildings only | **0**, "found" = false, entity none |
| Ceiling z above (x, y, z) | from z up to 1000 | buildings, dummies | **20**, "found" = false (a debug message if no "found" output was given) |
| Ceiling z at (x, y) | from −1000 up to 1000 | buildings, dummies | **20** |

Each returns the hit point's z. The second also returns the entity hit. "Ceiling at (x, y)" from
−1000 upwards finds the **lowest** surface, not a ceiling.

### Multi-hit vertical line **[V]**

Collects **every** surface along a vertical line (used for stacked floors):

1. New scan code; hit count = 0 (the line-test counter is not reset).
2. One cell, as the vertical line. Lists in order. Direction *s* = +1 if end z ≥ start z, else −1.
3. Per entity (skip if scanned or not using collision; the **ignored entity is not skipped**): test
   the line from the current start; if it hits and fewer than **32** hits are stored:
   - if the hit point is strictly before the end (*s* = +1: end z − hit z > 0; *s* = −1: < 0): store
     the hit point, count + 1, move the line start to the hit point plus *s* × 0.1 in z, and test **the
     same entity again** (it can be hit several times);
   - otherwise the hit is dropped and the next entity is taken (with the original line).
   With 32 hits stored, further hits are dropped silently.
4. Returns true if the count (over all lists) is > 0.

### Entities in range **[V]**

Inputs: centre, radius *r*, "flat" (2D), a maximum *max*, an optional output array, kind flags.
Output: the count, and up to *max* entities.

1. Cells from *cell*(centre.x − *r*) … *cell*(centre.x + *r*) and the same for y. New scan code;
   count = 0.
2. Rows outer (ascending), columns inner (ascending); lists in the usual order.
3. Per entity: skip if scanned; mark it. Then the test (three variants):
   - **by position**: squared distance from the centre to the entity's position (x, y only when
     flat) **strictly less** than *r*². (A NaN distance passes **(original behaviour)**.)
   - **by position, one model**: as above, but the entity must also have exactly the given model.
   - **by bounding sphere**: distance (with square root) from the centre to the entity's bounding
     sphere centre (2D when flat) strictly less than *r* + bounding radius.
4. If it passes and count < *max* (signed 16-bit compare): store it in the array if one was given,
   count + 1. When the count has reached *max*, further entities are still marked but not counted.

The array order is the visit order: rows, columns, then list order, then list order within a list
(most recently inserted or moved first).

A variant searches only the **LOD grid** for one model (by position, 2D or 3D) with the LOD cell
formula and no clamp. **[V]**

### Entities intersecting a box **[V]**

- **Axis-aligned box** (min, max, kind flags): cells of min x/y … max x/y. An entity passes if, on
  each of x, y and z, position + bounding radius ≥ box min and position − bounding radius ≤ box max
  (the cube around the bounding sphere **centred on the entity position**, not on the sphere centre;
  inclusive).
- **Oriented box** (box, rotation matrix, origin, a world rectangle to walk, kind flags): the
  rectangle's cells are walked; each entity's position − origin is rotated into the box's space (by
  the transpose of the matrix, rotation only); the cube of half-size bounding radius around it must
  overlap the box (inclusive on all axes). This is a cube test, not a true sphere-box test.
- **Mission entities in a box** (vehicles, peds, objects flags only): repeat sectors only, in order
  vehicles, peds, objects; only mission vehicles and peds (created by a script) and objects of the two
  mission object kinds pass to the axis-aligned test. Marking happens before the mission filter.

Count, maximum and array as in *Entities in range*.

### Nearest entity of a model **[V]**

Inputs: model (−1 or any negative = any model), centre, radius *r*, flat, kind flags. Output: the
nearest entity, or none.

1. Cells of centre ± *r*, new scan code, best distance = *r*.
2. Rows, columns, lists in the usual order. Per entity: skip if scanned; mark; skip if the model
   differs (and a model was given); distance (square root, 2D when flat) from the centre to its
   position; if **strictly less** than the best, it becomes the result.

Ties keep the first found. Nothing closer than *r* → none.

### Test a sphere against the world **[V]**

Inputs: centre, radius *r*, an entity to ignore, kind flags, the time rule. Output: the **first**
entity whose collision touches the sphere, or none.

1. Cells of centre ± *r*; new scan code. Rows, columns, lists in the usual order; the time rule is
   applied to the objects list only.
2. Per entity: skip if scanned; mark; skip if it is the ignore entity or does not use collision;
   skip by the time rule; skip unless distance(centre, bounding sphere centre) < bounding radius + *r*;
   then a model-versus-model test between the entity's collision model and a temporary model of one
   sphere of radius *r* at the centre ([physics/collision.md](../physics/collision.md)). The first
   entity that touches is returned **at once** (later cells and lists are not visited).

"First" therefore depends on the cell order (rows from south to north, columns from west to east)
and the list order, not on distance.

Users: "start a fire if something is there" checks buildings and objects with *r* and starts a fire
(strength 0.8, 7000 ms) only if no fire is already within 2 m **[V]**.

### Explosion push

An explosion walks the **repeat sectors** of the cells of centre ± radius (rows outer, columns
inner; lists vehicles, peds, objects) and applies damage and impulse to every entity whose position
is within the radius. **No scan code** is used **[V]**: an entity filed in several of the walked
cells (a vehicle whose bounding square crosses a 50 m line) is damaged and pushed **once per cell**
**(original bug)**. A faithful engine reproduces this. The forces and damage belong to the explosion
page (phase 3). **[D]**

### Other users of the grids

The renderer, the physics collision step, ped and vehicle scanners (what an AI sees around it), the
car and ped population, and the shadow system walk the same grids with their own per-list tests and
the same scan code. Their rules are on their pages.

## Interactions

- [sectors.md](sectors.md): grids, cell formula, scan code, list order.
- [physics/collision.md](../physics/collision.md): line versus model, model versus model, animated ped
  collision models, wheel spheres, surface options.
- [world.md](world.md): the ignored entity and options are world state.
- Weapons, camera, AI, scripts: callers (their pages).

## Fidelity notes

- **Area codes are ignored by every query**: a line in an interior can hit exterior buildings at the
  same coordinates and the other way round.
- Process line of sight keeps the nearest hit but ties go to the first tested: cells in walk order,
  lists buildings → vehicles → peds → objects → dummies, newest entity first.
- The grow factor applies to everything **except buildings**.
- The wheel rule can return a farther hit than the body hit.
- In process line of sight, skipped entities are not marked; in the clear test they are.
- Vertical lines test only one cell.
- The multi-hit line ignores the ignored entity and caps at 32 hits.
- An explosion can hit the same entity more than once (no scan code).
- "Entities in range by position" uses the entity position, not its bounding sphere; a large building
  whose origin is outside the radius is not found.
- Default results when nothing is hit: 20 for ground and ceiling queries, 0 for the "below a point"
  query.

## Open questions

- Meaning of the object-data byte and the hour byte used by the time rule.
- Meaning of the "flagged peds" option and the ped flag it tests.
- How often the repeated explosion push (an entity in two cells) happens in play: not measured.
