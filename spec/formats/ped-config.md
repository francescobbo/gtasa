# Ped configuration files

## Purpose

Six text files in `DATA\` tune pedestrians without touching their models: who hates whom
(`PED.DAT`), each ped's temperament numbers (`PEDSTATS.DAT`), which models make up each population
group (`PEDGRP.DAT`), how the player's clothes combine (`CLOTHES.DAT`), the melee fighting moves
(`MELEE.DAT`) and the event responses of the AI (the decision-maker files in `DATA\DECISION\`).
This page describes how each file is parsed and what values the engine keeps. The behaviour that
uses the values belongs to later pages; each section ends with a pointer.

## Concepts

- **Ped type**: one of 32 social classes (civilian, cop, gang 1 … 10, and so on). Every ped has
  one. Relationships are bit masks over ped types.
- **Ped stat**: one of 43 temperament records. A ped model names its stat record in its IDE line
  (see [ide.md](ide.md)).
- **Ped group**: a list of ped models that the population system picks from (workers, beach folk,
  gang 1 members …).
- **Decision maker**: a table that tells the AI how a ped (or a group of peds) responds to each kind
  of event: for each event, up to 6 candidate response tasks with weights.
- **Event type**: the AI's number for a kind of event (damage, gun aimed at me, …). Decision files
  use these numbers.

## Data

### Common line reading **[V]**

All files on this page except the decision files and `PEDGRP.DAT` are read through one line reader:

1. Read one line, at most 511 characters (a 512-byte buffer). A longer line is split: the rest is
   read as the next line.
2. Replace every byte below 32 (tab, CR, LF and other control bytes) and every comma by a space.
3. Skip leading spaces. The rest is "the line". Bytes 128–255 are kept unchanged.

A line that is then empty, or whose first character is `#`, is skipped by every loader on this page
that uses this reader. A `#` later in a line is **not** a comment for this reader: each loader reads
only the fields it needs and ignores the rest.

### Ped type names **[V]**

The ped type index is the position in this table. Names are compared **case-sensitively**.

| Index | Name | Index | Name | Index | Name | Index | Name |
|---|---|---|---|---|---|---|---|
| 0 | `PLAYER1` | 8 | `GANG2` | 16 | `GANG10` | 24 | `MISSION1` |
| 1 | `PLAYER2` | 9 | `GANG3` | 17 | `DEALER` | 25 | `MISSION2` |
| 2 | `PLAYER_NETWORK` | 10 | `GANG4` | 18 | `MEDIC` | 26 | `MISSION3` |
| 3 | `PLAYER_UNUSED` | 11 | `GANG5` | 19 | `FIREMAN` | 27 | `MISSION4` |
| 4 | `CIVMALE` | 12 | `GANG6` | 20 | `CRIMINAL` | 28 | `MISSION5` |
| 5 | `CIVFEMALE` | 13 | `GANG7` | 21 | `BUM` | 29 | `MISSION6` |
| 6 | `COP` | 14 | `GANG8` | 22 | `PROSTITUTE` | 30 | `MISSION7` |
| 7 | `GANG1` | 15 | `GANG9` | 23 | `SPECIAL` | 31 | `MISSION8` |

An unknown name gives the value **32** ("no type"). The same lookup serves the IDE `peds` section.

## Behaviour

### `PED.DAT`: relationships between ped types **[V]**

The engine keeps, for each of the 32 ped types, five 32-bit masks of ped types:

| Slot | Relationship | Keyword in the file |
|---|---|---|
| 0 | respect | `Respect` |
| 1 | like | `Like` |
| 2 | (neutral; never set by the file) | – |
| 3 | dislike | `Dislike` |
| 4 | hate | `Hate` |

All masks are zero before the file is read. The file is read with the common line reader. For each
line, the first word decides:

1. `Hate`, `Dislike`, `Like` or `Respect` (case-sensitive): build a mask from the other words of the
   line (separated by spaces, tabs or commas): each word that is a ped type name sets the bit of
   that type; unknown names add nothing. The mask **replaces** the slot of the current ped type.
   A second `Hate` line for the same type therefore discards the first.
2. Any other word: it becomes the current ped type (looked up in the table above).

The current type is "none" (32) until the first type line. **(original bug)** A relationship line
before any type line, or after an unknown type name, writes outside the 32-entry table. The shipped
file does neither; an implementer can ignore such lines.

