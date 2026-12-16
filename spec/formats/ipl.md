# Item placement files (IPL)

## Purpose

IPL files place the world: every building, tree, lamp post and interior object is an **instance**
of a model (from the IDE files, [ide.md](ide.md)) at a position and rotation. The text IPL files
named in `GTA.DAT` also declare map zones, cull and mirror zones, occluders, garages, entrances and
exits, pickups, stunt jumps, time-cycle boxes and audio zones. Most instances are not in the text
files: they are in **binary streamed IPL** files inside `GTA3.IMG`, which the engine loads and
unloads as the player moves. The text files hold the far-away **LOD** (level of detail) models that
are always present; the streamed files hold the detailed models and point to their LOD parents.

## Concepts

- **Instance**: one placed model: model ID, position, rotation, interior (area) number, flags, LOD
  index.
- **Area (interior) code**: 0 is the outside world; other numbers are interiors. Entities of other
  areas are not drawn or collided with while the player is in another area (world pages, phase 2).
- **LOD parent**: a low-detail model drawn instead of a group of detailed instances when they are
  far away or not loaded. An instance names its LOD parent by **index into the instance list of the
  text IPL file it belongs to**. −1 means none.
- **Text IPL**: a file listed in `GTA.DAT`, read once at start-up.
- **Streamed IPL**: an IMG entry `<name>_stream<N>.ipl` (binary). It belongs to the text IPL
  `<name>.ipl`: its LOD indexes refer to that text file's instances.
- **IPL slot**: the engine's record for one streamed IPL file: name, bounding rectangle, loaded
  state, interior flag, the text IPL it belongs to. There are **256** slots; slot 0 is named
  `generic` and is never used for a file.
- **Mission IPL**: an IPL entry in the archive without `_stream` in its name (`barriers1.ipl`,
  `barriers2.ipl`, `carter.ipl`, `crack.ipl`, `truthsfarm.ipl`); scripts load and unload these
  (script pages, phase 4).

## Data: text IPL **[V]**

Same line rules as IDE files ([ide.md](ide.md), *Lines*): commas are spaces, `#` lines and empty
lines skipped, a section opens with a line whose first 4 characters are its name, and a line
starting with `end` closes it.

| Section | Content | Parser |
|---|---|---|
| `inst` | Instances | below |
| `zone` | Map zones | below |
| `cull` | Cull zones and mirror zones | below |
| `occl` | Occluders | below |
| `grge` | Garages | below |
| `enex` | Entrances / exits | below |
| `pick` | Pickups | below |
| `cars` | Parked car generators | below |
| `jump` | Unique stunt jumps | below |
| `tcyc` | Time-cycle modifier boxes | below |
| `auzo` | Audio zones | below |
| `mult` | – | recognised; its lines are ignored |
| `path` | – | see below: **stops the file** |

### inst

`id model area_and_flags x y z qx qy qz qw lod`

- `id`: model ID. `model`: model name, **ignored** (the ID decides).
- `area_and_flags`: integer. Low 8 bits: area code. Higher bits: instance flags (*Instance flags*).
- `x y z`: position (metres, world).
- `qx qy qz qw`: rotation as a quaternion.
- `lod`: index of the LOD parent among this file's `inst` lines (0-based, in file order), or −1.

The model name is read into a 24-byte buffer (longer overflows in the original). The field count is
not checked. An instance whose model ID has no definition **crashes the original** (the entity is
missing when LODs are linked); an implementer should skip the line.

### zone **[V]**

`name type x1 y1 z1 x2 y2 z2 level text` (10 fields required, else the line is ignored): a named box.
`level` is passed as a byte. Zone meaning: zones page (phase 2).

### cull

Two forms:

- 14 fields `cx cy cz ax ay zBottom bx by zTop flags nx ny nz mirror`: a **mirror zone**.
- otherwise `cx cy cz ax ay zBottom bx by zTop flags unused`: a **cull zone** with `flags` (the 11th
  field is read and ignored).

`(cx,cy,cz)` is the centre; `(ax,ay)` and `(bx,by)` are the two half-axis vectors of the zone's
rotated rectangle **[?]** (render/world pages). For a mirror zone the last four values are handed on
in the order `mirror, nx, ny, nz`; their names are not proven by this code.

### occl

