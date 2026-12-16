# Vehicle configuration files

## Purpose

Four text files in `data\` tell the engine which colours each vehicle can have, which tuning parts
fit which vehicle, which vehicles each kind of street population drives, and what shop items cost:
`carcols.dat`, `carmods.dat`, `cargrp.dat` and `shopping.dat`. A fifth file, `numplate.dat`, is
shipped but never read. This page describes how each file is parsed and what values the parser
produces. What the game then does with the values belongs to later pages; each section names
its consumer.

## Concepts

- **Model name**: a vehicle or part is named in these files by its model name from the IDE files
  (see [ide.md](ide.md)). The lookup is case-insensitive (by a hash of the upper-cased name) and
  searches all model types, not only vehicles.
- **Palette index**: vehicles do not store colours, they store indices (0–127) into one global
  palette of 128 colours defined in `carcols.dat`.
- **Colour variation**: one allowed combination of palette indices for a model (2 or 4 indices).
  When the game creates a vehicle it picks one variation of its model.
- **Upgrade part**: a model (in `veh_mods.ide`) that can be fitted to a vehicle. Each part gets an
  **upgrade slot** number from the prefix of its model name; the slot says where it goes.
- **Car group**: a list of vehicle models that one kind of population (a population-cycle group,
  a gang, …) drives.
- **Shop category**: the type of things a shop sells (car mods, clothes, haircuts, tattoos, food,
  weapons, …). Prices are defined per category; a shop lists the items it offers.

## Data

### Common line handling

The four loaders use three slightly different line readers. The differences matter only for
unusual files.

| Reader | Used by | Line length | What it does to the line |
|---|---|---|---|
| A | `carcols.dat` | up to 1023 characters | Skips leading characters with code below 0x21. From there up to the newline, turns `,` and carriage return into spaces. Cuts the line at the newline. |
| B | `carmods.dat`, `shopping.dat` | up to 511 characters | Turns every character with code below 0x20 and every `,` into a space, then skips leading characters with code 0x20 or below. |
| C | `cargrp.dat` | up to 1023 characters | Turns `,` and carriage return into spaces up to the newline and cuts the line there. Tokens are then read one by one; see `cargrp.dat`. |

A longer line is read in pieces, each piece is treated as a line of its own.

In all four files a line whose first non-blank character is `#`, or an empty line, is skipped.
Only `cargrp.dat` also ends a line at a `#` later in the line; in the other files text after the
values is ignored only because the parser stops reading after a fixed number of values.

### `carcols.dat`: palette and colour variations **[V]**

The file has up to three sections. Each starts with a keyword line and ends with a line that
starts with `end`. Section keywords are recognised only between sections; `end` only inside one.
The keywords are compared as leading characters only: a line `cargo` would open the `car` section.

| Keyword (line starts with) | Section |
|---|---|
| `col` | Palette |
| `car4` | 4-colour variations (tested before `car`) |
| `car` | 2-colour variations |

Any other line outside a section is ignored.

**Palette lines.** Three decimal integers *r g b*, separated by spaces or commas. Each value is
truncated to 8 bits. The colour is stored with alpha 255 in the next palette entry, starting at
entry 0. The game's file has 127 lines (entries 0–126); entry 127 stays all zero (black, alpha 0).
The loader does not check the count. Colour indices in the game are below 128; the original's
storage has room for 144 entries before other data **[?]** (128 is the safe capacity). Text after
the third number (the file uses it for a colour name and a "radio name") is ignored. A line where
the numbers cannot be read still uses up an entry, which gets the values of the previous palette
line (or undefined values for the first). **(original behaviour)**

**Variation lines.** A model name, then palette indices:

| Section | Values per variation | Meaning | Maximum read |
|---|---|---|---|
| `car` | 2 | primary, secondary | 16 numbers (8 variations) |
| `car4` | 4 | primary, secondary, third, fourth | 32 numbers (8 variations) |

1. The number of variations is (numbers read) ÷ (values per variation), rounded down. Numbers
   past the maximum are ignored: the game's `stafford` line lists 9 pairs, only the first 8 are
   used. A trailing incomplete group is ignored.
2. For a `car` line the third and fourth colours of every variation are set to 0.
3. Each index is stored as an 8-bit value.
4. A later line for the same model replaces the earlier one (only the new variations count).

The model name must exist. **(original bug)** An unknown name crashes the original (it writes to
the missing model). An implementer should skip the line.

