# Item definition files (IDE)

## Purpose

An IDE file defines **model types**: for each model ID, the name of its model file in the archives,
its texture dictionary, how far away it is drawn, and its kind (simple object, object visible only
at certain hours, weapon, vehicle, pedestrian, animated object). It also attaches **2D effects**
(lights, particles, ped attractors, signs, …) to models and declares **texture dictionary parents**.
Placement files ([ipl.md](ipl.md)) and the archives ([img-archive.md](img-archive.md)) refer to these
definitions by ID and by name. Nothing is drawn from an IDE line: it only fills the model table.

## Concepts

- **Model ID**: index into one table of **20000** model definitions. The ID is chosen by the file; a
  later line with the same ID replaces the definition in that table slot. **[?]** (what happens to
  the replaced definition's storage is a model-store question, phase 2.)
- **Model name**: stored only as a **case-insensitive hash** (a CRC-32 of the upper-cased name; see
  the hash page, phase 2). All later lookups by name (archive entries, `.col` entries, scripts) compare
  hashes.
- **Texture dictionary (TXD) slot**: a named slot in the texture dictionary store. An IDE line names
  one; if no slot of that name exists yet, it is **created** (empty, nothing loaded).
- **TXD parent**: a dictionary can name a parent dictionary; texture lookups that fail in the child
  continue in the parent (render pages, phase 5).
- **Draw distance**: the distance in metres up to which the model is drawn (multiplied at run time
  by the draw-distance setting). Default for models whose line gives none: **2000**.
- **Model property bits**: the IDE "flags" column is **not stored as is**. The loader converts it
  into a smaller set of model properties (see *Flags*). Unconverted bits are lost.
- **Model kind**: one 4-bit number per simple model that selects special behaviour (vegetation,
  glass, garage door, graffiti tag, …).

## Data: file layout

### Lines **[V]**

Text. Every line goes through the common line clean-up (see [data-lists.md](data-lists.md), *Data*):
commas and control characters become spaces, leading spaces are skipped, lines are at most 511
characters. Fields are then separated by white space; **commas and spaces are equivalent**.

- An empty line, or a line whose first character is `#`, is skipped (inside and outside sections).
- Outside a section, a line whose **first four characters** are one of the section names below
  (lower case, case-sensitive) opens that section. Any other line outside a section is ignored. The
  section line itself carries no data.
- Inside a section, a line whose first three characters are `end` closes it.
- There is no other section name. Files may contain sections in any order and repeat them.

| Section | Defines |
|---|---|
| `objs` | Simple objects (one atomic, optional damaged version) |
| `tobj` | Simple objects visible only between two hours |
| `weap` | Weapon models |
| `hier` | Hierarchical models without special behaviour (cutscene objects, clothes, …) |
| `anim` | Hierarchical models with an animation |
| `cars` | Vehicles |
| `peds` | Pedestrians |
| `path` | Path nodes (no effect, see below) |
| `2dfx` | 2D effects attached to models |
| `txdp` | Texture dictionary parents |

Numbers are read with C `sscanf` rules: `%d` reads a decimal integer, `%x` hexadecimal (with or
without `0x`), `%f` a decimal float, `%s` a word up to the next white space. A field that cannot be
read stops the line's reading; the following fields keep their defaults (stated per section).

Name fields (`%s`) are read into fixed buffers without a length limit in the original (24 bytes for
model and dictionary names). **(original behaviour: a longer name overflows)** An implementer should
reject or truncate names of 24 characters or more. The archive directory only matches names of at
most 20 characters before the extension ([img-archive.md](img-archive.md)).

### objs **[V]**

Four layouts are accepted:

| Layout | Fields |
|---|---|
| A (normal) | `id model txd drawDist flags` |
| B | `id model txd 1 drawDist flags` |
| C | `id model txd 2 drawDist1 drawDist2 flags` |
| D | `id model txd 3 drawDist1 drawDist2 drawDist3 flags` |

Layouts B–D are the "mesh count" layouts of earlier games. Only the **first** distance is used.

Parsing:

1. Read layout A. If all five fields were read **and** `drawDist ≥ 4.0` (single-precision compare;
   a NaN distance also passes), use it.
2. Otherwise read `id model txd count`. If these four fields cannot be read, the line is ignored.
3. If count is 1, 2 or 3, read the matching layout B, C or D. Fields it cannot read keep the values
   of step 1. For any other count nothing more is read: the values of step 1 stay.

Example **[O]**: `1489, DYN_SALE_POST, BREAK_STREET2, 1, 0` has `drawDist` 1 < 4, so it is read as
layout B: count 1, draw distance 0, and flags (missing) stay 0 from step 1. The line in
`DEFAULT.IDE` `320, airtrain_vlo, generic, 1, 2000, 0` is layout B with distance 2000.

Effect:

1. Create the definition: a **damageable** simple model if `flags & 0x1000`, else a plain simple
   model. (A damageable model has a second, damaged atomic: the model-file frame named
   `<name>_dam`.)
2. Draw distance := the first distance. Name hash := hash of `model`. TXD slot := found or created
   by name `txd`.
3. Convert the flags (*Flags*, simple-model table).

### tobj **[V]**

Like `objs`, with two more integers at the end of every layout: `timeOn timeOff` (hours, 0–23).
Layout A is `id model txd drawDist flags timeOn timeOff` and must give 7 fields with `drawDist ≥ 4`;
otherwise the count layouts are tried as for `objs`, each ending in `flags timeOn timeOff`.

Effect: as `objs` (always a plain, non-damageable time model), plus:

- The hours are stored as bytes. How they decide visibility is a world/render topic (phase 2).
- **Day/night twin**: if the model name contains `_nt`, the engine looks for an already defined
  time model whose name is the same with that `_nt` replaced by `_dy` (and the reverse for a name
  containing `_dy`). Only the first occurrence of `_nt` (or, if there is none, of `_dy`) is replaced,
  and **everything after the tag is dropped** before the search (`a_nt_b` looks for `a_dy`)
  **(original behaviour)**. The search takes the first matching time model in ID order.
  If found, both models record each other as twin. Twins share their collision model (see
  *Collision ownership*).

### weap **[V]**

`id model txd animFile count drawDist` (6 fields; any further field is ignored; the game's lines
have a seventh value, always 0).

Effect: a weapon model; name hash; draw distance; TXD slot; animation file name (`null` = none);
the collision model is a **shared, empty** collision model, not owned by the model. `count` is read
and ignored. There are no flags.

### hier **[V]**

`id model txd` (3 fields required; the game's lines have two more, `null` and a distance, which are
ignored: the draw distance stays 2000).

Effect: a hierarchical model; name hash; TXD slot; a second shared, empty collision model (not
owned).

### anim **[V]**

`id model txd animFile drawDist flags` (all 6 required; else the line is ignored).

Effect: a hierarchical model; name hash; TXD slot; draw distance; animation file name; the common
flag conversion (*Flags*, common part) plus: property bit `0x400` from `flags & 0x20`; property bit
`0x100` ("has an animation") set when `animFile` is not exactly `null` (case-sensitive). A placed
instance of such a model becomes an animated building (see [ipl.md](ipl.md)). The animation file
name is read into a 16-byte buffer without a limit: keep it under 16 characters.

### cars **[V]**

`id model txd type handling gameName anims class frequency flags compRules wheelModel wheelScaleFront wheelScaleRear upgradeClass`

| Field | Read as | Meaning |
|---|---|---|
| id, model, txd | int, word, word | As for other sections. |
| type | word | Vehicle type, table below. |
| handling | word | Name of the handling entry (`HANDLING.CFG`, its own page); stored as the entry's index. |
| gameName | word | Text key of the vehicle's name. Every `_` except the first character becomes a space. At most **8 characters** are kept. |
| anims | word | Animation file of the vehicle (`null` = none). |
| class | word | Vehicle class, table below. |
| frequency | int | Spawn frequency, stored as 16-bit. |
| flags | int | Stored as one byte. **[?]** meaning (vehicle pages). |
| compRules | **hex** | Rules for random extras ("components"), stored as 32-bit. **[?]** meaning (vehicle pages). |
| wheelModel | int | Model ID of the wheels; for bikes the **steering angle** (see type table). |
| wheelScaleFront, wheelScaleRear | float | Wheel scale. Default **1.0** each. |
| upgradeClass | int | Wheel-upgrade class, stored as a byte. Default **−1**. |

The game's `VEHICLES.IDE` also has 11-field lines (boats): the last four fields stay at their
defaults (scales 1.0, upgrade −1; `wheelModel` is undefined in the original, harmless because boats
store no wheel data). The line's field count is never checked.

Before parsing, the TXD slot `vehicle` is found or created. After parsing, the vehicle's TXD slot
gets `vehicle` as its **parent**.

Vehicle type (exact, case-sensitive word):

| Word | Type number | Wheel fields stored |
|---|---|---|
| `car` | 0 | model, front, rear |
| `mtruck` | 1 (monster truck) | model, front, rear |
| `quad` | 2 | model, front, rear |
| `heli` | 3 | model, front, rear |
| `plane` | 4 | model, front, rear |
| `boat` | 5 | none |
| `train` | 6 | none |
| `f_heli` | 3 (same as `heli`) | none |
| `f_plane` | 8 | model; both scales forced to 1.0 |
| `bike` | 9 | `wheelModel` stored as a float **steering angle** (degrees **[?]**), front, rear |
| `bmx` | 10 | as `bike` |
| `trailer` | 11 | model, front, rear |
| other | type not set | none (handling, upgrade class and class are still stored) |

Vehicle class (exact word): `normal` 0, `poorfamily` 1, `richfamily` 2, `executive` 3, `worker` 4,
`big` 5, `taxi` 6, `moped` 7, `motorbike` 8, `leisureboat` 9, `workerboat` 10, `bicycle` 11. These
also store `frequency`. `ignore` sets class 255 and **does not store** `frequency`. Any other word
leaves the class unset and stores `frequency`.

### peds **[V]**

`id model txd pedType statType animGroup carsMask flags animFile radio1 radio2 voiceType voice1 voice2`

| Field | Read as | Meaning |
|---|---|---|
| pedType | word | Ped type name (e.g. `CIVMALE`), looked up in the ped type table (peds pages). |
| statType | word | Ped stats name (`PEDSTATS.DAT`), looked up by name. |
| animGroup | word | Animation group name. Index of the first group with exactly this name (case-sensitive); if none, the number of groups (one past the last). |
| carsMask | **hex** | Which car groups this ped can drive, 16-bit. |
| flags | **hex** | Ped flags, 16-bit. **[?]** meaning. |
| animFile | word | Animation file (`null` = none). |
| radio1, radio2 | int | Favourite radio stations. Stored as **value + 1** (so −1 in the file becomes 0). |
| voiceType | word | Audio ped type name (`PED_TYPE_GEN`, …). |
| voice1, voice2 | word | First and last voice name of the ped's voice range (looked up within the voice type). The "next voice to use" starts at voice1. |

Also, from the first two letters of the model name, a **ped race class** byte: look at letter 1,
then letter 2 (case-insensitive); the first that is `B` gives 1, `W` gives 2, `I` or `O` gives 3,
`H` gives 4; if neither letter matches, 0. (The game names peds like `bfori`, `wmyst`, `hmyri`.)
**[?]** where the class is used.

Peds get the third shared, not-owned collision model.

### path **[V]**

Groups of 13 lines: a header `type id name`, then 12 node lines
`a b c x y z r f1 f2 f3 f4 radius flag` (types 0 = ped, 1 = car, 2 = car on water). The engine reads
them **but stores nothing**: the functions that would keep them are empty in this build. All path
data comes from the `nodes*.dat` files in the archives (see [path-nodes.md](path-nodes.md)). The
game's IDE files have only empty `path` sections.

### txdp **[V]**

`child parent`. Both TXD slots are found or created by name; the child's parent becomes the parent
slot. Used by `TXDCUT.IDE` (cutscene vehicle dictionaries use the normal vehicle dictionary as parent)
and map files (for example `gb_la` → `gb_global`).

### 2dfx

See *2D effects* below.

## Flags **[V]** (conversion) / **[D]** (known effects)

### Common part (objs, tobj, anim)

| IDE bit | Model property | Known effect |
|---|---|---|
| `0x4` or `0x8` | draw last (`0x2`) | Instances are drawn in the late, alpha-sorted pass. |
| `0x8` | additive (`0x4`) | Drawn with additive blending (destination blend "one"). |
| `0x40` | no z-write (`0x8`) | Drawn without writing the depth buffer. |
| `0x80` | `0x10` | Instances that become buildings get an entity flag **[?]** meaning ("no shadows" is not proven). |
| `0x200000` (absent) | backface culling (`0x40`) | Set when the bit is **clear**. A model with `0x200000` is drawn without backface culling. |

### Simple models only (objs, tobj)

After the common part:

| IDE bit | Model property | Known effect |
|---|---|---|
| `0x1` | `0x100` | Buildings with it are drawn in a separate pass of their own **[?]** purpose. |
| `0x8000` | `0x400` | Treated by some collision tests like vegetation (ignorable) **[?]** exact use. |

and the **model kind**, assigned by these tests **in this order** (a later match overwrites an
earlier one; if none matches, the kind stays 0):

| Order | IDE bit | Kind | Known effect |
|---|---|---|---|
| 1 | `0x200` | 4 | Glass (breakable glass, kind A). |
| 2 | `0x400` | 5 | Glass (kind B; treated differently from A when placed, see [ipl.md](ipl.md)). |
| 3 | `0x800` | 7 | Garage door. |
| 4 | `0x2000` | 1 | Vegetation (sways in the wind). |
| 5 | `0x4000` | 2 | Vegetation (second kind, same sway). |
| 6 | `0x100000` | 6 | Graffiti tag (sprayable). |
| 7 | `0x400000` | 11 | Not usable as cover by peds. |
| 8 | `0x80000` | 10 | **[?]** |

The kind `0x8000` property is set between tests 5 and 6 but is independent of the kind.

`0x1000` selects the damageable model type (objs only). All other bits are ignored by the loader.
**[O]** The game's files also use `0x2`, `0x10`, `0x20`, `0x100`, `0x10000`, `0x20000`, `0x40000`:
these have no effect.

### Collision ownership

A new model owns its collision model by default. `weap`, `hier` and `peds` models are given shared
collision models that they do not own; a later collision file entry for them is skipped
([data-lists.md](data-lists.md), *Collision file entries*). Day/night twins share collision: when a
collision model is attached to one twin as owned, it is also attached to the other twin as not owned.
**[V]**

## 2D effects (2dfx) **[V]**

Every line starts with `modelId x y z type`. The effect is appended to the model's list of effects
(there is no check that the model exists, and no limit on the shared effect store). The position is
relative to the model. While the line is read, the current texture dictionary is `particle`, so
texture names in it are found in `MODELS\PARTICLE.TXD`.

The effect is added to the model **before** its type-specific fields are read. A line that stops
early leaves an effect with partly undefined fields **(original behaviour)**; an implementer should
zero the record first. The type is stored as one byte, but the choice of fields uses the full integer:
type 256 is stored as 0 and parsed as "other".

| Type | Effect | Remaining fields |
|---|---|---|
| 0 | Light | see below |
| 1 | Particle system | `name` |
| 2 | – | none (only the common fields) |
| 3 | Ped attractor | see below |
| 4 | – | none |
| 5 | (interior furniture group) | see below |
| 6 | Enter/exit marker | see below |
| 7 | Road sign | see below |
| 8 | Trigger point | `index` |
| 9 | Cover point | `dirX dirY coverType` |
| 10 | Escalator | see below |
| other | – | none |

All fields below come after the common `modelId x y z type`. "byte" means the integer is truncated
to its low 8 bits (signed or unsigned depends on the user of the field, not on the loader).

**Type 0, light.** `r g b a "corona" "shadow" farClip range coronaSize shadowSize shadowIntensity flash wet flare flags shadowZ dirX dirY dirZ`

- `r g b a`: colour, 4 bytes (integers).
- `"corona"`, `"shadow"`: texture names **in double quotes**. The corona name is the text between the
  first two `"` of the line; the shadow name is between the next two. Reading continues after the
  fourth `"`. (Quotes are mandatory: without them the original reads past the line.)
- `farClip`, `range`, `coronaSize`, `shadowSize`: floats (corona far clip distance, point-light
  range, corona size, shadow size).
- `shadowIntensity`, `flash`, `wet`, `flare`: bytes (shadow intensity; flash type; reflection on wet
  roads; lens-flare type).
- `flags`: 16 bits. **If bit `0x4` is set, bit `0x2` is cleared** after reading.
- `shadowZ`: byte (shadow z distance). `dirX dirY dirZ`: three bytes (a direction).
- Both textures are looked up by name in `particle` and kept.

The meaning of the light fields at run time is a render topic (phase 5).

**Type 1, particle.** `name`: the name of a particle system, a word of at most **47** characters
(longer overflows in the original).

**Type 3, ped attractor.** `attractorType v1 v2 v3 v4 v5 v6 v7 v8 v9 i1 i2 script`

- `attractorType`: byte. Nine floats in order (the game uses them as three vectors, the
  queue/use/forward directions **[?]**). `i1`, `i2`: bytes. `script`: a word of at most **7**
  characters (copied without a limit in the original).

**Type 5, interior furniture group** (name from the files that use it: `gen_int*.ide`, `int_veg.ide`)
**[?]** meaning. 33 fields:

In file order after `type` (names are logical, their meaning belongs to the interior pages):

| # | Read as | Default if missing | Stored as |
|---|---|---|---|
| 1 | int | undefined | byte `groupType` |
| 2, 3, 4 | float each | undefined | each **truncated toward zero** to an integer, then a byte: `w`, `d`, `h` |
| 5 | float | undefined | float `rotation` |
| 6 | int | undefined | byte `e1` |
| 7 | int | undefined | byte `e2` |
| 8 | int | −1 | byte `e3` |
| 9 | int | **50** | byte `e4` |
| 10 | int | −1 | byte `S0` |
| 11–33 | int each | −1 | bytes `S1`…`S23`, see below |

Field 11 + k (k = 0…22) goes to slot number (in this order of k):
1, 4, 5, 2, 3, 6, 7, 10, 11, 8, 9, 12, 15, 18, 21, 13, 16, 19, 22, 14, 17, 20, 23.
(So the last 12 values, read as 4 groups of 3, are stored as 3 groups of 4.) The byte names `w d h`
and `rotation` are guesses from the values in the files **[?]**.

**Type 6, enter/exit.** `f1 … f7 w b name c`: seven floats, `w` 16-bit, `b` byte, `name` a word
of which the first 8 bytes are kept (not terminated if 8 or longer), `c` byte. **[?]** field
meanings (entry/exit pages).

**Type 7, road sign.** `sizeX sizeY rotX rotY rotZ flags line1 line2 line3 line4`

- Five floats (the names follow the game's use **[?]**), `flags` 16-bit.
- Four words, the text lines. Each line keeps its **first 16 characters**; a missing line is a single
  space followed by zeros; a word shorter than 16 is padded with zeros; a word of 16 or more has no
  terminator. Underscores in the words are not converted here. The 64 bytes of text are kept with
  the effect; the sign's drawing data starts empty.

**Type 8, trigger point.** `index`: a 32-bit integer (undefined if missing).

**Type 9, cover point.** `dirX dirY coverType`: two floats, one byte.

**Type 10, escalator.** `x1 y1 z1 x2 y2 z2 x3 y3 z3 direction`: nine floats (three positions:
bottom, top, end **[?]** order), then `direction` stored as "not zero".

**Types 2, 4 and others**: nothing more is read; the effect has only position and type.

**[O]** The game's IDE files use only type 5 (97 lines). The other effects come from the model files
(the 2D effect plugin of the DFF format, its own page); this parser is the text form of the same
records.

## Behaviour

### Reading an IDE file **[V]**

1. The loading screen shows "Loading <file name>".
2. The file is read line by line (see *Lines*); each data line is handled by its section's parser
   at once, in file order.
3. Definitions are created immediately; nothing is loaded from the archives. The models' files are
   located when the archive directories are read ([data-lists.md](data-lists.md), late set-up) and
   loaded on demand by streaming.

## Interactions

- [data-lists.md](data-lists.md): which IDE files are read and when.
- [img-archive.md](img-archive.md): `.dff` / `.txd` / `.ifp` entries are matched to these names.
- [ipl.md](ipl.md): placements refer to models by ID.
- Handling, ped types, ped stats, animation groups, audio voice tables: looked up by name; they must
  be loaded before the IDE files (their own pages).

## Fidelity notes

- Commas are white space. `1,2` and `1 2` are the same.
- `objs` lines with a draw distance below 4 are re-read as "count" layouts: a distance of 1, 2 or 3
  is a **count**, not a distance.
- The game name of a vehicle keeps an underscore in first position, and is cut at 8 characters.
- Ped radio values are stored +1.
- Path sections have no effect.

## Open questions

- Meaning of model property `0x10` (IDE `0x80`), `0x100` (IDE `0x1`), `0x400` (IDE `0x8000`), kind 10.
- Vehicle `flags` and `compRules` meaning (vehicle pages).
- Units of the bike steering angle.
