# Route finding

## Purpose

Vehicles and pedestrians move on the path-node network (see
[formats/path-nodes.md](../formats/path-nodes.md)). This page describes the searches the engine runs
on that network: the shortest-route search between two points, the queries that find the node
closest to a point (with their filters and scoring), the helpers that turn a node into a usable
point or heading, how pedestrians wander from node to node, and how a vehicle's route is stored and
consumed. How cars drive along a route (lanes, steering, speed) is on [traffic.md](traffic.md).

## Concepts

- **Node address**: (area, index), see [path-nodes.md](../formats/path-nodes.md). "None" is area
  `0xFFFF`. Most queries that fail write only the area word `0xFFFF` and leave the index word as it
  was.
- **Node kind** of a query: *vehicle* (index 0 … V−1 of each area) or *pedestrian* (V … N−1). Every
  query works on one kind; the two kinds never link to each other.
- **Loaded area**: an area whose node table is in memory. Queries and searches ignore unloaded
  areas: they never look at their nodes and never follow a link into them.
- **Score**: the closest-node queries do not rank nodes by Euclidean distance but by a weighted
  score (below). Scores are in "metres-like" units but are not distances.
- **Route**: an ordered list of node addresses. A vehicle keeps at most **8** route nodes; a
  pedestrian node route also holds at most 8.
- **Connected group**: node byte 23. Two nodes in different groups are never connected; the search
  gives up at once.

## Data

### Working storage in the nodes **[V]**

The route search keeps its state inside the node records themselves (the bytes the area file leaves
unused, see [path-nodes.md](../formats/path-nodes.md), node record offsets 0–7 and 14):

| Node bytes | Use during a search |
|---|---|
| 0–3 | Link to the next node in the same distance bucket. |
| 4–7 | Link back to whatever points at this node (bucket head or previous node). |
| 14–15 | Signed 16-bit distance from the search origin, in whole metres. **32 766 = not reached.** The files hold 32 766, and the search restores it on every node it touched. |

Node flag 25.1 is the working mark of the "n closest nodes" queries.

### Search tables **[V]**

- **512 bucket heads**, cleared at the start of every search.
- A **visited list** of up to **5000** node addresses (used only to reset the distances at the end).

### Route records **[V]** (sizes and pools) **[D]** (patrol route contents)

| Record | Content | Pool size |
|---|---|---|
| Point route | count (32-bit), up to 8 points (x, y, z floats) | 64 |
| Patrol route | count, up to 8 entries of (24-character name, 16-character name), up to 8 points | 32 |
| Node route | count (32-bit), up to 8 node addresses | 64 |

Adding to a full route (8 entries) does nothing. A route can be reversed in place (first and last
swapped, and so on inwards).

### A vehicle's route **[V]**

Each vehicle's driving state ([traffic.md](traffic.md)) holds a destination point, a list of up to 8
route node addresses and a signed 16-bit count. **Advancing** the route removes the first entry:
count − 1, then every entry moves down one place.

## Behaviour

### The shortest-route search **[V]**

Inputs: node kind; start point A (and optionally A's node); end point B; an output array (may be
absent) and its capacity; an optional distance output; a **radius** for the closest-node queries; a
**maximum route length** in metres; a flag *check lanes*; a *forbidden link* node; a flag *may cross
between water and land*; a flag *water* (only passed to the closest-node queries).