Example (shipped file, **[O]**): the block `COP` / `Hate CRIMINAL DEALER` / `Respect MEDIC FIREMAN COP`
gives cop slot 4 = bits 20 and 17, slot 0 = bits 18, 19 and 6.

Scripts can change these masks later. Consumer: the acquaintance scanner (phase 3, `ai/`).

### `PEDSTATS.DAT`: ped temperaments **[V]**

There are **43** ped stat records. Before the file is read, each record gets these defaults:
flee distance 20.0, heading change rate 15.0, fear 50, temper 50, lawfulness 50, sexiness 50,
attack strength 1.0, defend weakness 1.0, shooting rate 0, default decision maker 0. The
name is not initialised.

Each non-comment line fills the **next** record, in file order (line 1 → record 0). The name is
stored, but it does not choose the record. There is no capacity check; the shipped file has exactly
43 data lines. Columns are separated by white space:

| Column | Content | Type | Stored as | Notes |
|---|---|---|---|---|
| A | Name, e.g. `STAT_COP` | word | text, at most 23 characters significant | Used to find the record by name (below). |
| B | Flee distance | float | float, metres | |
| C | Heading change rate | float | float, **degrees** per time-step unit | Stored unconverted. The ped's turning code converts it to radians and multiplies it by the frame time step (phase 2). |
| D | Fear | int | 8-bit | 0–100, 100 = scared of everything (file comment). |
| E | Temper | int | 8-bit | 0–100. |
| F | Lawfulness | int | 8-bit | 0–100. |
| G | Sexiness | int | 8-bit | 0–100; consumers compare it as a signed byte. |
| H | Attack strength | float | float | Multiplier on damage dealt (file comment). |
| I | Defend weakness | float | float | Multiplier on damage received (file comment). |
| J | Shooting rate | int | 16-bit | The file calls it "shooting rate (0–100)". Consumers use it as a fighting skill number, and one consumer tests bit 0x80 of it **[D]**. |
| K | Default decision maker | int | 8-bit, read back as **signed** | Index of a ped decision maker (see the decision maker section). |

Integer columns are truncated to the stored width without a range check.

The record index is the ped's "stat type". The name lookup (used by the IDE `peds` section) compares
the name **case-sensitively** with the 43 stored names and returns the first match; an unknown name
gives record **16** (in the shipped file `STAT_SENSIBLE_GUY`).

**(original bug)** The name is read into a 32-byte buffer and copied into a 24-byte field; a name
longer than 23 characters would overwrite the next field. No shipped name is that long.

Consumers: ped creation (heading change rate, decision maker), ped AI and fighting (phase 3).

### `PEDGRP.DAT`: population ped groups **[V]**

This loader does not use the common line reader:

1. Each line is read into a 1024-byte buffer.
2. Commas and CR bytes up to the line feed become spaces; the line feed ends the line.
   **(original bug)** A last line without a line feed makes this scan run past the text. The
   shipped file ends with a line feed.
3. Words are separated by bytes ≤ 32. A word that starts with `#` ends the line (the rest is a
   comment).
4. At most **21** words per line are read, known or not. Each word is looked up as a model name (see
   [ide.md](ide.md); the lookup compares name hashes only). A known name appends its model ID to the group; an unknown name is skipped
   silently.
5. A line with at least one word (known or not) creates the next group; a line with no word (empty,
   blank, or only a comment) creates nothing.
6. The group's model count is stored, and the unused entries up to 21 are filled with model ID
   **2000** (a filler; consumers use only the first "count" entries).

Capacity: **57 groups** of 21 models **[D]** (from the layout of the tables in memory). The loader does not
check it; the shipped file has exactly 57 groups
**[O]**, of up to 21 names each.

Groups are numbered by their order in the file. The shipped file's comments name them **[O]**:

| Groups | Meaning |
|---|---|
| 0–2 | workers (Los Santos, San Fierro, Las Venturas) |
| 3–5 | business |
| 6–8 | clubbers |
| 9 | farmers |
| 10 | beach folk |
| 11–13 | park folk (LS, SF, LV) |
| 14–16 | casual rich |
| 17–19 | casual average |
| 20–22 | casual poor |
| 23–25 | prostitutes |
| 26–28 | criminals |
| 29 | golfers |
| 30–32 | servants |
| 33–35 | aircrew |
| 36–38 | entertainers |
| 39 | out-of-town factory workers |
| 40 | desert folk |
| 41 | aircrew (runway) |
| 42–51 | gangs 1–10 (gangs 9 and 10 unused) |
| 52 | dealers |
| 53 | shopkeepers |
| 54 | office workers |
| 55 | husbands |
| 56 | wives |

