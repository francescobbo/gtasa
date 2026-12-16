# Collision files (COL)

## Purpose

Every model that things can touch has a **collision model**: a simple shape made of spheres,
boxes and a triangle mesh, much lighter than the drawn model. Physics, the camera, bullets, peds'
feet, shadows and the line-of-sight tests all use it. Collision models are stored in `.col` files
(mostly inside the IMG archives, streamed with the map) and, for vehicles, inside the vehicle's
`.dff` file. This page specifies the file layout, how each record is converted to the in-memory
form, and how a record finds the model it belongs to.

## Concepts

- **Collision model**: one record. It has a bounding box and bounding sphere, and optionally
  *collision data*: spheres, boxes, a triangle mesh, face groups and a shadow mesh.
- **Record**: a COL file is a list of records, one per model, each with a 4-byte version tag.
  Versions: `COLL` (version 1), `COL2`, `COL3`, `COL4`.
- **Surface bytes**: each sphere, box and triangle carries a *material* (the surface type, see
  [surface-data.md](surface-data.md)) and a *lighting* byte; spheres and boxes also carry a
  *piece* byte.
- **Compressed vertex**: three signed 16-bit integers in units of 1/128 m.
- **Face group**: a box around a contiguous run of triangles, used to skip triangles quickly.
- **Shadow mesh**: a second triangle mesh used only to cast and receive shadows.
- **Collision slot**: each `.col` file inside an IMG archive is one streamable resource, a *slot*.
  A slot knows the range of model IDs its records belong to and a map rectangle; the streaming
  system loads and unloads whole slots as the player moves.
- **Owned collision**: a model either owns its collision model (loaded from a file, freed with the
  data) or uses a shared one made by the engine. Only owned collision is loaded from COL files.

## Data: file layout

All integers and floats are little-endian. Floats are IEEE single precision. Offsets in the
tables are from the start of the structure they describe.

### Record header (32 bytes) **[V]**

A COL file is records one after another, with no file header.

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Version tag: ASCII `COLL`, `COL2`, `COL3` or `COL4`. |
| 4 | 4 | Record size: number of bytes after this field (so the next record starts at record start + 8 + size). Unsigned. |
| 8 | 22 | Model name, ASCII, zero-terminated inside the 22 bytes. Bytes after the terminator are garbage in the game's files and must be ignored. |
| 30 | 2 | Model ID, unsigned. A hint only (see *Binding*). |

The record **body** starts at offset 32 and is `size − 24` bytes long.

**[O]** The game's files hold only `COLL` (the 6 records of `MODELS\COLL\WEAPONS.COL` and the other
loose files), `COL2` (885 records) and `COL3` (9270 records, including all vehicle collision). No
file uses `COL4`. The model-ID hint agrees with the ID-file number for 5890 of 10155 records in the
IMG archives; the other 4265 records are found by name.

### Version 1 body (`COLL`) **[V]**

The body is read in sequence. Counts are 4-byte fields; how much of each field is used is given in
the table, because it changes results for odd files.

| Part | Layout |
|---|---|
| Bounds (40 bytes) | radius; centre x, y, z; box min x, y, z; box max x, y, z (10 floats). |
| Sphere count | 4 bytes; only the low **16 bits** are used, as a signed number. |
| Spheres | 20 bytes each: radius (float); centre x, y, z (floats); material (byte); piece (byte); byte 18 (ignored); lighting (byte 19). |
| Line count | 4 bytes; only the **low byte** is used, as a signed number. |
| Lines | 24 bytes each (two points). **Skipped**: the engine never keeps version 1 lines. A count byte of 128–255 skips nothing (reads as negative). |
| Box count | 4 bytes; low 16 bits, signed. |
| Boxes | 28 bytes each: min x, y, z; max x, y, z (floats); material (byte 24); piece (byte 25); byte 26 (ignored); lighting (byte 27). |
| Vertex count | 4 bytes, signed 32-bit, all used. |
| Vertices | 12 bytes each: x, y, z floats. |
| Triangle count | 4 bytes; low 16 bits, signed. |
| Triangles | 16 bytes each: vertex indices a, b, c (4 bytes each, low 16 bits used); material (byte 12); bytes 13–14 (ignored); lighting (byte 15). |

