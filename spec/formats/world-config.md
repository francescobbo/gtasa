# World configuration files

## Purpose

These text files in `data\` tune the world as a whole rather than single models: the colours of the
sky, light and fog for each hour and weather (`timecyc.dat`), how many pedestrians and cars live in
each kind of zone at each time (`popcycle.dat`), the water surface of the whole map (`water.dat`),
the named areas of the map (`map.zon`, `info.zon`) and the physical properties of dynamic objects
(`object.dat`). This page describes how each file is **parsed and stored**: every column, its
conversion on load, defaults and capacities. What the game then does with the values is described
on the page of the system that uses them (linked in each section).

Smaller files (`plants.dat`, `procobj.dat`, `polydensity.dat`, `furnitur.dat`, `gridref.dat`,
`fonts.dat`, `ar_stats.dat`, `statdisp.dat`) are on [config-misc.md](config-misc.md). The main data
list `gta.dat` is on [data-lists.md](data-lists.md).

## Concepts

- **Line reader**: all files on this page are read line by line through the same reader (below).
  A column separator is any run of spaces, tabs, other control characters **or commas**.
- **Slot table**: `timecyc.dat` and `popcycle.dat` have no keys. The loader reads a fixed number of
  data lines in a fixed order and puts line *n* into a fixed slot. The file must have exactly that
  many data lines, in that order.
- **Truncation**: "truncate" on this page means conversion of a float to an integer **toward
  zero** (−2.7 → −2). "Round" means: add 0.5, then truncate (correct for non-negative values only).
  "Byte" means the low 8 bits of the integer are kept (300 → 44, −1 → 255).
- **Stale value**: the loaders keep the parsed numbers in variables that are not reset between
  lines. If a line has fewer values than the loader asks for, the missing ones **keep the value of
  the previous line** (and are undefined before the first line). Several files of the game depend
  on this by accident; it is noted where it matters.

## Data: the common line reader **[V]**

Every loader on this page gets its lines like this:

1. Read one line of at most **511 characters** (C `fgets` with a 512-byte buffer; a longer line
   is split and its rest is read as the next line).
2. Replace every byte below 32 (tab, CR, LF, …) and every comma with a space.
3. Skip the leading spaces. The result is "the line". An empty result is an empty line.

The files are opened in binary mode, so a CR before the LF becomes a trailing space. What counts
as a comment differs per file and is given in each section. Numbers are parsed like C `sscanf`
(`%d`, `%f`): a field that is not a number stops the parse of the rest of the line.

## timecyc.dat: time cycle **[V]**

Read once at start-up from `DATA\TIMECYC.DAT`. Consumer: the time cycle and weather renderer
(`render/timecycle.md`, phase 5).

### Layout

Lines whose first character (after the leading spaces) is `/`, and empty lines, are skipped. The
loader then reads exactly **23 × 8 = 184** data lines: 23 blocks of 8 lines. The block is the
**weather slot**, the line in the block is the **hour slot**.

Weather slots, in file order (names from the file's own comments) **[O]**:

| Slot | Name | Slot | Name | Slot | Name |
|---|---|---|---|---|---|
| 0 | EXTRASUNNY_LA | 8 | RAINY_SF | 16 | RAINY_COUNTRYSIDE |
| 1 | SUNNY_LA | 9 | FOGGY_SF | 17 | EXTRASUNNY_DESERT |
| 2 | EXTRASUNNY_SMOG_LA | 10 | SUNNY_VEGAS | 18 | SUNNY_DESERT |
| 3 | SUNNY_SMOG_LA | 11 | EXTRASUNNY_VEGAS | 19 | SANDSTORM_DESERT |
| 4 | CLOUDY_LA | 12 | CLOUDY_VEGAS | 20 | UNDERWATER |
| 5 | SUNNY_SF | 13 | EXTRASUNNY_COUNTRYSIDE | 21 | EXTRACOLOURS_1 |
| 6 | EXTRASUNNY_SF | 14 | SUNNY_COUNTRYSIDE | 22 | EXTRACOLOURS_2 |
| 7 | CLOUDY_SF | 15 | CLOUDY_COUNTRYSIDE | | |

Hour slots: the 8 lines of a block belong to the hours **0, 5, 6, 7, 12, 19, 20, 22** (the
renderer's hour table, which also has a 9th entry, 24, to wrap back to slot 0). **[V]**

### Columns

Each data line has up to 52 values. The loader stores each value as a small integer per (hour slot,
weather slot). "int" columns are parsed as integers, "float" columns as floats. Names are the
column labels of the file's own header comment where it has one.

| # | Header label | Parsed | Stored as |
|---|---|---|---|
| 1–3 | Amb (R G B) | int | byte |
| 4–6 | Amb_Obj (R G B) | int | byte |
| 7–9 | Dir (R G B) | int | **not stored** (read and discarded) |
| 10–12 | Sky top (R G B) | int | byte |
| 13–15 | Sky bot (R G B) | int | byte |
| 16–18 | SunCore (R G B) | int | byte |
| 19–21 | SunCorona (R G B) | int | byte |
| 22 | SunSz | float | byte, round(value × 10): tenths |
| 23 | SprSz | float | byte, round(value × 10): tenths |
| 24 | SprBght | float | byte, round(value × 10): tenths |
| 25 | Shdw | int | byte |
| 26 | LightShd | int | byte |
| 27 | PoleShd | int | byte |
| 28 | FarClp | float | signed 16-bit, truncate(value) |
| 29 | FogSt | float | signed 16-bit, truncate(value) (negative values occur) |
| 30 | LightOnGround | float | byte, round(value × 10): tenths |
| 31–33 | LowCloudsRGB | int | byte |
| 34–36 | BottomCloudRGB | int | byte |
| 37–40 | WaterRGBA | float | byte, truncate(value) |
| 41 | Alpha1 | float | byte, truncate(value × 2) |
| 42–44 | RGB1 | float | byte, truncate(value) |
| 45 | Alpha2 | float | byte, truncate(value × 2) |
| 46–48 | RGB2 | float | byte, truncate(value) |
| 49 | CloudAlpha | float | byte, truncate(value) |
| 50 | (no label) | int | byte |
| 51 | (no label) | int | byte |
| 52 | (no label) | float | byte, (byte(truncate(value)) × 100) |

Notes on the conversions:

- The "tenths" columns (22, 23, 24, 30) hold value × 10 as an integer; the renderer divides by 10
  when it uses them. The sun size column (22) is read back by the renderer as a **signed** byte, so
  a sun size above 12.7 would turn negative. The file's largest value is 8.4. **[V]** **[O]**
- Columns 41 and 45 are doubled and stored in a byte. The game's `timecyc.dat` has **255** in both
  columns of every line; 255 × 2 = 510 keeps only its low byte, **254**. (original behaviour: the
  doubling is meant for files with alpha in 0–127, such as the unused `timecycp.dat`, which has 127)
- Column 52 is truncated to an integer, cut to a byte, multiplied by 100 and cut to a byte again:
  1.0 → 100, 0.0 → 0, 2.0 → 200, 3.0 → 44. The renderer divides it by 100.
- After the loop the loader also sets the renderer's fixed light direction to the normalised vector
  (cos(−135°)·cos(45°), sin(−135°)·cos(45°), sin(45°)) = (−0.5, −0.5, 0.7071), and resets two
  timecycle state values to 0 (renderer page).

### Lines with missing values (stale values)

Each line is parsed with one 52-value pattern. Missing values keep their **stale** value:

- **The game's `timecyc.dat` has only 51 values per line** (it lacks column 52). Column 52 is
  therefore never read: every slot gets whatever value the parser variable held before the loader
  ran. **(original bug)** The stored result in the original is not known; see *Open questions*.
  **[?]** **[O]**
- One line (block 16 RAINY_COUNTRYSIDE, hour slot 6 = 20:00) has only **49** values: its first
  group reads `255` instead of three numbers, so its values shift by two (ambient = 255, 167, 198;
  object ambient = 223, 255, 255; and so on). The shifted token for column 20 is `2.00`: the
  integer conversion reads 2 and the next integer column (21) fails on `.00`, which **stops the
  parse**. Columns 1–20 come from the shifted tokens; **every column from 21 to 52 keeps the value
  of the previous line** (19:00 of the same weather): sun size, sprite sizes, shadows, far clip,
  fog start, clouds, water colour and alpha are those of 19:00. A faithful engine parses the file
  the same way. **(original data bug)** **[V]** (checked against the original's code) **[O]**

### timecycp.dat

`data\timecycp.dat` (same layout, 52 values per line, alpha columns 127, column 52 = 1.00 or 0.00)
is **never opened** by this executable: no code refers to its name. **[V]** **[O]**

## popcycle.dat: population cycle **[V]**

Read once at start-up from `DATA\POPCYCLE.DAT`. Consumer: ped and car population
(`peds/population.md`, phase 3).

### Layout

Lines starting with `/`, and empty lines, are skipped. The loader reads exactly
**20 × 2 × 12 = 480** data lines, nested in this order:

1. **Zone type** (20, outermost), in file order **[O]**: BUSINESS, DESERT, ENTERTAINMENT, COUNTRYSIDE,
   RESIDENTIAL_RICH, RESIDENTIAL_AVERAGE, RESIDENTIAL_POOR, GANGLAND, BEACH, SHOPPING, PARK,
   INDUSTRY, ENTERTAINMENT_BUSY, SHOPPING_BUSY, SHOPPING_POSH, RESIDENTIAL_RICH_SECLUDED, AIRPORT,
   GOLF_CLUB, OUT_OF_TOWN_FACTORY, AIRPORT_RUNWAY.
2. **Day type** (2): weekday first, then weekend.
3. **Time slot** (12, innermost): the file's comments label them midnight, 2am, 4am … 10pm, i.e.
   one slot per 2 hours. **[O]** (how the population code picks the slot: population page.)

Each data line has **24 integers** (anything after them, such as a trailing `// Midnight`, is
ignored). Labels from the file's header:

| # | Label | Stored as |
|---|---|---|
| 1 | #Peds: maximum number of peds | byte |
| 2 | #Cars: maximum number of cars | byte |
| 3 | Dealers (percent) | byte |
| 4 | Gang (percent) | byte |
| 5 | Cops (percent) | byte |
| 6 | Other (percent) | byte |
| 7–24 | 18 ped-group percentages: Workers, Business, Clubbers, Farmers, BeachFolk, Parkfolk, Casual_Rich, Casual_Average, Casual_Poor, Prozzies, Criminals, Golfers, Servants, Aircrew, Entertainers, Out-of-town factory, Desertfolk, Aircrew_runway | bytes, normalised (below) |

Values 1–6 are stored unchanged. (The file comment says columns 3–6 "do not add up to anything".)

### Normalising the 18 group percentages

For each line, after storing the 18 values as bytes:

1. *sum* = the sum of the 18 bytes (integer).
2. *scale* = 100 ÷ *sum*, in double precision.
3. Each value becomes byte(truncate(value × *scale*)).
4. *total* = the sum of the 18 new values. Find the **largest** new value; on a tie the **last**
   one in column order wins.
5. Add (100 − *total*) to that value (as a byte).

The result always sums to 100 (for *sum* > 0). The file comment promises a warning when the sum is
not 100; this build prints none. 439 of the 480 lines already sum to 100; the others sum to 80–180.
**[O]**

