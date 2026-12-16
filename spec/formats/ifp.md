# IFP animation packages

## Purpose

An IFP file is an **animation package**: a named set of animations for skeletons (peds, cutscene
actors) and for plain objects made of named parts (doors, vehicles, animated buildings). Each
animation is a set of key-frame tracks, one track per bone or part. The engine loads a whole package
at once into an **animation block**, and later plays single animations from it by name or by a
numeric ID (see [anim-config.md](anim-config.md) for how IDs are given).

## Concepts

- **Animation block**: the loaded contents of one IFP. It has a name (from the file), a contiguous
  range in the engine's global animation table, a "loaded" flag and a reference count.
- **Animation** (also "hierarchy"): one named clip. It has a list of sequences, a total length in
  seconds and a "compressed" flag.
- **Sequence**: the key frames of one bone or object part. It is matched to the bone either by a
  **bone tag** (a numeric bone ID) or by **name**.
- **Key frame**: a rotation (unit quaternion x, y, z, w), optionally a translation (x, y, z, metres,
  relative to the parent), and a time. In the file, times are **absolute** (from the start of the
  animation). The engine turns them into **delta times** (time since the previous key).
- **Compressed key**: the same key stored as 16-bit fixed-point integers. The engine keeps most
  animations compressed in memory and expands an animation into floats only while it is used
  (see *Uncompressed cache*).
- **Two file formats** are accepted: the binary "new" format (`ANP3`, and the identical-but-shorter
  `ANP2`), and the chunked "old" format (`ANPK`). The game's data uses `ANP3` for all general
  animation packages and `ANPK` for the cutscene packages and one map package.

## Data: where the files are **[O]**

| Location | Contents | Format |
|---|---|---|
| `ANIM\PED.IFP` | Block `ped`: 294 ped animations (walk cycles, fighting, car entry, damage, …). Loaded at start-up, never unloaded. | ANP3 |
| `MODELS\GTA3.IMG`, entries `*.ifp` | 148 streamed blocks: 132 general ones (`baseball.ifp`, `bikes.ifp`, `gangs.ifp`, …) and 16 map packages for animated buildings (`countryn.ifp`, `law2.ifp`, `sfse.ifp`, `vegasw.ifp`, …). | ANP3, except `las.ifp`: ANPK |
| `ANIM\CUTS.IMG`, entries `<cutscene>.ifp` | One package per cutscene (148). See [anim-config.md](anim-config.md#cutscene-container-animcutsimg). | ANPK |
| `ANIM\ANIM.IMG` | An archive with 132 IFPs, the same names as the general blocks of `GTA3.IMG`. **The engine never opens it** (no reference in the executable). | – |

## Data: ANP3 / ANP2 layout **[V]**

All integers are little-endian, signed 32-bit unless stated. All strings are fixed-size,
zero-padded ASCII.

### File header (40 bytes)

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Tag: `ANP3` (or `ANP2`). |
| 4 | 4 | Size of the rest of the file (file length − 8). **Not read by the engine.** |
| 8 | 24 | Block name, for example `ped`, `baseball`. Only the first 16 characters can be kept (see *Blocks*). |
| 32 | 4 | Number of animations *A*. |

Then *A* animations follow, back to back.

### Animation header

| Offset | Size | Content |
|---|---|---|
| 0 | 24 | Animation name. |
| 24 | 4 | Number of sequences *S*. |
| 28 | 4 | **ANP3 only.** Total size in bytes of all key frames of this animation (the sum over its sequences of frame count × key size). |
| 32 | 4 | **ANP3 only.** Flags. Bit 0: compressed. Other bits unused. |

The header is 36 bytes in ANP3 and 28 bytes in ANP2. Then *S* sequences follow.

### Sequence header (36 bytes), then its keys

| Offset | Size | Content |
|---|---|---|
| 0 | 24 | Sequence (bone or part) name. |
| 24 | 4 | Key type, 1 to 4 (table below). |
| 28 | 4 | Number of keys *K*. |
| 32 | 4 | Bone tag, or −1 for "match by name". |
| 36 | *K* × key size | The keys, in time order. |

### Key types

| Type | Content | Key size | Layout |
|---|---|---|---|
| 1 | rotation, float | 20 | quaternion x, y, z, w (4 × float32), time in seconds (float32) |
| 2 | rotation + translation, float | 32 | quaternion x, y, z, w, time (float32), translation x, y, z (float32) |
| 3 | rotation, compressed | 10 | quaternion x, y, z, w (4 × int16, value ÷ 4096), time (int16, in 1/60 s) |
| 4 | rotation + translation, compressed | 16 | as type 3, then translation x, y, z (3 × int16, value ÷ 1024 metres) |

Note the field order: in the float type 2 the **time comes before the translation**; in the old
format (below) it comes after.

The fixed-point ranges follow from int16: a quaternion component is in [−8, 8) (unit quaternions
need only ±1, so ±4096); a time in [0, 546] seconds; a translation in [−32, 32) metres with a step
of about 1 mm. Animations with larger translations (map animations with world-space positions) must
use type 2.

What the game's files contain **[O]**: every ANP3 animation except one uses compressed keys (types 3
and 4, mixed freely within one animation; header flag 1). The one exception is `bd_fire1_o` in
`levelxre.ifp`: type 2, flag 0, translations of about 64 m. Type 1 is never used. The size field at
offset 28 always equals the key bytes that follow. Compressed times are whole ticks of 1/60 s; the
first key of a sequence is usually at time 0, but in 158 sequences it is later (the bone holds the
first key until then), and in one float sequence it is negative (−1/3 s).