The algorithm is a bucketed Dijkstra search (Dial's algorithm) **from B outwards towards A**, with
integer link lengths in whole metres (the link length byte of the area file).

1. Clear the 512 bucket heads and the count of open nodes.
2. **Node of B**: always found with the closest-node query (below), for point B, the search's node
   kind, the radius as maximum score, no filters except *water*, interiors included.
3. If there is none: the result is 0 nodes, distance **100 000**; stop.
4. **Node of A**: the given node, if one is given and its area is loaded (no distance check);
   otherwise the closest-node query for point A, as in step 2.
5. If there is none: 0 nodes, distance 100 000; stop.
6. If A's node is B's node: 0 nodes, distance **0**; stop.
7. If the two nodes have different connected-group numbers: 0 nodes, distance 100 000; stop.
   (Steps 3–7 leave the nodes untouched.)
8. B's node gets distance 0, goes into bucket 0, and is the first entry of the visited list. The
   current step is 0.
9. **Sweep** the bucket `step mod 512`, from its head. For each node N in it:
   1. If N is A's node, note "found" (the sweep and the search go on).
   2. For each link of N, in link order, to node O:
      - skip it if O's area is not loaded;
      - if *check lanes*: take the navi record of this link (only if the node table of the navi's
        area is loaded). The final route drives this link from O to N, so the lane count that
        matters is the one for traffic leaving O: the "away from attached node" count (byte 11 bits
        3–5) when O is the navi's attached node, otherwise the "towards" count (bits 0–2). Skip the
        link if it is 0;
      - skip it if the link address equals the *forbidden* node;
      - skip it if N and O differ in the water bit (24.7) and *may cross* is not set;
      - d = N's distance + the link length. If d is not smaller than O's distance (signed 16-bit
        compare), skip;
      - if O was already in a bucket, take it out; if O was not reached before and the visited list
        has fewer than 5000 entries, add O to the visited list;
      - put O at the **head** of bucket `d mod 512` and set its distance to d.
   3. Take N out of its bucket and continue with N's old successor.
10. step = step + 1.
11. Stop with **no route** if the open list is empty, or if the new step (converted to a float) is
    greater than the maximum route length, or if the visited list has 4950 or more entries. Because
    the step was already incremented, a route of length D is only reported when `D + 1 ≤` the maximum.
12. Otherwise, if "found" is set, build the result (below). Otherwise go to step 9.

Because a link is at most 255 m long, all open nodes lie within 255 m of the current step, so the
bucket being swept holds only nodes of exactly that distance.

**Result**: the distance output gets A's node distance (a whole number of metres, as a float). If
there is an output array: entry 0 is A's node; then from node t, the first link (in link order, to a
loaded area) whose node O has `distance(O) = distance(t) − length(t→O)` gives the next entry; this
repeats until B's node has been written or the array holds its capacity. So the route runs **from
A's node to B's node, both included**, and is cut at the capacity. Entry 0 is written even when the
capacity is 0; a caller without an output array must pass capacity 0 (with an absent array and a
larger capacity the original writes through a null pointer). The count is only increased when there
is an output array, so a search without one always reports 0 nodes.

**Clean-up**: after a search that ran (found or not), every node on the visited list gets distance
32 766 again. After "no route", the count is 0 and the **distance output is not written**.

Not tested by the search: switched-off nodes (24.5), node types, the no-through bit. Those rules
apply only when a car picks its next node while driving ([traffic.md](traffic.md)).

Units and limits:

- Distances are whole metres; a node can only be reached with a distance below 32 766, so routes
  longer than 32 765 m cannot be found.
- All vehicle callers use radius and maximum length **999 999.875** (in practice unlimited); the
  search is bounded only by the loaded areas and the 4950-node limit.

**(original bug)** The test "found" comes only after the stop tests. If the bucket that contains A's
node is also the one that empties the open list (A is the farthest reachable node, for example at the
end of a dead end), or step then exceeds the maximum length, or the visited list reached 4950, the
search reports **no route** although it found one.

**(original bug, latent)** Nodes reached after the visited list is full keep their distance after the
search. A later search treats them as already reached. It needs more than 50 new nodes in the last
bucket; not seen in practice.

The walk back does not repeat the lane, forbidden and water tests, so on ties it can choose a link
the search refused. It also assumes each link has a reverse link of the same length; in the game's
files all 143 622 links do **[O]**. With a missing reverse link the walk would never end.

### Callers of the search **[V]**

