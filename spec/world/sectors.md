# World sectors

## Purpose

The world keeps every placed entity (buildings, dummies, vehicles, peds, objects) in a fixed grid of
square cells, so that a query ("what is near this point", "what does this line hit") only looks at
the few cells it touches instead of every entity. The grid also decides **in which order** entities
are found, which decides which hit wins when two are equal. This page describes the grids, the
coordinate-to-cell formulas with their exact rounding, how an entity is inserted and removed, and
the "scan code" that stops a query from visiting the same entity twice.

## Concepts

- **World extent**: the map is the square **−3000 … +3000** metres on x and y. z is not partitioned.
- **Sector**: a 50 × 50 m cell of the main grid. **120 × 120 = 14 400** sectors cover the map.
  Each sector holds two lists: **buildings** and **dummies**. These entities never move.
- **Repeat sector**: a 50 × 50 m cell of a small **16 × 16** grid that **wraps around**: the cell
  for grid column *x* is *x* mod 16. One repeat sector therefore stands for every 50 m square whose
  column and row are equal modulo 16 (a pattern repeated every 800 m). Each repeat sector holds three
  lists: **vehicles**, **peds**, **objects**. Moving entities change cells often; the small grid
  keeps that cheap. A query on a repeat sector also sees entities 800 m (or a multiple) away and
  must reject them by distance.
- **LOD sector**: a 200 × 200 m cell of a separate **30 × 30** grid. It holds one list: the
  **LOD (big building)** entities, the low-detail models drawn from far away (see
  [formats/ipl.md](../formats/ipl.md), *LOD linking*). An entity marked as a LOD entity is in the
  LOD grid **only**, not in the sectors.
- **Entity type** decides the list: building, dummy (sector lists), vehicle, ped, object (repeat
  sector lists). See [core/entities.md](../core/entities.md).
- **Bounding rectangle**: the axis-aligned x/y rectangle an entity is inserted by. An entity goes
  into **every** cell its rectangle touches, so a large entity is in several lists.
- **Scan code**: a 16-bit counter of the world. Each query takes a new value; each entity stores the
  value of the last query that looked at it. A query skips an entity that already carries the
  current value. This is how an entity that lies in several cells is tested once per query.

## Data

| State | Type | Notes |
|---|---|---|
| Sectors | 120 × 120 records, row-major (index = *x* + *y* × 120) | building list (singly linked), dummy list (doubly linked) |
| Repeat sectors | 16 × 16 records (index = (*y* mod 16) × 16 + (*x* mod 16)) | vehicle, ped, object lists (doubly linked) |
| LOD sectors | 30 × 30 lists (index = *x* + *y* × 30) | LOD entity list (singly linked) |
| World scan code | unsigned 16-bit, 1 … 65535 | advanced by each query |
| Entity scan code | unsigned 16-bit per entity | last query that visited the entity |

A list node holds a pointer to the entity. Lists are unordered sets in meaning, but their **order is
observable** (it decides ties and "first found" results): a new node is always put at the **head**,
so a list is walked from the most recently inserted entity to the oldest. **[V]**

Moving entities (vehicles, peds, objects) also keep, per entity, the list of the nodes they occupy
(list, node, cell), so they can be removed without recomputing their rectangle. **[V]**

## Behaviour

### Cell formulas **[V]**

For a world coordinate *v* (x or y, single precision):

- **Sector / repeat-sector column or row**:
  *c* = floor( float32( *v* ÷ 50 + 60 ) ).
  The division and the addition are done in double precision, the result is rounded to single
  precision, then floored. Column 0 starts at −3000, column 119 ends at +3000.
- **Sector index clamp** (sectors only): *c* < 0 → 0, *c* > 119 → 119. Entities and queries outside
  the map therefore use the edge sectors.