## Data: ANPK layout (old format) **[V]**

The file is a tree of chunks. Every chunk starts with an 8-byte header: a 4-character tag and a
32-bit unsigned data size. For the chunks whose data the engine reads (`INFO`, `NAME`, `ANIM`), the
size is **rounded up to a multiple of 4** before reading, so the data of these chunks is padded to
4 bytes. In the game's files the `NAME` sizes are not multiples of 4 and the padding bytes follow
the name.

```mermaid
graph TD
  ANPK["ANPK (size unused)"] --> INFO1["INFO: count, block name"]
  ANPK --> A["per animation"]
  A --> NAME["NAME: animation name"]
  A --> DGAN["DGAN (size unused)"]
  DGAN --> INFO2["INFO: sequence count, 4 more bytes"]
  DGAN --> CPAN["CPAN (size unused), per sequence"]
  CPAN --> ANIM["ANIM: name, key count, bone tag"]
  CPAN --> KEYS["KR00 / KRT0 / KRTS: keys"]
```

In file order:

1. `ANPK` header. Its size is not used.
2. `INFO` chunk. Data: 32-bit animation count, then the block name as a zero-terminated string
   (the rest of the chunk).
3. Per animation:
   1. `NAME` chunk. Data: the animation name, zero-terminated.
   2. `DGAN` header (size not used).
   3. `INFO` chunk. Data: 32-bit sequence count, then 4 unused bytes.
   4. Per sequence:
      1. `CPAN` header (size not used).
      2. `ANIM` chunk, normally 44 bytes:

         | Offset | Size | Content |
         |---|---|---|
         | 0 | 28 | Sequence name, zero-terminated. |
         | 28 | 4 | Number of keys *K*. |
         | 32 | 8 | Not read. (In `las.ifp`: 0 and *K* − 1.) |
         | 40 | 4 | Bone tag, or −1. **Read only when the chunk size is exactly 44.** |

      3. If *K* is not zero: one key chunk. If *K* is zero there is **no** key chunk.

         | Tag | Key content (float32 each) | Key size |
         |---|---|---|
         | `KR00` | quaternion x, y, z, w, time | 20 |
         | `KRT0` | quaternion x, y, z, w, translation x, y, z, time | 32 |
         | `KRTS` | quaternion x, y, z, w, translation x, y, z, scale x, y, z, time | 44 |

         The key chunk's size field is not used: the engine reads exactly *K* keys.

The engine reads at most **0x1d0 = 464 bytes** of chunk data into a fixed buffer; a longer `INFO`,
`NAME` or `ANIM` chunk overruns it **(original bug; no file of the game comes close)**.