Example: a line has Workers 15 and Desertfolk 100, all others 0 (*sum* 115). *scale* = 0.869565…;
Workers → truncate(13.04) = 13, Desertfolk → truncate(86.96) = 86; *total* = 99; Desertfolk is the
largest and becomes 87.

If all 18 values are 0, the division is by zero **(original bug)**. The original does not crash
(floating-point exceptions are masked): every scaled value becomes 0, the total is 0, and the tie
rule gives all 100 to the **last** group. No line of the game does this.

After loading, the population cycle's current-zone state is reset (current zone info cleared, a
"last zone" value set to −1). **[V]**

## water.dat: water surface **[V]**

Consumer: water level queries and water rendering (`world/water.md`, `render/water.md`, phases 2
and 5). The textures named there (`waterclear256`, `seabd32`, `waterwake` from the `particle`
dictionary) are loaded at the end of the same step.

### Which file

The loader opens `DATA\water.dat` when the world's **water file index** is 0 and `DATA\water1.dat`
when it is 1. The index starts at 0. It is stored in and restored from saved games. The setter that
would change it and reload the water is **never called** in this build, so in practice the game
uses `water.dat` only. **[V]** If the file cannot be opened, the original reads from no file and
**crashes** **(original bug)**. (Its retry loop tests for a negative file handle, which the open
function never returns, so it never retries.) If the index is neither 0 nor 1, the file name is
undefined **(original bug)**.