- **Repeat sector**: column *c* & 15 (two's complement mask, so negative *c* wraps too), no clamp.
- **LOD sector column or row**: *c* = truncate-toward-zero( *v* ÷ 200 + 15 ), all in double
  precision with no rounding to single in between, no floor, no clamp in the index.

Worked example: an entity at x = −0.00001 m. *v* ÷ 50 + 60 = 59.9999998 in double, which rounds to
60.0 in single precision: the column is **60**, not 59. At x = −0.001: 59.99998 → column 59.

An entity "lives" in exactly one sector: the one that contains the **centre** of its bounding
rectangle (same formula). The renderer uses this to draw a building once although it is in several
sectors (render pages, phase 5). **[V]**

### Bounding rectangles **[V]**

- **Buildings and dummies** (and any entity marked as a LOD entity): the rectangle of four corners of
  the model's collision box, transformed by the entity's position and rotation. Only these four of
  the eight corners are used: (min x, min y, min z), (max x, max y, max z), (max x, min y, min z),
  (min x, max y, max z). **(original behaviour)** For a box that is tilted about x or y, the true
  footprint can be larger than this rectangle. The rectangle starts empty (min = +1 000 000,
  max = −1 000 000) and grows with each corner.
- **Vehicles, peds and objects**: a square around the collision model's bounding sphere: centre ±
  bounding radius, where the centre is the sphere centre transformed into the world.

### Inserting a building or dummy (or a LOD entity) **[V]**

1. Compute the bounding rectangle.
2. Clamp it to the map: min x < −3000 → −3000; max x ≥ 3000 → 2999; min y < −3000 → −3000;
   max y > 3000 → 2999. Only these four tests exist: a rectangle wholly outside the map (for example
   min x = 3100) ends with min > max on one axis, the loops below run zero times, and the entity is
   in **no** list **(original behaviour)**: queries never find it.
3. If the entity is a **LOD entity**: compute LOD columns and rows of the four edges and add the
   entity to every LOD sector from (column of min x, row of min y) to (column of max x, row of max y),
   rows outer, columns inner, both ascending. Stop. Because max y is only clamped when it is
   **above** 3000, a LOD entity whose max y is exactly 3000 gets row 30, one past the grid
   **(original bug: writes past the LOD table)**; treat row 30 as 29. No shipped LOD entity is
   known to reach it **[?]**.
4. Otherwise compute sector columns/rows of the four edges with the sector formula. For each row from
   the min row to the max row, and in it each column from min to max (inclusive):
   - building: add to the building list of the sector (clamped indexes);
   - dummy: add to the dummy list of the sector (clamped indexes).

Removing is the same computation with "delete from the list" instead of "add" (in each list, the
first node that holds the entity is unlinked and freed; nothing happens if there is none). It uses the entity's
**current** rectangle, so a building or dummy must not move while it is in the world: remove it,
move it, add it again.

### Inserting a vehicle, ped or object **[V]**

1. If the entity is marked as a LOD entity, it is treated as above. (No game entity of these types
   is.)
2. Compute the bounding-sphere square. **No clamp** to the map.
3. For each row, and in it each column, of the cells it covers (sector formula, inclusive), add the
   entity to the repeat sector (*column* & 15, *row* & 15), to its vehicle, ped or object list. Each
   insertion is recorded in the entity's own node list.

A square wider than 16 cells (800 m) covers the same repeat sector more than once; the entity is
then in that list more than once. No game entity is that large.

**Update while moving.** After a moving entity has moved, the physics step re-files it
([physics/collision.md](../physics/collision.md)): the cells are recomputed as above, and the
entity's existing nodes are reused in order: each is unlinked from its old list and put at the
**head** of the new list; missing nodes are created, nodes left over at the end are freed. The
consequence: every move puts the entity at the front of its lists. **[V]**

**Removal** walks the entity's own node list and unlinks every node. **[V]**

### The scan code **[V]**

Each query that can meet an entity in several cells starts with **a new scan code**:

1. If the world scan code is below 65535, add 1.
2. Otherwise set the scan code of **every entity in every sector list and every repeat sector list**
   to 0, then set the world scan code to 1.

The query then visits cells; for each entity in a list:

- if the entity's scan code equals the world's, skip it;
- else set the entity's scan code to the world's and test it.

The LOD lists are **not** cleared in step 2 **(original bug)**: after a wrap, a LOD entity that still
carries an old code equal to a later code is skipped by that one query of the LOD grid. It happens at
most once per 65 535 queries and only affects the LOD-grid query ([queries.md](queries.md)).

Some per-list tests mark an entity as visited **before** their filters (so a filtered entity is not
tested again from another cell), others only after; [queries.md](queries.md) gives the rule per
query.

The renderer, the physics step and several AI systems use the same counter for their own sector
walks.

### Clearing the grids

At shutdown or a full restart the world deletes every entity of every LOD list, every repeat sector
list and every sector list, in that order; see [world.md](world.md). **[V]**

## Interactions

- [world.md](world.md): adding and removing entities calls the insertion and removal above.
- [queries.md](queries.md): every query walks these grids.
- [physics/collision.md](../physics/collision.md): the collision step walks the cells around a moving
  entity and re-files it after it moved.
- [formats/ipl.md](../formats/ipl.md): placed instances are added to the world after loading; the IPL
  store keeps its own quad tree of file rectangles, which is not part of the world grids.
- [streaming/](../streaming/): the streaming system loads models for the sectors around the camera.
- [core/entities.md](../core/entities.md): entity types, the LOD-entity mark.

## Fidelity notes

- The sector formula rounds to single precision **before** flooring; computing it in double or with
  a different order changes the cell of points just below a 50 m boundary.
- Buildings use a 4-corner rectangle; moving entities use a sphere square. Both can be larger or
  smaller than the true footprint.
- Repeat sectors alias cells 800 m apart. Queries always test distance or geometry after the list
  walk; an implementation with a real per-cell grid gets the same results but a different visit
  order, which changes ties.
- The order of a list is "most recently inserted or moved first". "First found" results and ties
  depend on it.
- Only sectors clamp; repeat sectors wrap. A vehicle outside the map is still found by queries near
  the matching wrapped cells (and rejected by distance).
- Max-x clamps at ≥ 3000, max-y at > 3000: a building whose max y is exactly 3000 goes into row 120,
  which the index clamp then turns into row 119. The result is the same; only the asymmetry is
  visible.

## Open questions

- Whether any shipped LOD entity has a rectangle with max y of exactly 3000 (LOD row 30).
- All cell maths runs on the x87 unit with double constants; if the Direct3D device left the FPU in
  24-bit precision mode, the divisions round earlier. Not measured.