`x y z width length height rotZ [rotY rotX flags]` (the last three default to 0). The occluder's
stored centre height is `z + height × 0.5` (the file gives the bottom). The occluder is an
**interior** occluder if characters 7, 6 and 5 from the end of the file name are `i`, `n`, `t`
(case-sensitive; meant for names like `occluint.ipl`). **(original bug)** Names from `GTA.DAT` end
with a space ([data-lists.md](data-lists.md), *Fidelity notes*), which shifts the test by one
character: `occluint.ipl` is **not** recognised, and no occluder of the game is an interior occluder.
`rotZ` has no default (a line with fewer than 7 values gives an undefined rotation).

### grge **[V]**

`x1 y1 z1 x2 y2 x3 y3 zTop flags type name` (11 fields required). `type` is passed as a byte,
`flags` as a byte. Garage meaning: garages page (phase 4).

### enex

`x y z angle sizeX sizeY unused exitX exitY exitZ exitAngle area flags "name" e1 e2 e3 e4`

- 11 floats, `area` (passed as a byte), `flags` (integer), a quoted name, four integers.
- Name: the word after `flags` (at most 31 characters); the last `"` in it is cut and the first
  character is skipped. The name cannot contain spaces. Without a `"`, the entry has no name.
- Fields are not checked: a short line leaves values undefined.
- The four trailing integers, in file order, are read into: `e1` (no default), `e4` (default 2),
  `e2` (default 0), `e3` (default 24). **[?]** meanings (entry/exit pages).
- After the entry is created, the bits `0x01`…`0x80` of `flags` are also set in the entry's flags.

### pick

`weapon x y z` (4 fields required): a weapon pickup placed at start of game. The weapon type is
mapped to the pickup model (table below); other weapon types are ignored. The pickup is created as
"on a timer" (respawning) with default ammo. See the pickups page (phase 4).

| Weapon type | Model | Weapon type | Model | Weapon type | Model |
|---|---|---|---|---|---|
| 4 | 331 | 21 | 349 | 38 | 326 |
| 5 | 334 | 22 | 351 | 39 | 327 |
| 6 | 335 | 23 | 372 | 40 | 328 |
| 9 | 333 | 24 | 352 | 41 | 330 |
| 10 | 336 | 25 | 353 | 43 | 343 |
| 11 | 337 | 26 | 355 | 44 | 362 |
| 12 | 338 | 27 | 356 | 45 | 351 |
| 13 | 339 | 28 | 357 | 46 | 359 |
| 14 | 341 | 29 | 358 | 47 | 360 |
| 15 | 344 | 31 | 361 | 48 | 364 |
| 16 | 342 | 32 | 362 | 49 | 365 |
| 17 | 363 | 33 | 321 | 50 | 366 |
| 18 | 346 | 34 | 322 | 51 | 367 |
| 19 | 347 | 35 | 323 | 52 | 368 |
| 20 | 348 | 36 | 324 | 53 | 369 |
| | | 37 | 325 | 54 | 370 |
| | | | | 55 | 371 |

Weapon types 0–3, 7, 8, 30, 42 and above 55 are ignored. (The table is the original's, including
its oddities: 32 and 44 give the same model, 22 and 45 too.) The pickup is created with: the
model, pickup type 2, ammo 0, and the remaining arguments 0/false (pickups page).

### cars

`x y z angle model colour1 colour2 flags alarm doorLock minDelay maxDelay` (12 fields required):
see *Car generator record* (same values as the binary record).

### jump

16 fields, all required (else the line is ignored): start box `minX minY minZ maxX maxY maxZ`,
landing box (same), camera position `x y z`, reward (integer).

### tcyc