`water1.dat` (an older, smaller water set: 261 quads, 6 triangles, no flag column) is described by
the same layout. **[O]**

### Lines

A line is skipped if it is empty or its first character is `;`, `*` or `p` (the files start with
the word `processed`). Every other line is a **quad** or a **triangle**:

- A **vertex** is 7 numbers: `X Y Z FlowX FlowY WaveA WaveB` (all parsed as floats).
- A quad line is 4 vertices (28 numbers) and an optional integer **flags** value (29 numbers).
- A triangle line is 3 vertices (21 numbers) and an optional flags value (22 numbers).

The loader first tries to read 29 numbers; if it got exactly 29, it is a quad with flags. Else it
tries 28; if it got exactly 28, it is a quad and flags = **1**. Else the line is a triangle, read
with a 22-number pattern without checking the count; flags is 1 if missing. **[V]**

Counts in the game's files **[O]**: `water.dat` 301 quads and 6 triangles, all with flags
(1 × 284, 3 × 21, 0 × 2); `water1.dat` 261 quads and 6 triangles, no flags.

### Vertex conversion

| Value | Stored as |
|---|---|
| X, Y | integer world units, truncate(value) (16-bit) |
| Z | float, unchanged (height of the water surface) |
| FlowX, FlowY | signed byte, truncate(value × 64): the flow in 1/64 units. The water code later reads them back as value ÷ 64. Values outside about −2 … +1.98 wrap. |
| WaveA, WaveB | floats, unchanged: two wave amplitude factors (how the wave generator uses them: water page) |

Then, for each vertex in file order:

1. **Map edge clamp.** If X ≤ −3000, set X = −3000; if X ≥ 3000, set X = 3000; the same for Y. A
   vertex that is clamped on any side also gets Z = 0, flow (0, 0), WaveA = 1, WaveB = 0.
2. **Sharing.** If an existing vertex has the same X, Y (integers) and exactly the same Z (float),
   the polygon uses that vertex. Its flow and wave values stay those of the **first** vertex.
3. Otherwise a new vertex is added.

### Polygons

- A polygon whose vertices (after truncation, before the clamp) all have the same X, or all have
  the same Y, is dropped; its vertices are not added. **[V]**
- The loader expects **axis-aligned rectangles** for quads: it takes the vertices with the lowest Y
  (the first two found) as the "near edge" sorted by X, and the other two as the "far edge" sorted
  by X. A triangle has two vertices with the same Y: those are sorted by X and the third vertex is
  the apex. The water level code relies on this order. **[V]**
- **Flags** (the low byte of the flags value):

  | Bit | Meaning when set |
  |---|---|
  | 0 (value 1) | The polygon is drawn. When clear, the water is invisible but still exists for the level queries. |
  | 1 (value 2) | Limited depth: a level query from a point more than 6 units below the surface finds no water here. |

  (Meaning from the users of the flags: **[D]**.) The loader keeps only these two bits; the other
  bits of the line's flags value are ignored. **[V]**