Observed in the game's file **[O]**: 127 palette lines, 196 `car` lines, 3 `car4` lines
(`camper`, `cement`, `squalo`). See Fidelity notes for irregular separators the parser accepts.

Consumer: vehicle creation picks a random variation and the paint/respray code reads the
palette (phase 3, `vehicles/`). Indices 1–10 are the "service" colours (comment in the file).

### `carmods.dat`: upgrade parts per vehicle **[V]**

Three sections, each opened by a line starting with a keyword and closed by a line starting
with `end` (recognised only inside a section; that line does nothing else). Values are separated
by spaces, tabs or commas.

| Keyword | Section | Line format |
|---|---|---|
| `link` | Linked parts | `partA partB` |
| `mods` | Parts per vehicle | `vehicle part part …` |
| `wheel` | Wheel classes | `class wheel wheel …` |

**Every part name read in any section gets its upgrade slot assigned** (table below).

**Linked parts.** Each line adds the pair (partA, partB) to one global list of **30** pairs
(no bound check). The game's file has 23 pairs, all left/right halves (for example the left and
right side skirts). Consumer: fitting one part of a pair also fits the other.

**Parts per vehicle.** The first name is the vehicle model. The following part names are stored,
in order, in the vehicle model's list of compatible parts. After the last one, the loader always
appends the parts `hydralics` (sic, the model's name) and `stereo`. The list has **18** places:
at most 16 parts per line (the game's longest line has exactly 16). There is no bound check.

**Wheel classes.** The first value is the class number (a decimal integer, 0–3). Each wheel model
after it is appended to that class's list. There are **4 classes** of at most **15** wheels each;
all four lists are emptied when the loader starts. The game's file defines classes 0, 1 and 2
with 10, 10 and 9 wheels. Which class a vehicle uses comes from the last column of its IDE
`cars` line (see [ide.md](ide.md)).

An unknown model name in any section crashes the original, and so does a `link` line with only
one name, or a `#` comment after the names of a `mods` line (it is read as a model name).
**(original bug)** A wheel line whose first value is not a number uses an undefined class.
The vehicle model itself gets no upgrade slot. A `mods` line with only the vehicle name still
gets `hydralics` and `stereo`.

#### Upgrade slot from the part name **[V]**

The slot is derived once per model: if the model already has a slot, nothing changes. The name
is compared, case-sensitively, by prefix, against list A in this order, then list B. The first
match wins. A name that matches neither gets no slot.

List A ("component" parts):

| Prefix | Slot | | Prefix | Slot |
|---|---|---|---|---|
| `bnt_` | 0 | | `fbb_` | 10 |
| `bntl_` | 1 | | `bbb_` | 11 |
| `bntr_` | 2 | | `lgt_` | 12 |
| `spl_` | 6 | | `rf_` | 14 |
| `wg_l_` | 8 | | `nto_` | 15 |
| `wg_r_` | 9 | | `hydralics` | 16 |
| | | | `stereo` | 17 |

List B ("replacement" parts, a separate kind with its own numbering):

| Prefix | Slot |
|---|---|
| `chss_` | 1 |
| `wheel_` | 2 |
| `exh_` | 19 |
| `fbmp_` | 12 |
| `rbmp_` | 13 |
| `misc_a_` | 20 |
| `misc_b_` | 21 |
| `misc_c_` | 22 |

The kind (A or B) and the slot (0–31) are both kept; slot numbers of the two kinds overlap
(A 12 is lights, B 12 is the front bumper). Consumer: the vehicle upgrade code (phase 3,
`vehicles/`) decides where a part attaches and which part it replaces from kind and slot.

### `cargrp.dat`: car groups **[V]**

No sections. Every line that names at least one known model is one group, numbered from 0 in
file order. Lines without a known model (comments, blank lines) do not use a group number.

1. Values are separated by spaces, tabs or commas.
2. A value that starts with `#` ends the line (so comments can follow the names). A `#` inside a
   value does not.
3. At most **23** values per line are examined. Values that are not a known model name are
   skipped silently, but still count toward the 23.
4. The group stores the model IDs in order (a repeated name counts twice: the game's file lists
   `elegant` twice in group 1, which doubles its chance). Unused places are filled with an
   empty marker.
5. There is no bound check on the number of groups. The game's file has **34** groups.

The game's lines 6 and 7 list 26 and 29 names; only the first 23 of each are used. **[O]**

Meaning of the group numbers (from the file's comments and from the code that reads them) **[O]**:

| Groups | Used for |
|---|---|
| 0–17 | The population-cycle ped groups, same order as the ped groups (workers, business, clubbers, farmers, …; see [ped-config.md](ped-config.md)) |
| 18–27 | Gangs 1–10 (the gang's cars) |
| 28 | Drug dealers |
| 29 | Boats |
| 30–33 | Cheat traffic sets |

Consumer: traffic generation picks a random model from a group (phase 3, `ai/` traffic).

### `numplate.dat`: not used **[V]**

The file holds 16-colour palettes for number-plate character sets, in a paint program's palette
format, with `;` comments. The executable contains no reference to the file name, and nothing
opens it. An implementer can ignore it. (Number plates are built from the textures
`platecharset` and `plateback1`–`3`; see the vehicle rendering page, phase 5.)

### `shopping.dat`: prices and shop contents **[V]**

The file is a tree of nested sections. A section starts with a line `section <name>` (the name
is the second space- or tab-separated word; text after it is ignored) and ends with a line that
starts with `end`. Within the file, values are separated by spaces, tabs or commas.

```mermaid
graph TD
  F[shopping.dat] --> P[section prices]
  F --> S[section shops]
  P --> PC["section &lt;Category&gt; ... end (one per category)"]
  S --> SS["section &lt;shop name&gt; ... end (one per shop)"]
```

Section names are compared without regard to case. A search for a section looks only at depth 1
below the section where the search starts, and stops at the `end` that closes the outer section.

#### Categories

| Number | Name |
|---|---|
| 0 | None |
| 1 | CarMods |
| 2 | CarPaintJobs |
| 3 | Furniture |
| 4 | Clothes |
| 5 | Haircuts |
| 6 | Tattoos |
| 7 | Gifts |
| 8 | Food |
| 9 | Weapons |
| 10 | Property |

#### Item key

Every item is identified by a key derived from its first column, according to its category:

| Category | Key |
|---|---|
| Clothes, Haircuts, Tattoos | the case-insensitive name hash of the texture name |
| Weapons | the weapon type with that name (see [weapon-config.md](weapon-config.md)) |
| CarPaintJobs | no key from the file (see Fidelity notes) |
| all others | the model ID with that name, −1 if unknown |

#### Price lines (`section prices`)

One nested section per category; the section name is a category name. Columns:

| Category | Columns |
|---|---|
| CarMods, Food (and Furniture, Gifts, Property) | name, nametag, stat1, value1, stat2, value2, price |
| Clothes, Haircuts | texture name, nametag, model name, body part, stat1, value1, stat2, value2, price |
| Tattoos | texture name, nametag, body part 1, body part 2, stat1, value1, stat2, value2, price |
| Weapons | weapon name, nametag, ammo, stat1, value1, stat2, value2, price |

- **nametag**: the key of the item's display text in the game's text file (see `formats/gxt.md`).
  At most 8 characters are kept (an 8-character tag is kept without a terminator).
- **stat** names: `fat`, `respect`, `sexy`, `health`, `stamina`, `calories`, or `-` for none.
  An unknown name also means none. Names are case-sensitive.
- **value**: decimal integer, stored as a signed 8-bit number (−128…127).
- **body part** (Clothes, Haircuts): decimal integer, the clothing slot the item goes in
  (the file's comment lists 0 torso, 1 hair, 2 legs, 3 shoes, 13–16 extras).
- **body part 1** (Tattoos): decimal integer, or `-` for none (−1). **body part 2** is stored as
  the name hash of the text (in the game's file it is always `-`).
- **model name** (Clothes, Haircuts): stored as its name hash (it is a model in `PLAYER.IMG`,
  not a model ID; see [img-archive.md](img-archive.md)).
- **ammo** (Weapons): decimal integer, the rounds given with the purchase.
- **price**: decimal integer, in dollars.

The prices section is read in two different ways:

1. **At game start**, every price line of every category is read once, in file order, into one
   table of at most **560** items (no bound check; the game's file has 544). For each item it keeps
   the key, the two stat changes and a "bought" flag (cleared). The price and the other columns
   are not kept here.
2. **When a shop is entered** (see below), the lines of one category are read again into the
   *category list* of at most **300** entries: key, nametag, the category's extra columns, and the
   price. A script can set price overrides (up to 20 pairs of key and price); an override for the
   same key replaces the file's price; if several overrides have the key, the last one wins.

#### Shop lines (`section shops`)

One nested section per shop; the section name is the shop's name (used by the mission scripts).
Lines:

| Line | Meaning |
|---|---|
| `type <Category>` | Makes `<Category>` the current category. If it differs from the one already loaded, the category list is rebuilt from the prices section. |
| `item <name>` | Adds the item with this name (key as above, for the current category) to the shop's list. |

The words `type` and `item` are case-sensitive. Other lines are ignored. A shop list has at most 300 entries. The game's file has 25 shops with
4 to 90 items each.

The special shop name `bought` does not read the file: its list is every item of the current
category list whose "bought" flag is set.

For category CarMods, an `item` is only added if it fits the player's current vehicle:

1. A wheel (kind B, slot 2) fits if it is in the wheel list of the vehicle model's wheel class.
2. The stereo (kind A, slot 17) is offered depending on the vehicle's built-in radio and bass
   settings (vehicle audio, phase 5).
3. Any other part fits if it is in the vehicle model's list of compatible parts from
   `carmods.dat` (18 places).

Loading a category or a shop list is skipped if the same name (case-insensitive) is already
loaded. While the file is read, the game clock is paused, so the read time does not count as
game time. When a category is loaded, the engine also streams in the animation block whose name
is the category's name, if one exists, and releases the previous category's block.

**(original bug)** For the shop name `bought` the original pauses the game clock and never
resumes it (the pause is a counter, so each visit adds one more pause level). A faithful engine
needs this only if it reproduces the pause counter; see the timer page (phase 2).

#### Price conversion

The price charged and shown is the file's (or overridden) price multiplied by a factor of the
town the player is in, truncated toward zero to whole dollars. The town is the level number of
the map zones (see [world-config.md](world-config.md), `map.zon`):

| Level | Factor |
|---|---|
| 0 (outside the three cities) | 1.0 |
| 1 (Los Santos) | 1.0 |
| 2 (San Fierro) | 1.0 |
| 3 (Las Venturas) | 1.2 |

When the item is bought, each of its two stat changes is applied to the player's statistics.
`respect` and `sexy` values are multiplied by 10 first. Consumer: the shop and stats systems
(phase 4, `game/`).

## Interactions

- **IDE files** ([ide.md](ide.md)): every model name in these files must be defined first. The
  loader order is: all IDE files listed before the first `IPL` line of `gta.dat`, then
  `object.dat`, then `carcols.dat`, then `carmods.dat` (see `formats/data-lists.md`).
- `cargrp.dat` is read by the population system at start-up, right after `pedgrp.dat`.
- The prices table of `shopping.dat` is read once at game start; categories and shop lists are
  read on demand by the shop scripts.
- Handling data ([handling.md](handling.md)) is independent of these files.

## Fidelity notes

- `carcols.dat` accepts irregular separators: `40,1 62,1` (missing comma) and a trailing comma
  both parse fine, because commas are only spaces.
- The `car` section keeps at most 8 variations; the extra 9th pair of `stafford` in the game's
  file is dropped. An engine that reads all pairs changes the colours that appear.
- In `cargrp.dat` the 23-value limit counts unknown names too, and duplicates are kept: both
  change the random choice of models.
- `carmods.dat` always appends `hydralics` and `stereo` after each vehicle's parts, so every
  vehicle listed there can get hydraulics and a stereo.
- The upgrade slot of a model is set once, from the first file and line where its name appears.
- Shop prices are whole dollars after the town factor; Las Venturas items costing 150 cost 180.
- The last line of `cargrp.dat` must end with a newline; without one the original reads past the
  line. **(original bug)** The game's file ends with one.
- A CarMods shop list is built for the player's vehicle; the original does not check that there
  is one, nor that the item name is known. **(original bug)** Scripts only open it in a vehicle.
- A missing column in a price line crashes the original. **(original bug)**
- CarPaintJobs: in the start-up table, an item of this category gets the key of the previous
  line **(original bug)**; in a category list its key is the number 2. The game's file has no such
  section.

## Open questions

- Which code picks among the colour variations, and how the third and fourth colours are used
  (phase 3).
- What the stereo filter's vehicle flag means (phase 5, vehicle audio).