| Caller | A / A's node | B | Output | Check lanes | Water | Other |
|---|---|---|---|---|---|---|
| Car: choose the next node towards a target point | position of the car's next node / that node | the target point | 2 nodes, distance | no | no | radius 50 instead of unlimited in weather regions 0 and 4 (see *Car routes*) |
| Car: route to the destination | car position / the car's next node | destination | 8 route nodes | the car's *route lanes* flag | no | |
| Car: set a destination ("go to point") | car position / none | the point | 8 route nodes | the car's *route lanes* flag | the caller's flag (boats) | |
| Car: stuck re-route check | car position / a nearby node | target (player, destination or target entity) | none / 2 nodes | the car's flag | no | forbidden = the car's current node |
| Bike-style steering: refresh route when fewer than 4 nodes | car position / next node | destination | 8 route nodes | the car's flag | no | |
| Pedestrian node route | ped / start node | target | 8 nodes | no | no | node kind pedestrian |

In all vehicle callers *may cross* is set only for model **539** (`vortex`, the hovercraft). The
forbidden node is "none" in every caller except the stuck re-route.

A further helper ("is the route between two points shorter than 100 m", radius 50, maximum length
100) exists but nothing calls it **(dead in the original)**.

### Trimming the start of a route **[V]**

After a "go to point" search the engine drops the first route node when it is already behind the
vehicle: with P = route node 0 and Q = route node 1 (if both areas are loaded and there are at least
2 nodes), if `(Q − pos) · (P − pos) < 0` in 2D (the position lies between them), route node 0 is
removed.

### The closest-node query **[V]**

Inputs: point P, node kind, a maximum score (start value of "best"), and filters: *skip switched-off*
(24.5), *skip marked* (25.1), the wanted value of the water bit (24.7: 0 land only, 1 water only;
there is no "either"), *no interiors*. Output: a node address or none.

**Score of a node** (computed per area, nodes in index order):

1. Skip the node if a filter excludes it.
2. Coarse score `s1 = 0.3 × (|dy| + |dx| + 3 × |dz|)` (d = node − P; the sum and products in extended
   precision, 0.3 and 3 as doubles, rounded to single precision once).
3. If `s1 ≥ best`, skip the node.
4. `s = s1 + 0.2 × L`, L = the distance from P to the nearest of the node's link segments (3D
   point-to-segment distance; only links to loaded nodes; L = √999 999.875 ≈ 1000 if none).
5. If `s < best` (strict), the node becomes the result and `best = s`. Ties keep the first node.

So x and y count as a city-block distance, height counts three times, and a node whose road passes
near P is preferred.

**Order of areas**:

1. P's own area (column and row as in [path-nodes.md](../formats/path-nodes.md), clamped to 0 … 7).
2. *edge* = the distance from P to the nearest border of that cell (minimum of the four).
3. If `edge < best`: rings 1 to 4 around the cell. Ring r visits, skipping cells outside the 8 × 8
   grid: column c − r for rows row − r … row + r (increasing); column c + r for the same rows; row
   row − r for columns c − r + 1 … c + r − 1; row row + r for the same columns. After each ring
   `edge = edge + 750`; stop the rings when `edge > best`. At most rings 1–4 (a 9 × 9 block): a node
   5 or more cells away is never found, even when nothing nearer exists.
4. Unless *no interiors*: the interior areas 64 … 71.

**(original bug)** The stop tests compare a distance in metres (edge) with the score, which is about
0.3 × the city-block distance. Near a cell border the query can therefore return a node that is not
the best-scoring one. A faithful engine keeps the same area order and the same stop tests.

### Other node queries **[V]**

- **n-th closest**: clear the working mark 25.1 on the nodes of the kind in every loaded area 0 … 71;
  n times: run the closest-node query with *skip marked*, mark the result (stop with "none" if none);
  then run it once more and return that node. So n = 0 gives the closest node. The last query
  **always includes interiors**, whatever the caller asked **(original behaviour)**. An optional
  output receives each intermediate result.
- **n closest into a list**: the same marking, writing the first n results into an array; it stops at
  the first "none" and leaves the rest of the array as it was.