- A quad whose vertices are not a rectangle aligned to the axes (for example three vertices with
  the minimum Y) makes the original's corner sorting write past its small work lists
  **(original bug)**; the shipped files have none. Treat such a quad as invalid.
- After the file, every polygon is entered into a grid of 12 × 12 blocks of 500 × 500 units that
  covers −3000 … +3000 on X and Y (water page).

### Capacities **[V]** (from the sizes the original clears and reserves; no bounds check exists)

| Item | Capacity |
|---|---|
| Vertices | 1021 |
| Quads | 301 |
| Triangles | 6 |

There is **no bounds check**. `water.dat` fills all three tables exactly (1021 distinct vertices
under the sharing rule above). **[O]** An engine that wants to accept mods should raise the limits.

## map.zon and info.zon: zones **[V]**

Both files are ordinary text placement (IPL) files that contain only a `zone` section. They are
loaded through `gta.dat` (`IPL DATA\MAP.ZON` first, then `IPL DATA\INFO.ZON`) before the other IPL
files. Section framing (`zone` … `end`, comments): [ipl.md](ipl.md). Consumer: zones and the map
(`world/zones.md`, phase 2).

### Zone line

Ten fields, separated by commas:

| # | Field | Parsed | Stored as |
|---|---|---|---|
| 1 | Name | word | upper-cased (`a`–`z` only), first **7** characters |
| 2 | Type | int | selects the table (below) |
| 3–5 | Corner 1: X, Y, Z | float | 16-bit integer, truncate |
| 6–8 | Corner 2: X, Y, Z | float | 16-bit integer, truncate |
| 9 | Level | int | byte |
| 10 | Text label | word | upper-cased, first **7** characters (the key of the zone's display name in the game text) |

A line with fewer than 10 fields is ignored.

1. The corners are **sorted per axis** first: if corner 2's X is smaller than corner 1's X, the two
   X values are swapped; the same for Y and for Z. The stored box is always (min, max).
2. Type < 0: ignored. Type 0 or 1: a **navigation zone** (`info.zon`, 378 lines, all type 0).
   Type 2: ignored. Type 3: a **map zone** (`map.zon`, 6 lines). Type > 3: ignored. **[O]**

### Navigation zones

- Zone 0 always exists: name and label `SAN_AND`, box (−3000, −3000, −2000) … (3000, 3000, 2000),
  type 0, level 0. File zones are added from index 1 in file order.
- Capacity **380** zones including zone 0, with **no bounds check**. **[V]**
- Each navigation zone is linked to a **zone info** record (per-area state such as gang and dealer
  strength, owned by the zones page). The loader searches the zones already added (index 0 up), and
  if one has the **same 8-byte name**, the new zone shares that zone's record (first match). Else it
  gets the next new record (numbered from 1; record 0 belongs to zone 0). Capacity 380 records.
  `info.zon` has 377 distinct names. **[O]**

### Map zones

- Zone 0 always exists: name and label `THEMAP`, the same whole-map box, level 0. File zones are
  added from index 1. Capacity **39** including zone 0, no bounds check. **[V]**
- The level field of `map.zon` gives the city of the area: 1 Los Santos (`LA01`, `LA02`),
  2 San Fierro (`SF01`–`SF03`), 3 Las Venturas (`Vegas`) (city names inferred from the zone
  names); outside every box the level is zone 0's, 0 (none of the three cities). **[O]** (lookup
  rule: zones page)

## object.dat: dynamic object properties **[V]**

Consumer: dynamic objects and their physics, damage and breaking (`physics/objects.md`, phase 3).

### When it is loaded

While `gta.dat` is processed, at the **first `IPL` line** (that is, after all IDE files), the game
loads `DATA\OBJECT.DAT` once. Every model needs to exist already because entries are matched to
models by name.

### Built-in entries

The table of object property records starts with 5 built-in records (indices 0–4). Record 0, the
default:

| Property | Value |
|---|---|
| Mass, turn mass | 99999.0 |
| Air resistance | 0.99 |
| Elasticity | 0.1 |
| Buoyancy | 1599.9841 |
| Uproot limit | 0.0 |
| Collision damage multiplier | 1.0 |
| Collision damage effect, special collision response, causes explosion, FX type | 0 |
| Camera avoid | **2** |
| FX offset, FX system, breakable fields | 0 / none |

Records 1–4 are copies of record 0 with these changes:

| Record | Special collision response | Camera avoid |
|---|---|---|
| 1 | 0 | 0 |
| 2 | 4 (fence part) | 2 |
| 3 | 4 (fence part) | 0 |
| 4 | 5 (grenade) | 2 |

Models that get no entry keep "no object properties" (the object code treats them by its own
default rules).

### Lines

- Empty lines and lines starting with `;` are skipped.
- A line starting with `*` **ends the file**. The game's file has a section header
  `*********melee weapons*************` near its end: the entry after it (`flowera`) is **never
  loaded**. **(original data bug)** **[O]**
- A line starting with `#` is **not** a comment: it is parsed as an entry named `#`, which matches
  no model and is dropped. (The game's file has one such line.)

Each entry line has up to 24 fields (letters are the file header's):

| # | Field | Parsed | Unit / meaning |
|---|---|---|---|
| 1 | A: Name | word | model name (from the IDE files) |
| 2 | B: Mass | float | kg |
| 3 | C: Turn mass | float | moment of inertia |
| 4 | D: Air resistance | float | 0 = total resistance … 1 = none |
| 5 | E: Elasticity | float | 0 = no bounce … 1 = full bounce |
| 6 | F: Percent submerged | float | percent; converted to buoyancy (below), not stored |
| 7 | G: Uproot limit | float | force needed to uproot |
| 8 | H: Collision damage multiplier | float | |
| 9 | I: Collision damage effect | int | byte: 0 none, 1 change model, 20 smash completely, 21 change then smash, 200 breakable, 202 breakable then removed |
| 10 | J: Special collision response | int | byte: 0 none, 1 lamppost, 2 small box, 3 big box, 4 fence part, 5 grenade, 6 swing door, 7 lock door, 8 hanging, 9 pool ball |
| 11 | K: Camera avoid | int | byte: 0 no, non-zero yes |
| 12 | L: Causes explosion | int | byte: non-zero = explodes |
| 13 | FX type | int | byte: 0 none, 1 play when hit, 2 play when destroyed, 3 both |
| 14–16 | FX offset X, Y, Z | float | from the object's pivot; X = −999.0 means "at the collision point" |
| 17 | FX name | word | effect system name; used only if FX type > 0 |
| 18 | B-SM: Smash multiplier | float | |
| 19–21 | B-VX, B-VY, B-VZ: Break velocity | float | velocity of the broken parts |
| 22 | B-VR: Break velocity random | float | |
| 23 | B-GUN: Gun break mode | int | 0 not by gun, 1 breakable, 2 smashable |
| 24 | B_SPK: Sparks on impact | int | 0 no, 1 yes |

(The value lists come from the file's header comment. **[O]**)

The game's file has 757 entries with 17 fields (no breakable info) and 235 with 24. **[O]**

### Building an entry

For each entry line:

1. Clear a new record to all zero, then parse the line into it.
2. Integer fields 9–13 are kept in bytes.
3. If FX type > 0, look up the effect system with the FX name (none if not found).
4. **Buoyancy** = mass × 0.008 × (100 ÷ percent submerged). The division and products are done in
   double precision (0.008 is the single-precision value 0.00800000038 widened); the result is
   stored as a float. Example: mass 20, 50 % submerged → 0.32. A percent of 0 gives infinity (and "not a number" if the
mass is also 0).
5. Find the model by name. If there is none, the line is dropped.
6. **Default shortcut**: if mass, collision damage multiplier and collision damage effect equal
   record 0's (99999.0, 1.0, 0), and the special collision response is 0 or 4, the model gets a
   built-in record and **all its other fields are ignored**:

   | Special response | Camera avoid 0 | Camera avoid ≠ 0 |
   |---|---|---|
   | 0 | record 1 | record 0 |
   | 4 | record 3 | record 2 |

   **(original behaviour)** E.g. an entry with mass 99999 but elasticity 0.5 still gets
   elasticity 0.1.
7. Else search records 0 up to the last one for an exact duplicate: every stored field equal (floats
   compared exactly; the FX system compared by identity; sparks compared on its low byte only). If
   found, the model uses it.
8. Else the record is kept as the next new record and the model uses it.

Capacity: **160** records including the 5 built-in ones, with **no bounds check**. **[V]** The
game's file needs at most 159. **[O]**

### Missing fields (stale values)

Fields 2–5, 7–8, 14–16 and 18–24 are parsed straight into the cleared record: when missing they
are **0**. Fields 6 (percent submerged), 9–13 (the integers) and 17 (FX name) are parsed into
reused variables: **when missing they keep the previous line's value.** **(original behaviour)** In
the game's file two entries (`JUD_LAN`, `spraydoor_LAw2`) have only 13 fields, so their FX name is
the previous line's. Both take the default-object shortcut (mass 99999, multiplier 1.0, effect 0,
special 4), so this has no effect in the shipped game; it matters for mods. **[O]**

## Interactions

- [data-lists.md](data-lists.md): `gta.dat` lists `MAP.ZON`/`INFO.ZON` as IPL files; the first IPL
  line triggers `OBJECT.DAT`.
- [ipl.md](ipl.md): section framing of the zone files.
- [ide.md](ide.md): model names used by `object.dat`.
- `render/timecycle.md` (phase 5): uses the time cycle tables, the hour table and the light
  direction.
- `peds/population.md` (phase 3): uses the population cycle tables.
- `world/water.md`, `render/water.md`: water polygons, flags, flow and waves.
- `world/zones.md`: zone tables, levels, zone info records; the save game stores the water file
  index and zone state.
- `physics/objects.md` (phase 3): object property records.
- [config-misc.md](config-misc.md): the other small configuration files.

## Fidelity notes

- Commas are separators everywhere on this page. `0.0,0.0` is two values.
- The time cycle and population files have no keys: one missing or extra line shifts every later
  slot. The game's own `timecyc.dat` has a line with two missing values; reproduce the shift and
  the early stop at the float text `2.00` in an integer column. If
  either file ends before all its lines are read, the original crashes (it parses a missing line).
- Alpha columns 41 and 45 of `timecyc.dat` end up as 254, not 255.
- The original does the timecyc rounding (value × 10 + 0.5) and the popcycle scale (100 ÷ sum) on
  the x87 unit, with double constants, in whatever precision mode the FPU is in at load time. A
  value exactly on a rounding border could differ by 1 from plain double arithmetic. No such
  value was found in the shipped files. **[?]** (precision mode at load time not traced)
- The water loader keeps the **first** vertex's flow and waves when two polygons share a corner
  with the same height, and clamps the map edge to height 0.
- A water quad that is not an axis-aligned rectangle is accepted but its corners are misordered.
- Zone boxes are stored as integers: a zone edge at 476.093 is at 476. Corners are sorted, so a
  zone line may list its corners in any order.
- The `object.dat` shortcut (step 6) and the `*` end marker both silently drop data from the file.
- The default object record has camera-avoid **2**, file entries use 1 for "yes".

## Open questions

- `timecyc.dat` column 52: the game's file has no such column, so the stored value comes from
  whatever the parser variable held before loading. Its value in the running original (and so the
  value the renderer divides by 100) is not known. Measure it in the running game.
- Whether loading a saved game with water file index 1 reloads the water from `water1.dat`: the
  order of "restore index" and "load water" during a save load has not been traced.
- Exact capacities of the map-zone table and zone-info table are inferred from the clear loops and
  the memory layout, not from a bounds check (there is none).
