# Models (DFF)

## Purpose

A `.dff` file holds one model: its node hierarchy, its meshes with materials and texture names,
and the extra data the game needs to draw and use it (night lighting, reflections, 2D effects such
as lights and particles, breakable pieces, collision for vehicles, bone data for characters). The
format is a RenderWare clump written as a chunk stream ([rw-stream.md](rw-stream.md)) plus
Rockstar's own plugin chunks. This page describes every chunk the game's model files contain and
what the engine does with each when it loads a model.

## Concepts

- **Clump**: the model. It owns a frame hierarchy, a list of atomics, and (in some files) lights.
- **Frame**: a node with a local transform and a parent. The first frame is the root.
- **Atomic**: a drawable: it links one geometry to one frame.
- **Geometry**: a mesh: vertices (positions, optional normals, prelit colours, texture
  coordinates), triangles, and the list of materials its triangles use.
- **Material**: a colour, lighting coefficients and an optional texture reference (by name; the
  texture itself lives in a texture dictionary, [txd.md](txd.md)).
- **Prelit colour**: a per-vertex RGBA colour baked by the artists' lighting tool. Buildings are
  drawn with it instead of (or in addition to) dynamic lighting.
- **Night colours**: a second set of prelit colours for night time. The engine blends between the
  two sets by time of day.
- **Plugin data**: extra per-object data in extension chunks (see [rw-stream.md](rw-stream.md)).

## Data: file layout

All integers little-endian, floats IEEE-754 single precision. "Find X" means the chunk search of
[rw-stream.md](rw-stream.md): chunks of other types in front are skipped.

### Top level **[O]**

A model file contains one clump chunk (`0x10`), with two exceptions found in the game's files:

| Layout | Files |
|---|---|
| clump | 14,989 files in `GTA3.IMG` / `GTA_INT.IMG`, the loose `MODELS\GRASS\*.DFF` and `MODELS\GENERIC\*.DFF` |
| UV-animation dictionary (`0x2B`), then clump | 25 files (animated signs and water) |
| three clumps one after another | the 152 clothing models in `PLAYER.IMG` (read by the clothing system, phase 3) |

### Clump (`0x10`) **[V]**

