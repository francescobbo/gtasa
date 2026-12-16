# Collision tests (narrow phase)

## Purpose

This page describes how the engine tests two collision models against each other and what a
test returns: the list of **contact points** (position, normal, depth, surface bytes of both
sides), which pairs of parts are tested and in which order, the count limits, the per-line
results that vehicles use for their wheels, the run-time triangle planes, and the primitive
tests (sphere, box, line, disc, triangle). The responses to the contacts (impulses, friction,
the shift pass) are on [rigid-body.md](rigid-body.md). The collision file layout is on
[formats/col.md](../formats/col.md); surface types and the adhesion table are on
[formats/surface-data.md](../formats/surface-data.md). Which entities are tested against which,
and how often per frame, is on [rigid-body.md](rigid-body.md) (*The collision step*).

## Concepts

- **Collision model** and **collision data**: as in [formats/col.md](../formats/col.md): a
  bounding box and bounding sphere, and optionally spheres, boxes, lines (or discs), and a
  triangle mesh with optional face groups. All coordinates are in the model's own space.
- **Model A and model B.** A test always has an ordered pair: model A (the entity that is
  processed, "this side") with its world matrix *MA*, and model B (the other entity) with *MB*.
  Most work is done in **B space**: A's parts are carried into B's model space with
  *MA→B* = inverse(*MB*) × *MA*. The reverse pass uses *MB→A* = inverse(*MA*) × *MB*.
- **Contact point.** One result record:

  | Part | Meaning |
  |---|---|
  | Position | World position of the contact. |
  | Normal | Unit vector. It points **towards side A** (out of B's surface). |
  | Side A material, piece, lighting | Surface bytes of A's part that touches. |
  | Side B material, piece, lighting | Surface bytes of B's part that touches. |
  | Depth | How far the parts overlap (positive) or a marker value −1 (empty). |

  The "piece" byte is the collision part number of [formats/col.md](../formats/col.md)
  (*Surface bytes*). Triangles have no piece; a triangle side gets piece 0.
- **Line fraction.** For a line test, a number 0..1: where on the line (start = 0, end = 1) the
  first hit is. The caller passes in its current best value; a test can only lower it.
- **Disc.** A model whose "lines are discs" flag is set ([formats/col.md](../formats/col.md))
  has discs in place of lines: each disc is a start sphere (centre, radius *R*, surface bytes)
  and an end sphere whose radius field is the disc's **half thickness**. The disc axis is the
  model x axis. Vehicle wheels use discs and lines; see
  [vehicles/suspension-and-wheels.md](../vehicles/suspension-and-wheels.md).
- **Best squared distance.** The sphere tests with contact output take an in/out value: the
  smallest squared distance found so far for this sphere. A test accepts a hit only if it is
  nearer than that value, and then lowers it. This is how "the nearest hit per sphere" is found.
- **Triangle plane.** For each triangle the engine computes a quantised plane at run time
  (*Triangle planes* below). Planes are kept in a cache of 50 models.

## Data

### Limits **[V]** (writer-read, see the provenance file)

| Limit | Value |
|---|---|
| Contacts returned by one model-vs-model test | 31 counted (array of 32: the 32nd only holds the −1 marker) |
| A spheres or B spheres carried into the other space | 128 each (scratch arrays) |
| Disc spheres listed | 128 (shares the B-sphere list) |
| B boxes listed | 64 |
| B triangles listed (forward pass) | 599 per inner loop; see *Fidelity notes* |
| A triangles listed (reverse pass) | 599 |
| A boxes listed (reverse pass) | no limit (scratch array of 64; see *Fidelity notes*) |
| Models with triangle planes at one time | 50 |
| Initial "best squared distance" | 1.0 × 10²⁴ |
| "No disc hit" line value | −1.0 × 10⁸ |

### Triangle plane **[D]**

Per triangle: a normal as three signed 16-bit integers in units of 1/4096, a distance as a
signed 16-bit integer in units of 1/128 m, and a **dominant axis** byte 0..5:

| Byte | Largest normal component | Sign |
|---|---|---|
| 0 / 1 | x | positive / not positive |
| 2 / 3 | y | positive / not positive |
| 4 / 5 | z | positive / not positive |

The plane is computed from the triangle's vertices *a, b, c* (stored 1/128 m units, converted to
metres by × 1/128):

1. *n* = normalise((*c* − *a*) × (*b* − *a*)).
2. Stored normal = each component × 4096.0, truncated toward zero to 16 bits.
3. *n′* = stored normal ÷ 4096 (the quantised normal). Distance *d* = *a* · *n′*; stored
   distance = *d* × 128.0, truncated toward zero.