What the game's files contain **[O]**: 149 ANPK files (148 cutscene packages and `las.ifp`), 975
animations, 33 905 sequences. All `ANIM` chunks are 44 bytes. Key chunks: 21 937 `KR00`, 11 964
`KRT0`, 4 `KRTS` (all with scale 1, 1, 1). No sequence has zero keys. Cutscene sequence names can
start with a space (` Spine 1`); 4 652 sequences have tag −1, the rest have tags.

## Behaviour

### Loading a package **[V]**

Input: the file, a flag *compress* (true for every caller in the game), and an optional list of
animation names that must stay uncompressed (only the cutscene loader passes one; see
[anim-config.md](anim-config.md#cutscene-container-animcutsimg)).

1. Read the 8-byte tag. `ANP2` or `ANP3` → new format. **Any other tag** is read as the old format
   (no check that it is `ANPK`).
2. Read the block name and animation count (new format: header fields; old format: the first
   `INFO` chunk).
3. **Find or create the block** (case-insensitive name compare):
   - No block with this name: take the next block slot, copy at most 16 characters of the name,
     set its animation count to the file's count, its first animation index to the current end of
     the global animation table, and look up the animation group that uses this block name (see
     [anim-config.md](anim-config.md)).
   - Block exists with animation count 0 (it was registered by name from an IMG directory, but
     never loaded): set its count to the file's count and its first index to the current end of
     the table.
   - Block exists with a non-zero count (it was loaded before and unloaded): keep its count and
     first index. The animations are loaded **into the same slots as before**.

   Set the block's "loaded" flag.
4. Load the animations into consecutive slots starting at the block's first index. The number
   loaded is the **file's** count in the new format, the **block's** count in the old format.
5. At the end, if the slot after the last one written is beyond the current end of the table, the
   end of the table moves there.

The block name inside the file is what counts, not the name of the IMG entry. In the game's files
they agree (case aside: the ANPK block of `las.ifp` is named `LAs`).

### New format: one animation **[V]**

1. Read the header. ANP3: read the data size and flags; set the animation's compressed flag from
   flag bit 0; allocate one buffer of the data size for all keys of this animation. ANP2: no buffer;
   each sequence allocates its own.
2. Set the animation's name (stored as its name hash, see *Names*).
3. For each sequence:
   1. Read name, type, key count, bone tag. Store the name hash. If the bone tag is not −1, store it
      and mark the sequence "match by tag".
   2. For the **first sequence only**: the animation's compressed flag becomes *false* if the type
      is 1 or 2, *true* otherwise. This overrides the header flag.
   3. Types 1–4: the sequence takes its keys from the next part of the animation's buffer (ANP3)
      or a new allocation (ANP2), and the keys are read **as stored, without conversion**: the
      quaternion sign, absolute times and fixed-point values are kept.
   4. Any other type: no keys are set up and **nothing is read**, so the rest of the file is
      misread **(original behaviour: no error)**. (As a first sequence, such a type also makes
      the animation "compressed".)
4. If the animation is not compressed: remove quaternion flips, then compute the total time
   (below). If compressed, both are deferred to the first use.

All sequences of one animation are expected to be all compressed or all float: the animation has a
single compressed flag taken from its first sequence.

### Old format: one animation **[V]**

1. Read the `NAME` chunk; store the name hash.
2. The animation is compressed if *compress* is set, **unless** its name hash equals the hash of
   any name in the "keep uncompressed" list (compared until the first empty name).
3. Skip the `DGAN` header; read the `INFO` chunk for the sequence count.
4. For each sequence: skip `CPAN`, read `ANIM` (name hash; bone tag if the chunk is 44 bytes). If the
   key count is 0, go to the next sequence. Otherwise read the key chunk tag: `KRTS` or `KRT0` give a
   sequence with translation, `KR00` one without. Then for each key:
   1. Read the key's floats. Scale values (`KRTS`) are read and discarded.
   2. **Conjugate the rotation**: negate x, y and z; keep w. (The old format stores the inverse
      rotation of the new format.)
   3. Uncompressed: store the quaternion, the time and, if present, the translation as floats.
   4. Compressed: store, each as a 16-bit integer,
      - quaternion component: truncate(q × 4096),
      - translation component: truncate(t × 1024),
      - time: truncate(time × 60 + 0.5), i.e. rounded to the nearest 1/60 s for positive times.

      The float value is multiplied by the double constant (and 0.5 added) in double or wider
      precision; truncation is toward zero to a 32-bit integer, of which the low 16 bits are kept
      (values wrap, they do not saturate).
5. If the animation is not compressed: remove quaternion flips, then compute the total time.

A key chunk with an unknown tag: the sequence gets no keys (key count stays 0) and the key data is
**not skipped**, so the rest of the file is misread **(original behaviour)**. No file of the game
has one.

The *compress* flag and the "keep uncompressed" list apply to the old format only; the new format
ignores both.

### Remove quaternion flips **[V]**

A quaternion q and −q are the same rotation, but interpolating between keys of opposite sign takes
the long way round. Per sequence with at least 2 keys, for key i = 1 … K−1 in order: if the dot
product of key i−1's quaternion (as already corrected) and key i's quaternion is **negative**, negate
all four components of key i. A dot product of exactly 0 is left alone. Only float keys are
corrected.

### Total time and delta times **[V]**

Per animation, in float keys:

1. Total time = 0.
2. For each sequence in order: t = the time of its **last** key. If total < t, total = t. Then,
   going backwards from the last key to key 1, replace each key's time by (its time − the previous
   key's time). Key 0 keeps its absolute time.

So the total time is the latest last-key time over all sequences, and every key's stored time is
now the time from the previous key (key 0: from the start). The compare is strict: an equal or
NaN time keeps the old total. Subtractions are single-precision float.

**(original bug)** A sequence with 0 keys makes this step read the key before the start of the
key storage. No file of the game has such a sequence; an implementer can skip it.

### Uncompressed cache **[V]**

Compressed animations are expanded to floats when they are played:

- Expansion: quaternion = int16 × 1/4096, time = int16 × 0.01666666753590107, translation =
  int16 × 1/1024. Each product is computed in double (or wider) precision and rounded to a
  single-precision float once, when stored. The time factor is the float nearest to 1/60, used as
  a double. All sequences of the animation are expanded into one new buffer; the compressed
  buffer is freed. The animation is marked uncompressed.
- **On the first expansion only** (recognised by total time still being exactly 0): remove
  quaternion flips, then compute the total time and delta times, as for a float animation.
- The engine keeps at most **50** expanded animations that came from compressed data, in
  most-recently-used order. Using an expanded one moves it to the front. When a 51st is needed,
  the least recently used one is **compressed again** (from its float keys, which now hold delta
  times, with the same formulas as the old-format loader) and dropped from the cache.
- Animations loaded as float (ANP3 type 1/2, or ANPK kept uncompressed) are never in the cache and
  never compressed.

### Names **[V]**

Animation names and sequence names are not stored as text: the engine stores a **32-bit hash** of
the name, and every lookup compares hashes. The hash is the standard CRC-32 (reflected polynomial
0xEDB88320) of the name with each byte passed through `toupper`, started at 0xFFFFFFFF and **not**
inverted at the end. So all name matching is case-insensitive. (Details: the hash page, phase 2.)

A bone tag is stored in place of the low 16 bits of the sequence's name hash. Tags are therefore
16-bit values; tags in the files are small (0–5021).

### Binding sequences to bones or parts **[V]**

When an animation is prepared for a model (an "association" per model and animation), each
sequence is matched to one node of the model:

- **The model's nodes**:
  - Skinned model (a skeleton, peds and cutscene actors): one node per bone of the skin, in
    skeleton order; each node has the bone's **bone ID** from the model file.
  - Other models: one node per frame of the model, depth-first, without the root frame; these
    nodes have no bone ID.
- **Sequence with a bone tag**: the node whose bone ID equals the tag. (On a model without a
  skeleton nothing matches.)
- **Sequence without a tag**: on a skinned model, the node whose bone ID has a **standard bone
  name** (table below) with the same hash as the sequence name; on other models, the node whose
  frame name has the same hash.
- If several nodes match, the **last** one wins. A sequence with 0 keys is never bound. Nodes with
  no sequence keep their pose.

Standard bone names (bone ID → name) used for name matching on skinned models:

| ID | Name | ID | Name | ID | Name |
|---|---|---|---|---|---|
| 0 | `Root` | 21 | `Bip01 R Clavicle` | 41 | `L Thigh` |
| 1 | `Pelvis` | 22 | `R UpperArm` | 42 | `L Calf` |
| 2 | `Spine` | 23 | `R Forearm` | 43 | `L Foot` |
| 3 | `Spine1` | 24 | `R Hand` | 44 | `L Toe` |
| 4 | `Neck` | 25 | `R Fingers` | 51 | `R Thigh` |
| 5 | `Head` | 26 | `R Finger01` | 52 | `R Calf` |
| 6 | `L Brow` | 31 | `Bip01 L Clavicle` | 53 | `R Foot` |
| 7 | `R Brow` | 32 | `L UpperArm` | 54 | `R Toe` |
| 8 | `Jaw` | 33 | `L Forearm` | 201 | `Belly` |
| | | 34 | `L Hand` | 301 | `R Breast` |
| | | 35 | `L Fingers` | 302 | `L Breast` |
| | | 36 | `L Finger01` | | |

Any other bone ID has no standard name and can only be matched by tag.

### Blocks **[V]**

- At most **180** blocks and **2 500** animations in total (the sizes of the engine's tables; the
  engine does not check either limit). The game uses 149 blocks.
- A block name keeps at most 16 characters, copied without a terminator when it is exactly 16
  long. Block names are compared case-insensitively.
- Blocks named in an IMG directory are registered by name at start-up (count 0, see
  [img-archive.md](img-archive.md)); block `ped` is registered before the IMG directories are read.
- **Unloading** a streamed block: the animation groups that use it lose their associations, every
  animation of the block frees its sequences and is marked uncompressed, the loaded flag and the
  reference count are cleared. The block keeps its name, first index and count, so a reload fills
  the same slots.

## Interactions

- [img-archive.md](img-archive.md): `.ifp` entries become animation blocks (resource IDs 25575 +
  block index).
- [anim-config.md](anim-config.md): animation groups, IDs and flags; `PED.IFP` start-up order;
  cutscene packages.
- Model files (DFF, phase 1, page to do): bone IDs (skin / HAnim data) and frame names that
  sequences bind to.
- Streaming (phase 2): loads a streamed block only if something requested it; after loading a block
  it creates the associations of every group that uses it.
- Animation playback and blending ([peds/animation.md](../peds/animation.md)): uses delta times, the total time and the
  bound nodes.

## Fidelity notes

- **Times in the file are absolute; the engine plays delta times.** Key 0 keeps its absolute time,
  so a track whose first key is later than 0 holds that pose from the start.
- **Delta times can be negative.** Cutscene packages contain keys whose time is slightly smaller
  than the previous key's (export jitter, thousands of keys). The engine does not sort or clamp
  them.
- **Lossy re-compression of negative deltas.** When a cached animation is compressed again, a delta
  time d becomes truncate(d × 60 + 0.5). For d ≥ 0 this rounds to the nearest tick; for a negative
  d it truncates toward zero: −1/60 s becomes 0, −2/60 s becomes −1/60 s. So such an animation's
  timing changes after it has been evicted from the cache once **(original behaviour)**. Positive
  ticks, quaternions and translations survive the round trip exactly.
- **Compressed translations wrap.** The old-format loader converts translations to int16 without a
  range check. A translation of 32 m or more wraps to a wrong value **(original bug)**. Many
  cutscene packages have world-space translations beyond ±32 m; the cutscene files list those
  animations as "keep uncompressed", which avoids the bug.
- **Rotation sign conventions differ** between the formats: ANPK rotations are conjugated at load,
  ANP3 rotations are used as stored.
- The compressed flag of an ANP3 animation comes from its **first sequence's key type**, not from
  the header flag.
- Quaternion-flip removal and the delta-time conversion of compressed animations happen at their
  first expansion. An engine that converts at load must produce the same values, including the
  rounding of expanded fixed-point values to single-precision floats before subtraction.

## Open questions

- Meaning of the 8 unread bytes of the ANPK `ANIM` chunk and of the unused 4 bytes of the `DGAN`
  `INFO` chunk (not read by the engine; not needed).
