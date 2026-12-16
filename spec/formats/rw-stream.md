# RenderWare binary streams

## Purpose

Models (`.dff`), texture dictionaries (`.txd`), UV-animation dictionaries and a few other assets
are stored as **RenderWare binary streams**: a tree of typed, sized chunks written by the
RenderWare 3.x toolchain (the engine was built on RenderWare 3.6). This page describes the chunk
container that all these files share, how the engine reads it, and the table of chunk types
the game's files use. The contents of each asset type are on their own pages:
[dff.md](dff.md) (models) and [txd.md](txd.md) (texture dictionaries).

## Concepts

- **Chunk**: a 12-byte header followed by a payload of the size the header gives. A chunk's
  payload is either raw data or a sequence of child chunks.
- **Struct chunk** (type `0x01`): the raw fixed-layout data of its parent. Most container chunks
  start with one struct chunk, then their children.
- **String chunk** (type `0x02`): a NUL-terminated string, padded with zero bytes to a multiple of
  4 bytes.
- **Extension chunk** (type `0x03`): the last child of most objects (clump, frame, geometry,
  material, texture, atomic, dictionary). Its payload is a sequence of **plugin chunks**, one per
  plugin that stored data for the object. An empty extension (size 0) is normal.
- **Plugin**: a module that attaches extra data to an object type and registers a reader for one
  chunk type inside extensions. RenderWare's own plugins (skinning, bone hierarchies, material
  effects, …) and Rockstar's game plugins use the same mechanism.
- **Version stamp**: the third word of every header. It encodes the RenderWare library version
  that wrote the chunk and a build number.

## Data **[V]**

All values are little-endian.

### Chunk header (12 bytes)

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Chunk type (unsigned). |
| 4 | 4 | Payload size in bytes, **not** counting this header (unsigned). |
| 8 | 4 | Version stamp. |

The payload of a container chunk is exactly the sum of its children (each 12 + size). No
alignment padding exists between chunks.

### Version stamp

The engine converts a stamp into a *library version* (a number such as `0x36003` for "3.6.0.3")
and a *build number*:

- If the upper 16 bits of the stamp are zero (an old-style stamp), the library version is
  `stamp × 256` and the build is 0.
- Otherwise: library version = `0x30000 + (stamp >> 22) × 0x100 + ((stamp >> 16) & 0x3F)`, and
  build = `stamp & 0xFFFF`.

(Equivalently: bits 22–31 hold the minor version digits as `0xMN` for "3.M.N", bits 16–21 the
binary revision, bits 0–15 the build.)

Stamps found in the game's files **[O]**:

| Stamp | Library version | Where |
|---|---|---|
| `0x1803FFFF` | `0x36003` (3.6.0.3), build `0xFFFF` | Almost every model and dictionary. |
| `0x1400FFFF` | `0x35000` (3.5.0.0) | The 16 grass models in `MODELS\GRASS\`. |
| `0x1003FFFF` | `0x34003` (3.4.0.3) | `MODELS\TXD\OUTRO.TXD`. |

Writing (not needed to play the game): the engine writes `0x36003` / build `0xFFFF`, i.e. stamp
`0x1803FFFF`.

## Behaviour

### Reading a header **[V]**

Read 12 bytes. If fewer than 12 bytes are available, the read fails (error, no object).
Decode the version as above. The type is not validated against a list of known types.

### Finding a chunk of a given type **[V]**

Almost every reader looks for its next chunk with "find chunk of type T":

1. Read a header.
2. If its type is not T, skip its payload (size bytes) and go back to step 1. **Skipped chunks
   are not version-checked.** Running out of data fails the search.
3. If its type is T, the library version must be in the range **`0x34000` to `0x36003`
   inclusive** (3.4.0.0 to 3.6.0.3). Otherwise the search fails with a version error.
4. Success: the stream is positioned at the start of the payload; the caller gets the payload
   size and version.

Consequences that matter for faithful loading:

- Because unknown chunks are skipped, a reader that expects a struct chunk silently passes over
  anything in front of it. This is how a model file with a UV-animation dictionary in front of the
  clump still loads (see [dff.md](dff.md)).
- Chunks written by RenderWare older than 3.4 or newer than 3.6.0.3 are refused **when they are
  the chunk being searched for**.

### Reading an extension **[V]**

Every object reader ends by reading the object's extension with the plugin registry of that object
type (clump, frame, geometry, material, texture, atomic, texture dictionary):

1. Find the next chunk of type `0x03` (as above, so anything before it is skipped). The
   extension is mandatory: if none is found, the whole object read fails.
2. Loop while the extension's remaining byte count is not zero:
   1. Read a child header (type, size).
   2. If a plugin registered for this object type has this chunk type **and** a stream-read
      function, call it with the payload size. If the reader reports failure, the whole object
      read fails.
   3. Otherwise skip `size` bytes.
   4. Subtract `12 + size` from the remaining count.
3. Afterwards every registered plugin of this object type that has an "always" callback gets it
   called, in registration order (used by RenderWare plugins to finish set-up even when the file
   had no data for them). A failing callback fails the object.

If the sizes disagree (a plugin over-reads, or child sizes do not add up to the extension size)
the remaining count passes zero without stopping and the loop goes on reading "headers" from the
following data until a read fails. **(original behaviour)**

Reads are plain byte copies; reading past the end of a memory stream copies what is left and
fails the read (the caller sees a short count).

**The reader does not re-synchronise after a plugin reader.** The remaining count is reduced by
`12 + size` whatever the plugin actually consumed; a plugin that reads fewer or more bytes than
its chunk size leaves the stream at the wrong place for everything that follows. All plugin
readers the game uses consume their chunk exactly for the game's files, but some depend on
values in the data (see [dff.md](dff.md) *2D effects*).

### Streams

The engine reads these chunks either from a file on disk (a few loose files such as
`MODELS\GENERIC\VEHICLE.TXD`) or from a memory buffer holding an asset read from an IMG archive
([img-archive.md](img-archive.md)). For an archive asset the buffer is a whole number of
2048-byte sectors; the bytes after the top-level chunk are padding and are never read, because
each loader reads only the top-level chunk(s) it wants.

## Chunk types used by the game's files

### RenderWare core types **[V]** (ids from the readers that search for them)

| Type | Meaning | Page |
|---|---|---|
| `0x01` | Struct (raw data of the parent) | – |
| `0x02` | String | – |
| `0x03` | Extension (plugin data list) | – |
| `0x05` | Camera (inside a clump) | [dff.md](dff.md) |
| `0x06` | Texture reference (inside a material) | [dff.md](dff.md) |
| `0x07` | Material | [dff.md](dff.md) |
| `0x08` | Material list | [dff.md](dff.md) |
| `0x0E` | Frame list | [dff.md](dff.md) |
| `0x0F` | Geometry | [dff.md](dff.md) |
| `0x10` | Clump (the top-level chunk of a model) | [dff.md](dff.md) |
| `0x12` | Light (inside a clump) | [dff.md](dff.md) |
| `0x14` | Atomic | [dff.md](dff.md) |
| `0x15` | Native texture (inside a dictionary) | [txd.md](txd.md) |
| `0x16` | Texture dictionary (the top-level chunk of a `.txd`) | [txd.md](txd.md) |
| `0x1A` | Geometry list | [dff.md](dff.md) |
| `0x1B` | Animation (inside a UV-animation dictionary) | [dff.md](dff.md) |
| `0x2B` | UV-animation dictionary (top-level, in front of some clumps) | [dff.md](dff.md) |

### Plugin chunk types (inside extensions)

RenderWare plugins (ids registered by the library's plugin modules, which the `$Id` source strings
in the executable name):

| Type | Registered by | Found in extension of | Page |
|---|---|---|---|
| `0x0116` | skinning plugin | geometry (also an atomic reader exists) | [dff.md](dff.md) |
| `0x011E` | bone hierarchy (HAnim) plugin | frame | [dff.md](dff.md) |
| `0x0120` | material effects (MatFX) plugin | material, atomic | [dff.md](dff.md) |
| `0x0135` | UV-animation plugin | material | [dff.md](dff.md) |
| `0x001F` | rendering rights (core) | atomic, material (also registered for clump and world sector) | [dff.md](dff.md) |
| `0x050E` | mesh list ("bin mesh", core world library) | geometry | [dff.md](dff.md) |
| `0x0127` | anisotropy plugin | texture | below |

Anisotropy (`0x0127`, texture extension) **[V]**: the chunk must be exactly 4 bytes, an i32 whose
low byte becomes the texture's maximum anisotropy (no clamp; default 1). Any other size makes the
whole texture read fail. The game's model files carry no such chunk **[O]**.

Rockstar's game plugins, all with ids `0x0253F2xx`:

| Type | Object | Data | Page |
|---|---|---|---|
| `0x0253F2F3` | atomic | render pipeline id | [dff.md](dff.md) |
| `0x0253F2F4` | atomic | (registered without a stream reader: per-atomic env-map state, never in files) | [dff.md](dff.md) |
| `0x0253F2F5` | texture dictionary | (registered without a stream reader: parent dictionary link) | [txd.md](txd.md) |
| `0x0253F2F6` | material | specular map | [dff.md](dff.md) |
| `0x0253F2F8` | geometry | 2D effects | [dff.md](dff.md) |
| `0x0253F2F9` | geometry | night vertex colours | [dff.md](dff.md) |
| `0x0253F2FA` | clump | embedded collision model | [dff.md](dff.md) |
| `0x0253F2FB` | clump | (registered without a stream reader: animation blend data) | – |
| `0x0253F2FC` | material | environment map parameters | [dff.md](dff.md) |
| `0x0253F2FD` | geometry | breakable model | [dff.md](dff.md) |
| `0x0253F2FE` | frame | node name | [dff.md](dff.md) |

Plugin chunk types that appear in the files but that **no reader is registered for** (skipped):
`0x0110` (in a few texture-reference extensions) and `0x0134` (in two vehicle geometries).
**[V]**

## Interactions

- [img-archive.md](img-archive.md): where the bytes come from.
- [dff.md](dff.md), [txd.md](txd.md): the contents.
- Streaming (phase 2): decides when each asset is read.

## Fidelity notes

- Version checking happens only on chunks that a reader **searches for**. Skipped chunks and the
  children of an extension are never version-checked; the extension chunk itself is.
- A plugin reader that does not consume exactly its chunk breaks the rest of the object. An
  engine that re-synchronises by chunk size would be more robust, and would load some damaged or
  modded files that the original rejects or misreads.
- Old-style stamps (upper 16 bits zero) decode to versions far below `0x34000`, so they are
  refused when searched for.

## Open questions

- None for the game's files.