4. Dominant axis: x if |*n*y| < |*n*x| and |*n*z| < |*n*x|; otherwise z if |*n*y| ≤ |*n*z|;
   otherwise y. Sign byte from that component (> 0 → the even value).

Readers use normal = stored ÷ 4096 and distance = stored ÷ 128.

The normal points to the side from which the vertex order *a, c, b* turns counter-clockwise.

## Behaviour

### Triangle plane cache **[D]**

Before a model's triangles are tested, its planes are fetched. If the model already has planes,
its cache link moves to the front (most recently used). Otherwise a free link is taken; if none
is free, the model at the back (least recently used) loses its planes and gives up its link.
Planes are then computed for every triangle. A model without triangles gets nothing. Freeing a
model's collision data also frees its planes and link.

### Primitive tests

Notation: sphere *s* = centre *c*, radius *r*; box = min, max (axis-aligned in the model's
space); line = start *S*, end *E*. All tests run in one model's space (B space unless noted) in
single precision, except where noted.

#### Sphere touches box (yes/no) **[V]** (writer-read)

True if, for x, then y, then z: min ≤ *c* + *r* and max ≥ *c* − *r* (inclusive both sides).

#### Sphere vs sphere with contact **[V]** (writer-read)

For sphere *a* (side A) against sphere *b* (side B):

1. *d* = *c*a − *c*b; dist = |*d*| − *r*b; depth = *r*a − dist (computed **before** step 2).
2. If dist < 0: dist = 0.
3. Reject unless best > dist² **and** *r*a > dist (both strict).
4. Accept: *n* = normalise(*d*); position = *c*a − dist × *n*; normal = *n*; side A bytes = *a*'s,
   side B bytes = *b*'s; depth from step 1; best = dist².

#### Sphere vs box with contact **[V]** (writer-read)

1. Per axis x, y, z: if min > *c* + *r* or max < *c* − *r*: reject at once. The nearest box
   point per axis is min if *c* < min, max if *c* > max, else *c*.
2. **Centre inside** (min < *c* < max strictly on all three axes): the *inside-face rule*: per
   axis, the distance to the nearer face is *c* − min if *c* − (min + max) × 0.5 ≤ 0, else
   max − *c*. The axis chosen is x if dx < dy and dx < dz; else y if dy < dx and dy < dz; else z
   (ties go to the later axis). Normal = that axis, sign −1 for the low half and +1 for the high
   half; depth = that face distance. Then depth += *r* and position = *c* − normal × *r*. Side A =
   sphere bytes, side B = box bytes; best = 0. **This case does not compare with the incoming
   best** and always succeeds.
3. Otherwise: *d* = *c* − nearest point; reject unless best > |*d*|² (strict); dist = √|*d*|²;
   reject unless *r* ≥ dist (inclusive). Position = nearest point; normal = *d* / dist; side A =
   sphere bytes, side B = box bytes; depth = *r* − dist; best = |*d*|².

#### Sphere vs triangle **[D]**

Both the yes/no test and the contact version:

1. Plane: *n*, *d* from the triangle plane. *p* = *c* · *n* − *d* (signed distance). Reject if
   *r* < |*p*|. The contact version also rejects if best < *p*².
