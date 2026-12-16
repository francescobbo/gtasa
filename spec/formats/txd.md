# Texture dictionaries (TXD)

## Purpose

A `.txd` file is a texture dictionary: a named set of textures, stored already in the pixel
format the PC's Direct3D 9 hardware uses (mostly DXT-compressed), with their mip levels. Models
refer to textures by name only; the engine resolves a name through the dictionary assigned to the
model and that dictionary's parents. This page describes the file layout, how the engine reads
it, and how names are resolved.

## Concepts

- **Texture dictionary**: a list of textures. Names are unique enough within one dictionary for
  the lookup rule below.
- **Native texture**: a texture stored in the platform's own format (here: Direct3D 9), ready to
  upload without conversion.
- **Raster**: the pixel data of a texture (all mip levels), with a format and a size.
- **Mip levels**: the full-size image, then each further level half the width and height
  (minimum 1), down to the level count stored.
- **Current dictionary**: the dictionary that texture lookups start from. Loaders make the right
  dictionary current before reading a model.
- **Parent dictionary**: a dictionary may have one parent; lookups that fail in a dictionary
  continue in its parent, then the parent's parent.

## Data: file layout

Chunk container as in [rw-stream.md](rw-stream.md). All values little-endian.

### Dictionary (`0x16`) **[O]**

1. Struct (4 bytes): u16 texture count, u16 device id.
2. Count × native texture chunk (`0x15`).
3. Extension (empty in every file).

Device id in the files: 2 (Direct3D 9) in 3,705 dictionaries; 6 in 11 empty dictionaries inside
`GTA3.IMG` (count 0); 1 in `MODELS\TXD\MISC.TXD`, `MODELS\GENERIC\WHEELS.TXD` and
`MODELS\TXD\SPLASH3.TXD`; 0 in `MODELS\TXD\OUTRO.TXD`. The game's reader ignores it (see
*Behaviour*).

### Native texture (`0x15`) **[O]**

1. Struct:

   | Offset | Size | Content |
   |---|---|---|
   | 0 | 4 | Platform id: 9 = Direct3D 9. (8 in the 22 textures of `MISC.TXD` / `WHEELS.TXD` and in `OUTRO.TXD`; see below.) |
   | 4 | 4 | Filter and addressing: bits 0–7 filter mode, bits 8–11 U address mode, bits 12–15 V address mode. Upper 16 bits 0. |
   | 8 | 32 | Texture name, zero-terminated, zero-padded. |
   | 40 | 32 | Mask name (alpha mask), zero-terminated; empty in most textures. |
   | 72 | 4 | Raster format (u32): pixel format in bits 8–11, flags in bits 12–15 (below). Bits 0–7 are 0. |
   | 76 | 4 | Direct3D 9 surface format (a `D3DFORMAT` value: 21 = A8R8G8B8, 22 = X8R8G8B8, or the FourCC `DXT1` = `0x31545844`, `DXT3` = `0x33545844`). |
   | 80 | 2 | Width (u16). |
   | 82 | 2 | Height (u16). |
   | 84 | 1 | Bits per pixel (16 for DXT textures, 32 for 8888/888, 8 for palettised). |
   | 85 | 1 | Level count. |
   | 86 | 1 | Raster type: 4 (texture) in every file. |
   | 87 | 1 | Flags: bit 0 = has alpha, bit 1 = cube map, bit 2 = automatic mip-map generation, bit 3 = compressed (DXT). |
   | 88 | … | If the raster format has the 8-bit palette flag: 256 × 4-byte palette entries. If the 4-bit palette flag: the 4-bit palette (see *Behaviour*). |
   | … | … | For each face (6 for a cube map, else 1), for each level: u32 byte size, then that many bytes of pixel data. |

2. Extension (empty in every file).