Children in this order (the reader finds each one in turn; the frame list, the geometry list and
every object's extension are mandatory: a missing one fails the whole model):

1. Struct: always 12 bytes are read: i32 atomic count, i32 light count, i32 camera count.
   (Cameras: 0 in every file.)
2. Frame list (`0x0E`).
3. Geometry list (`0x1A`).
4. The atomics: `atomic count` × atomic chunk (`0x14`).
5. The lights: per light, a struct chunk (i32 frame index) followed by a light chunk (`0x12`).
   322 building models carry 1 to 116 lights. The game never uses them: see *What the game does
   with a model* below.
6. The cameras (none in the files): per camera a struct (i32 frame index) and a camera chunk
   (`0x05`).
7. Extension: may contain the embedded collision (`0x0253F2FA`, vehicles only).

Reader rules **[V]**:

- Atomics, then lights, then cameras are added to the clump in file order.
- The clump's root frame is frame 0 of the frame list.
- Frame and geometry indices (atomics, lights, cameras) are **not range-checked**; an
  out-of-range index reads garbage in the original. The files have none.
- A geometry of the list that no atomic uses is destroyed after the atomics are read.
- No struct is skipped by its size: each reader reads a fixed number of bytes (clump 12, frame
  list 4 + 56 × n, geometry 16, light/camera struct 4) or exactly the chunk size into a
  fixed-size record (atomic 16, material 28, texture reference 4). A struct of another size
  desynchronises or overflows.

### Frame list (`0x0E`) **[V]**

1. Struct: i32 frame count *n*, then *n* records of 56 bytes:

   | Offset | Size | Content |
   |---|---|---|
   | 0 | 36 | Rotation: three vectors of 3 floats: right, up, at (the rows of the 3×3 part). |
   | 36 | 12 | Position (x, y, z). |
   | 48 | 4 | Parent frame index (i32); −1 (any negative) for a root. In every file, frame 0 is the root and a parent always comes before its children. |
   | 52 | 4 | Matrix flags (u32). Values in the files: `0x00000003`, `0x00000000`, `0x00020003`. **Ignored by the reader.** |

2. *n* extension chunks, one per frame in the same order. Each holds the node name
   (`0x0253F2FE`) and, for skeletal models, the bone hierarchy data (`0x011E`).

Each frame with parent ≥ 0 is attached as a child of that frame (frames are created in file
order, so a parent must precede its children; this is not checked). The stored matrix flag word
is discarded; the engine classifies the matrix itself from its values: it is treated as
orthonormal (rotation only) only if its axes pass unit-length, perpendicularity (tolerance 0.01)
and handedness (triple product ≥ 0.99) tests, otherwise as a general matrix. *(exact test formulas
not derived; an implementer may simply treat every frame matrix as general)*

### Geometry list (`0x1A`) **[O]**

Struct: i32 geometry count, then that many geometry chunks (`0x0F`). Atomics refer to geometries
by index in this list.

### Geometry (`0x0F`) **[V]** (layout also **[O]**)

1. Struct:

   | Size | Content |
   |---|---|
   | 4 | Format word. Low byte = flags (table below). Bits 16–23 = number of texture-coordinate sets (0–3 in the files). Bit 24 = native data (never set in the files). Other bits are 0. |
   | 4 | Triangle count (i32). |
   | 4 | Vertex count (i32). |
   | 4 | Morph target count (i32). Always 1 in the files. |
   | 4 × V | If flag `0x08`: prelit colours, RGBA bytes per vertex. |
   | 8 × V × T | T texture-coordinate sets, each a (u, v) float pair per vertex. |
   | 8 × triangles | Triangles: four u16 per triangle: (a, b, material index, c). |
   | per morph target | 4 floats bounding sphere (centre x, y, z, radius); i32 has-positions; i32 has-normals; then V × 3 floats positions (if has-positions); then V × 3 floats normals (if has-normals). |

   Flags (the low byte):

   | Bit | Meaning | Files |
   |---|---|---|
   | `0x01` | Triangle strips: the mesh list (`0x050E`) holds strips. | 17,858 of 18,340 geometries |
   | `0x02` | Has positions. | all but 3 |
   | `0x04` | One texture-coordinate set. | 16,073 |
   | `0x08` | Prelit colours present. | most |
   | `0x10` | Normals present (matches has-normals in the morph target). | 4,945 |
   | `0x20` | Dynamically lit: the renderer's lighting step is skipped when clear **[V]**. | 17,354 |
   | `0x40` | Modulate by material colour **[?]** (stored; its use in the renderer not confirmed). | 3,848 |
   | `0x80` | Two texture-coordinate sets. | 2,210 |

   When the count in bits 16–23 is not 0 it is the number of sets; it agrees with `0x04` / `0x80`
   in every file (57 geometries have no texture coordinates at all).

   Triangle corners **[V]**: the engine's triangle is (b, a, c), i.e. first corner = the file's
   second u16, second corner = the first u16, third corner = the fourth u16; the third u16 is the
   material index. With P = position, (P[a] − P[b]) × (P[c] − P[b]) points to the side the vertex
   normals point to in 99 % of the triangles of the files that have normals. **[O]**

   The bounding sphere is stored as read, never recomputed **[V]**; in the files it contains all
   vertices (checked on 3,000 geometries) **[O]**. An atomic copies the sphere of morph target 0.

   Reader rules **[V]**:

   - The vertex count must be below 65,536 and the triangle count not negative, else the model
     fails.
   - Number of texture-coordinate sets: bits 16–23 if not zero, else 2 if flag `0x80`, else 1 if
     flag `0x04`, else 0. The stored flags are then normalised: `0x04` set exactly when the
     count is 1, `0x80` exactly when it is 2 or more. Bits 8–23 and 28–31 of the format word are
     not kept.
   - A morph target count of 0 is treated as 1. has-positions / has-normals are taken from the
     morph-target record, not from flags `0x02` / `0x10`.
   - A geometry struct of library version exactly `0x34000` carries 3 more floats (ambient,
     specular, diffuse for all its materials) after the 16-byte head. No game file is of that
     version.
   - After the extension: if the mesh-list plugin (`0x050E`) did not provide the meshes, the
     engine builds them from the triangles, grouped by material (strips when flag `0x01`). Material
     indices are not range-checked.

2. Material list (`0x08`).
3. Extension. Contents in the game's files: mesh list (`0x050E`, every geometry), breakable data
   (`0x0253F2FD`, every geometry; usually the 4-byte "none" form), night colours (`0x0253F2F9`,
   12,970), 2D effects (`0x0253F2F8`, 1,844), skin (`0x0116`, 485, characters), and the unread
   `0x0134` (2 vehicles).

### Material list (`0x08`) **[V]**

1. Struct: i32 material count *m*, then *m* i32 values. A negative value means "a new material
   chunk follows"; a value ≥ 0 reuses the material already at that position of the list (not
   range-checked). Every value is −1 in the files.
