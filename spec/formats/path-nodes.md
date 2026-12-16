# Path nodes and other path data

## Purpose

The path network tells traffic and pedestrians where they can go. Cars, boats and pedestrians
follow graphs of **nodes** joined by **links**. The graph of the whole map is cut into 64 square
**areas**; each area is one file that the engine streams in and out around the player, like any
other asset. This page describes those files byte for byte, what each field and flag bit means to
the engine, how a world position maps to an area, and when areas are loaded and unloaded. It also
covers the other files in `data/Paths/`: train tracks, the road-block list and files the engine
does not read. Vehicle recordings (`carrec.img`) have their own page:
[vehicle-recordings.md](vehicle-recordings.md). How vehicles and pedestrians choose routes on the
graph is phase 3 (`paths/`).

## Concepts

- **Area**: one of 64 squares of 750 × 750 m that cover the map from −3000 to +3000 m on x and y,
  in an 8 × 8 grid. Area number = column + 8 × row; column 0 is the west edge (x = −3000), row 0
  is the south edge (y = −3000).
- **Node**: a point of the network. Each area holds its **vehicle nodes** first (roads and water
  lanes), then its **pedestrian nodes** (pavements, paths, crossings). The two kinds never link to
  each other.
- **Node address**: (area number, node index in that area), two 16-bit numbers. Area `0xFFFF`
  means "no node". Areas 64 to 71 exist at run time only: they hold the nodes of up to 8 loaded
  interiors, built from interior data, not from these files.
- **Link**: a directed reference from a node to a neighbour node, which can be in another area.
  Every connection is stored twice, once at each end. Each node has 0 to 15 links (the files use
  1 to 6), stored as a contiguous run in the area's link table.
- **Navi node** (navigation node): one record per road **segment** between two linked vehicle
  nodes. It holds the data for driving along the segment: a point, a direction, lane counts, the
  road width and traffic-light data. Both directions of the connection refer to the same navi
  node.
- **Navi address**: a 16-bit number: area in the top 6 bits, navi index in the lower 10 bits
  (so at most 1024 navi nodes per area).
- **Fixed point**: positions are signed 16-bit integers in units of **1/8 m**
  (value × 0.125 = metres; range ±4096 m). Directions are signed bytes in units of **1/100**.

## Data: the area file **[V]** (layout) **[O]** (contents)

One file per area, `nodes0.dat` … `nodes63.dat` (the number is the area number). All integers
are little-endian. The file is a sequence of tables, without padding between them:

| Part | Size in bytes | Content |
|---|---|---|
| Header | 20 | Five unsigned 32-bit counts: **N** total nodes, **V** vehicle nodes, **P** pedestrian nodes, **K** navi nodes, **L** links. |
| Nodes | 28 × N | Node records. Records 0 … V−1 are vehicle nodes, V … N−1 pedestrian nodes. |
| Navi nodes | 14 × K | Navi records. |
| Links | 4 × (L + 192) | Link records: L real links, then **192 spare** records. |
| Navi links | 2 × L | One navi address per link (no spare records). |
| Link lengths | L + 192 | One unsigned byte per link, then 192 spare bytes. |
| Link flags | L + 192 | One flag byte per link, then 192 spare bytes. |

So the file size is 20 + 28N + 14K + 8L + 1152. All 64 files of the game satisfy this exactly,
and in all of them N = V + P. **[O]**

### Node record (28 bytes)