2. A 2D frame in the plane: *va, vb, vc* = vertices; *L* = |*vb* − *va*|; *e2* = (*vb* − *va*)/*L*;
   *e1* = *e2* × *n*. Projected points: *C* = ((*vc* − *va*)·*e1*, (*vc* − *va*)·*e2*),
   *P* = ((*c* − *va*)·*e1*, (*c* − *va*)·*e2*), *B* = (0, *L*).
3. Three side tests (each "inside" when ≥ 0): AB: *P*x × *L* ≥ 0; AC: *C*x × *P*y − *C*y × *P*x ≥ 0
   (the difference of the two products is taken in double precision); BC: *P*x × (*C*y − *L*) −
   (*P*y − *L*) × *C*x ≥ 0.
4. By the number of passed tests:
   - 3: over the face. dist = |*p*|; contact point = *c* − *n* × *p*.
   - 2: near the edge of the failed test (checked in the order AB, AC, BC). With *q* = *P*
     (for BC: *P* − *B*) and the edge's 2D vector *e*: *t* = (*q*·*e*)/|*e*|². *t* ≤ 0 → nearest
     the edge's start vertex (AB: *va*, AC: *va*, BC: *vb*); *t* ≥ 1 → its end vertex (AB: *vb*,
     AC: *vc*, BC: *vc*); else dist = √(*h*² + *p*²) with *h* the 2D distance from *P* to the
     edge line, contact point = start + *t* × (end − start) in 3D.
   - 1: near a vertex: AB passed → *vc*; else AC passed → *vb*; else *va*. dist = |*c* − vertex|.
   - 0: no contact.
5. Accept if *r* > dist (strict) and, for the contact version, best > dist² (strict).
6. Contact: normal = normalise(*c* − contact point); position = contact point; side A = sphere
   bytes; side B material = triangle material, side B piece = 0; **side B lighting is not
   written** (it keeps the record's previous value); depth = *r* − dist; best = dist².

#### Line vs sphere **[D]**

*d* = *E* − *S*, *o* = centre − *S*, *b* = −(*o*·*d*), disc = *b*² − (|*o*|² − *r*²)|*d*|². No hit if
disc < 0. *t* = (−*b* − √disc)/|*d*|². No hit if *t* < 0, *t* > 1, or best ≤ *t*. Hit: position =
*S* + *d t*; normal = normalise(position − centre); side B bytes = sphere's; side A material and
piece = 0 (side A lighting not written); best = *t*. A line that starts inside the sphere gives
*t* < 0 and **no hit**.

#### Line vs box **[D]**

- If *S* is strictly inside the box: the inside-face rule (as for spheres, with *r* = 0);
  position = *S*; side A material and piece = 0; side B = box bytes; best = 0. Always succeeds,
  without comparing to the incoming best.
- Otherwise a local best = 1.0. For axis x, y, z, first the min face then the max face: with
  *f* = min − *S*a, *g* = min − *E*a (min face) or *f* = *S*a − max, *g* = *E*a − max (max face):
  if *f* × *g* < 0: *t* = *f*/(*f* − *g*); the other two coordinates at *t* must be strictly
  inside the face rectangle; and *t* < local best. Then hit point = on the face, normal = −axis
  (min face) or +axis (max face), local best = *t*.
- Success only if local best < the incoming best: position, normal, side B = box bytes, side A
  material and piece = 0, best = local best.

#### Line vs triangle **[D]**

*s0* = *n*·*S* − *d*, *s1* = *n*·*E* − *d*; no hit unless *s0* × *s1* ≤ 0 (a line crossing from
either side counts). *t* = (*d* − *n*·*S*)/(*n*·(*E* − *S*)); *p* = *S* + *t*(*E* − *S*). The
inside test is 2D in the plane picked by the dominant axis (x → (y, z); y → (z, x); z → (x, y));
for the odd axis bytes vertices *b* and *c* are swapped. Inside if
(*c*0 − *a*0)(*p*1 − *a*1) − (*c*1 − *a*1)(*p*0 − *a*0) ≥ 0 and
(*b*0 − *a*0)(*p*1 − *a*1) − (*b*1 − *a*1)(*p*0 − *a*0) ≤ 0 and
(*p*1 − *c*1)(*b*0 − *c*0) − (*p*0 − *c*0)(*b*1 − *c*1) ≥ 0, and *t* < best. Hit: position = *p*,
normal = the quantised plane normal, side B material and lighting = the triangle's, side B piece
= 0, side A material and piece = 0, best = *t*.

### Model A vs model B **[D]** (limits and list handling **[V]** writer-read)

Inputs: *MA* and model A, *MB* and model B, a contact array (32 records), optionally a per-line
contact array and a per-line value array (one per line/disc of A; for lines the value is a line
fraction, for discs a height, see below), and a **split** flag (used by vehicle bodies, see 3).
Output: the number of contacts, 0..31.

1. **Early exits.** If A or B has no collision data: 0. A's bounding sphere is moved into B space
   (centre by *MA→B*, radius kept); if it does not touch B's bounding box (inclusive test): 0.
2. **Candidate lists.**
   - Every A sphere is carried into B space; the *A-sphere list* holds, in order, those that
     touch B's bounding box. Likewise every B sphere into A space; the *B-sphere list* holds those
     touching A's bounding box.
   - If A has no listed sphere, no lines, and B has no listed sphere: 0.
   - If B's "lines are discs" flag is set and B has discs: each disc's start sphere is carried into
     A space too, and the B-sphere list is **overwritten from its start** with the disc numbers
     (0-based) of the discs that touch A's bounding box; their count is *nDiscB* (*Fidelity
     notes*).
   - *B-box list*: B's boxes that touch A's bounding sphere (in B space), in order, at most 64.
   - B's triangle planes are fetched. *B-triangle list*: B triangles that touch A's bounding
     sphere (the sphere-vs-triangle yes/no test). With face groups, only groups whose box touches
     A's bounding sphere are visited (group order as in [formats/col.md](../formats/col.md)),
     each from its first to its last triangle.
   - If the B-sphere list, the B-box list and the B-triangle list are all empty: 0.
