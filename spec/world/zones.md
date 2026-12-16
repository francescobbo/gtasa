# Zones

## Purpose

Zones are named boxes laid over the map. **Navigation zones** (from `info.zon`) name the
neighbourhoods: the name shown on screen when the player enters one, the area a script refers to
by name, and the per-area **zone info** (gang densities, drug dealer strength, population type,
radar colour). **Map zones** (from `map.zon`) split the map into its levels: the three cities and
the countryside. This page describes how zones are stored, which zone a point belongs to when
zones overlap, the zone info record, and the small "visited map squares" record kept beside them.
The file syntax is in [formats/world-config.md](../formats/world-config.md) (*map.zon and info.zon*)
and [formats/ipl.md](../formats/ipl.md) (`zone` section).

## Concepts

- **Zone**: a name (up to 7 characters, upper case), a **text key** (up to 7 characters, upper
  case: the key of the display name in the game text, [formats/gxt.md](../formats/gxt.md)), a box of
  whole metres (min and max per axis), a **type** byte, a **level** byte and, for navigation zones,
  the index of a zone info record.
- **Navigation zone**: a zone line of type 0 or 1. Zone 0 is the whole map, `SAN_AND`.
- **Map zone** (level zone): a zone line of type 3. Zone 0 is the whole map, `THEMAP`.
- **Zone info**: the state of an area that game logic changes at run time (gang wars, scripts).
  Several navigation zones **with the same name** share one record: a neighbourhood made of several
  boxes is one area.
- **Level**: 0 = countryside (no city), 1 = Los Santos, 2 = San Fierro, 3 = Las Venturas (city names
  inferred from the zone names; [formats/world-config.md](../formats/world-config.md)).

## Data

| State | Type | Capacity |
|---|---|---|
| Navigation zones | zone records, in file order after zone 0 | 380 |
| Map zones | zone records | 39 |
| Zone infos | records, numbered in order of first use | 380 |
| Current player level | integer 0 … 3 | |
| Visited squares | 10 × 10 booleans, one per 600 × 600 m square | 100 |
| Visited count | integer | |

**Zone box**: six signed 16-bit integers, min x, min y, min z, max x, max y, max z. Loaded values are
truncated toward zero and sorted per axis so that min ≤ max (format page). **[V]**

**Zone info record** **[V]** (layout of the logical fields; field meanings from their users):

| Field | Type | Meaning |
|---|---|---|
| Gang strength | 10 bytes | density of each gang (gang *i* = ped type 7 + *i*) in the area **[D]** |
| Dealer strength | byte | drug dealer density **[D]** |
| Radar colour | 4 bytes r, g, b, a | colour of the area on the radar / map in gang-territory display |
| Population type | 5 bits | index of the zone type in `popcycle.dat` ([formats/world-config.md](../formats/world-config.md)); default **5** (RESIDENTIAL_AVERAGE) **[D]** |
| Radar mode | 2 bits | 0 = not shown; bit 0 set = shown as gang territory **[D]**; bit 1 **[?]** |
| No-cops bit | 1 bit | **[?]** |
| Population races | 4 bits | **[?]** (all four set by default) |

## Behaviour

### Initialisation **[V]**

At start-up and when a new game starts:

1. Every navigation zone record is cleared (name, key, box, info index 0, type 0). The **level byte
   of navigation zones 1 … 379 is not cleared** (it keeps an old value until the zone is reloaded;
   every loaded zone sets it).
2. Every zone info is reset: gang strengths 0, dealer 0, population type 5, radar mode 0, no-cops bit
   0, the four race bits **set** (others kept). The radar colour is **not** reset.
3. Navigation zone count = 1, zone info count = 1 (record 0 belongs to zone 0).
4. Visited squares cleared, visited count 0.
5. Zone 0 = name and key `SAN_AND`, box (−3000, −3000, −2000) … (3000, 3000, 2000), type 0, level 0,
   info 0.
6. Player level = 0.
7. Map zones cleared with type 3 (levels of map zones 1 … 38 keep old values, as in step 1);
   map zone count = 1; map zone 0 = `THEMAP`, the same box, level 0.

Zone lines are then read from `map.zon` and `info.zon`.

### Creating a zone from a line **[V]**

1. The name and the key are upper-cased in place (`a`–`z` only) and cut to 7 characters.
2. Corners are sorted per axis and truncated to integers.
3. Type < 0: ignored. Type 0 or 1: a navigation zone is written at index = count, with its type and
   level; it gets its zone info (below); count + 1. Type 2: ignored. Type 3: a map zone at index =
   map count, type 3; map count + 1. Type > 3: ignored.
4. No capacity check: a 381st navigation zone or a 40th map zone overwrites the next table in memory
   **(original behaviour: overflows)**. Reject such lines.

**Zone info assignment**: the zones 0 … count − 1 are searched in order for one with the **same
8-byte name** (all 8 bytes compared, including the zero padding); the first match's info record is
shared. Else the zone takes the next record (info count + 1). Map zones have no zone info.

### Which navigation zone contains a point **[V]**

Used for zone infos, the on-screen place name, the map's place names and police reports:

1. Result = zone 0; best size = (max x − min x) + (max y − min y) of zone 0 (= 12 000).
2. For each navigation zone 1 … count − 1 in file order:
   - if a "only type-0 zones" option is on, a zone whose type is not 0 is skipped;
   - the point must be inside the box on **all three axes**, inclusive (point ≥ min and ≤ max,
     comparing the point's float with the integer converted to float);
   - size = (max x − min x) + (max y − min y) (unsigned integer; z is ignored for the size);
   - if size < best size (**strictly**), this zone becomes the result and its size the best.
3. Return the result.

So **the zone with the smallest half-perimeter wins**; on equal size the **earlier** zone in the file
wins; a point outside every zone (or in no zone smaller than the whole map) gets zone 0. A point
whose z is outside a zone's z range is not in it, even if x and y are.

**Zone info of a point** = the info record of that zone.

### Which level contains a point **[V]**

Map zones 1 … count − 1 in order: the **first** whose box contains the point (inclusive, three axes)
gives its level; else map zone 0's level (0). Unlike navigation zones, the first match wins, not the
smallest.

### Zone tests by name **[V]**

- "Is the point in a zone with key *K*": every navigation zone (from 0) whose 8-byte text key equals
  *K* and whose box contains the point → true.
- "Is the point in a zone named *N*": the same comparing the 8-byte name. Scripts use both forms.
- "Index of the zone named *N*": the first navigation zone with that 8-byte name, else −1. The name
  is copied into an 8-byte buffer without a length check **(original behaviour: overflows)** for a
  name over 7 characters.
- Zone and map zone by index: no bounds check.
- **Distance between two zones**: per axis x and y, the gap between the boxes if they do not overlap
  (else 0), as integers; result √(dx² + dy²) in single precision. Used by gang wars.

### Zone display name **[V]**

A zone's display name is the game text entry with the zone's text key ([formats/gxt.md](../formats/gxt.md)).
The on-screen place name (HUD page, phase 4) looks up the navigation zone of the player's position (of
the vehicle when in one; for a ped in an interior, the position of the entrance it came through) every
frame; when the zone changes, and its key differs from the old zone's key, the name is shown for
**250** frames. Zones with the same key (several boxes of one neighbourhood) do not re-show the name.

### Radar colours from gang strength **[V]**

When gang territory changes (gang war code, script commands), every assigned zone info is recoloured:

1. *total* = strength of gang 0 + gang 1 + gang 2 (the other seven gangs are ignored).
2. Colour = Σ (gang colour × strength) ÷ max(*total*, 1) per channel, integer division. Gang colours
   (built into the exe):

   | Gang | r | g | b |
   |---|---|---|---|
   | 0 | 200 | 0 | 200 |
   | 1 | 70 | 200 | 0 |
   | 2 | 255 | 200 | 0 |

3. Alpha = min(3 × *total*, 120); if *total* > 0, at least 55.
4. Radar mode: shown (bit 0 set, bit 1 cleared) if *total* > 0, the recolouring was not called with
   "hide all", and the zone info is in the gang-war system's list of territories **[D]**; else 0.

Scripts can also set one zone's colour and radar mode directly (the alpha is then unchanged).

### Player level and visited squares **[V]**

Every **5000 ms** of game time while the current area is 0 (inside an interior the timer only
restarts), the zone system:

1. Sets the **player level** from the current player's position (vehicle position when in one). The
   level is used by the car generators, trains, shops (prices per city) and others.
2. Stops if the current area is not 0, or a "map is being shown" **[?]** flag is set, or the square
   is already visited.
3. Clamps x and y to −2999 … 2999, column = truncate((x + 3000) ÷ 600), row = truncate((y + 3000) ÷
   600) (double precision), and marks square (column, 9 − row) visited (rows stored from the north);
   visited count + 1.

The first check runs 5000 ms after the start (the timer starts at "now − 5000", so the first call
after start-up can already run). The visited test itself uses the **unclamped** position: at
x or y ≥ 3000 it reads outside the table **(original bug)**; treat such points as visited.

The visited squares are the "map fog" of the pause map and are saved (save page).

## Interactions

- [formats/world-config.md](../formats/world-config.md), [formats/ipl.md](../formats/ipl.md): zone
  lines.
- [formats/gxt.md](../formats/gxt.md): display names.
- [peds/population.md](../peds/population.md): the zone info of the player's position (re-read only
  while the player's z < 950, i.e. not in a high interior) gives the population type and gang
  densities.
- Gang wars, the radar, the HUD place name, scripts, car generators, trains: users of zones and
  levels (their pages).
- [world.md](world.md): the current area.

## Fidelity notes

- Overlapping navigation zones: **smallest half-perimeter** wins, ties to the earlier line; z counts
  for containment but not for size.
- Overlapping map zones: **first** match wins.
- Zone infos are shared by **name**, not by key.
- Zone boxes are whole metres (truncated), compared inclusive.
- Only the first three gangs colour the radar.
- The level is updated only every 5 seconds and never inside interiors.

## Open questions

- The meaning of radar-mode bit 1, the no-cops bit and the race bits of the zone info.
- The flag that stops the visited-square update (set while the map is shown?).