| Offset | Size | Content |
|---|---|---|
| 0 | 8 | Not used. The files contain left-over values; the engine overwrites them at run time (they are working storage of the route search). |
| 8 | 2 × 3 | Position x, y, z: signed 16-bit, 1/8 m. |
| 14 | 2 | Working value of the route search. Every file has 32766 here; the engine does not need the file value. |
| 16 | 2 | Index of the node's first link in the area's link table (signed 16-bit). |
| 18 | 2 | Area number of this node (equals the file's area in every file). |
| 20 | 2 | Index of this node in its area (equals its record number in every file). |
| 22 | 1 | Width, unsigned (see *Width* below). Pedestrian nodes: always non-zero in the files. Vehicle nodes: mostly 0. |
| 23 | 1 | Connected-group number: two nodes with the same number are connected through the network. A route search between nodes of different groups gives up at once. Values 1 … 179 in the files. |
| 24 | 1 | Bits 0–3: **number of links**. Bits 4–7: flags (table below). |
| 25 | 1 | Flags (table below). |
| 26 | 1 | Bits 0–3: **spawn rate** (0–15). Bits 4–7: **node type** (table below). |
| 27 | 1 | Unused (0). |

The links of a node are link records `first … first + count − 1`. In every file the first-link
indices run without gaps: node k starts where node k−1 ends, and the last node ends at L. **[O]**

#### Node flag bits

| Byte.bit | Files | Meaning to the engine |
|---|---|---|
| 24.4 | 2594 vehicle nodes | **No-through road.** Traffic never drives from a node without this bit into a node with it. Ambient cars are not created heading into such a node when the road beyond it is a dead end (see *Dead-end test*). **[V]** |
| 24.5 | 7669 vehicle, 6019 ped | **Switched off.** No ambient vehicles or pedestrians are created on links that touch such a node (unless the caller asks for any node), traffic does not drive into it from a node without it, and the closest-node searches can skip it. Scripts change it at run time (see *Switching nodes off and on*). **[V]** (traffic and switching) **[D]** (generators, searches) |
| 24.6 | 391 vehicle nodes | No reader found in the reconstructed code. **[?]** |
| 24.7 | 1596 vehicle nodes | **Water node** (a boat lane). Vehicles move only between nodes with the same value of this bit; the one exception is model 539 (`vortex`, the hovercraft), which may cross. Ambient vehicles created on a water node are boats. The closest-node searches ask for one value of this bit. **[V]** (traffic) **[D]** (others) |
| 25.0 | same nodes as 24.5 | **Switched off by default**: the value of 24.5 as the map was built. The engine copies 24.5 into 25.0 when it loads the area (see *Loading an area*); "restore" operations set 24.5 back from it. **[V]** |
| 25.1 | 0 | Working mark of the "n closest nodes" search. Always 0 in the files. **[D]** |
| 25.2 | 17 ped nodes | **Don't wander.** Set at run time by a script command on the vehicle node closest to a point, cleared for all loaded vehicle nodes by another command. A mission vehicle on the plain "cruise" mission does not drive from a node without it into a node with it. **[D]** (setting **[V]**) |
| 25.3 | 0 | Not read. |
| 25.4–5 | 2-bit value, vehicle nodes | **Speed class** 0–3 of the road. Vehicles that join the road at this node take a speed factor from it: class 0 → 0.65, class 2 → 2.3, classes 1 and 3 → 1.0; a node of type 8 or 9 replaces the class with −1 → factor 0.5. A player within 40 m of a segment with 2 or more lanes in one direction whose nearest node has class 2 or 3 counts as "near a big road" (used by the traffic generator). **[D]** (factor table **[V]**) |
| 25.6–7 | 0 | Not read. |

#### Node type (byte 26, bits 4–7)

Values in the files: 0 (almost all), 1 (one node), 2 (215 nodes), 8 (9 nodes), 9 (7 nodes). The
code also tests 5, 10 and "greater than 10". **[O]**

| Type | Effect **[V]** (entry rules) **[D]** (generation, stops) |
|---|---|
| 0 | Ordinary node. |
| 1, 2 | Entry nodes of special places (the code treats them like the gates of car parks and similar areas): they are never switched off by the box commands, and do not count as neighbours in the switching walk. Only vehicles not created by a script, whose driver (if any) was not created by a script, enter them; never law-enforcement models (427, 430, 432, 433, 490, 523, 528, 596–599, 601), vehicles of class `big`, or vehicles whose driver has pedestrian type 20; and no vehicle enters while **any** vehicle in the world is on one of the four special missions that these places start (so only one vehicle uses such a place at a time). Type 1 is entered only when the node lies to the left of the line from the current node through the vehicle (2D cross product z ≥ 0); type 2 only when it lies on the vehicle's right side (dot product with the vehicle's right vector ≥ 0). In both cases no vehicle may be within 5 m (2D) of the node; the search can find the vehicle itself. A vehicle created at a type 1 node starts one special mission, at a type 2 node another (phase 3). |
| 5, 10 | Only vehicles whose collision box reaches 2.0 m or higher (max z ≥ 2.0) may enter, and only on a normal (not blocked) move. A vehicle that joins the road at a type 10 node stops for 10 seconds first. |
| 8, 9 | Only small vehicles may enter, and only on a normal move: collision box max z ≤ 1.5, max x ≤ 2.0, max y ≤ 4.0. Speed class becomes −1 (factor 0.5). An ambient vehicle reaching a type 9 node stops for 4.5 seconds. |
| > 10 | Counts as an ordinary road in the dead-end test. |

