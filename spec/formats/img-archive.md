# IMG archives (VER2)

## Purpose

An IMG archive is one large file that holds many small asset files (models, textures, collision,
map placements, path nodes, animations, vehicle recordings, streamed scripts). The engine never
opens these small files one by one. It reads the archive's directory once at startup and later
reads each asset straight from its position in the archive. This makes streaming fast: one open
file, aligned reads, and assets that are used together lie next to each other.

## Concepts

- **Sector**: the unit of all positions and sizes in an archive. One sector is **2048 bytes**
  (the sector size of a CD/DVD, which is what the format was designed for). Every asset starts on
  a sector boundary and occupies a whole number of sectors.
- **Directory**: the table at the start of the archive. Each entry gives an asset's name, its start
  sector and its length in sectors.
- **Image slot**: the engine keeps a small table of open archives. An asset's location is
  "(image slot, start sector, sector count)".
- **Resource ID**: the engine gives every streamable asset a number in one shared ID space, split
  into ranges by asset type. The directory loader is what fills this table. See *Resource IDs* below.

## Data: file layout **[V]**

All integers are little-endian.

### Header (8 bytes)

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Version tag. The files of the game contain the ASCII bytes `VER2`. The engine reads it and **does not check it**. |
| 4 | 4 | Number of directory entries, signed 32-bit. |

### Directory entry (32 bytes each, directly after the header)

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Start position, in sectors from the start of the file. Unsigned. |
| 4 | 2 | Size in sectors ("streaming size"). Unsigned. |
| 6 | 2 | Alternative size in sectors ("size in archive"). Unsigned. **If not zero, it replaces the size at offset 4.** In the game's files it is normally zero. |
| 8 | 24 | Name, ASCII, zero-padded, for example `infernus.dff`. The engine forces byte 23 to zero, so at most **23 characters** are significant. |

The data of each asset is at byte position `start × 2048`, length `size × 2048`. The asset's real
length can be shorter: the rest of its last sector is padding. The parsers of the asset formats
(RenderWare streams, collision files and so on) find their own end.

There is no separate `.dir` file. (The older "version 1" layout of earlier games, with the
directory in a separate file, is not supported by this engine.)

## Behaviour

### Which archives are opened, and in which order **[V]**

There are **8 image slots**. A slot is taken by the first free one, in the order archives are added:

1. At streaming start-up: `MODELS\GTA3.IMG`, then `MODELS\GTA_INT.IMG`.
2. While reading `DATA\GTA.DAT` (the main data list), each line `IMG <path>` adds `<path>`. Lines
   are processed in file order. The game's `GTA.DAT` adds `DATA\PATHS\CARREC.IMG`,
   `DATA\SCRIPT\SCRIPT.IMG` and `MODELS\CUTSCENE.IMG`, which become slots 2, 3 and 4 **[O]**.
   The loader means to skip a line for `MODELS\GTA_INT.IMG` (already open), but the path it
   compares keeps a trailing space (see [data-lists.md](data-lists.md)), so the test never matches
   **(original bug)**. The game's `GTA.DAT` has no such line, so this has no effect.
3. When the clothing system starts: `MODELS\PLAYER.IMG`. This archive is **marked as not
   streamable**: the general directory loader skips it. The clothing system reads its directory
   on its own (see the clothes page, phase 3).

If all 8 slots are taken, adding another archive silently returns slot 0. **(original behaviour:
the extra archive is lost without an error)**

`ANIM\CUTS.IMG` (cutscene data) is **not** put in a slot. The cutscene system reads its directory
into a private table and reads entries by name (see the cutscene page, phase 4).

### Loading the directories **[V]**

The loader visits the image slots 0 to 7 in order and stops at the first empty slot. It skips
slots marked as not streamable and archives that fail to open. For each archive, it reads the
header, then each entry in file order, and does these steps:

1. Remember the largest "streaming size" (offset 4) seen in any entry of any archive. Note: this
   is the value at offset 4 **before** step 7 can replace it. The streaming system uses this
   maximum to size its read buffers.
2. Force byte 23 of the name to zero.
3. Find the **first** `.` in the name. If there is none, or the name part before it is longer
   than **20 characters**, skip the entry.