The meaning of a group number is fixed by the population cycle (`POPCYCLE.DAT`, see
[world-config.md](world-config.md)) and the gang code, which index groups by number.
Consumer: ped population (phase 3).

### `CLOTHES.DAT`: clothing rules **[V]**

The file holds rules about the player's clothes. The loader turns them into one flat list of
32-bit numbers, which the clothes system walks later.

1. The list is emptied.
2. Outside a block, a line that starts with `rule` (lower case, case-sensitive) opens a block. All
   other lines outside a block are ignored.
3. Inside a block, a line that starts with `end` (lower case, case-sensitive) closes it.
   Note: `ENDIGNORE` in capitals does not close the block, but `endignore` or `endexclusive` in lower
   case **would** (they can only be written in capitals).
4. Any other line inside a block is a rule. Words are separated by spaces, tabs or commas. The first
   word is the keyword, compared **case-insensitively**. The rule is appended as an opcode followed
   by its operands:

| Keyword | Opcode | Operands appended | Meaning (file comment) |
|---|---|---|---|
| `CUTS m1 m2` | 0 | hash(m1), hash(m2) | If the player wears m1, a cutscene uses m2. |
| `SETC m1 comp m2 tex` | 1 | hash(m1), component(comp), hash(m2) or 0, hash(tex) or 0 | If the player wears m1, set component comp to model m2 with texture tex. `-` gives 0. |
| `TEX m tex` | 2 | hash(m), hash(tex) | If the player wears m, use texture tex. |
| `HIDE m comp` | 3 | hash(m), component(comp) | If the player wears m, hide component comp. |
| `ENDIGNORE m` | 4 | hash(m) | End ignoring rules about m. |
| `IGNORE m` | 5 | hash(m) | Ignore rules about m. |
| `ENDEXCLUSIVE m` | 6 | hash(m) | |
| `EXCLUSIVE m` | 7 | hash(m) | |

"hash" is the engine's case-insensitive name hash: a CRC-32 over the upper-cased bytes, starting
from 0xFFFFFFFF, **without** the final inversion of standard CRC-32 (see the hash page, phase 2). Component names (case-sensitive, lower case): `torso` 0, `head` 1, `hands` 2,
`legs` 3, `feet` 4, `necklace` 5, `watch` 6, `glasses` 7, `hat` 8, `extra1` 9; any other word gives 0.

**(original bug)** An unknown keyword is not rejected: the opcode of the previous rule is appended
again with this line's words as operands (for the very first rule the value is undefined). A rule
with missing operands crashes the original. The shipped file has neither.

Capacity: **600** numbers, not checked. The shipped file uses 587 **[O]**.

Consumer: the player clothes builder (phase 3, `peds/`).

### `MELEE.DAT`: melee combos **[V]**

#### Records

There are **13 combo records** and **7 hit-level rows**. Before the file is read, each combo is
reset to: animation group "none", range 1.5, for each of the 5 moves: hit time 100.0, chain time
100.0, radius 1.0, hit level "none" (7), damage 0, hit sounds 0; ground loop time 0.0, block times
100.0 and 100.0, flags 0. The hit-level rows are reset to (0.0, 0.75, 0.0).

#### Sections

The file is read with the common line reader. Lines are matched by prefix:

1. `END_MELEE_DATA`: stop reading, in any mode (a combo still open is not counted).
2. When not inside a section: `START_COMBO` opens a combo section, `START_LEVELS` opens the
   hit-level section, any other line is ignored. The rest of the `START_COMBO` line (the combo's
   name) is ignored: **combos are numbered by their order in the file**.
3. `END_COMBO` closes either section. If a combo section was open, the combo number advances. It
   also resets the line counter of the section. (The shipped file closes `START_LEVELS` with
   `END_COMBO` too.)

#### Hit-level section

Each line is "keyword x y z" (three floats). Lines fill rows 0, 1, 2, … in order; the keyword is
ignored. A missing number keeps the value of the previous levels line (0.0, 0.75, 0.0 for the
first line). There is no check on the 7 rows. Row *n* is the point, in the attacker's local
frame (x right, y forward, z up, metres), where a hit of level *n* is tested. Shipped rows **[O]**:

| Row | Level | x | y | z |
|---|---|---|---|---|
| 0 | `H` high | 0.0 | 0.7 | 0.5 |
| 1 | `L` low | 0.0 | 0.7 | 0.0 |
| 2 | `G` ground | 0.0 | 0.7 | −1.0 |
| 3 | `B` behind | 0.0 | 0.7 | 0.4 |
| 4 | `HL` | 0.0 | 0.7 | 0.5 |
| 5 | `LL` | 0.0 | 0.7 | 0.0 |
| 6 | `GL` | 0.0 | 0.7 | −1.0 |

#### Combo section

The lines of a combo are taken by **position** (counting only non-comment lines); the keyword at the
start of each line is ignored:

| Line | Shipped keyword | Fields | Stored |
|---|---|---|---|
| 0 | `ANIMGROUP` | name | The animation group with this name (case-sensitive; see [anim-config.md](anim-config.md)). No match leaves "none". |
| 1 | `RANGES` | float | Range, metres, unconverted. |
| 2–6 | `ATTACK1`, `ATTACK2`, `ATTACK3`, `AGROUND`, `AMOVING` (moves 0–4) | hit, chain, radius, hit level, damage, sound 1, sound 2, [ground loop] | See below. |
| 7 | `ABLOCK` | float, float | Two block times. |
| 8 | `FLAGS` | hexadecimal | 16-bit flag word. |
| 9+ | – | – | Ignored. |

Move lines:

- **hit** and **chain** are given in animation frames at 30 frames per second. Each is stored in
  seconds: value × 0.033333335 (the single-precision value of 1/30).
- **radius**: metres, unconverted.
- **hit level**: only the **first letter** counts: `H` → 0, `L` → 1, `G` → 2, `B` → 3, anything
  else → 7 (none). **(original bug)** The two-letter levels `HL`, `LL`, `GL` were meant to select
  rows 4–6, but the comparison sees only one letter, so they act as `H`, `L`, `G`. Rows 4–6 are
  therefore never used by the shipped combos.