Note the order of the bounds: **radius first**, unlike versions 2–4.

**[O]** In `WEAPONS.COL` the sphere surface bytes are 0, 0, 11, 187: the engine takes 187 (byte 19)
as the lighting value, not 11.

### Version 2–4 header (after the 32-byte record header) **[V]**

| Offset | Size | Content |
|---|---|---|
| 0x00 | 12 | Box min x, y, z |
| 0x0C | 12 | Box max x, y, z |
| 0x18 | 12 | Sphere centre x, y, z |
| 0x24 | 4 | Sphere radius |
| 0x28 | 2 | Sphere count (signed 16-bit) |
| 0x2A | 2 | Box count (signed 16-bit) |
| 0x2C | 2 | Triangle count (signed 16-bit) |
| 0x2E | 1 | Line count (byte) |
| 0x2F | 1 | Padding |
| 0x30 | 4 | Flags (only the low byte is read): see below |
| 0x34 | 4 | Spheres offset |
| 0x38 | 4 | Boxes offset |
| 0x3C | 4 | Lines offset |
| 0x40 | 4 | Vertices offset |
| 0x44 | 4 | Triangles offset |
| 0x48 | 4 | Not read (zero in the game's files) |
| 0x4C | 4 | `COL3`/`COL4` only: shadow triangle count (signed 32-bit) |
| 0x50 | 4 | `COL3`/`COL4` only: shadow vertices offset |
| 0x54 | 4 | `COL3`/`COL4` only: shadow triangles offset |
| 0x58 | 4 | `COL4` only: not read |

Header size: **0x4C** for `COL2`, **0x58** for `COL3`, **0x5C** for `COL4`.

**Offsets** count from **byte 4 of the record** (the record's size field), that is, from the body
start minus 28. An offset of 0 means "no array".

Flags:

| Bit | Value | Meaning |
|---|---|---|
| 1 | 0x02 | The model has collision volumes. The engine copies this bit; it does not count the arrays. |
| 3 | 0x08 | Face groups are present before the triangles. |
| 4 | 0x10 | **[O]** Set exactly when the record has a shadow mesh. The engine does not read it: it decides from the shadow count and offsets. |
| others | – | Not read. |

**[O]** In the game's files bit 1 is set exactly when the sphere, box or triangle count is not
zero. Records whose body holds only the header (no arrays at all) exist: 267 `COL2` and 1938
`COL3` records (models with bounds only).

### Version 2–4 arrays **[V]** (layout) **[O]** (order in the game's files)

The arrays follow the header. The game's files store them in this order, each starting right after
the previous one: spheres, boxes, vertices, (face groups), triangles, shadow vertices, shadow
triangles. The engine finds each array by its offset, so the order is not required.

| Array | Element size | Element layout |
|---|---|---|
| Spheres | 20 | centre x, y, z (floats); radius (float); material; piece; lighting; 1 unused byte |
| Boxes | 28 | min x, y, z; max x, y, z (floats); material; piece; lighting; 1 unused byte |
| Lines | 32 | start x, y, z, 4 unused bytes; end x, y, z, 4 unused bytes (layout from the engine's in-memory form; **[O]** no record of the game uses lines) |
| Vertices | 6 | x, y, z as signed 16-bit integers; metres = value ÷ 128 |
| Triangles | 8 | vertex indices a, b, c (unsigned 16-bit); material; lighting |
| Shadow vertices | 6 | as vertices |
| Shadow triangles | 8 | as triangles, indices into the shadow vertices |

Note the sphere layout differs from version 1: **centre first, then radius**.

The number of vertices is **not stored**. It is implied by the largest index the triangles use.
**[O]** The vertex array (and the shadow vertex array) is padded to a multiple of 4 bytes; in one
record of the game (in `seabed5.col`) the vertex array holds one unused vertex more.

**[O]** The unused fourth surface byte of spheres and boxes holds garbage in the game's files.

### Face groups **[V]** (layout) **[O]** (content)

When flag bit 3 is set, the bytes right before the triangle array hold the face groups and then a
4-byte group count:

```text
… vertices │ group 0 │ group 1 │ … │ group n−1 │ count n (4 bytes) │ triangles …
```

Each group is 28 bytes: box min x, y, z; box max x, y, z (floats); first triangle index; last
triangle index (signed 16-bit, inclusive).

**[O]** In the game's files (3612 records with groups, 36 435 groups): group 0 starts at triangle 0;
each group starts right after the previous one's last triangle; the last group ends at the last
triangle. Groups hold 1 to 60 triangles, mostly up to 50. Each box encloses its triangles'
vertices to within 0.01 m (the boxes were computed before the vertices were rounded to 1/128).

The engine visits the groups starting from the one **next to the count** (group n−1 in file
order) down to group 0. A collision test that stops at its first hits therefore sees the last
triangles first.

### Surface bytes **[V]**

| Byte | Meaning |
|---|---|
| Material | Surface type, 0–178: index into the surface table ([surface-data.md](surface-data.md)). |
| Piece | Spheres and boxes only. Which part of the object was hit. Used by vehicles and peds (body part numbers, vehicle part numbers; see the vehicle and ped pages, phase 3). |
| Lighting | Brightness of the surface for things drawn on it (shadows, particles, plants, bullet effects): low 4 bits = day brightness, high 4 bits = night brightness, each 0–15. |

The engine's brightness for a lighting byte *L* and a scale *s* is:

> day = s × (L mod 16) ÷ 15, night = s × (L div 16) ÷ 15,
> brightness = day × (1 − b) + night × b

where *b* is the renderer's current day/night balance (0 to 1; see the render pages, phase 5).
**[O]** The common value in the game's files is 187 (0xBB: day 11, night 11).

## Behaviour

### Loading a record into memory **[V]**

All four versions set the model's bounding box (min, max) and bounding sphere (centre, radius) from
the file. They differ in the rest.

**Version 1** (`COLL`):

1. Read the parts in sequence (table above).
2. Spheres, boxes and triangles are copied into separate arrays, keeping material, piece (spheres
   and boxes) and lighting.
3. Each vertex coordinate is converted to fixed point: multiply the float by 128.0 (in double
   precision), **truncate toward zero** to an integer and keep its **low 16 bits**. There is no
   clamp: a coordinate of 256 m or more wraps around. (A value too large for 32 bits gives 0.)
4. Lines are skipped (the model has no lines). No face groups, no shadow mesh.
5. The "has collision volumes" flag of the model is **set** if the sphere, box or triangle count
   is not zero (a negative 16-bit count also counts as not zero). The loader never clears it.

**Versions 2, 3, 4**:

1. The model's "has collision volumes" flag := flag bit 1 of the file (this can clear it).
2. If the body is exactly the header (no bytes after it), stop. The model keeps whatever data it
   had (normally none).
3. Otherwise copy everything after the header unchanged and turn the offsets into positions
   (offset 0 = no array). Counts: spheres, boxes, triangles (16-bit), lines (8-bit).
4. Face groups present := flag bit 3.
5. `COL2`: no shadow mesh. `COL3`/`COL4`: the shadow mesh exists only if the shadow triangles
   offset is not 0, the shadow vertices offset is not 0 **and** the shadow triangle count is
   greater than 0. If it exists, the shadow vertex count = largest index used by the shadow
   triangles + 1; otherwise 0.
6. The lines read from a version 2–4 file are plain lines (never the "disc" form, below).

No values are converted: version 2–4 vertices are already fixed point in the file.

**Vertex positions** are read back as value × 0.0078125 (= 1/128) in single precision. This is
exact for every 16-bit value.

### Binding records to models **[V]**

#### Loose COL files (`COLFILE` lines)

A `COLFILE` line in `DATA\DEFAULT.DAT` or `DATA\GTA.DAT` (see `formats/data-files.md`) loads a
file at start-up into collision slot 0. The text from the 11th character of the line is the path;
the number after `COLFILE` is not read. For each record:

1. Read the 8-byte tag and size, then 24 bytes (name and ID; the ID is ignored), then size − 24
   bytes of body into a buffer of **32 768 bytes**. A larger record overflows it **(original
   bug)**.
2. An unknown tag keeps the version of the previous record.
3. Find the model by name among all models. Skip the record if there is no such model or the model
   does not own its collision.
4. If the model already has a collision model, load the record into it. If it has none, the engine
   creates one and gives it to the model, but then loads the record into the collision model of the
   **previous** matched record (for the first record: an undefined one). **(original bug)** The new
   collision model stays empty.
5. Record slot 0 as the collision model's slot.

**[D]** The game loads only `MODELS\COLL\WEAPONS.COL` this way (`VEHICLES.COL` is commented out).
Its five records name weapon models, which use the engine's shared weapon collision and do not own
it, so the file changes nothing in the game as shipped. The bug in step 4 is never reached.

#### Collision files in IMG archives

Each `.col` entry of an IMG archive becomes a **new** collision slot (the engine never reuses a
slot by name; see [img-archive.md](img-archive.md)). Up to **255** slots exist; slot 0 (`generic`)
is created first, so the archive files get slots from 1 upward. Slot properties set from the file
name (without extension), compared case-insensitively:

| Property | File names |
|---|---|
| Procedural (never unloaded by the area logic) | exactly `procobj`, `proc_int`, `proc_int2` |
| Interior | starting with `int_la`, `int_sf`, `int_veg`, `int_cont`, `gen_int1` … `gen_int5`, `gen_intb`, `savehous`, `levelmap`, `stadint`; or exactly `props`, `props2` |

A new slot has an empty model ID range (minimum 32767, maximum −32768) and an empty rectangle
(min x and min y = 1 000 000, max x and max y = −1 000 000).

When the streaming system has read a slot's file, the engine walks the records. The walk goes on
while more than 8 bytes remain (an unsigned comparison), steps by size + 8, and **ends at the first
unknown tag**. For each record:

1. Copy the 22-byte name. Take the 16-bit ID.
2. Find the model: if the ID is below 20 000, take the model with that ID. If there is no such
   model, or its name hash differs from the record name's (case-insensitive), search by name (see
   below). If the ID is 20 000 or more, the model found for the **previous record** is tested
   instead, and searched again only if its name hash differs.
3. **First load of the slot** (its ID range is still empty): the search is over all models. When
   a model is found, the slot's ID range grows to include its ID (whether or not it owns its
   collision). If the model owns its collision, a **new** collision model is created, loaded and
   given to it; the previous one is not freed.
4. **Later loads** (the range is known): the search is only among model IDs inside the slot's
   range, inclusive. If the model owns its collision, its existing collision model is reloaded (one
   is created if missing). After loading, if the model is a plain single-mesh object, the engine
   updates its procedural-object flag (see the procedural objects page, phase 5).
5. The collision model records this slot as its slot.

At start-up, just before the first `IPL` line of `GTA.DAT` is processed, the engine loads every
slot once (request, load, remove) so that every model gets its bounding box and the slot ranges
are known. After the whole of `GTA.DAT` is processed, the slot rectangles are finished (below) and
every slot that the streaming system does not hold is removed again. **[V]** The collision cache file
(`MODELS\CINFO.BIN`) is never read or written in this exe, so collision info is always built from
the COL files (dead in the original, see [core/startup.md](../core/startup.md#collision-cache-cinfobin)).

#### Slot rectangle **[V]**

While the map placement files are read, each placed entity whose model has a collision model with
the "has collision volumes" flag and a slot other than 0 grows its slot's rectangle to include the
entity's bounding rectangle. If the flag is clear, the entity is marked as **not using collision**.
After all placements are read, each slot's rectangle grows by **120 m** on every side. The
streaming system uses these rectangles to decide which slots to load (phase 2).

#### Unloading a slot **[V]**

When a slot is removed, every model in its ID range that owns its collision model, and whose
collision model's slot is this slot, loses its collision data (spheres, boxes, mesh). The bounding
box and sphere stay, so far-away objects keep their bounds.

#### Sharing with a paired model **[V]**

When a model is given an owned collision model and it has a time-of-day pair model (a model that
replaces it at certain hours; see the IDE page), the pair model gets the **same** collision model,
marked as not owned.

### Collision inside vehicle DFF files **[V]**

A vehicle `.dff` can carry its collision model in a RenderWare extension chunk of the clump, plugin
ID **0x0253F2FA** (see `formats/dff.md` for chunks). The chunk data is a whole COL record (32-byte
header and body). The engine:

1. Reads the chunk into a buffer of **16 384 bytes** (a larger chunk overflows it, original
   limit).
2. Loads it by tag: `COLL`, `COL2`, `COL3`, `COL4`, with size = header size field − 24. The name
   and ID in the header are ignored. For any **other tag**, the engine loads the chunk data as a
   version 1 **body without the 32-byte header** (bounds at offset 0).
3. Converts the data to separately allocated arrays. **Face groups are lost** in this conversion
   (only spheres, lines, boxes, vertices, triangles and shadow mesh are copied).
4. Gives the collision model to the vehicle as owned, and marks the model "collision comes with
   the model file": unloading the model frees its collision.

The chunk is read only while a vehicle model is being loaded. **[O]** All 209 vehicle DFFs in
`GTA3.IMG` carry one: 206 `COL3` records with flags 0x12 (volumes + shadow mesh), 6 with flags 0x02;
`rccam.dff` and `bloodrb.dff` hold a headerless version 1 body (the "other tag" case). The record
name in the chunk is the model name plus `_col`.

### Engine-made collision models **[V]**

When the IDE files are read, every model of the `weap`, `peds` and `hier` sections is given a
collision model shared by its whole section, as not owned. COL records naming such models are
skipped. What the engine puts into these shared models is described on the model pages (phase 2).
**[?]**

## Interactions

- [img-archive.md](img-archive.md): `.col` entries become collision slots.
- `formats/data-files.md`: `COLFILE` lines; IDE files define the models and their time pairs.
- `formats/dff.md`: the vehicle clump extension chunk.
- [surface-data.md](surface-data.md): material byte → surface properties.
- Streaming: slot loading by area, the collision model pool ([streaming.md](../streaming/streaming.md)). The `CINFO.BIN` cache: [core/startup.md](../core/startup.md#collision-cache-cinfobin).
- Physics ([physics/collision.md](../physics/collision.md)): uses spheres, boxes, triangles, face groups; computes triangle planes at
  run time. Vehicles build their suspension lines (discs for monster trucks) at run time from the
  wheel dummies and the handling data, not from the file: see [vehicles/suspension-and-wheels.md](../vehicles/suspension-and-wheels.md).
- Shadows and weather (phase 5): the shadow mesh and the lighting bytes.

## Fidelity notes

- **Version 1 and version 2+ store spheres differently** (radius first vs centre first) and the
  bounds differently (radius, centre, min, max vs min, max, centre, radius).
- Version 1 vertices are truncated, not rounded, to 1/128 m. 0.0078 becomes 0, −0.0078 becomes 0.
- Version 1 lighting comes from the **fourth** surface byte of spheres and boxes and the **last**
  byte of a triangle.
- Version 1 counts are only partly read: spheres, boxes and triangles 16 bits, lines 8 bits.
- The "has collision volumes" flag of versions 2–4 is trusted from the file, not computed. A
  model whose flag is clear makes its placed entities ignore collision even if the record has
  triangles.
- In a streamed slot, the first load decides the ID range; later loads only find models inside it.
  A record whose model ID hint is wrong and whose model lies outside the range is silently skipped
  on later loads.
- Collision models come from a pool of **10 150**; the first load of a slot creates a new one for
  every owning model it finds.
- A record name that fills all 22 bytes has no terminator; the hash then reads past it
  **(original bug)**. No file of the game has such a name.

## Open questions

None. (Suspension lines: answered in [vehicles/suspension-and-wheels.md](../vehicles/suspension-and-wheels.md).)