`minX minY minZ maxX maxY maxZ farClip extraColour strength falloff [x11] [lodMultiplier]`: a box
(the two corners are passed through a min/max box set-up), far clip distance (integer), extra colour
index (integer), strength, falloff (default 100), then the LOD distance multiplier: the 12th field
if present, else the 11th field if present, else 1.0. (The game's 8 `tcyc` lines have 11 fields.)

### auzo **[V]**

`name id on x1 y1 z1 x2 y2 z2` (9 fields): an audio box zone; otherwise `name id on x y z radius`: a
sphere zone. `id` is 16-bit, `on` is "not zero".

### path

Path sections are not parsed. **(original bug)** The first line inside a `path` section that is not
`end` **stops reading the whole file**: every line after it, in any section, is ignored. The game's
`paths*.ipl` files are affected (nothing in them after the first path header is read) without
consequence: all path data comes from `nodes*.dat` (see [path-nodes.md](path-nodes.md)). An empty
`path` / `end` pair (as in most map IPLs) is harmless.

## Data: binary streamed IPL **[O]** (layout) / **[V]** (what is read)

All integers little-endian. The file starts with a 76-byte header:

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | `bnry` |
| 4 | 4 | Number of instances. **The engine reads only the low 16 bits, signed** (≤ 0 = none). |
| 8 | 4 | Count of an unused section (0 in all game files) |
| 12 | 4 | Count of an unused section (0) |
| 16 | 4 | Count of an unused section (0) |
| 20 | 4 | Number of car generators (low 16 bits, signed, as above) |
| 24 | 4 | Count of an unused section (0) |
| 28 | 4 | Byte offset of the instances (from the file start; 76 in all files) |
| 32 | 4 | Size field, 0 in all files, not read |
| 36–59 | 24 | Offset/size pairs of the three unused sections (0) |
| 60 | 4 | Byte offset of the car generators |
| 64 | 4 | Size field (0, not read) |
| 68 | 8 | Offset/size of the last unused section (0) |

Instance record, 40 bytes:

| Offset | Size | Content |
|---|---|---|
| 0 | 12 | Position x, y, z (float) |
| 12 | 16 | Rotation quaternion x, y, z, w (float) |
| 28 | 4 | Model ID |
| 32 | 4 | Area code (low 8 bits) and instance flags |
| 36 | 4 | LOD index into the owning text IPL's instances, or −1 |

### Car generator record, 48 bytes

| Offset | Size | Content |
|---|---|---|
| 0 | 12 | Position x, y, z (float) |
| 12 | 4 | Angle, **radians** (converted to degrees, then to the generator's 1-byte angle) |
| 16 | 4 | Model ID, or −1 (any; chosen at spawn time) |
| 20 | 4 | Colour 1 (−1 = random) |
| 24 | 4 | Colour 2 (−1 = random) |
| 28 | 4 | Flags: bit 0 "always spawn" **[?]**, bit 1 a second flag passed to the generator **[?]** |
| 32 | 4 | Alarm chance (percent, byte) |
| 36 | 4 | Door lock chance (percent, byte) |
| 40 | 4 | Minimum delay (16-bit) |
| 44 | 4 | Maximum delay (16-bit; −1 in the files becomes 65535) |

A generator with a model outside 400–630 (and not −1) is not created. Positions are kept with a
precision of 1/8 m (16-bit, so within ±4096 m). The car generator pages (phase 3) own the rest.

**[O]** `GTA3.IMG` holds 164 IPL entries, all binary: 159 streamed files of 26 text IPLs
(`lae_stream0` … `lae_stream5`, …) and the 5 mission files. 36569 instances (4648 with a LOD
parent), 1043 car generators (742 with model −1). Areas used: 0, 1, 2, 10, 13, 14, 17, 18.
Instance flag bits used: `0x100`, `0x200`, `0x400`, `0x800`, `0x1000`. All quaternions are unit
length.

## Behaviour

### Creating an entity from an instance **[V]**

Used for text and binary instances alike.

1. Look up the model definition by ID. None → no entity.
2. Entity class:
   - The model has **no object data record** (no line in `OBJECT.DAT`): a **building**; an
     **animated building** if the model is an `anim` model with an animation ([ide.md](ide.md)).
     If the model has property `0x10` (IDE flag `0x80`), the entity gets the matching entity flag
     **[?]** meaning. If the model's draw distance is below **2.0** the entity is made **not
     visible** **[D]** (the entity flag cleared is the "visible" one in the world pages' naming).
   - Otherwise: a **dummy** (a placeholder that becomes a dynamic object when the player comes near;
     world/objects pages). If the model is glass and its kind is not 5 (IDE `0x400`), the entity is
     made not visible (glass is drawn by the glass system).
3. Rotation (comparisons in double precision against 0.05000000074505806):
   - If |qx| > 0.05 or |qy| > 0.05, or (flag `0x200` set and qx ≠ 0 and qy ≠ 0): the entity gets a
     full matrix built from the quaternion **(−qx, −qy, −qz, qw)** (the file stores the inverse
     rotation).
   - Otherwise only a heading (rotation about z): heading = −2·acos(qw) if qz ≥ 0, else +2·acos(qw)
     (radians; acos computed in single precision). The flag `0x200` therefore forces a full matrix
     for slightly tilted objects.
4. Position := (x, y, z).
5. Instance flags → entity flags (*Instance flags*). Area code := low 8 bits of the flags field.
   LOD index stored for later linking.
6. The model named `traincross2` (railway crossing barrier) gets a matrix tilted by **1.3508849**
   rad (about 77.4°) about its own x axis **[D]** (axis per the matrix helper's name).
7. If the model has a collision model:
   - if the collision model is marked empty (no geometry, a flag of the collision format), the
     entity is made **not collidable** **[D]**;
   - else, if the collision model belongs to a collision file slot other than 0, that slot's
     bounding rectangle grows to include the entity's bounding rectangle;
   - in both cases: if (collision box minimum z + entity z) < 0, the entity is marked
     **underwater** (as with instance flag `0x400`).

### Instance flags **[V]** (mapping) / **[?]** (meaning)

| Bit | Effect |
|---|---|
| `0x100` | Sets an entity flag **[?]** meaning. |
| `0x200` | Forces a full rotation matrix (step 3). |
| `0x400` | Marks the entity **underwater**: drawn in the underwater alpha list; a LOD parent with this flag is drawn with the detailed entities, not in the LOD pass. |
| `0x800` | Sets an entity flag that vehicles copy from the building they stand on **[?]** meaning (tunnel-related by the files' use). |
| `0x1000` | As `0x800`, a second such flag **[?]**. |
| bits 0–7 | Area code. |

### LOD linking (text IPL) **[V]**

After the streamed files of a text IPL have been loaded (*Streamed files of a text IPL*), with *n*
text instances and *m* captured streamed entities:

1. For each text instance: LOD index −1 → no parent; otherwise the parent is text instance number
   *index* (not checked) and the parent's child counter (8 bits, wraps) increases by 1.
2. For each entity i = 0 … n + m − 1 (text instances first, then the captured ones):
   1. Without a valid bounds cache, captured entities are recorded in the cache first. With a valid
      cache, captured entities are skipped entirely in this step (none were captured anyway).
   2. **Big building test**: if the entity has at least one LOD child, or
      (model draw distance × LOD distance factor) > **300** (single precision), the entity is made a
      big building: it is drawn by the LOD pass, from far away, and its **model** is marked as a
      big-building model. Making an entity a big building also clears its "uses collision" flag,
      so **big buildings never collide** (see [core/entities.md](../core/entities.md)). The LOD distance factor is the camera's run-time draw-distance factor
      **[?]** its value during start-up (it may still be 0, which makes the test depend on children
      only).
   3. If the entity has a parent:
      - parent has exactly **one** child: if the entity is underwater, so is the parent; and if the
        child's model has a collision model different from the parent model's, the parent model's own
        collision is deleted and it uses the child's (not owned). (A single-child LOD collides like
        its detailed model.)
      - parent has several children: if the entity's model is a big-building model (step 2, which
        may have been set by another instance of the same model), its draw distance becomes **400**
        (this changes the model, so every instance of it); otherwise the link is **removed**: the
        entity gets no parent and the parent's child counter decreases by 1.
3. The bounds cache records the text instances, then every text instance is added to the world.
   Captured streamed entities are already in the world.

Consequence: a detailed model that is not itself a big building can only keep a LOD parent that has
exactly one child.

### IPL slots **[V]**

At start-up the IPL store creates 256 slots, the slot `generic` (slot 0), and a quad tree over the
square −3000…+3000 m (x and y) with 3 levels, which finds the slots whose rectangle contains a point.
Then the archive directory loader ([img-archive.md](img-archive.md)) creates one slot per `.ipl`
entry, named after the entry without extension (`lae_stream0`). A new slot has:

- an **empty** rectangle (left = top = 1 000 000, right = bottom = −1 000 000);
- no owning text IPL (LOD list −1), not loaded, not interior, not large;
- **dynamic streaming disabled**: the slot is not loaded or unloaded automatically until a text IPL
  claims it (next section) or a script enables it.

Slot names are compared case-insensitively. A slot name is at most 17 characters (longer overflows
in the original).

### Reading a text IPL **[V]**

1. The instance counter is reset. The file is read line by line, sections as in *Data*.
2. `inst` lines create entities at once (*Creating an entity*) and append them to the file's
   instance list, in file order. The **LOD index** of each entity is kept as a number for now.
3. Other sections call their systems at once (`cars` lines with IPL number 0: such car generators
   belong to no slot and are never removed).
4. At the end of the file, if it had instances, its instance list is kept for good as a **LOD list**
   (numbered in creation order).
5. **Claim the streamed files** (*Streamed files of a text IPL*).
6. **Link LODs** (*LOD linking*), then add all instances of the text file to the world.
7. Unload again every streamed IPL claimed by this file (they were loaded in step 5 only to compute
   their bounds and to link LODs). From now on streaming loads them when needed.

### Streamed files of a text IPL **[V]**

Given the text file's path:

1. Base name = the characters after the last `\` up to the first `.` (`DATA\MAPS\LA\LAe.IPL` →
   `LAe`). If there is no `\` or no `.`, stop: nothing is claimed.
2. The file is an **interior** file if the base name is, ignoring case, one of: `gen_int1`,
   `gen_int2`, `gen_int3`, `gen_int4`, `gen_int5`, `gen_intb`, `savehous`, `stadint`, `int_la`,
   `int_sf`, `int_veg`, `int_cont`, `levelmap`.
3. Prefix = base name + `_stream`. Every slot whose name **begins with** this prefix (ignoring case)
   is claimed: it records this text file's LOD list, the interior flag, and dynamic streaming is
   enabled. Each claimed slot is requested from streaming.
4. All requests are loaded at once (*Loading a streamed IPL*). While this happens, each streamed
   entity that has a LOD parent is also appended to a **capture list** (right after the text file's
   instances), used by *LOD linking*.

The bounds cache is never valid in this exe (dead in the original, see [core/startup.md](../core/startup.md#collision-cache-cinfobin)); for reference: if it were valid, step 3 instead copies each claimed slot's record from the cache
(rectangle and flags; the LOD list and interior flag set in step 3 are kept), marks it not loaded,
and puts it in the quad tree; nothing is loaded and nothing is captured.

### Loading a streamed IPL **[V]**

Called by streaming with the file's data. Text data (not starting with `bnry`) is also accepted: only
its `inst` sections are read, with the text `inst` syntax; its other sections, including `cars`, are
ignored.

For each instance, in file order:

1. Create the entity (*Creating an entity*) and record the slot number in it.
2. LOD: if the LOD index is −1, no parent. Otherwise the parent is entry *index* of the slot's LOD
   list, and the parent's **child counter** (8 bits) increases by 1. (A slot without a LOD list and
   an instance with a LOD index crash the original.)
3. Add the entity to the world; widen the slot's record of which building / dummy pool entries it
   created (used to delete them on unload).

**First load** (the slot's rectangle is still empty), in addition:

- If capturing (step 4 above), the entity is appended to the capture list when it has a parent.
- If the model's draw distance is above **150**, the slot is marked **large**.
- The slot's rectangle grows to include the entity's bounding rectangle.
- **No car generators are created.**
- After all instances: the rectangle is widened on all four sides by **350** m if large, else
  **200** m; it is stored in the bounds cache; the slot is inserted into the quad tree. The rectangle
  is never recomputed afterwards. A file with no instances keeps the empty rectangle, widened (still
  empty in practice).

**Later loads** (rectangle known): no capture, no rectangle change; then, for binary data only, every
car generator record is added with this slot's number (*Car generator record*), even when the file
has no instances.

The slot is then marked loaded.

Unloading a slot deletes every building, dummy and object entity that carries its slot number (an
object made from a dummy puts the dummy back into the world first) and every car generator of the
slot.

### Bounds of slots no text IPL claimed **[V]**

At the end of a data list ([data-lists.md](data-lists.md), end steps), every slot 1–255 whose rectangle
is still empty (the mission IPLs) is loaded once and unloaded again, which computes its rectangle (as a
first load). With a valid cache, the cached record is copied in instead (all of it) and the slot goes
into the quad tree.

### Streaming the IPLs while playing **[V]**

Every frame the streaming system (phase 2) calls this with the camera/player position, unless IPL
loading is disabled:

1. **Look-ahead**: if the player exists, the call allows look-ahead, and the player is in a vehicle,
   then x += d(vx) and y += d(vy), where d(v) = v × 80 (v in the game's speed unit per frame)
   **clamped only from above at 40**. **(original bug)** There is no lower clamp: driving towards −x
   or −y moves the point up to any distance backwards (speed −2 gives −160).
2. Mark the slots around the point as **required** for the player's area (*Required test*); also
   around a pending "extra" position (set by scripts) for the current area; also around every
   vehicle and ped held by the mission clean-up list (vehicles that are not attached and whose status
   is 2, 3 or 4; peds that are not attached and not in the two dead/dying states), unless flagged as
   not needing streaming, each with the reduced test in that entity's own area.
3. For each slot 1–255 with dynamic streaming enabled:
   - required and not loaded → request it with request flags `0x18`: "keep the request" (`0x08`) plus "priority" (`0x10`) **[V]** (see [streaming.md](../streaming/streaming.md));
   - not required and loaded → unload it; if the slot is marked "ignore when deleted", disable its
     dynamic streaming.
   - Clear its required mark (only on the "required" path; marks of disabled slots stay).
4. Clear the pending extra position, unless the call was without look-ahead.

### Required test **[V]**

A point (x, y, z) and an area number (−1 = the player's area, or the current area if there is no
player):

- If area ≠ 0 and z ≥ **900**: only **interior** slots whose rectangle shrunk by **140** m on each
  side contains the point.
- Else if area ≠ the current area: slots whose rectangle shrunk by **160** m contains the point;
  for area 0 only non-interior slots, otherwise only interior slots.
- Else: non-interior slots whose rectangle contains the point; interior slots only if area ≠ 0 and
  the rectangle shrunk by 140 contains the point.

"Contains" is inclusive on all sides.

### Loading at once **[V]**

When the game must have the IPLs now (teleport, start of game, script), with the player in the
current area: the required test runs; each required, dynamically streamed slot whose rectangle shrunk
by **190** m contains the point and that is not loaded is requested and loaded immediately (the game
clock is suspended meanwhile; the message `LOADCOL` is shown unless the screen is fading). A request
variant (scripts) only requests the slots (same 190 m inset, no area check, also slots with dynamic
streaming disabled).

## Interactions

- [ide.md](ide.md): model IDs and their properties.
- [img-archive.md](img-archive.md): streamed IPLs are archive entries; each gets an IPL slot named
  after the entry (without `.ipl`).
- [data-lists.md](data-lists.md): which text IPLs are read, and the late set-up.
- [path-nodes.md](path-nodes.md): path data (not from IPL files).
- Zones, garages, entrances/exits, pickups, stunt jumps, time cycle, audio zones, car generators:
  their own pages.

## Fidelity notes

- The LOD index of a streamed instance refers to the **text** IPL's instances, not to the streamed
  file. The text file and its `_stream` files must be loaded together for indexes to make sense.
- Slot matching is by **name prefix**: `lae_stream` also matches any slot that merely starts with it.
- The text IPL's `path` section stops the file **(original bug)**; `mult` is ignored.
- Car generators in text IPLs have IPL number 0; those in binary files are created only from the
  second load of a slot on (the first load at start-up only computes bounds).
- Slot rectangles are widened once (200 or 350 m) and never shrink. The required tests then shrink
  them again (140, 160, 190 m): the effective load distance depends on which test is used.
- Look-ahead has no lower clamp **(original bug)**.
- The big-building test multiplies by a run-time camera factor: an implementer must decide its value
  at start-up (see *Open questions*).
- Changing a model's draw distance to 400 in LOD linking is global to the model.
- Instance counts in binary files are 16-bit.
- Quaternions are stored inverted.

## Open questions

- Value of the LOD distance factor (camera draw-distance factor) while the map loads at start-up.
- Meanings of the entity flags set by instance flags `0x100`, `0x800`, `0x1000` and model property
  `0x10`.
- Meaning of the four trailing `enex` integers and of the car generator flag bit 1.
- The four unused section counts of the binary header (always 0 in the game's files).