- **damage**: integer, stored as one byte (0–255; larger values wrap).
- **sound 1 / sound 2** (the file's "hit" and "altHit"): a number 1–8 selecting one of 8 punch
  sounds; any value outside 1–8 behaves as 2. The two values are the sound played on a normal hit and
  on an alternative hit (phase 5 audio, ped sounds).
- **ground loop** (optional ninth field, used on `AGROUND`): frames at 30 fps; if greater than 0,
  stored × 0.033333335 as the combo's ground-loop time. Any move line may set it; the last one with
  a positive value wins.

Block line: both values × 0.033333335.

The multiplication is done at extended precision with the double value of 0.033333335f and
rounded to single precision; the result equals the single-precision product.

Missing fields: only the ground loop value is reset (to 0.0) before each move line. Any other field
missing from a line keeps the value parsed on an earlier line of the file (for the very first
lines: undefined). The shipped file has no short lines. A line still counts for its position even
when fields are missing.

Flag word: the shipped file documents the bits; the fighting code tests "move *n* allowed" bits and
"no fall on hit *n*" bits by shifting a base bit by the move number **[D]**. The file's own key
**[O]**: bits 0x1 attack 2, 0x2 attack 3, 0x4 ground, 0x8 running; 0x10/0x20/0x40 fall on hit
1/2/3, 0x80 fall to ground; 0x100 fall when running, 0x200 block, 0x400 own idle; 0x1000/0x2000/
0x4000 no fall on hit 1/2/3.

Combo numbering in the shipped file **[O]**: 0 `UNARMED_1` (fists), 1 `UNARMED_2` (boxing), 2
`UNARMED_3` (kung-fu), 3 `UNARMED_4` (street), 4 `BBALLBAT`, 5 `KNIFE`, 6 `GOLFCLUB`, 7 `SWORD`, 8
`CHAINSAW`, 9 `DILDO`, 10 `FLOWERS`, 11 `KICK_STD`, 12 `PISTOL_WHIP`. Code refers to combos by these
numbers (the last one is the gun-butt attack). A commented-out `SKATEBOARD` combo is skipped.

There is no check on the number of combos (13).

Consumer: the melee fight tasks (phase 3, `peds/`).

### Decision makers: `DATA\DECISION\` **[V]**

#### Which files are read

- `DATA\DECISION\PedEvent.txt`: the event list.
- `DATA\DECISION\ALLOWED\*.ped` and `*.grp`: decision tables. **Only the `Allowed` folder is ever
  read.** The `.ped`/`.grp` files directly in `DATA\DECISION\` and the other subfolders (`andyd`,
  `chris`, `ChrisM`, `Craig`, `david`, `Imran`, …) are leftovers that the engine never opens.

#### `PedEvent.txt`: event list

Each line that is not empty is "name number" (the file is read in text mode, so CR LF line ends
are plain line ends). The name is ignored. The number is an AI event type (0–95).
The *n*-th line (counting from 0) makes event type `number` use **decision index n**. Event types
not listed map to decision index 0. The shipped file lists **41** event types **[O]**, so each
decision table has **41 decisions**:

| Index | Event type | Name in file | Index | Event type | Name in file |
|---|---|---|---|---|---|
| 0 | 7 | dragged out of car | 21 | 48 | scripted attractor |
| 1 | 8 | knocked off bike | 22 | 49 | shot fired, whizzed by |
| 2 | 9 | damage | 23 | 50 | low anger at player |
| 3 | 11 | dead ped | 24 | 51 | high anger at player |
| 4 | 12 | potential get run over | 25 | 52 | health really low |
| 5 | 13 | potential walk into ped | 26 | 53 | health low |
| 6 | 15 | shot fired | 27 | 54 | leader entered car as driver |
| 7 | 17 | ped entered my vehicle | 28 | 55 | leader exited car as driver |
| 8 | 20 | sexy ped | 29 | 56 | potential walk into vehicle |
| 9 | 27 | attractor | 30 | 59 | fire nearby |
| 10 | 30 | vehicle threat | 31 | 61 | sound loud |
| 11 | 31 | gun aimed at | 32 | 62 | sound quiet |
| 12 | 36 | acquaintance ped: hate | 33 | 63 | acquaintance ped: hate, badly lit |
| 13 | 37 | acquaintance ped: dislike | 34 | 65 | seen panicked ped |
| 14 | 38 | acquaintance ped: like | 35 | 71 | player command to group |
| 15 | 39 | acquaintance ped: respect | 36 | 72 | seen cop |
| 16 | 41 | vehicle damage (weapon) | 37 | 73 | vehicle damage (collision) |
| 17 | 42 | special | 38 | 75 | danger |
| 18 | 43 | got knocked over by car | 39 | 76 | player command to group: gather |
| 19 | 44 | potential walk into object | 40 | 79 | vehicle on fire |
| 20 | 46 | potential walk into fire | | | |

#### Decision file (`.ped`, `.grp`)

A decision table is 41 decisions. Each decision has 6 response slots; a slot holds a task type
(−1 = empty), four weights (one per *source kind*, below) and two "allowed" flags (on foot, in a
vehicle). A cleared decision has every task −1, every weight 0 and every flag 0.

File layout:

1. The first line is a header (`data values2:` in every shipped file) and is skipped.
2. Every further line is 80 comma-separated numbers:

| Position | Count | Content |
|---|---|---|
| 1 | 1 | Event type (an AI event number, as in `PedEvent.txt`). |
| 2 | 1 | Ignored (4 in every shipped line). |
| 3–80 | 6 × 13 | The 6 response slots, 13 numbers each. |

Each slot's 13 numbers, in file order:

| # | Content | Stored as |
|---|---|---|
| 1 | Task type (−1 = empty slot) | integer |
| 2 | Weight when the event source is a **friend** | byte (see below) |
| 3 | Weight when the source is a **threat** | byte |
| 4 | Weight when the source is the **player** | byte |
| 5 | Weight when the source is **anything else** (another ped, or no ped) | byte |
| 6 | Allowed **in a vehicle** (0/1) | flag = value ≠ 0 |
| 7 | Allowed **on foot** (0/1) | flag = value ≠ 0 |
| 8–13 | Unused | ignored |

Weight conversion: the float is truncated to an integer and then stored in **one unsigned byte**
(value modulo 256). **(original bug)** Weights above 255 wrap: 300 → 44, 500 → 244, 1000 → 232,
5000 → 136. The shipped `R_*.ped` and `RANDOM*.grp` files use such weights **[O]**; a faithful
engine stores the wrapped byte.

The line's decision (all 6 slots, including empty ones) **replaces** decision index
map(event type). A line that does not parse fully keeps the previous line's values for the missing
numbers; the blank line at the end of every shipped file therefore rewrites the previous decision
with the same content (no effect). **(original bug)** An event type not listed in `PedEvent.txt` maps to index 0
and so overwrites the decision for "dragged out of car". The shipped files contain lines for event
types 0, 16, 45 and 74, which are not listed **[O]**; whichever line comes last in the file wins
for index 0. In `Indoors.ped` and `m_empty.ped` the final decision 0 therefore comes from the
event-0 line.

Source kinds: when an event reaches a ped, its source is classified: 3 = a ped that threatens this
ped, else 2 = a ped this ped is friendly with, else 1 = a player ped (ped type 0 or 1), else 0
(also when the source is not a ped). The "in a vehicle" flag is used when the deciding ped is in a
vehicle, the "on foot" flag otherwise. The choice and its weights are described in the AI pages (phase 3).

#### Tables built at start-up

1. The event list is loaded. All 20 decision maker slots are freed.
2. Five **built-in default tables** are loaded, each from a cleared table:

| Default | File | Used for |
|---|---|---|
| 0 | `RANDOM.ped` | peds without their own maker (random peds) |
| 1 | `m_norm.ped` | peds without their own maker that a script created |
| 2 | `m_plyr.ped` | the players |
| 3 | `RANDOM.grp` | groups without their own maker |
| 4 | `MISSION.grp` | groups without their own maker that a script marked |

3. Then these files are loaded into the slot table, in this order, each into the first free slot,
   so they get slots 0–9. A missing file still takes its slot, with an all-empty table:

| Slot | File | Kind |
|---|---|---|
| 0 | `GangMbr.ped` | ped |
| 1 | `Cop.ped` | ped |
| 2 | `R_Norm.ped` | ped |
| 3 | `R_Tough.ped` | ped |
| 4 | `R_Weak.ped` | ped |
| 5 | `Fireman.ped` | ped |
| 6 | `m_empty.ped` | ped |
| 7 | `Indoors.ped` | ped |
| 8 | `RANDOM.grp` | group |
| 9 | `RANDOM2.grp` | group |

The `PEDSTATS.DAT` column K is a slot number from this table (its file comment: 0 group member,
1 cop, 2 random normal, 3 random tough, 4 random weak; the fireman stat uses 5).

The slot table has **20** slots. Start-up makers and scripted makers without mission clean-up use
slots 0–14; makers that scripts create with mission clean-up use slots 15–19 **[D]** (the slot ranges are
verified; which script commands pass the clean-up flag is from the script reconstruction).

#### Files loaded by scripts

Scripts load decision files by number, not by name. Ped decision makers: 0 `m_empty.ped`,
1 `m_norm.ped`, 2 `m_tough.ped`, 3 `m_weak.ped`, 4 `m_steal.ped`. Group decision makers:
0 `MISSION.grp`. All from the `Allowed` folder (see [scm.md](scm.md)).

Consumer: event responses of peds and groups (phase 3, `ai/`).

## Interactions

- [ide.md](ide.md): ped model definitions name a ped type and a ped stat (lookups above); `PEDGRP.DAT`
  needs the model names, so it is read after the IDE files.
- [anim-config.md](anim-config.md): `MELEE.DAT` names animation groups, so it is read after them.
- [weapon-config.md](weapon-config.md): melee weapons select a combo by number.
- [world-config.md](world-config.md): `POPCYCLE.DAT` refers to ped groups by number.
- [scm.md](scm.md): script commands that load decision makers and change relationships.
- Phase 3 (`peds/`, `ai/`): every consumer named above.

## Fidelity notes

- `PED.DAT` relationship lines replace the mask; they do not add to it.
- `PEDSTATS.DAT` records are assigned by line order, not by name.
- Melee times are frames at 30 fps, converted with the single-precision constant 0.033333335.
- Two-letter melee hit levels behave as their first letter.
- Decision weights wrap at 256, and unlisted event types overwrite decision 0. Both change which
  responses peds pick in the shipped data.
- Decision weight columns are in the order friend, threat, player, other in the file, which is not
  the order the engine indexes them.
- Only `DATA\DECISION\ALLOWED\` is read.

## Open questions

- The exact meaning of each `MELEE.DAT` flag bit as the fighting code tests it (phase 3).
- The 8 punch sounds selected by the melee sound numbers (phase 5 audio).
- What the second number of each decision line (always 4) and the 6 unused numbers per slot were
  meant for. The engine ignores them.