2. One material chunk (`0x07`) per −1 entry.

Triangles refer to materials by their index in this list.

### Material (`0x07`) **[V]**

1. Struct (28 bytes; the reader reads the chunk size into a zeroed 28-byte record):

   | Offset | Size | Content |
   |---|---|---|
   | 0 | 4 | Flags; 0 in every file. |
   | 4 | 4 | Colour R, G, B, A (bytes). |
   | 8 | 4 | Unused (0). |
   | 12 | 4 | Textured (i32): 1 if a texture chunk follows. |
   | 16 | 12 | Surface properties: ambient, specular, diffuse (floats). |

2. If textured: a texture-reference chunk (`0x06`).
3. Extension: env-map parameters (`0x0253F2FC`, 16,097), specular map (`0x0253F2F6`, 7,513),
   material effects (`0x0120`, 7,466), rendering rights (`0x001F`, 101), UV animation (`0x0135`, 1).

### Texture reference (`0x06`) **[V]**

1. Struct (4 bytes): bits 0–7 filter mode, bits 8–11 U address mode, bits 12–15 V address mode
   (0 = same as U), bit 16 "no automatic mip-maps" (set in about a third of the files'
   materials), bits 17–31 zero.
2. String chunk: texture name.
3. String chunk: mask (alpha) texture name, usually empty. Both string chunks are required.
4. Extension (normally empty; `0x0110` in 131 references, ignored).

Filter mode values in files: 1, 2, 6. Address mode values: 1 in nearly all, 2 and 3 in a few dozen.

Reading: the texture is looked up by name ([txd.md](txd.md) *Name lookup*). The struct's
filter/addressing and bit 16 only apply to a texture **loaded from disk by this lookup**; a texture
found in a dictionary keeps the dictionary's settings. Because the game disables loading from disk,
**the filter and addressing in model files never take effect** in the game.

**Missing texture (original bug)**: when the name is not found, the reader returns at once
without reading the reference's own extension chunk. The material stays (untextured), but its
extension read then consumes the texture reference's (empty) extension, so **the material's real
extension — env map, specular, MatFX — is never read** and is skipped later. If it was the last
material of the geometry, the geometry's extension read consumes that leftover material extension
instead of its own, so the geometry also loses its mesh list (meshes are rebuilt from triangles),
night colours, 2D effects and breakable data. A faithful engine reproduces this when a texture is
missing from the dictionary chain.

### Atomic (`0x14`) **[V]**