4. Split the name into *base* (before the dot) and *extension*. Compare only the first
   **3 characters** of the extension, ignoring case:

   | Extension | Resource type | How the slot is found |
   |---|---|---|
   | `DFF` | Model | The model definition (from the IDE files, loaded earlier) with this name. If none exists, see *Models without a definition* below. |
   | `TXD` | Texture dictionary | The dictionary slot with this name. If none exists, a new one is created; then the *vehicle paint check* below runs. |
   | `COL` | Collision file | Always a **new** collision slot: the search by name never finds one **(original behaviour)**. See [col.md](col.md). |
   | `IPL` | Binary map placement file | The placement slot with this name, or a new one. |
   | `DAT` | Path-node area | The number written after the first 5 characters of the base name (the files are named `nodes0` … `nodes63`). |
   | `IFP` | Animation block | Registered by name with the animation system. |
   | `RRR` | Vehicle recording | Registered by name with the recording system. |
   | `SCM` | Streamed script | Registered by name with the script system. |
   | anything else | – | The entry is skipped. |

5. If the resource already has a location, skip this entry. Because archives are visited in slot
   order, **the first archive that contains an asset wins**. `GTA3.IMG` therefore has priority
   over every archive listed in `GTA.DAT`.
6. Store the image slot in the resource's location.
7. If "size in archive" (offset 6) is not zero, use it as the size.
8. Store start sector and size. Clear the resource's state flags.
9. **Disk chain**: if the previous entry in this same archive was accepted, record this resource
   as the previous one's "next on disc". Every skipped entry (steps 3, 4, 5, and the model case
   below) breaks the chain.

The streaming system uses the disk chain to read neighbouring assets in one pass when they are
also wanted.

Name lookup for models, texture dictionaries and the other named types is case-insensitive.
**[V]** The lookup compares the name hash of [core/hash.md](../core/hash.md): a CRC-32 that folds only
`a`–`z`; bytes of 0x80 and above are not folded.

### Models without a definition **[V]**

A `.dff` entry whose base name matches no model definition is not dropped. It goes into a separate
list of up to **550** entries, with its image slot kept. When this list is full, the entry is lost
and the message "Too many objects without modelinfo structures" is printed.

This list serves **special models**: scripts and cutscenes load a model by name into one of a few
reserved model IDs (special characters, cutscene objects). The lookup searches the list in order
and compares names case-insensitively by hash.

### Vehicle paint check for new texture dictionaries **[V]**

When the loader creates a **new** texture dictionary slot (step 4, `TXD` row), it checks whether
the dictionary is a paint-job variant of a vehicle:

1. If the name does not end in a digit, stop.
2. Remove all trailing digits.
3. Look for a model with the remaining name among the vehicle model IDs **400 to 630**.
4. If that model is a vehicle, add the dictionary to that vehicle's list of paint variants.

Example: `elegy1.txd` → base `elegy` → added as a paint variant of the Elegy.

**(original bug)** A dictionary name made only of digits makes step 2 read before the start of the
name. No file of the game triggers it; an implementer can treat such a name as "not a variant".

### Resource IDs **[V]**

The original numbers every streamable asset in one table. An implementer does not need the same
numbers, but the ranges give the **capacity** of each type, which limits what mods can add:

| Type | First ID | Count |
|---|---|---|
| Models | 0 | 20000 |
| Texture dictionaries | 20000 | 5000 |
| Collision files | 25000 | 255 |
| Binary placement files | 25255 | 256 |
| Path-node areas | 25511 | 64 |
| Animation blocks | 25575 | 180 |
| Vehicle recordings | 25755 | 475 |
| Streamed scripts | 26230 | 82 (last ID 26311) |

### Reading an asset **[V]**

A read is always whole sectors: "slot, start sector, sector count". The original addresses the
position as one 32-bit number: slot number in the top 8 bits, sector in the lower 24 bits. This
limits one archive to 2^24 sectors (32 GiB), which no file of the game approaches.

## Interactions

- **Data files** (`GTA.DAT`, IDE files): must be loaded before the directories, so that model
  names can be matched. (Page: `formats/data-files.md`, to do.)
- **Streaming** (phase 2): owns the resource table, the request queue and the read buffers.
- **Clothes** (phase 3) and **cutscenes** (phase 4): read `PLAYER.IMG` and `CUTS.IMG` by name.

## Fidelity notes

- The **first archive wins** rule (step 5) is what makes asset overrides work. Mods that add an
  archive in `GTA.DAT` cannot replace an asset that is in `GTA3.IMG`.
- The maximum entry size (step 1) comes from offset 4 even when offset 6 replaces it. An engine
  that sizes buffers from the final size can differ if a file uses offset 6.
- Only 3 characters of the extension count: `x.dffold` is still a model.
- An entry name longer than 20 characters before the dot is ignored silently.

## Open questions

None.