- **Closest node pair** (used to place cars): the 4 best land vehicle nodes (no interiors, unlimited
  score). The first is the best; the second is the first of the other three that is **not directly
  linked** to the first. If all three are linked or missing, the second output is **not written**
  (the caller's old value stays).
- **Closest node favouring a direction** (used when a car joins the road): over all loaded areas
  0 … 71, all nodes of the kind, **no filters**: `s = |dx| + |dy| + 3|dz|` (no 0.3 factor, no link
  term); if `s < best` (start 10 000): `score = s + 20 × (1 − cos θ)`, θ the angle between the
  normalised direction (a zero direction becomes (1, y)) and the normalised 2D direction from P to the
  node; a lower score wins.
- **Closest node with a long link**: as above without the angle term (`s`, start 10 000), filters
  *skip switched-off* (on the node and on the neighbour) and water (both); among the node's links, one
  whose 3D length is greater than a minimum. If several links of the best node qualify, the **last**
  one is kept. The result is rejected unless `best < maximum score`. The heading output is the
  heading from the neighbour towards the node.
- **Water node nearby**: true if any water vehicle node of areas 0 … 63 is within a radius in 2D
  (strict).
- **Street node for an interior node**: the closest *pedestrian* node, maximum score **3.0**, no
  filters, no interiors (links an interior's nodes to the street; interiors are phase 4).

### Node and link helpers **[V]**

Headings are in degrees: `atan2(−vx, vy) × 180 / π` (0 = +y, counter-clockwise positive, range
−180 … 180; π is the single-precision value), computed in double precision and rounded to single
precision once. A zero vector is normalised to (1, 0), giving −90.

- **Node heading**: the heading of the node's first link that carries traffic **away** from the node
  (the navi's lane count for that direction is not zero). Only links 0 … count − 2 are tested; if none
  qualifies, the heading of the **last** link. 0 if the area is unloaded or the node has no links.
- **Point beside a node** (kerb point): if the node's width is 0, or it has no links, or its first
  neighbour's area is unloaded: the node position. Otherwise d = the 2D unit direction to the first
  neighbour, negated if `d.x < 0`; the point is the node moved by `(−d.y, d.x) × (width × 0.0625 + 2.7)`
  (the left perpendicular of d). Most vehicle nodes have width 0, so the result is usually the node.
- **Point beside a link** A → B and its heading: heading of A → B; if A's width is 0, A's position;
  otherwise A moved by `(d.y, −d.x) × (A.width / 16 + 2.7)` (right perpendicular). **(original bug)**
  d is normalised as a 3D vector whose z component is never set: it holds the upper 32 bits of the
  double value of B's y coordinate, reinterpreted as a float (B.y = 1000 m gives z ≈ 4.477, B.y = 0
  gives 0). This shortens the offset. Used by the script stuck-car check ([traffic.md](traffic.md)).
- **Navi link between two linked nodes**: the navi word of the link A → B. **(original bug)** the scan
  of A's links has no bound; it is only called for linked pairs.
- **Are two nodes linked**: one of A's links is B. A must be in a loaded area (not checked).
- **Road density** around a point: over areas 0 … 63, every vehicle node with `|dx| < 80` and
  `|dy| < 80` (a square, z ignored); for each of its links to a loaded node: add (lanes towards + lanes
  away of the link's navi record) × the 2D link length (nothing when the navi's area is unloaded). Result = sum / 2500. Links with both ends in the square count twice.
  The player's road density is recomputed every 16th frame at the player (or his vehicle); **every**
  frame it is then smoothed `v = (v − 1) × 0.6 + 1` and clamped to 0.5 … 1.45, so between
  recalculations it decays towards 1 **(original behaviour; probably a bug, reproduce it)**. Its use
  is on [peds/population.md](../peds/population.md).
- **"Don't wander" marks**: a script command sets bit 25.2 on the land vehicle node closest to a point
  (unlimited score, interiors included); another command, and the end of every mission, clears 25.2 on
  all vehicle nodes of loaded areas 0 … 63. Marks on an area that unloads are lost.

### Script queries **[V]**

Script commands (numbers as in [formats/scm.md](../formats/scm.md)). Point inputs: a z of −100 or
less is replaced by the ground height at (x, y) ([world/queries.md](../world/queries.md)), except
for `04B9`. The condition result is "found"; when nothing is found all outputs are 0.

| Command | Query | Outputs |
|---|---|---|
| `02C0` | closest **pedestrian** node, skipping switched-off nodes | its position |
| `02C1` | closest vehicle node (switched-off nodes allowed, land only) | the point beside it |
| `03D3` | as `02C1` | point beside it, node heading |
| `04B9` | closest vehicle node with a link longer than a minimum, within a maximum score, skipping switched-off nodes | point beside each of the two nodes, heading from the second towards the first |
| `04D3` | n-th closest vehicle node (n ≤ 1 means the closest) | point beside it |
| `06F8` | as `04D3` | point beside it, node heading |
| `0994` | mark the closest vehicle node "don't wander" | – |
| `0995` | clear all "don't wander" marks | – |

There is **no route shown to the player** (no GPS): the radar and HUD never use the path finder.

### Pedestrians wandering **[V]**

A wandering pedestrian keeps a current node, a next node and a heading octant h (0 = +y, 2 = +x,
4 = −y, 6 = −x). Each time it needs a new target:

1. If its current node is valid and loaded, and its 3D distance to it is at most
   `max(width × 0.125, 7.0)` m, it keeps the current node; otherwise the current node becomes the
   closest pedestrian node (unlimited score, no filters, land). If there is none, it has no target.
2. Among the current node's links to loaded nodes, skipping a link into a switched-off node when the
   current node is not switched off, and into a "don't wander" node when the current node is not one,
   it chooses the one whose 2D unit direction e has the greatest `e.x × sin(hπ/4) + e.y × cos(hπ/4)`.
   Ties go to the **later** link.
3. The new octant is the compass sector of e, with boundaries where one component is twice the other
   (so the four axis sectors are 53.1° wide and the diagonal ones 36.9°):
   for e.x ≥ 0: `2|e.y| < e.x` → 2; else `2e.x < e.y` → 0; else `−2e.x > e.y` → 4; else e.y > 0 → 1,
   else 3. For e.x < 0: `2|e.y| < −e.x` → 6; else `−2e.x < e.y` → 0; else `2e.x > e.y` → 4; else
   e.y > 0 → 7, else 5.
4. If no link was chosen, the next node is the node itself; if that is the node it came from, it takes
   the first link to a loaded area without any test (turning back at a dead end).

The point the pedestrian walks to is the node spread sideways by its width, as in
[path-nodes.md](../formats/path-nodes.md) *Width*. Wandering tasks are on
[ai/task-catalogue.md](../ai/task-catalogue.md).

### Pedestrian node routes **[V]**

A pedestrian that cannot walk straight to its target asks for a route: the search above with node
kind *pedestrian*, unlimited radius and length, no lane check, into a node route of at most 8 nodes
(the pedestrian's end first). Inside interiors, when the pedestrian is outside but the target's first
node is inside, the route is computed from the target to the pedestrian and then reversed. Links
flagged as road crossings or pedestrian lights make the pedestrian look or wait first
([path-nodes.md](../formats/path-nodes.md) *Link flags*; the tasks are on
[ai/task-catalogue.md](../ai/task-catalogue.md)).

### Car routes **[V]**

A car's position on the network is a chain of three nodes, *previous*, *current* and *next*, and the
road links between them ([traffic.md](traffic.md) *The driving state*). Routes add to that chain:

**Joining the road** (any car that has no valid nodes, after a teleport, when a mission gives up,
and on creation):

1. Clear the three nodes, the three links and the route.
2. A = the closest vehicle node favouring the car's forward direction (above).
3. If there is none, or its area is unloaded: the car stays without nodes.
4. B = A's linked node (loaded area) with the smallest 2D distance to A (direction not considered;
   ties keep the first link).
5. If the forward direction has zero x and y, x is taken as 1. If `(A − B) · forward ≥ 0` (A is ahead):
   current = B, next = A; otherwise current = A, next = B. Previous = none.
6. Set the links (below); both lanes = 0. Timing is not set here.

**Setting the links** from current node C and next node N: the next link is the navi link of C → N
(the scan looks at 12 link records from C's first link without checking C's link count: **(original
bug, latent)**); the current link is the link from C to another loaded node T (not N) whose segment
is nearest in 3D to the car; if C has only one link, it is that link (current and next link are then
the same segment, opposite directions).

**Route to a destination** ("go to point" missions, chases that have lost direct contact):

1. Store the destination.
2. Run the search from the car's position to the destination, vehicle nodes, into the car's 8-node
   route; *check lanes* = the car's *route lanes* flag; water nodes for boats.
3. Trim the route start (above).
4. If the route has 2 or more nodes: current = route node 0, next = route node 1, both removed from
   the route (it then holds the following nodes); previous = none; set the links; both lanes 0;
   success.
5. Otherwise join the road (above), route count 0; failure.

**Following the route** when a car reaches its current node, for the "go to point" missions: if the
route is empty, search again from the next node to the destination (8 nodes); fewer than 2 nodes →
failure (the mission switches to driving straight at the point, [traffic.md](traffic.md)). Route
entries equal to the next node are dropped; the first route node becomes the new next node and is
removed. Lane choice is on [traffic.md](traffic.md).

**Heading for a moving target** (chases): when a car reaches its current node, it runs the search
from its next node to the target with an output of 2 nodes and takes the first one that is not the
next node itself. When the search finds nothing it takes the link whose direction is closest to the
direction from the car to the target (ties: the later link; it does not take the link back to the
previous node unless that is the only link). In weather region 0 or 4 (the region value of the
weather system, set from the camera position; [?] which parts of the map) the search radius is
50 m instead of unlimited, and the car **gives up** (the mission reacts, [traffic.md](traffic.md))
when no route is found or the route is more than 3 times longer than the straight 2D distance.

**Stuck re-route check** every 2 seconds (phase by the car's random seed) for the chase, go-to and
target missions: the directed road segment that best fits the car (search over the car's area and
the neighbouring areas whose border is within 200 m, vehicle nodes within 150 m; score = 3D distance
to the segment with heights × 3, plus `(1 − cos)` × 5 for the angle between segment and forward
direction) is compared with the car's links. After 5 misses in a row (about 10 s) the engine runs
a search meant to re-route the car, but that search is asked for 0 output nodes, so its node count
is always 0 and the re-route **never happens**; the miss counter is just reset **(original bug)**.

**Unloaded areas**: a car whose current or next node or link lies in an unloaded area is flagged
"waiting for paths": it brakes (0.2) and does nothing else until all areas within ±270 m (x and y) of
it are loaded; then it rejoins by mission (join the road, or route to the player, the destination or
the target). The node pickers never choose a node in an unloaded area; a random car with no loaded
way on turns back.

## Interactions

- [formats/path-nodes.md](../formats/path-nodes.md): the network, flags, areas and their loading.
- [traffic.md](traffic.md): cars choose and follow nodes and routes.
- [peds/population.md](../peds/population.md): spawn points from node queries, road density.
- [ai/task-catalogue.md](../ai/task-catalogue.md): pedestrian wandering and route tasks.
- Script commands ([script/commands.md](../script/commands.md), phase 4): the queries listed above,
  node switching.

## Fidelity notes

- The closest-node score is not a distance: city-block x/y, height × 3, plus 0.2 × the distance to
  the node's road. Using a Euclidean nearest-node query changes which node cars and peds start from.
- The route search runs from the **end** point; the result list starts at the start point's node.
  Ties between equal-length routes are decided by link order and by "head of bucket" insertion.
- Link lengths are whole metres from the file, not recomputed distances.
- Unloaded areas are invisible: a route can only use loaded areas (about 350 m around the player),
  and a car far from the player finds no route to a point beyond the loaded areas.
- Keep the "found too late" failure of the search and the stop test of the closest-node query.

## Open questions

- Which parts of the map weather regions 0 and 4 cover (owned by the weather page, phase 5).
- How often the "found too late" case happens on the game's data (not measured).