#### Spawn rate (byte 26, bits 0–3)

The chance that the generators create an ambient vehicle or pedestrian on a link. The generator
takes the smaller rate R of the link's two nodes and continues only when a random number from
0 to 15 (the low 4 bits of the game's random number generator) is **not greater than** R. So
R = 15 always passes and R = 0 passes 1 time in 16. Files: 15 on almost all nodes; 1, 2, 7 and 0
elsewhere. **[D]**

#### Width (byte 22)

The engine uses the width to spread pedestrians and lane positions sideways. A random 8-bit value
(two 4-bit halves, a and b, each 0–15) moves a point by

    Δx = (a − 7) × width × 0.00775 m,    Δy = (b − 7) × width × 0.00775 m

Wandering pedestrians apply this to the node's position with the node's own width. Newly created
pedestrians apply it to their spawn point with the **smaller** width of the two nodes of the link.
The offset is along the world x and y axes, not across the road. The product (a − 7) × width is an
integer; the factor is the single-precision value 0.00775 widened to double (0.00774999987334013);
the result is rounded to single precision. **[V]**

### Navi record (14 bytes)

| Offset | Size | Content |
|---|---|---|
| 0 | 2 × 2 | Position x, y: signed 16-bit, 1/8 m. No z. In the files it is the midpoint of the segment for 78 % of the records; the others are moved along it. **[O]** |
| 4 | 4 | **Attached node**: node address (area, index) of one end of the segment. In every file it is the end with the **smaller** address (compared by area, then index). **[O]** |
| 8 | 2 | Direction x, y: signed bytes, 1/100 (length 99–100 in the files). It points along the segment **towards the attached node**. **[O]** |
| 10 | 1 | Road width, unsigned. 0 on most records; up to 120. |
| 11 | 1 | Bits 0–2: number of lanes for traffic **moving towards** the attached node. Bits 3–5: number of lanes for traffic moving away from it. Bit 6: which way the traffic light faces (set: the light faces the attached node). Bit 7: unused. Lane counts in the files are 0, 1 or 2 per direction. |
| 12 | 1 | Bits 0–1: traffic-light kind (0 none; 1 and 2 are the two phases of a junction's lights). Bit 2: set at run time by a script command that switches the lights of the navi nodes inside a rectangle; 0 in the files. Bits 3–7: 0. |
| 13 | 1 | Unused (0). |

Lane count use **[D]**: the generator creates no ambient car on a segment with 0 lanes in its
direction, and does not create the two special models 437 and 431 on single-lane roads.

One-way lane offset **[V]**: the lateral offset (in lanes) of the centre of traffic on a segment is

- 0.5 − 0.5 × (lanes away) when there are 0 lanes towards the attached node,
- 0.5 − 0.5 × (lanes towards) when there are 0 lanes away,
- 0.5 + width / 86.4 otherwise (width = byte 10).

### Link record (4 bytes)

| Offset | Size | Content |
|---|---|---|
| 0 | 2 | Area number of the neighbour node. |
| 2 | 2 | Index of the neighbour node in that area. |

In the files 2424 of 143,622 links point into another area. The 192 spare records at the end of
the table have area `0xFFFF`, index 0; see *Spare link records*. **[O]**

### Navi link (2 bytes)

A navi address (area × 1024 + index) per link. For a link between two vehicle nodes it gives the
navi node of that segment (stored in the area of one of the two ends). Links of pedestrian nodes
have 0 here. **[O]**

### Link length (1 byte)

The length of the link in whole metres: in 99 % of the links of the game it is the 3D distance
between the two nodes, truncated (all others are within one metre). The route search adds these
lengths. Spare bytes are 0. **[O]** Runtime links (see below) get length 5. **[D]**

### Link flags (1 byte)

| Bit | Meaning |
|---|---|
| 0 | **Road crossing**: a pedestrian about to walk this link first looks both ways (crossing-road task), and pedestrians are never created on it. |
| 1 | **Pedestrian traffic light**: a pedestrian about to walk this link first waits for the lights (traffic-light task). |
| 2–7 | Not used (0). |

Only pedestrian links have these bits in the files (bit 0 on 1812 links, bit 1 on 1346). **[V]**
(bit tests) **[D]** (the pedestrian tasks that use them)

## Behaviour

### Where the files are read from **[V]**

The engine reads area files **only from the IMG archives**: `models\gta3.img` holds `nodes0.dat` …
`nodes63.dat`, registered as path-area resources by the directory loader (see
[img-archive.md](img-archive.md)). The copies `data\Paths\NODES*.DAT` are byte-identical to the
archive entries **[O]**; the exe contains a loader that opens `data\paths\nodes%d.dat` directly,
but nothing calls it.

### From world position to area **[V]**

For a coordinate c (x for the column, y for the row):

    index = trunc((c + 3000) / 750), then clamped to 0 … 7

and area = column + 8 × row. Positions outside ±3000 m belong to the edge areas. The corner of a
cell is (750 × column − 3000, 750 × row − 3000). The subtraction and division are real
operations on the single-precision coordinate with double constants (not a multiplication by
1/750); truncation is toward zero, then the clamp. A non-finite coordinate gives index 0.

### Loading an area **[V]**

When the area resource arrives from the archive, the engine:

1. Reads the five counts.
2. If N > 0, reads the N node records. If N = 0, it still creates an (empty) node table: an area
   with no nodes counts as **loaded**. The engine's test for "area loaded" is "the node table
   exists".
3. If K > 0, reads the K navi records; else the area has no navi table.
4. If L > 0, reads the link table (L + 192 records), the navi links (L), the link lengths
   (L + 192) and the link flags (L + 192). If L = 0, it reads none of these.
5. For every node: copies flag 24.5 into 25.0.
6. Applies every stored switch box (see below), in the order they were stored, to this area only.
7. Clears the area's 16-entry list of moved link blocks (see *Spare link records*).

Unloading frees all tables of the area; the area is then not loaded.

### Which areas are loaded **[V]**

Once per frame (in the main game step, after the scripts have run) the path streamer decides which
areas must be in memory. It does the work only when one of these holds; otherwise it does nothing
in that frame:

- the game time in milliseconds has crossed a multiple of 512 since the previous frame (the bits
  above bit 8 of the previous and current time differ);
- an extra position was requested (see below);
- the call is forced (a script's area request forces it).

When it runs, it builds a fresh 8 × 8 table of wanted areas. A *circle* of radius r around (x, y)
marks every cell from column(x − r) to column(x + r) and from row(y − r) to row(y + r) (a square,
using the area formula above; x − r, x + r, y − r and y + r are each rounded to single precision
before the conversion). Marked are:

1. A circle of **350 m** around the player's position (the vehicle's position when the player is
   in one), when a player exists.
2. A circle of **300 m** around the extra position, if one was requested; the request is then
   cleared. (The engine requests an extra position when the player uses an entrance/exit marker,
   for the destination.)
3. A circle of **300 m** around every **mission vehicle** (a vehicle created by a script), except
   helicopters, planes, boats, trains and vehicles of kind 8 **[?]** (an internal vehicle kind not
   yet identified).
4. The cells of a pending **script rectangle** (min/max x and y, no margin). These cells are also
   marked **urgent**. A script sets the rectangle and forces an update; another script command
   clears it.

Then for each cell: if it is not wanted and is loaded, the area is removed; if it is wanted and not
loaded, it is requested from the streamer with request flag `0x04` ("keep, mission") if it is
marked urgent, else with `0x08` ("keep the request"). Neither is the streamer's priority flag
(`0x10`). See [streaming.md](../streaming/streaming.md) for the flag meanings.

**Load scene** **[V]**: when the game loads the scene at a point (new game, teleport, save load),
the wanted table is cleared, a 350 m circle around the point is marked, and every marked area is
requested.

**Are paths loaded** **[V]**: other systems ask whether all areas that touch a rectangle are
loaded (for example before creating gang-war attackers or before an interior group is used); the
answer is true only if every cell from column(min x) to column(max x) and row(min y) to row(max y)
is loaded.

### Switching nodes off and on **[V]**

Scripts switch roads or pavements off and on inside an axis-aligned box. The engine keeps a list
of up to **64** boxes (min/max x, y, z, on/off, vehicle-or-pedestrian nodes). For one command:

1. In every loaded map area (0–63), every node of the chosen kind inside the box (inclusive on all
   six sides) whose type is not 1 or 2 and whose 24.5 bit differs from the wanted state is switched:
   its 24.5 bit is set to the wanted state. The switch then spreads along the road: from a switched
   node with fewer than 3 counted neighbours, each linked node (in a loaded area, type not 1 or 2,
   not already in the wanted state, with fewer than 3 counted neighbours) is switched too, and the
   spreading continues from it, up to two chains per node. So switching a box also switches the
   rest of each road up to the next junction, **outside the box too**. ("Counted neighbours" are
   links to loaded nodes of type other than 1 and 2.) A "restore" command compares and sets
   against bit 25.0 instead of a wanted state.
2. Stored boxes that lie entirely inside the new box (inclusive), whatever their on/off and kind,
   are removed from the list, also for a restore command. The removal is faulty **(original bug)**:
   instead of shifting the rest of the list down, it copies the next box onto the removed one
   repeatedly, so the removed box is replaced by its successor, the count drops by one and the
   **last** box of the list is lost; the same position is then tested again.
3. Unless the command is a "restore", the new box is appended to the list when it has fewer
   than 64 entries; otherwise it is silently not stored.

Areas that load later get every stored box applied (loading step 6). After a mission ends, the list
is cut back to its first **54** boxes **[V]** (switched nodes are not restored by this). The list is
part of the save game (phase 4).

### Spare link records **[V]**

The 192 spare entries at the end of the link, length and flag tables are 16 blocks of 12. The
engine uses them when it adds a link at run time (to connect a map node with an interior's nodes):
the node's links are copied into the first free block (free = its first record has area `0xFFFF`),
the new link is appended with length 5 and flags 0, and the node's first-link index is moved to the
block. The area remembers up to 16 moves (old and new first index) so that they can be undone when the
interior is removed; a 17th move is not remembered. Nothing checks that a free block exists or
that a block has room: a node already in a spare block gets the new link appended in place, and
the 4-bit link count wraps at 16 **(original bug)**.

### Dead-end test **[V]**

Starting at node B, coming from node A: look at B's links to loaded nodes other than the one we came
from, counting only nodes of type 0 or above 10. None: the road is a dead end. Two or more: it is
not. Exactly one: step to it and repeat. Only the previous node is excluded, so on a loop of such
nodes the walk never ends **(original bug)**; the game's data must avoid it.

## Other files in `data/Paths/`

### `tracks.dat`, `tracks2.dat`, `tracks3.dat`, `tracks4.dat`: train tracks **[V]**

Four closed loops of rail, read once when the train system starts (a track already in memory is
not read again), in this order:

| Track number | File | Points in the game's file |
|---|---|---|
| 0 | `tracks.dat` | 926 (the main line, with 6 stations) |
| 1 | `tracks3.dat` | 300 |
| 2 | `tracks2.dat` | 67 |
| 3 | `tracks4.dat` | 656 |

Text format, lines separated by `\n` (the game's files use `\r\n`; the `\r` is harmless):

1. First line: the point count, read with a `%d` conversion. If the first line is exactly
   `processed` (with nothing after it, not even `\r`), the count is on the second line instead.
2. Then one line per point: `x y z station`, three decimal numbers and an integer separated by
   spaces. The result of each conversion is not checked: a line that fails to parse repeats the
   previous point's values. Point lines are copied over the previous line without a terminator,
   so a line shorter than the one before it can pick up that line's tail **(original bug)**; the
   game's lines end in `\r`, which stops the number conversion, so nothing happens there.

The file is meant to fit a buffer of **46,384 bytes**; the engine does not check this, and a
longer file or a last line without `\n` overruns memory **(original bug)**. Each point is stored
with x, y, z in 1/8 m: value × 8 (in double precision), truncated toward zero, kept as a 16-bit
integer (values outside the range wrap).

Distances along the track: walking the points in order, the engine stores for each point the
distance from point 0 to it, in units of **1/3 m** as an unsigned 16-bit number
(truncate(distance × 3), stored before the next segment is added). Distances are **2D** (x and y
only, from the stored 1/8 m values). Precision: each segment is the square root of the sum of the
squared x and y differences, each step rounded to single precision; the running total is single
precision. The track length is the sum of all segments **including the segment from the last
point back to point 0** (every track is a loop). Lengths in the game: track 0 about 18,107 m,
track 1 about 5,128 m, track 2 about 1,045 m, track 3 about 13,594 m. **[O]**

Stations: only in `tracks.dat`, a non-zero `station` field marks a station. Their positions (the
unscaled x, y, z of the line) fill a table of **6** station positions in file order. The game's
file marks exactly 6 points; a file with more overflows the table **(original bug)**. After all
four tracks are read, each station gets a distance along track 0: the engine finds the closest
track point (3D distance, searching **all four tracks**, start value 99999.9, strictly smaller
wins) and takes the stored distance of the point **with that index on track 0**, divided by 3
(metres). If the closest point were on another track, the index would be used on the wrong table
**(original bug)**; in the game's files every station is itself a point of track 0.

How trains move on the tracks: phase 3.

### `ROADBLOX.DAT`: road-block nodes **[V]**

Binary. A signed 32-bit count, then **325** node addresses (4 bytes each: area, index, 16-bit
each). The engine always reads exactly 1300 bytes of addresses, whatever the count. The game's file
has count 325, and every entry is a vehicle node with exactly 2 links and type 0 **[O]**. Police
road blocks are placed across the road at these nodes (phase 3).

### `carrec.img`

An IMG archive of vehicle recordings, opened through `DATA\GTA.DAT`. See
[vehicle-recordings.md](vehicle-recordings.md).

### Files the engine does not read **[V]**

`train.dat`, `train2.dat` and `spath0.dat` are not referenced by the executable (no file name or
format string names them). An implementer can ignore them.

### `path` sections in text map files **[V]**

Object-definition files (IDE) and text placement files (IPL) can hold `path` sections (a header
line, then 12 node lines per group). The engine parses the lines but **keeps nothing**: the
functions that would store them are empty. In a text IPL file, reading of the whole file **stops**
at the first line after a `path` header that is not `end` **(original bug)**. In the game's files
(`data\maps\paths*.ipl`) all other sections after `path` are empty, so nothing is lost. See the IPL
and IDE pages of `formats/` for the section syntax.

## Interactions

- [img-archive.md](img-archive.md): the area files are archive entries; resource type `DAT`.
- Streaming (phase 2): requests, priorities and removal of area resources.
- Scripts (phase 4): switch boxes, "don't wander" marks, the area rectangle request, traffic-light
  switch boxes.
- Traffic, pedestrians, police road blocks, trains (phase 3, `paths/`, `ai/`, `vehicles/`): all
  route finding and generation on the graph.
- Interiors (phase 4): build areas 64–71 at run time and link them to map nodes through the spare
  link records.

## Fidelity notes

- The area test is "node table exists". An area file with zero nodes is still a loaded area.
- Area boundaries are cells of the 8 × 8 grid, and the streamer marks whole **squares** around the
  player, not circles: a cell is wanted when any part of the bounding square of the 350 m circle
  touches it.
- The streamer runs only every 512 ms of game time (on boundary crossings), not every frame. Fast
  movement can reach an area before it is loaded; the route code must handle unloaded neighbours.
- The link table, length table and flag table each have 192 extra entries in the file; the navi
  link table does not. A reader that sizes all four tables the same way reads the wrong bytes.
- Positions are truncated fixed point (1/8 m). Use the same 1/8 m values for distances, as the
  engine does (for example the train track lengths are computed from the stored 1/8 m values).
- Water nodes and land nodes are separate networks in practice: only the hovercraft may cross.
- In the box-switching walk, a node with 3 or more counted neighbours is still switched itself but
  stops the spreading.

## Open questions

- Byte 24 bit 6 (391 vehicle nodes): no reader found yet.
- Vehicle kind 8, which the streamer skips with helicopters, planes, boats and trains.
- The exact meaning of node types 1 and 2 (the missions their vehicles start) and of the special
  vehicle stops at types 9 and 10: to be named in the phase 3 pages.
- How the navi position is chosen when it is not the midpoint (a build-tool choice; the engine
  only reads it).