3. **A spheres.** The first free contact gets depth −1. For each listed A sphere, in list order,
   with best = 10²⁴:
   - against each listed B-sphere entry *k*: B's own sphere *k* if *k* < B's sphere count; else,
     if B has discs, disc start sphere *k* − (sphere count); else skipped. Sphere-vs-sphere
     contact into the current record.
   - against each listed B box: sphere-vs-box contact; on success side A bytes are set to the A
     sphere's.
   - against each listed B triangle: sphere-vs-triangle contact.
   - With **split** on, a box or triangle hit of an A sphere whose piece is ≤ 2 closes the record
     at once (if fewer than 31 contacts: count +1, best back to 10²⁴, next record's depth −1), so
     such a sphere can give several contacts.
   - Otherwise, after all three, if the sphere hit anything: if 31 contacts exist the A-sphere
     loop stops; else the record is closed (count +1, next depth −1).

   The result is one contact per A sphere: the nearest of its sphere, box and triangle hits
   (the order sphere, box, triangle only matters for exact ties).
4. **Lines** (A has lines, not discs). Each A line is carried into B space. For line *i*: test it
   against each listed B sphere (B's sphere at the listed index), each listed B box, each listed
   B triangle, using line contact *i* and line value *i* as the best fraction. If any hit, line
   contact *i* is carried to world space by *MB* (position as a point, normal rotated only).
5. **Discs** (A has discs). For disc *i*: the disc start sphere's centre z is first set to the
   caller's line value *i*. Then all disc start spheres are carried into B space. For each disc:
   the current contact's depth = −1; skipped if its sphere misses B's bounding box; best =
   bestBox = 10²⁴. *h*(*p*) below is the height of the disc rim over a point *p* (in A space):
   √(*R*² − *dx*² − *dy*²) + *p*z, with *dx, dy* the offset of *p* from the disc centre.
   - Listed B spheres: on a sphere-vs-sphere contact, the point goes back to A space; if line
     value *i* ≤ *h*: line hit, line value *i* = *h*, line contact *i* = the contact with side A
     bytes = the disc's. best is reset to 10²⁴ after each sphere hit.
   - Listed B boxes: on a contact, point and normal go to A space. If disc centre z ≤ point z or
     normal z ≤ 0.5: if bestBox > best: bestBox = best, the contact's side A = disc bytes, body
     hit. Otherwise if line value *i* ≤ *h*: when *h* − line value *i* > 0.35 × *R*, also a body
     hit (bestBox = best, side A = disc bytes); and in any case a line hit with line value *i* =
     *h* and line contact *i* = the contact. best is reset to 10²⁴ after every box.
   - Listed B triangles: each triangle is tested into a temporary record (depth −1 before each).
     On a contact: if the triangle normal z > 0.3 and *MB*'s up axis z > 0.9, the temporary
     normal is replaced by the triangle normal. Then the **disc-triangle rule**: point and normal
     go to A space; if |axis · normal| < 0.77 (axis = the disc's axis) and |axis · (point − disc
     centre)| < the disc's half thickness: with *h* as above, if line value ≤ *h*: line hit, line
     value = *h*, line contact = the temporary record; no body contact. Otherwise, if the disc's
     piece byte < 17 and the current contact's depth < the temporary depth: the current contact
     = the temporary record with side B material set to **60** (WHEELBASE); body hit.
   - After the disc: a body hit with fewer than 31 contacts closes the record. A line hit carries
     line contact *i* to world by *MB*; without a line hit, line value *i* = −10⁸.
6. All contacts so far are carried to world space by *MB*.
7. **Reverse pass** (B spheres against A's boxes and triangles), only if the B-sphere list is
   not empty and A has triangles or boxes. B's bounding sphere goes into A space; A's planes are
   fetched; the A-triangle list = A triangles touching it (face groups **not** used; at most
   599); the A-box list = A boxes touching it. *nB* = listed B spheres − *nDiscB*.
   - Triangles: for each of the first *nB* listed B spheres, best = 10²⁴; the nearest
     sphere-vs-triangle contact over all listed A triangles; on a hit the normal is negated; then
     stop if 31 contacts exist, else close the record.
   - Boxes: for each of the first *nB* listed B spheres (best = 10²⁴ once per sphere): for each
     listed A box with a sphere-vs-box contact: side A bytes = the box's, side B bytes = the
     sphere's, normal negated; stop the box loop at 31 contacts, else close the record. **Each
     box hit is its own contact.**
   - The reverse contacts are carried to world by *MA*, then side A and side B material, piece
     and lighting are swapped, so side A is always A's part. For the reverse **box** contacts the
     explicit assignment above plus this swap leave side A = B's sphere and side B = A's box
     (*Fidelity notes*).
8. Return the count.

### Entity vs entity **[V]**

The test of entity A against entity E gives E a matrix first if it has none, then runs the
model test with A as model A, split off, without line outputs. If it finds contacts, each side
records the other in its list of collided entities (a building records nothing), and if E is a
building, static or frozen, A is marked **hit a fixed obstacle** (entity flag "hit fixed obstacle",
[core/entities.md](../core/entities.md)). Vehicles replace this test with their own, which adds
the wheel lines/discs; see [vehicles/automobile.md](../vehicles/automobile.md),
[vehicles/bike.md](../vehicles/bike.md).

### Reading surfaces per contact **[D]**

The responses read, per contact: side A piece (wheel pieces 13 to 16 select the soft response),
side B piece (the same test for the other body), side A and side B material (surface table), and
the **adhesive limit** = the adhesion table value for (group of side B material, group of side A
material) ([formats/surface-data.md](../formats/surface-data.md)). Material 65
(CAR_MOVINGCOMPONENT) on the own side adds the vehicle's moving-part speed; material 43
(WOOD_SOLID) on side B doubles a boat's elasticity and cancels its friction against buildings;
material 60 (WHEELBASE) on both sides cancels friction of a soft contact
([rigid-body.md](rigid-body.md)).

## Interactions

- [rigid-body.md](rigid-body.md): calls the model test per pair, then applies the responses.
- [world/sectors.md](../world/sectors.md), [world/world.md](../world/world.md): the grids and
  the passes that choose the pairs.
- [world/queries.md](../world/queries.md): line-of-sight and line tests use the line primitives
  above with their own surface filters.
- Vehicle pages: wheel lines and discs, the wheel results per line.
- [formats/col.md](../formats/col.md), [formats/surface-data.md](../formats/surface-data.md).

## Fidelity notes

- **Disc numbers overwrite the B-sphere list** from its start (original bug). When B has discs,
  the A-sphere loop reads entries *k* < B's sphere count as B's own spheres, so a disc number
  that is smaller than B's sphere count is tested as **that sphere**, not as the disc; larger
  disc numbers are read as disc *k* − sphere count, i.e. a different disc. Reproduce exactly.
- **599 triangle limit with face groups** (original behaviour: overflows): the limit only stops
  the triangle loop of the current group; the next group continues adding. The list has 600
  places. An implementation keeps the list larger (or stops at 600) so that the same triangles
  are tested; with fewer than 600 listed triangles the order is the same.
- **Reverse-pass A boxes**: no count limit (original behaviour: overflows past 64 boxes touching
  B's bounding sphere). Safe up to 64.
- **Reverse box contacts** end with side A = B's sphere and side B = A's box (the bytes are
  assigned already in A's order, then swapped). The normal still points towards A. Responses that
  read side A piece/material for these contacts therefore see B's sphere bytes (original bug).
- **Side B lighting of sphere-vs-triangle contacts is not written**; it keeps whatever the
  record held (from an earlier test in the same frame). Deterministic; reproduce by not writing
  it.
- The inside cases of sphere-vs-box and line-vs-box succeed without comparing to the incoming
  best and set best = 0, so they win over every later candidate of the same sphere.
- Only the AC side test of sphere-vs-triangle uses double precision for its difference.
- All other tests are single precision; see [core/math.md](../core/math.md) for the x87 mode.

## Open questions

- **[?]** The exact rounding of the triangle plane distance when *d* × 128 exceeds 16 bits
  (very large models); not seen in the game's files.
- **[?]** Vehicle overrides of the entity-vs-entity test (which lines are passed and how the
  results are used) belong to the vehicle pages.
- **[?]** The model test used by line-of-sight with a collision model (see-through/shoot-through
  filters) is summarised on [world/queries.md](../world/queries.md); its own skip rules were not
  verified here.