1. Struct (16 bytes): i32 frame index, i32 geometry index, u32 flags (5 in every file; only the
   low byte is kept as the atomic's flags), i32 unused (0). The atomic is attached to its frame
   and geometry. *(meaning of the flag bits not traced: [?])*
2. Extension: rendering rights (`0x001F`, 3,303), material effects flag (`0x0120`, 2,862),
   pipeline id (`0x0253F2F3`, 307).

## Data: plugin chunks

### Node name (`0x0253F2FE`, frame) **[V]**

The payload is the frame's name, **without** a terminating zero; its length is the chunk size
(2 to 23 bytes in the files). The engine copies the bytes into a 24-byte name slot and appends a
zero. The game finds frames by these names (vehicle parts, weapon positions, ped bones, LOD
naming).

### Pipeline id (`0x0253F2F3`, atomic) **[V]**

The payload is one u32, the id of the custom render pipeline the model was exported for. The
reader copies `size` bytes (4 in every file) into the atomic. Values:

| Value | Pipeline | Files |
|---|---|---|
| `0x53F2009A` | vehicle / reflective-object pipeline (env map and specular) | 250 |
| `0x53F20098` | vertex-colour (night colour) building pipeline | 44 |
| `0x53F2009C` | building pipeline | 13 |

Atomics without the chunk have id 0. How the id is used: *What the game does with a model*.

### Night vertex colours (`0x0253F2F9`, geometry) **[V]**

| Size | Content |
|---|---|
| 4 | Present flag (u32). Any non-zero value means present; 12,968 files contain arbitrary non-zero values (leftover pointers), 4 contain 0. |
| 4 × V | If present: night colours, RGBA bytes per vertex. |

The chunk size is not used. If the flag is non-zero the engine:

1. allocates a night array and a day array of V colours,
2. sets the geometry's blend balance to 1.0,
3. reads V × 4 bytes into the night array,
4. if the geometry has prelit colours, copies them (the file's ordinary prelit colours) into the
   day array; otherwise the day array stays uninitialised.

So the file's ordinary prelit colours are the **day** colours and this chunk holds the **night**
colours. The time-of-day blend is described in *What the game does with a model*.

### 2D effects (`0x0253F2F8`, geometry) **[V]**

A list of point effects attached to the model: lights (coronas, light sources, shadows), particle
systems, ped attractors, entry/exit markers, road signs, and other markers. Their meaning is
described in [ide.md](ide.md) (*2D effects*), where the same records come from the `2dfx` section
of IDE text files; the binary fields below map onto the same values.

Payload: u32 count *n*. If *n* is 0 nothing else is read and the geometry has no effect list.
Otherwise the engine allocates room for *n* effects, then per effect reads a 20-byte header and the
type's data:

| Size | Content |
|---|---|
| 12 | Position in model space (3 floats). |
| 4 | Type (u32; only the low byte is kept and compared). |
| 4 | Data size (u32). |
| size | Data. |

Size handling:

- A **known** type (0, 1, 3, 6, 7, 8, 9, 10) with a data size it does not accept: the data is
  skipped, the entry is not kept, and the effect count is reduced by one.
- **Any other type** (2, 4, 5, 11–255): the entry is kept with only its position and type, and
  **nothing is read or skipped**. If its data size is not 0 the rest of the plugin chunk is read
  out of step. **(original bug)** No model file contains such a record.

Types in the files **[O]**: 9 (15,007 records), 0 (2,178), 3 (916), 7 (489), 6 (78), 1 (55),
8 (33), 10 (5).

**Type 0, light** (data size 80 or 76):

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Colour R, G, B, A (bytes). |
| 4 | 4 | Corona far-clip distance (float). |
| 8 | 4 | Point-light range (float). |
| 12 | 4 | Corona size (float). |
| 16 | 4 | Shadow size (float). |
| 20 | 1 | Flash type. |
| 21 | 1 | Wet-road reflection. |
| 22 | 1 | Lens-flare type. |
| 23 | 1 | Shadow intensity. |
| 24 | 1 | Flags, low byte. |
| 25 | 24 | Corona texture name. |
| 49 | 24 | Shadow texture name. |
| 73 | 1 | Shadow Z distance. |
| 74 | 1 | Flags, high byte (flags = high × 256 + low, 16 bits). |
| 75 | 3 | Direction x, y, z (signed bytes). Only in the 80-byte form; the 76-byte form gets (0, 0, 100). |
| 78 | 2 | Unused (80-byte form). |

The two textures are looked up (no mask) with the dictionary named `particle` made current, then
the previous current dictionary is restored. A missing texture leaves the pointer empty. Every
light record in the files uses the 80-byte form. (The field names follow the IDE `2dfx` light
fields of [ide.md](ide.md).)

**Type 1, particle system** (size 24): a name (the particle system to attach). The engine copies
up to and including the first zero byte; a name without a zero byte in its 24 bytes runs past the
record. **(original bug)**

**Type 3, ped attractor** (size 56):

| Offset | Size | Content |
|---|---|---|
| 0 | 1 | Attractor kind (0–9; kind 5 requests a script brain by the name below). |
| 1 | 3 | Unused. |
| 4 | 36 | 9 floats (the nine floats of the IDE form, same order). |
| 40 | 8 | Script name (copied up to the first zero, zero-padded to 8). |
| 48 | 1 | Byte (the IDE form's `i1`). |
| 49 | 3 | Unused. |
| 52 | 1 | Byte. |
| 53 | 1 | Unused. |
| 54 | 1 | Byte (the IDE form's `i2` **[?]** pairing of 52/54 with the IDE fields not traced). |
| 55 | 1 | Unused. |

**Type 6, entry/exit marker** (size 44 or 40): 7 floats at 0–27, u16 at 28, bytes at 30 and 31, an
8-byte interior name at 32 (copied up to the first zero), bytes at 40, 41, 42 (43 unused). The
40-byte form gets 0 for byte 40 and 24 for byte 41; its byte 42 is left uninitialised **(original
bug)**.

**Type 7, road sign** (size 88): 5 floats at 0–19 (width, height, then three rotation angles),
u16 flags at 20, 64 bytes of text at 22–85 (four lines of 16 characters, copied unchanged to a
separately allocated block), 2 unused bytes.

**Type 8, trigger point** (size 4): one i32 index; the game finds the point by this index.

**Type 9, cover point** (size 12): 2 floats (direction x, y) at 0 and 4, 1 byte (cover type) at
8, 3 unused bytes.

**Type 10, escalator** (size 40): 9 floats (three points, model space) and 1 byte at 36, 3 unused.

The engine adds the geometry's effect count to its model information when the atomic is attached.

### Breakable model (`0x0253F2FD`, geometry) **[V]**

| Size | Content |
|---|---|
| 4 | Present flag (u32). 0 = no breakable data (18,074 geometries). |

If present (264 geometries: glass panes, fences, signs), a 52-byte header follows, then the
arrays:

| Header offset | Size | Content |
|---|---|---|
| 0 | 4 | Position rule: 0 = the breaking pieces take their ground height from the object's transform (read as a 16-bit word by the breaking code; see the breakable-objects page, phase 3). |
| 4 | 2 | Vertex count V (u16). |
| 6 | 14 | Unused (pointer slots, garbage in the files). |
| 20 | 2 | Face count F (u16). |
| 22 | 10 | Unused. |
| 32 | 2 | Material count M (u16). |
| 34 | 18 | Unused. |

Then, in this order and without padding: V positions (3 floats), V texture coordinates (2
floats), V colours (RGBA bytes), F faces (3 × u16 vertex indices), F face material indices (u16), M
texture names (32 bytes each), M mask names (32 bytes each), M material colours (3 floats each,
R, G, B). Nothing is validated.

For each material the texture is looked up by name (with the mask name, or no mask if the mask
name is empty) through the current lookup; a missing texture leaves the material untextured.

### Embedded collision (`0x0253F2FA`, clump) **[V]**

Only vehicle models carry it (214 files). The payload is a collision model in the collision file
format ([col.md](col.md)): a `COL3` record with its file header in 212 files, and a headerless
version-1 body in 2 files (`bloodrb.dff`, `rccam.dff`).

The reader copies the whole payload into a 16 KiB buffer (no size check; the largest in the files
is 11,388 bytes) and dispatches on the first four bytes:

- `COLL`: a version-1 body starting after the 32-byte record header;
- `COL2`, `COL3`, `COL4`: that version's body after the 32-byte header, body size = (u32 at
  offset 4) − 24;
- anything else: a version-1 body starting at the first byte of the payload.

The collision model is then given to the model being loaded (marking it as owning its collision)
and the model gets a flag "collision from the model file". The model is known only while a
**vehicle** clump is read; a non-vehicle model file carrying this chunk would crash the original.
**(original bug)**

### Skin (`0x0116`, geometry) **[V]**

Character models (485 geometries) carry per-vertex bone weights. V is the geometry's vertex count
(not stored in the chunk).

| Size | Content |
|---|---|
| 1 | Bone count B. |
| 1 | Used-bone count U. |
| 1 | Maximum weights per vertex W (1–4 in the files). |
| 1 | Padding (ignored). |
| U | Used-bone indices (bytes). |
| 4 × V | Per vertex 4 bone indices (bytes). |
| 16 × V | Per vertex 4 weights (floats). |
| 64 × B | Per bone the inverse bind matrix (4 × 4 floats), one block, no separators. |
| 12 | Three u32: bone limit, split-mesh count, run count. |

If the split-mesh count is greater than 0, a further B + 2 × (split-mesh count + run count) bytes
of split data follow and the three counts are kept; otherwise nothing more is read. In the game's
files the split-mesh count is 0 **[O]**.

**Old layout** (W = 0, not in the game's files): byte 1 is ignored and U = B; no used-bone list;
indices and weights as above; each matrix is preceded by 4 skipped bytes; no trailing 12 bytes.
W is then computed per file as 1 + the largest count of non-zero weights, limited to 1..4, and the
used-bone list is derived from the vertex data. (A geometry with the native-data flag goes to a
separate reader; the game's files do not use it.)

After the read the engine post-processes the skin:

- Each vertex's four weights are sorted into **descending** order, the bone indices moving with
  them. The comparison is on the weights' bit patterns as integers (equal to the float order for
  non-negative weights). Vertices whose first weight is already ≥ 1.0 are left as they are.
- The used-bone list is sorted ascending.
- Weights are never normalised or range-checked, and bone indices are not checked against B.

A skin already on the geometry is replaced. An older atomic-level form of the same chunk (u32 B,
4 skipped bytes, indices, weights, then per bone 12 skipped bytes and 64 bytes of matrix) is
accepted only when the atomic's geometry has no skin yet; the game's files do not use it.

Pipeline: an atomic whose geometry has a skin is drawn with the skinning pipeline, set after every
atomic's extension is read (with or without a rendering-rights chunk).

### Bone hierarchy (`0x011E`, frame) **[V]**

Every frame of a skeletal model has one (17,105 frames):

| Size | Content |
|---|---|
| 4 | Version: must be 0x100, otherwise the whole load fails. |
| 4 | Bone id of this frame (i32; a frame without the chunk has −1). |
| 4 | Node count N; non-zero only on the frame that owns the hierarchy (535 frames). |

If N ≤ 0 the chunk ends here. Otherwise: i32 flags (0 in the files), i32 key-frame size (36 in the
files), then N records of three i32: bone id, node index, node flags. Nothing is validated; the
key-frame size directly sizes the animation buffer. Hierarchy flag bit 1 (value 2) means no
matrices are allocated. Node flags are used when the hierarchy is walked in depth-first order:
bit 0 (value 1) = pop the parent after this node, bit 1 (value 2) = push it before descending.

### Material effects (`0x0120`) **[V]**

In a **material** extension: u32 effect type, then exactly two effect slots. Each slot is a u32
effect id followed by that effect's data. The effect type sets up the material's slots:

| Type | Slot 0 | Slot 1 | Files |
|---|---|---|---|
| 1 | bump | – | 1 |
| 2 | env map | – | 7,437 |
| 3 | bump | env map | 1 |
| 4 | dual texture (default blends 5, 6) | – | 26 |
| 5 | UV transform | – | 1 |
| 6 | UV transform | dual texture | 0 |

Type 0 or above 6 sets up no slots. The data per effect id:

| Id | Effect | Data |
|---|---|---|
| 1 | Bump map | f32 coefficient, i32 has-texture-A, [texture chunk], i32 has-texture-B, [texture chunk] |
| 2 | Environment map | f32 coefficient, i32 use-frame-buffer-alpha (kept as read), i32 has-texture, [texture chunk] |
| 4 | Dual texture | i32 source blend, i32 destination blend, i32 has-texture, [texture chunk] |
| other (0, 3, 5, 6, …) | – | nothing |

Each "[texture chunk]" is a texture reference (`0x06`) as in a material, present only when the
flag before it is non-zero. A missing texture leaves the effect without a texture; any other read
error fails the whole material. 2,358 env-map effects have no texture.

- Bump: the coefficient is stored **negated** in the slot of type bump. With texture A: A is the
  bump texture, B the second texture, and a scale is derived from A. With only B: B is converted
  into the bump texture and then released. If the type sets up no bump slot, the coefficient is
  written through a missing slot and the original crashes **(original bug)**; not in the files.
- Env map: the texture replaces any earlier one in the env-map slot.
- Dual: blends are stored even without a texture, with no range check.

In an **atomic** extension: one i32. Non-zero switches the atomic to the material-effects pipeline
(once); zero changes nothing (2,862 atomics, all with value 1).

### Rendering rights (`0x001F`) **[V]**

u32 plugin id, then, only if the chunk is exactly 8 bytes, a u32 extra value. Files contain
(`0x0120`, 0) and (`0x0116`, 1) in atomics, and (`0x0131`, arbitrary) in 101 materials of two
vehicle models.

Only the last such chunk of an object counts. After the object's whole extension is read, the
named plugin's "rights" handler runs, if the plugin is registered and has one. The only such
handler in the game is the skinning plugin's for atomics: it selects the skinning pipeline when
the geometry has a skin (the extra value makes no difference). So `0x0120` rights do nothing (the
material-effects atomic chunk does that work), and material rights do nothing at all.

### Mesh list (`0x050E`, geometry) **[V]** (layout also **[O]**)

| Size | Content |
|---|---|
| 4 | Flags: 0 = triangle lists, 1 = triangle strips (matches geometry flag `0x01` in the files; the reader does not compare them). |
| 4 | Mesh count (≤ material count in the files). |
| 4 | Total index count. |

Then per mesh: u32 index count, u32 material index, then that many u32 vertex indices, each kept
as its low 16 bits. The sum of the mesh index counts equals the total in the files; for lists, the
total is 3 × triangle count.

When the chunk is present it replaces the mesh list the engine would otherwise build from the
triangles. No check is made: the material index is not bounds-checked, the mesh count is kept in
16 bits, and the index buffer is sized from the total, so per-mesh counts that sum to more
overrun it.

### Env-map parameters (`0x0253F2FC`, material) **[V]**

24 bytes: five floats (scale x, scale y, translation scale x, translation scale y, shininess) and 4
bytes that are 0 in every file. (The reader copies the chunk size into a 24-byte record without a
size check.) The engine stores them in a compact 12-byte record:

- each of the four scales: `trunc(value × 8)` (double-precision multiply), low 8 bits kept as a
  signed byte (out-of-range values wrap, no clamp);
- shininess: `trunc(value × 255)`, low 8 bits as an unsigned byte;
- a 16-bit render-frame counter = 0;
- the file's last 4 bytes as the env texture (0 in the files; replaced later, see *Choosing a
  render pipeline*).

The record is compared with the shared default (scales 8, 8, 8, 8, shininess 255, counter 0,
texture 0). Equal: the material uses the shared default. Different: it gets its own record from a
pool of 4,096; if the pool is full, the default. **(original bug)** One padding byte of the compact
record is never written but takes part in the comparison, so a material with default values may
or may not share the default; the result only affects memory use, not rendering.

When used, scales are read back as byte ÷ 8 and shininess as byte ÷ 255.

Values in the files: scales (1, 1, 1, 1) in 15,656 materials and (1, 1, 4, 4) in 428; shininess
mostly 0 to 0.5.

### Specular map (`0x0253F2F6`, material) **[V]**

28 bytes: f32 specular level, then a 24-byte texture name (`vehiclespecdot64` in every file). If
the level is not 0 and the texture is found by the current lookup at load time (no dictionary
switch; the name is not forced to end in a zero), the material gets a specular record (level,
texture) from a pool of 4,096. Levels in the files: 0.05 to 1.0.

### UV animation (`0x0135`, material, and the `0x2B` dictionary) **[V]**

Material chunk (1 material in the files): an inner struct chunk (`0x01`, 36 bytes in the file),
whose payload is a u32 mask and, for each set bit among bits 0–7, a 32-byte animation name. Each
name is looked up in the **current UV-animation dictionary**; if it is not found, a placeholder
animation with that name is created (two identity key frames, duration 1.0) and no error occurs.

Dictionary (`0x2B`, at the start of 25 model files): a struct chunk whose 4-byte payload is the
entry count (the struct's size is not checked), then that many animation chunks (`0x1B`) read in
file order. A dictionary whose version is below 0x36000 calls a missing handler and crashes the
original **(original bug)**; the files use 0x36003.

Animation chunk (`0x1B`):

| Size | Content |
|---|---|
| 4 | Version: must be 0x100. |
| 4 | Animation type id: `0x1C0` or `0x1C1` for UV animations (an unknown id fails). |
| 4 | Key-frame count K (i32). |
| 4 | Flags. |
| 4 | Duration (f32). |
| 4 | Ignored. |
| 32 | Name. |
| 32 | Node-to-UV-channel map: 8 × u32. |
| 32 × K | Key frames: time (f32), six floats (the UV transform), i32 index of the previous key frame. |

The previous-key-frame index is turned into a pointer without a bounds check.

## Behaviour: what the game does with a model

### Loading a streamed model **[D]**

When the streaming system delivers a model:

1. The model's texture dictionary (and its animation file, if any) must already be loaded;
   otherwise the request is retried later. The model's dictionary is made current, so texture
   names resolve through it and its parents ([txd.md](txd.md)).
2. **Single-atomic models** (buildings and objects): if the data starts with a UV-animation
   dictionary (`0x2B`), it is read and made the current UV-animation dictionary. The clump is read
   from the start again (the search skips the dictionary). Each atomic of the clump is taken out
   of the clump, given its own new frame, and stored in the model information:
   - The atomic's frame name decides its role: a name ending in `_dam` makes it the **damaged**
     version; a name ending in `_L0` or `_l0` is stripped of that suffix; anything else is the
     normal version. **[V]**
   - The clump (with its frames and lights) is then destroyed: **the lights in model files are
     discarded**.
   - Models flagged as using vehicle textures resolve textures as vehicles do (below).
3. **Clump models** (vehicles, peds, weapons, animated objects): the clump is kept whole. For a
   vehicle, the embedded collision is directed to this model during the read, and textures resolve
   through the vehicle rule. A model with the "merge" flag (a model-information flag) reads **all**
   clumps of the file, one after another, and merges their frame trees and atomics under one new
   root frame.

### Texture lookup while loading vehicles **[V]**

While a vehicle model is read, a texture name is resolved by:

1. the common vehicle dictionary (`MODELS\GENERIC\VEHICLE.TXD`) first;
2. then the current dictionary only (its parents are not searched);
3. if the name starts with `remap` and was not found, the same name with its first character
   replaced by `#` is looked up in the current dictionary;
4. if a `remap…` texture was found in the current dictionary, its stored name gets `#` as its
   first character (it becomes `#emap…`). This marks the paint-job texture.

### Choosing a render pipeline per atomic **[V]**

When an atomic is attached to a building-type model (single or damaged atomic, or the atomics of a
clump model):

1. If the atomic's pipeline id is `0x53F20098` or `0x53F2009C`, **or** its geometry has night
   colours **and** prelit colours: it is a building atomic.
   - With night colours and prelit colours: the vertex-colour pipeline (pipeline id becomes
     `0x53F20098`), and the geometry is marked for dynamic prelit updates.
   - Otherwise: the building pipeline (id `0x53F2009C`).
   - In both cases every material is prepared for the env map (below).
2. Else, if the pipeline id is `0x53F2009A`: the vehicle/reflective pipeline (as for vehicles).
3. Else: the default RenderWare pipeline.

Vehicle models always get the vehicle pipeline on all atomics.

Material preparation **[V]**. The material's specular surface-property value is overwritten with
a small flag word (an original quirk: the specular coefficient read from the file is lost). Steps:

1. Clear the word.
2. If the material's MatFX effect type is 2 (env map): the material gets its own env-map record if
   it was using the shared default (if the pool is full it is left with no record at all), and the
   MatFX env-map texture becomes the record's texture.
   - Vehicle pipeline only: if that texture is missing, or shininess ÷ 255 is 0, the record is
     freed and the material goes back to the shared default.
   - Otherwise the texture's filter/address word gets `0x1102` in its low 16 bits (filter mode 2,
     address mode 1 for U and V).
3. Env value: if the material has an env record with non-zero shininess and a texture: 1; on the
   vehicle pipeline 2 instead of 1 when the env texture's name starts with a lower-case `x`.
   Otherwise 0.
4. Vehicle pipeline only: add 4 if the material has a specular record with a non-zero level and a
   texture.

Materials whose MatFX effect is not 2 keep the texture of their file env-map record (0 in the
files), so they get env value 0.

### Day/night prelit blend **[V]**

The global balance *b* follows the game clock (minutes since midnight *t*, including seconds / 60):

| Time | *b* |
|---|---|
| before 06:00 (t < 360) | 1 |
| 06:00–07:00 | (420 − t) / 60 |
| 07:00–20:00 | 0 |
| 20:00–21:00 | 1 − (1260 − t) / 60 |
| from 21:00 | 1 |

Each frame a slot counter advances (0 to 15, wrapping). An atomic on the vertex-colour pipeline is
re-coloured when its stored balance differs from *b* by more than 0.01 **and** either its slot
(its identity hashed into 0–15) equals the counter, or a "do all" flag is set, or the difference
exceeds 0.3. Forced updates ignore these tests.

Re-colouring stores *b* (unclamped) as the geometry's balance, then sets, for every vertex and
all four channels (alpha included), prelit = night × *b* + day × (1 − *b*), with *b* clamped to
0..1, (1 − *b*) rounded to single precision, the sum computed in extended precision and truncated
toward zero to a byte. Constants: 0.01 and 0.3 (single precision).

## Interactions

- [rw-stream.md](rw-stream.md): chunk container. [txd.md](txd.md): texture lookup.
- [col.md](col.md) (collision files): the embedded collision body.
- Model information ([ide.md](ide.md), phase 2 model pages): model types, flags, LOD and
  damage handling.
- Rendering (phase 5): pipelines, env maps, specular, 2D effect lights.
- Animation (phase 3): skin and bone hierarchy.

## Fidelity notes

- The material's **specular** surface property is overwritten by the pipeline flag word on
  building and vehicle atomics. An engine that keeps the file value lights these materials
  differently from the original.
- Lights stored in model files are discarded; the visible lights come from 2D effects.
- Night colours replace prelit colours in place (the geometry's prelit colours are rewritten when
  the balance changes), so the "current" prelit colour depends on the time the atomic was last
  updated.
- A node name of 24 bytes or more would overflow its slot; the files stay within 23.

## Open questions

- Geometry flag `0x40`: stored, use in the renderer not found.
- Atomic flag bits (low byte kept): their meaning was not traced.
- 2D effect types 3 and 9: how the file fields pair with the IDE text form (byte at offset 54).
- How the six floats of a UV key frame map to a texture transform, and how the renderer uses the
  `0x1C0`/`0x1C1` types (rendering phase).
- Whether the renderer branches on the skin's maximum-weights value.
- Loading a streamed model is **[D]**: the main load routine was not verified.