Raster format, pixel format part (bits 8–11) **[V]** (the engine's format table):

| Value | Format | Direct3D format | Bits | Alpha |
|---|---|---|---|---|
| `0x100` | 1555 | A1R5G5B5 | 16 | yes |
| `0x200` | 565 | R5G6B5 | 16 | no |
| `0x300` | 4444 | A4R4G4B4 | 16 | yes |
| `0x400` | LUM8 | L8 | 8 | no |
| `0x500` | 8888 | A8R8G8B8 | 32 | yes |
| `0x600` | 888 | X8R8G8B8 | 32 | no |
| `0xA00` | 555 | X1R5G5B5 | 16 | no |

(Values 7–9 of the table are depth-buffer formats D16, D24X8, D32, never in texture files.)

Raster format flags (bits 12–15): `0x1000` automatic mip-maps, `0x2000` 8-bit palette, `0x4000`
4-bit palette, `0x8000` has mip-maps. **[V]**

Combinations in the game's files **[O]**:

| Raster format | Surface format | Depth | Flags byte | Count |
|---|---|---|---|---|
| `0x0200` | DXT1 | 16 | 8 | 21,165 |
| `0x8200` | DXT1 | 16 | 8 | 7,008 |
| `0x0300` | DXT3 | 16 | 9 | 2,212 |
| `0x0600` | X8R8G8B8 | 32 | 0 | 1,052 |
| `0x0100` | DXT1 | 16 | 9 | 483 |
| `0x0500` | A8R8G8B8 | 32 | 1 | 291 |

For a compressed texture the pixel-format part only tells the alpha kind: 565 = DXT1 without
alpha, 1555 = DXT1 with 1-bit alpha, 4444 = DXT3. The `0x8000` flag is set exactly when the level
count is greater than 1.

Other observations **[O]**:

- Every size is a power of two, from 2 to 1024 (1024 only in test dictionaries).
- Filter/addressing values: `0x1106` (25,070), `0x1102` (4,466), `0x1101` (2,689), `0x1206` (8),
  `0x2106` (1).
- **Small DXT levels**: a DXT level whose width or height is below 4 is stored with byte size **0**
  in 10,065 cases (and with its full one-block size in 5,307 cases). Full levels are
  `ceil(w/4) × ceil(h/4) × 8` bytes for DXT1, `× 16` for DXT3.
- No dictionary contains two textures with the same name.

### Pixel data

Pixel data is exactly what Direct3D 9 stores for the surface format (a public, documented
standard):

- **A8R8G8B8 / X8R8G8B8**: 4 bytes per pixel in memory order B, G, R, A (X = unused, treat as
  opaque). Rows top to bottom, no padding.
- **DXT1**: 4×4 pixel blocks, 8 bytes each: two RGB565 colours c0, c1 (u16), then 32 bits of
  2-bit indices (row by row, low bits first). If c0 > c1: colours c0, c1, (2c0 + c1)/3,
  (c0 + 2c1)/3, all opaque. Otherwise: c0, c1, (c0 + c1)/2, and index 3 = transparent black.
- **DXT3**: 4×4 blocks of 16 bytes: 64 bits of explicit 4-bit alpha (row by row, low nibble
  first), then a DXT1-style colour block that always uses the four-colour mode.
- **Palettised (8-bit)**: one byte index per pixel into the 256-entry palette of 4-byte entries.

## Behaviour

### Reading a dictionary (the game's reader) **[V]**

The game reads every texture dictionary with its own reader (RenderWare's own dictionary reader,
which would check the device id, is never called):

1. Find the struct chunk (`0x01`); read its payload: u16 texture count, u16 device id. **The
   device id is not checked.** (The reader copies the whole struct payload into a 4-byte record:
   a larger struct would overflow it. **(original bug)**, harmless for the files.)
2. Create an empty dictionary.
3. Repeat *count* times:
   1. Find the next native-texture chunk (`0x15`). The search skips everything in between, which
      is how each texture's (empty) extension chunk is passed over.
   2. Read the native texture (below). Failure: destroy every texture read so far and the
      dictionary, and report failure.
   3. Filter mode fix-up: mode 1 becomes 2, mode 3 becomes 4 (modes 1 and 3 never reach the renderer).
   4. If anisotropic filtering is enabled in the settings, the texture allows anisotropy (its
      maximum is at least 1) and the effects quality is at least 2: set the texture's anisotropy
      to the device maximum.
   5. Add the texture to the **front** of the dictionary's list.
4. The dictionary's extension is not read.

A dictionary with count 0 loads as an empty dictionary.

**Split loading** (big dictionaries during streaming): the first call reads the first half of the
textures (⌈count / 2⌉ of them) and remembers the stream position; a later call continues from
there with the remaining ⌊count / 2⌋. The result is the same dictionary.

### Reading a native texture **[V]**

1. Find the struct chunk; its version must be in 0x34000–0x36003. The chunk size is not used.
2. Read 72 bytes (platform, filter/addressing, name, mask). **The platform must be 9**, otherwise
   the texture (and therefore the whole dictionary) fails. *Dictionaries with platform-8 textures
   (`MISC.TXD`, `WHEELS.TXD`, `OUTRO.TXD`) cannot be loaded by this reader.*
3. Read the next 16 bytes (raster format, surface format, width, height, depth, level count,
   raster type, flags).
4. Create the raster:
   - **Compressed** (flag bit 3): the device must support the surface format, else fail. The
     texture is created with the stored level count if the raster format has the mip-map flag,
     else 1 level. It records "has alpha" from flag bit 0. A cube map (flag bit 1) is created as a
     cube texture (with more than one level only if the device supports mip-mapped cube maps,
     else fail).
   - **Cube map, not compressed**: as above, uncompressed.
   - **Otherwise**: if the raster format has any bits outside `0x9000`, a raster of that
     pixel format is created; else the raster is created from the surface format.
   Automatic mip-map generation is **enabled** for the raster when its raster format has both
   `0x8000` and `0x1000` and the device can generate mip-maps for the format.
5. If flag bit 2 (automatic mip-maps) is set but generation was not enabled, fail.
6. The created raster must have exactly the file's raster format (so its low 8 bits must be 0),
   surface format, width and height; otherwise fail.
7. Palette: if the raster format has `0x4000` (4-bit, checked first) read 128 bytes (32 entries);
   else if `0x2000` (8-bit) read 1024 bytes.
8. Pixel data: for each face (6 for a cube map), for each level — **1 level if automatic
   mip-map generation was enabled** (step 4, regardless of flag bit 2), else the file's level
   count: read a u32 size *n* (exactly 4 bytes or fail), then *n* bytes into that level (short
   read: fail). A size of 0 reads nothing and leaves the level's contents undefined. *n* is not
   checked against the level's real size **(original bug: an oversized level overruns the
   texture memory)**. A file with raster format `0x9000` and several stored levels on a device
   that generates mip-maps would read only the first level and desynchronise; no game file has
   `0x1000`.
