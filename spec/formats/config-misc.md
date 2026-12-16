# Small configuration files

## Purpose

This page describes the small text files in `DATA\` that tune single subsystems: grass and
small plants on the ground (`PLANTS.DAT`), procedurally placed objects such as rocks and bushes
(`PROCOBJ.DAT`), furniture for generated interiors (`FURNITUR.DAT`), glyph widths of the two
fonts (`FONTS.DAT`), stat-triggered help messages (`STATDISP.DAT`), stat tuning values
(`AR_STATS.DAT`) and a map grid table (`GRIDREF.DAT`). It also lists the files in `DATA\` that the
engine never reads. This page is the parsing layer only: what each column is and how it is
converted on load. The behaviour that uses the values is on the pages of the consumers.

## Concepts

- **The common line reader.** Most text files of the game, and every file on this page, are read
  one line at a time by the same routine **[V]** (`PLANTS.DAT` then splits the line with its own
  tokeniser):
  1. Read one line with a buffer of **512 bytes** (C `fgets` semantics: at most 511 bytes; a longer
     line is returned in pieces, and each piece is treated as a line).
  2. Replace every byte below 32 (this includes TAB, CR and LF) and every comma `,` with a space.
  3. Skip leading bytes that are spaces (or lower than 32). The rest is "the line".

  So commas and tabs separate fields like spaces, and CR/LF line ends do not matter, whether the
  file is opened in text or binary mode. Unless a section below says otherwise, a line is
  ignored when, after step 3, it is empty or starts with `#`. The data lists
  ([data-lists.md](data-lists.md)) are read with the same reader.
- **Field reading.** Fields are read with C `sscanf` conversions: `%d` (decimal integer, stops at
  the first non-digit), `%f` (decimal float), `%s` (a word up to the next whitespace). A missing
  field leaves the target at whatever value it had before; extra fields are ignored.
- **Model names** are matched against the model definitions from the IDE files (see
  [ide.md](ide.md)) case-insensitively. **Surface names** are the names of the surface types
  of the collision system (179 types, numbered 0–178; see [surface-data.md](surface-data.md)).
  They are compared exactly (case-sensitive). An unknown name gives surface type 0, which is also
  the number of the first type, `DEFAULT`.

## Data

### PLANTS.DAT: ground cover per surface type **[V]** (column meanings **[O]**)

Location: `DATA\PLANTS.DAT`, opened in text mode. One line per (surface type, plant cover
definition). Fields are separated by spaces; after the common line reader this also means tabs,
commas and any other byte below 32. 18 columns, all required:

| Col | Name (from the file's own header) | Read as | Stored as | Default |
|---|---|---|---|---|
| 1 | Surface name | word | surface type (see below) | – |
| 2 | PCDid: plant cover definition 0–2 | integer | 16-bit unsigned; values above 2 become **0** | – |
| 3 | SlotID: plant slot (geometry set and big texture) | integer | 16-bit, **per surface type** (not per definition) | 0 |
| 4 | ModelID: sub-model 0–3 | integer | 16-bit unsigned | **65535** (no model) |
| 5 | UVoff: texture strip 0–15 | integer | 16-bit unsigned | 0 |
| 6, 7, 8 | R, G, B | integer | 8-bit each | 255, 255, 255 |
| 9 | I: colour intensity | integer | 8-bit | 255 |
| 10 | VarI: intensity variation | integer | 8-bit | 0 |
| 11 | A: alpha | integer | 8-bit | 255 |
| 12 | SclXY: size scale in x and y | float | 32-bit float | 1.0 |
| 13 | SclZ: height scale | float | float | 1.0 |
| 14 | SclVarXY: x/y scale variation | float | float | 0.0 |
| 15 | SclVarZ: height scale variation | float | float | 0.0 |
| 16 | WBendScl: wind bending scale (may be negative) | float | float | 0.0 |
| 17 | WBendVar: wind bending variation | float | float | 0.0 |
| 18 | Density: plants per square metre | float | float | 0.0 |

Integers are converted with C `atoi` and cut to the stored width (an 8-bit field keeps the low
8 bits). Floats are converted with `atof` (double) and rounded to single precision.

The engine keeps a table of up to **57 surface records**. Each surface record holds a slot ID and
**3** plant cover definitions (PCDid 0, 1, 2). Every definition starts with the defaults in the
last column of the table, so a definition that no line names keeps ModelID 65535 (no plants of
that definition). A second, separate table maps each surface type to its surface record.

The column meanings come from the header comment of the game's own `PLANTS.DAT`, which also
gives the intended formulas (final intensity = I + VarI × random 0..1; final scale = Scl +
SclVar × random 0..1; bend = (1 + WBendVar × random −1..1) × wind × WBendScl). Those formulas
are the consumer's behaviour and are confirmed on the grass rendering page (phase 5).

### PROCOBJ.DAT: procedural objects per surface type **[V]**

Location: `DATA\PROCOBJ.DAT`. One line per (surface type, object model). 14 columns, read in
this order:

| Col | Name (file header) | Read as | Conversion on load |
|---|---|---|---|
| 1 | Surface type | word | surface type number, stored as 8 bits |
| 2 | Object name | word | model ID (see *Loading*) |
| 3 | SPACING | float | stored; also stored as 1 / SPACING² (single precision) |
| 4 | MINDIST | float | clamped to at most **80.0**, then stored **squared** |
| 5 | MINROT | integer, degrees | MINROT / 180 × π, computed in double, stored as float |
| 6 | MAXROT | integer, degrees | as MINROT |
| 7 | MINSCL | float | stored |
| 8 | MAXSCL | float | stored |
| 9 | MINSCLZ | float | stored |
| 10 | MAXSCLZ | float | stored |
| 11 | ZOFFMIN | float | stored |
| 12 | ZOFFMAX | float | stored |
| 13 | ALIGN | integer | low 8 bits stored; non-zero = align to the surface normal (file label) |
| 14 | USEGRID | integer | low 8 bits converted to a float and stored; see below |

The π used is the single-precision π widened to double: **3.1415927410125732**.

Capacity: **128** lines. Units: metres for SPACING, MINDIST and the Z offsets; the scales are
factors.

**USEGRID, as the engine uses it:** a value of **0** selects placement on a regular grid (points
at whole multiples of SPACING in world x and y, kept if they fall inside the ground triangle);
any other value selects random placement (driven by the random number generator).
This is the opposite of what the file's header comment suggests. Every line of the shipped file
has 0, so the shipped game places all procedural objects on the grid. **[V]** (grid vs random
read from the branch structure only; the full placement algorithm is on the procedural objects
page, phase 5.)

**MINDIST, as the engine uses it:** a ground triangle whose centre is **closer** to the camera
than MINDIST gets no objects. This matches the file's label ("no objects created closer than
this"), not a maximum distance.

### FURNITUR.DAT: interior furniture **[V]**

Location: `DATA\FURNITUR.DAT`. A line-oriented file with three kinds of lines, chosen by the
first word:

| First word | Fields after it |
|---|---|
| `GROUP:` | group tag |
| `SUBGROUP:` | subgroup tag, A, B, C, D (4 integers), E, F, G (3 integers) |
| `ITEM:` | model name, ID, wealth min, wealth max, max angle (4 integers) |

Lines with any other first word are ignored. The comparison is exact (case-sensitive), including
the colon.

**Group tags** and their group numbers:

| Tag | Group |
|---|---|
| `IT_SHOP` | 0 |
| `IT_OFFICE` | 1 |
| `IT_LOUNGE` | 2 |
| `IT_BEDROOM` | 3 |
| `IT_KITCHEN` | 4 |
| `IT_MISC` | 8 |

Any other tag gives −1. There are 9 group slots (0–8); 5–7 stay empty.

**Subgroup tags** give a subgroup number inside their group. The engine knows exactly these tags
(exact, case-sensitive); any other tag gives −1:

| Group | Tags, in order of number 0, 1, 2, … |
|---|---|
| Shop | `SHOP_UNIT1_L`, `SHOP_UNIT1_R`, `SHOP_UNIT1_M`, `SHOP_UNIT2_L`, `SHOP_UNIT2_R`, `SHOP_UNIT2_M`, `SHOP_UNIT3_L`, `SHOP_UNIT3_R`, `SHOP_UNIT3_M`, `SHOP_UNIT4_L`, `SHOP_UNIT4_R`, `SHOP_UNIT4_M`, `SHOP_CHECKOUTS`, `SHOP_BASKETS`, `SHOP_LIGHTS` (0–14) |
| Office | `OFFICE_DESKS`, `OFFICE_CHAIRS`, `OFFICE_WATERCOOLERS`, `OFFICE_FILINGCABS` (0–3) |
| Lounge | `LOUNGE_SOFAS`, `LOUNGE_CHAIRS`, `LOUNGE_TVSTANDS`, `LOUNGE_TVS`, `LOUNGE_TABLES`, `LOUNGE_LAMPS`, `LOUNGE_HIFI_TABLES`, `LOUNGE_VIDEOS`, `LOUNGE_HIFIS`, `LOUNGE_CONSOLES` (0–9) |
| Bedroom | `BEDROOM_BEDS`, `BEDROOM_TABLES`, `BEDROOM_DRAWERS`, `BEDROOM_WARDROBES` (0–3) |
| Kitchen | `KITCHEN_UNIT_L`, `KITCHEN_UNIT_M`, `KITCHEN_UNIT_R`, `KITCHEN_UNIT_SINKS`, `KITCHEN_UNIT_FRIDGES`, `KITCHEN_UNIT_OVENS`, `KITCHEN_UNIT_WASHERS`, `KITCHEN_UNIT_CORNERS`, `KITCHEN_MICROWAVES`, `KITCHEN_TOASTERS`, `KITCHEN_TVS` (0–10) |
| Misc | `MISC_PLANTS`, `MISC_LIGHTS`, `MISC_RUGS`, `MISC_PLATES`, `MISC_FOOD`, `MISC_MAGAZINES`, `MISC_CLOTHES` (0–6) |

The number does not depend on the current group: the tag alone decides it.

**SUBGROUP fields.** A, B, C, D (labelled min/max width and depth in the file) are read and
**not used**. E (can be placed in front of a window), F (is tall), G (can be stolen) are stored
as 8-bit flags on the subgroup and copied to each item added to it later.

**ITEM fields.**

| Field | Stored as | Meaning |
|---|---|---|
| Model name | model ID, 16-bit | The furniture model. |
| ID | 16-bit signed | An item number; the interior generator can ask a subgroup for the item with a given number. |
| Wealth min, wealth max | 8-bit each | The item is eligible for an interior whose wealth value lies in [min, max], both ends included. |
| Max angle | 8-bit | Stored; used by the interior generator. |

Two more values are computed per item when it is added, from the model's collision bounding box
(the model's collision must be loaded by then):

- If the subgroup's G flag (stealable) is set: width = box max x − box min x, depth = box max y −
  box min y.
- Otherwise: width = box max x + 0.5, depth = box max y + 0.5 (the minimum corner is ignored).
- Each of width and depth is then rounded to a whole number of tiles: take the integer part
  (truncation); add 1 if the fractional part is **≥ 0.019999999552965164** (the float 0.02
  widened to double). The result is stored in 8 bits.

Capacities: **128** subgroups and **256** items in total, over all groups.

### FONTS.DAT: proportional glyph widths **[V]**

Location: `DATA\FONTS.DAT`, opened in binary mode. A section file: a line whose **first word**
is a tag in square brackets starts a section (the rest of that line is ignored), and the section's values are on the **immediately following line(s)**. Those
following lines are read raw: comment and empty lines are not skipped inside a section.

| Tag | Lines that follow | Effect |
|---|---|---|
| `[TOTAL_FONTS]` | 1 line: an integer | Read and ignored. |
| `[FONT_ID]` | 1 line: an integer | Selects the current font (low 8 bits). Starts as font 0. |
| `[PROP]` | **26** lines of 8 integers each | 208 glyph widths of the current font, glyph 0 to 207, in reading order. Anything after the 8th number on a line is ignored. |
| `[UNPROP]` | 1 line: an integer | Width used for every glyph when the font is printed non-proportionally. |
| `[REPLACEMENT_SPACE_CHAR]` | 1 line: an integer | Width stored for glyph 208. |

Every value is stored in **8 bits** (unsigned). The engine has room for **2 fonts**, each with
210 values: widths of glyphs 0–207, the replacement-space value (208) and the unproportional
width (209). Before reading, all 210 values of both fonts are set to **20**.

Units: the width is in 1/32 of a glyph cell of the font texture (the renderer multiplies it by
1/32). Glyph *n* is the character with code *n* + 32 in the font's own character mapping; that
mapping, and how the widths are used, are on the font page (phase 5).

If the file cannot be opened, the loader reports failure and the defaults (all 20) stay.

### STATDISP.DAT: stat-triggered help messages **[V]**

Location: `DATA\STATDISP.DAT`. One line per message:

| Col | Read as | Stored as |
|---|---|---|
| 1 | integer | stat number, 16-bit unsigned |
| 2 | word | stat name: ignored (for the reader of the file only) |
| 3 | word | `lessthan` → condition "at most"; `morethan` → condition "at least"; any other word leaves the condition unchanged (see *Fidelity notes*) |
| 4 | float | threshold value |
| 5 | word | text key in the game text (GXT), at most **7** characters |

Up to **128** messages are read, in file order. Each starts as "not shown".

### AR_STATS.DAT: stat tuning values **[V]**

Location: `DATA\AR_STATS.DAT`. One line per value:

| Col | Read as | Meaning |
|---|---|---|
| 1 | integer | Slot number, 0–59. |
| 2 | word | Name: ignored. |
| 3 | float | The value stored in that slot. |

There are **60** slots of single-precision floats; a slot not named by any line is 0. The game
reads the slots by number; the meaning of each slot (stat increment amounts, intervals, exercise
rates, …) is on the stats page (phase 4). The shipped file fills slots 0–58.

### GRIDREF.DAT: map grid owners **[V]**

Location: `DATA\GRIDREF.DAT`. One line per grid square: a letter and a number written together,
then a word: `A1 NAME`. The letter `A`–`J` and the number 1–10 select the square: index =
(letter − `A`) × 10 + (number − 1), 100 squares. The word (at most 31 characters) is stored in
lower case.

The map is cut into 10 × 10 squares of **600 units**, starting at x = −3000 and y = −3000: the
letter is (x + 3000) / 600 truncated, the number counts from the top, so the number is
10 − truncated((y + 3000) / 600).

The game loads this file at start-up but **no code reads the stored names** (the file is a
development aid naming who owns each part of the map). An implementer can skip it.

### Files in DATA\ that the engine does not read **[O]**

None of these names occurs in the executable, and no code opens them:

| File | Note |
|---|---|
| `POLYDENSITY.DAT` | Binary, 288 020 bytes. Not read. |
| `ANIMVIEWER.DAT` | Development tool data. Not read. |
| `Icons\*` (`bin.ico`, `saicon*.ICN`) | Desktop icons. Not read. |

(`NUMPLATE.DAT`, `TIMECYCP.DAT` and `GTA_QUICK.DAT` are also not named in the executable; they
are listed on [vehicle-config.md](vehicle-config.md), [world-config.md](world-config.md) and
[data-lists.md](data-lists.md).)

The executable also contains code that reads an optional binary `DATA\CAPS.DAT` (four 32-bit
integers, each −1 when the file is missing). The game does not ship this file and nothing calls
that code. **[V]**

## Behaviour

### PLANTS.DAT loading **[V]**

The file is opened from the `DATA` folder. Before reading, every surface record and every plant
definition is reset to the defaults of the table above, and the surface-to-record map is cleared.
Then, for each line from the common line reader:

1. If the line is exactly `;the end`, stop reading (the rest of the file is ignored). The common
   line reader has already turned the line end into a space, so this only matches when
   `;the end` is the **last line with no line end**, as in the shipped file. Anywhere else the
   line is a plain comment (step 2) and reading continues.
2. If the line starts with `;`, skip it (leading blanks are already removed, so an indented `;`
   is a comment too). `#` is **not** a comment character in this file: a `#` line is looked up
   as a surface name and fails the load.
3. Split the line into tokens at spaces (consecutive separators count as one).
4. Token 1: look up the surface type. If the result is surface type 0 (an unknown name, or
   `DEFAULT`), **the load fails**.
   If the surface type has no record yet, take the next free record and map the surface type to
   it. If **57** records are already in use, the load fails.
5. Token 2 picks the definition (values above 2 become 0). Token 3 sets the surface record's
   slot ID. Tokens 4–18 fill the picked definition as in the table.
6. Extra tokens after the 18th are ignored. If the line has **fewer than 18** tokens, the load
   fails.

Lines that name the same surface and PCDid again overwrite the earlier values. The slot ID is per
surface, so the last line of a surface sets it.

When the load fails, the file is left open **(original bug, harmless)** and the rest of the plant
system's start-up is skipped: the game runs with no grass.

An empty line gives no first token at all, and the original then reads the surface name from no
string: it **crashes** **(original bug)**. The shipped file has no empty lines; an implementer
should treat empty lines as comments.

A failure after a record was taken or some fields were stored keeps that partial state. Only an
unknown surface name builds an error message, and that message is never shown.

### PROCOBJ.DAT loading **[V]**

At start-up the manager is reset (no types, all placement nodes free) and the file is read with
the common line reader (comments `#`, empty lines skipped). Each line fills the next type record,
in file order:

1. The surface type is looked up and stored first.
2. The model is looked up by name. If no model has that name, the remaining fields are **not**
   stored, but the record **still counts** as a type (with its old contents and the surface just
   stored). **(original behaviour)** All 95 lines of the shipped file name existing models.
3. Otherwise, the conversions of the table are applied.

There is no capacity check; more than 128 lines would overrun the table **(original bug)**. The
shipped file has 95 lines.

### FURNITUR.DAT loading **[V]**

The 9 groups are emptied, the counts of subgroups and items are set to 0, and the file is read
with the common line reader. A current group and a current subgroup number are kept, both −1 at
the start.

1. `GROUP:` sets the current group to the tag's number.
2. `SUBGROUP:` sets the current subgroup number to the tag's number and adds a new subgroup
   record with that number and the flags E, F, G to the current group. If 128 subgroups exist,
   nothing is added (the current number still changes).
3. `ITEM:` looks up the model. If it does not exist, the line is ignored. Otherwise, for **every**
   subgroup record of the current group whose number equals the current subgroup number, one item
   is added to that record (with the size computed from that record's G flag). An item is not
   added when 256 items exist.

An unknown group tag (−1) makes the following lines write outside the group table **(original
bug)**. The shipped file uses only known tags.

New subgroup records and new items are put at the **front** of their lists, so later code sees
them newest first. Numbers missing from a line keep the values of the previous line. A model
whose collision is not loaded crashes the size computation **(original bug, not triggered)**.
Width and depth are not clamped; a negative result is cut to 8 bits.

The file is loaded when the interior system starts.

### FONTS.DAT loading **[V]**

1. Set all values of both fonts to 20. Current font = 0.
2. Open the file. If it fails, stop with failure.
3. For each line (comments `#` and empty lines skipped at this level), take its first word. If
   it is one of the tags, read the following line(s) as the table says. Other lines are ignored.

The font number from `[FONT_ID]` is not checked against the capacity of 2 **(original bug, not
triggered by the shipped file)**. If the file ends inside a section, the original crashes
**(original bug)**. A value row with fewer than 8 numbers keeps the missing values from the
previous row.

### STATDISP.DAT and AR_STATS.DAT loading **[V]**

Both are read at the start of the stats system, `AR_STATS.DAT` first.

`STATDISP.DAT`: the message count is set to 0, then each line fills the next message. There is no
capacity check while loading **(original bug)**; the check for messages uses at most 128 entries.
The shipped file has 122 messages.

`AR_STATS.DAT`: each line stores its value in the slot named by column 1. The slot number is not
checked. A later line with the same number wins.

### When stat messages are shown **[V]**

The stats system runs this check after many stat changes. The check does nothing while the
player has just left the frontend menu, while stat messages are switched off, or while one of
four other global game states is active (not yet identified here; see the stats page, phase 4). Each message that is not yet
shown is tested in file order:

- condition "at least": shown when stat value ≥ threshold;
- condition "at most": shown when stat value ≤ threshold.

Both tests include equality. A shown message prints its text as a help message and is marked as
shown; it is not tested again. Several messages can be triggered in one check, each with its
own help-message request, in file order. Whether the "shown" flags are saved is described on the
stats page (phase 4).

## Interactions

- **Surface types** (`SURFINFO.DAT`, [surface-data.md](surface-data.md)): `PLANTS.DAT` and
  `PROCOBJ.DAT` name surfaces; the surface data must be loaded first.
- **Model definitions** ([ide.md](ide.md)): `PROCOBJ.DAT` and `FURNITUR.DAT` name models; for
  furniture the collision bounding box must also be known.
- **Grass renderer** (phase 5) reads the plant definitions; **procedural objects** (phase 5)
  read the procobj types when the ground near the camera streams in.
- **Interiors** (phase 4) read the furniture groups.
- **Font renderer** (phase 5) reads the glyph widths.
- **Stats** (phase 4) read the `AR_STATS.DAT` slots and own the stat-message check.

## Fidelity notes

- `PLANTS.DAT` uses `;` for comments and ends at the line `;the end`; the other files use `#`.
- The surface-to-record map of `PLANTS.DAT` has 178 entries (surface types 0–177). A line for the
  last surface type, `RAILTRACK` (178), would write one entry past the map, into the first surface
  record **(original bug, not triggered by the shipped file)**.
- In `PLANTS.DAT`, the slot ID (column 3) belongs to the surface, not to the definition on the
  line.
- `PROCOBJ.DAT` column 4 is a **minimum** distance from the camera, clamped to 80.
- `PROCOBJ.DAT` USEGRID 0 means grid placement, against the file's own description.
- Furniture size: the non-stealable case uses only the box maximum plus 0.5, not the box size.
  The rounding threshold is the float 0.02 compared in double precision.
- Furniture subgroup numbers come from the tag alone; a repeated `SUBGROUP:` line with the same
  tag in the same group makes later items go into **both** records.
- `FONTS.DAT`: section values must be on the very next lines; a comment line between a tag and
  its values is read as the value line. A line with no number leaves the value of the previous
  conversion (the same temporary), so the result is a stale number, not 0.
- `STATDISP.DAT`: an unknown condition word keeps the condition the record had before; records
  start as "at most", so in practice an unknown word means "at most".
- Stat message tests include equality on both sides.

## Open questions

- `PLANTS.DAT`: the exact use of each column by the grass renderer (formulas in the file header
  not yet confirmed against the renderer; phase 5).
- Whether the error text built for an unknown plant surface or an unknown furniture model is ever
  printed (it is formatted into a local buffer and not passed on in the code read so far).