9. Create the texture on the raster: filter/addressing low 16 bits from the file (the defaults
   filter 1 and address modes 1/1 are overwritten), name and mask name from the file. Names
   keep at most **31 characters**.

### Name lookup **[V]**

At start-up the game installs its own lookup rules into RenderWare:

- **Find**: search the current dictionary for the name; if not found, its parent, and so on up
  the parent chain. The first hit wins. Within one dictionary the search runs from the most
  recently added texture, so of two textures with the same name the **later one in the file**
  wins. Names compare case-insensitively (ASCII letters only), whole string.
- **Read from disk**: disabled (always "not found"). A texture that is in no dictionary of the
  chain stays missing; the material is drawn untextured.

A successful lookup adds one reference to the texture.

The vehicle rule (common vehicle dictionary first, `remap` → `#`) is described in
[dff.md](dff.md) *Texture lookup while loading vehicles*. **[V]**

### Parents **[V]**

- A dictionary slot has an optional parent slot. The `txdp` lines of IDE files set it
  ("child parent", creating either slot if it does not exist), and every vehicle's dictionary gets
  the dictionary named `vehicle` as its parent ([ide.md](ide.md)).
- When a dictionary is loaded (whole, or the second half of a split load), its parent slot's
  dictionary is linked as its parent, and the parent gets one more user.
- Streaming does not load a dictionary before its parent is loaded (the request is retried).
- Unloading a dictionary releases one user of its parent; a parent with no users left is
  unloaded too.
- When a dictionary is destroyed, textures that are still referenced elsewhere are released and
  taken out of the dictionary first (so they survive).

## Interactions

- [rw-stream.md](rw-stream.md): container. [img-archive.md](img-archive.md): `.txd` entries and
  the vehicle paint-job dictionaries.
- [dff.md](dff.md): material texture names, env-map and specular textures, 2D-effect textures
  (from the `particle` dictionary).
- [ide.md](ide.md): `txdp`, model → dictionary assignment.
- Streaming (phase 2): load order, reference counting.

## Fidelity notes

- Filter modes 1 and 3 never reach the renderer: they are promoted to 2 and 4 at load.
- Levels stored with size 0 have undefined contents in the original (whatever the driver gave).
  They are the 2×2 and 1×1 levels of DXT textures, visible only at extreme distances or angles.
  A faithful engine should generate them (or treat them as the last stored level); this is the
  only place where the original's output is not determined by the files.
- The device id field is ignored by the game's reader, but the platform id is not.

## Open questions

- Whether the game ever loads the platform-8 dictionaries (`MISC.TXD`, `WHEELS.TXD`, `OUTRO.TXD`,
  device id 1 or 0): they are in `MODELS\TXD\` and `MODELS\GENERIC\`, which the game can load by
  name, but no caller was traced. If it does, the load fails. **[?]**
- Meaning of filter modes 1–6 and address modes 1–3 for the renderer (render pages, phase 5).
  Known here: modes 1 and 3 are promoted to 2 and 4 at load; env-map textures get filter 2 with
  address mode 1 on both axes. **[?]**
