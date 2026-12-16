# SFX banks (sound effects and speech)

## Purpose

Every short sound of the game (footsteps, weapons, engines, collisions, frontend clicks, pain
cries, ped speech, police scanner words, mission dialogue) is uncompressed PCM stored in **banks**.
Banks are packed back to back in nine large **pack files** in `AUDIO\SFX\`. At run time the engine
never plays a sound from disk: it first copies a whole bank (or one sound of it) into a fixed
region of memory, a **bank slot**, and plays from there. This page describes the pack files, the
three lookup tables in `AUDIO\CONFIG\` that locate banks (`PakFiles.dat`, `BankLkup.dat`,
`BankSlot.dat`), and how banks are loaded into slots.

## Concepts

- **Pack**: one file in `AUDIO\SFX\`, for example `GENRL`. Pack files have no extension.
  A pack is only a container: it has no header of its own.
- **Bank**: a group of up to 400 sounds that are loaded together. Banks are numbered in one global
  space, **bank ID 0 to 709**, across all packs. The engine refers to a bank only by its ID; the
  lookup table gives its pack and position.
- **Sound**: one PCM recording inside a bank, numbered from 0 within its bank (the *sound index*).
- **Bank slot**: a fixed region of one large memory buffer that holds one bank (or one sound of a
  bank) at a time. There are 45 slots. Their sizes come from `BankSlot.dat`. Each subsystem uses
  fixed slots (table in *Slot assignments*). A sound is played as "(slot, sound index)".
- **Load request**: an asynchronous order "copy bank B (or only sound S of bank B) into slot N".
  Requests are served by the streaming reader in whole 2048-byte sectors, like IMG archives
  (see [img-archive.md](img-archive.md)).
- **Headroom**: a per-sound gain correction in hundredths of a decibel, subtracted from the
  sound's playback volume.

## Data: file layouts **[V]**

All integers are little-endian. Sizes are in bytes.

### `AUDIO\CONFIG\PakFiles.dat`: pack names

An array of 52-byte records, with no header. Record *i* names pack *i*.

| Offset | Size | Content |
|---|---|---|
| 0 | 52 | File name inside `AUDIO\SFX\`, ASCII, terminated by a zero byte. The bytes after the zero are junk (the game's file has `0xCD` fill and zeros) and are ignored. |

Number of packs = file size ÷ 52, rounded down. The game's file has 9 records (468 bytes). **[O]**

| Pack | Name | Bank IDs | Content (from the subsystems that use the banks) |
|---|---|---|---|
| 0 | `FEET` | 0–6 | Footsteps. Bank 0 is the general set; banks 1–6 are surface sets. |
| 1 | `GENRL` | 7–143 | General effects (vehicles, weapons, collisions, weather, frontend, …). |
| 2 | `PAIN_A` | 144–146 | Speech shared by all peds (pain and similar), one bank per voice group. |
| 3 | `SCRIPT` | 147–364 | Mission and scripted sounds and dialogue. |
| 4 | `SPC_EA` | 365–410 | Speech, emergency-service voices (46 voices). |
| 5 | `SPC_FA` | 411–428 | Speech, girlfriend voices (18 voices). |
| 6 | `SPC_GA` | 429–637 | Speech, general ped voices (209 voices). |
| 7 | `SPC_NA` | 638–689 | Speech, gang voices (52 voices). |
| 8 | `SPC_PA` | 690–709 | Speech, the player (20 voices). |

Bank ID ranges are **[O]** (from `BankLkup.dat`). The speech rows are **[O]** from the voice→bank
tables in the executable's data: for each speech voice type, voice *v* uses bank
"first bank of the pack + *v*". Details belong to the speech page (`audio/speech.md`, to do).

### `AUDIO\CONFIG\BankLkup.dat`: bank directory

An array of 12-byte records, with no header. Record *b* describes bank ID *b*.

| Offset | Size | Content |
|---|---|---|
| 0 | 1 | Pack index (row of `PakFiles.dat`). Unsigned. |
| 1 | 3 | Padding. The game's file has `0xCC` bytes. Ignored. |
| 4 | 4 | Position of the bank's header in the pack file, in bytes. Unsigned 32-bit. |
| 8 | 4 | Size of the bank's **sample data** in bytes, *not* counting the 4804-byte bank header. Unsigned 32-bit. |

Number of banks = file size ÷ 12, rounded down. The game's file has 710 records (8520 bytes).

Observed in the game's files **[O]**: within each pack, banks are in ID order and contiguous: the
first bank starts at byte 0 and each next bank starts at `position + 4804 + size` of the previous
one; the last bank ends exactly at the end of the pack file.

### Pack file and bank layout

A pack file is the concatenation of its banks. Each bank is a **4804-byte header** followed
directly by the sample data of all its sounds.

Bank header:

| Offset | Size | Content |
|---|---|---|
| 0 | 2 | Number of sounds *N* in the bank, signed 16-bit, 1 to 400. |
| 2 | 2 | Padding (zero in the game's files). |
| 4 | 4800 | 400 sound entries of 12 bytes. Only the first *N* are meaningful; the others are zero in the game's files. |

Sound entry (12 bytes):

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Start of the sound's samples, in bytes from the **end of the bank header** (the first sample byte of the bank is offset 0). Signed 32-bit. The first sound has offset 0. |
| 4 | 4 | Loop start, in **samples** from the start of the sound. Signed 32-bit. **−1 = the sound does not loop.** 0 = the whole sound loops. Any other value: the part before it plays once, then the part from it to the end of the sound repeats. See *Fidelity notes* for the 16-bit limit. |
| 8 | 2 | Sample rate in Hz, unsigned 16-bit. |
| 10 | 2 | Headroom in hundredths of a decibel, signed 16-bit. |

The **length** of sound *i* in bytes is:

- `offset[i+1] − offset[i]` if *i* < *N* − 1;
- `bank data size − offset[i]` for the last sound, where *bank data size* is the value from
  `BankLkup.dat`.

There is no stored length. Sounds are back to back with no gaps.

### Sample format

Signed 16-bit little-endian PCM, **mono**, at the entry's sample rate. No compression and no
obfuscation (unlike the stream packs). Lengths are always even in the game's files. **[O]**

Observed values **[O]**: 62 018 sounds in 710 banks. Sample rates range from 2021 Hz to 44100 Hz;
speech is mostly 12000 Hz (some 8000, 10000, 15000, 16000 Hz), general effects mostly 18000,
22050, 15000 Hz. Loop values: −1 for 61 642 sounds, 0 for 291, positive for 60. Headroom ranges
from −200 to +6229 (−2.00 dB to +62.29 dB); −200 is the most common value.

### `AUDIO\CONFIG\BankSlot.dat`: bank slot sizes

| Offset | Size | Content |
|---|---|---|
| 0 | 2 | Number of slots *S*, signed 16-bit. The game's file has 45. |
| 2 | *S* × 4820 | *S* slot records. |

Slot record (4820 bytes). This is a memory image: the engine reads it as the slot's initial state.

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Buffer offset. **Ignored**: the engine recomputes it (see below). The game's file holds stale values. |
| 4 | 4 | Buffer size in bytes, signed 32-bit. **This is the only field that matters.** |
| 8 | 8 | Unknown. `0xFF` bytes in the game's file. Not used by the loading code. **[?]** |
| 16 | 2 | Bank ID loaded in the slot. −1 (empty) in the file. |
| 18 | 2 | Number of sounds in the slot. 0 in the file. |
| 20 | 4800 | 400 sound entries, same layout as in a bank header. Offsets −1, all else 0 in the file. |

The file size must be greater than 2 bytes. The loader reads the count, then reads all remaining
bytes (file size − 2) into the slot table, and fails if it gets fewer bytes. **[V]**

## Behaviour

### Start-up **[V]**

The SFX loader starts before the stream loader (see [audio-streams.md](audio-streams.md)). It
first clears the request queue (see *Load requests*), then reads, in this order:

1. `BankSlot.dat`. Then it computes each slot's buffer offset: slot 0 starts at 0 and each next
   slot starts where the previous one ends (`offset[i+1] = offset[i] + size[i]`). It allocates
   **one buffer** of `offset[S−1] + size[S−1]` bytes for all slots (8 578 144 bytes with the
   game's file).
2. `BankLkup.dat`. Fails if the file is missing or empty, or if fewer bytes than the file size are
   read.
3. `PakFiles.dat`. Same failure rules. Then each pack `AUDIO\SFX\<name>` is opened with the
   streaming reader, which returns a *file handle number* used for sector reads. The pack names
   are freed afterwards; only the handles are kept.

If any step fails, the audio engine fails to start. Files are opened in binary mode.

**(original behaviour)** If a pack file cannot be opened, the streaming reader returns handle
number 0 instead of an error, so later reads of that pack silently read the first file the
streaming reader opened. See the streaming page (phase 2) for the file handle table.

### Slot table and slot sizes **[O]**

The game's `BankSlot.dat`. Offsets are computed as above.

| Slot | Size | Offset | Fixed use (bank IDs loaded there by the engine) |
|---|---|---|---|
| 0 | 724 416 | 0 | Bank 59 (frontend and weather sounds) |
| 1 | 158 464 | 724 416 | Bank 60 (frontend) |
| 2 | 1 418 752 | 882 880 | Bank 39 (collisions, weapons, vehicles, peds). At start-up first holds one loading-music sound of bank 82. |
| 3 | 441 856 | 2 301 632 | Bank 27 (collisions, peds) |
| 4 | 308 672 | 2 743 488 | Bank 52 (weather, explosions) |
| 5 | 1 048 576 | 3 052 160 | Bank 143 (weapons, peds). At start-up first holds the other loading-music sound of bank 82. |
| 6 | 304 128 | 4 100 736 | Bank 105 (weather, vehicles) |
| 7–16 | 74 496 each | 4 404 864 + 74 496 × (slot − 7) | Engine banks of non-player vehicles (10 slots shared by reference count) |
| 17 | 246 680 | 5 149 824 | Bank 74 (vehicles, sirens) |
| 18 | 148 224 | 5 396 504 | Bank 13 (vehicles) |
| 19 | 821 248 | 5 544 728 | Bank 138 (vehicles, weapons, fire) |
| 20–24 | 83 456 each | 6 365 976 + 83 456 × (slot − 20) | Ped speech, one sound per slot (speech slots 0–4) |
| 25 | 98 304 | 6 783 256 | Ped speech (speech slot 5) |
| 26–28 | 148 456 each | 6 881 560 + 148 456 × (slot − 26) | Mission audio slots 1–3 (a bank or one sound) |
| 29 | 253 630 | 7 326 928 | Mission audio slot 4 |
| 30 | 99 584 | 7 580 558 | Surface footstep bank (one of banks 1–6) |
| 31 | 48 640 | 7 680 142 | Bank 51 (doors) |
| 32 | 152 064 | 7 728 782 | Bank 128 (peds) |
| 33–37 | 16 028, 12 910, 9 114, 10 124, 30 178 | 7 880 846, 7 896 874, 7 909 784, 7 918 898, 7 929 022 | Police scanner: the 5 sounds of the current report, one per slot |
| 38 | 54 976 | 7 959 200 | No fixed use found **[?]** |
| 39 | 39 680 | 8 014 176 | No fixed use found **[?]** |
| 40 | 290 048 | 8 053 856 | The player vehicle's engine bank; also banks 36, 44, 69, 79 for special sounds |
| 41 | 105 472 | 8 343 904 | Bank 0 (general footsteps) |
| 42 | 86 272 | 8 449 376 | Bullet fly-by sounds: one of banks 28–31, starting with 28 |
| 43 | 2 816 | 8 535 648 | No fixed use found **[?]** |
| 44 | 39 680 | 8 538 464 | No fixed use found **[?]** |

The slot uses come from scanning every call that loads or tests a bank with constant arguments,
plus the subsystems that pass computed bank or slot numbers **[D]**. The exact parameters each
subsystem uses are specified on the audio entity pages (`audio/entities/`, to do). Every fixed
pairing in this table fits its slot **[O]**: for example bank 59 needs 719 610 bytes and slot 0
has 724 416.

Banks that the start-up code loads (order of the calls; each is a load request, served later) **[V]**:

1. Frontend: bank 60 → slot 1, bank 59 → slot 0, bank 28 → slot 42, then two sounds of bank 82
   (sounds 2*k* → slot 2 and 2*k*+1 → slot 5: the loading-screen music). *k* is uniform in 0–3
  inclusive: ⌊r × 4⌋ with r = (C runtime `rand()` & 0xFFFF) ÷ 32768 rounded to single precision.
2. Peds: bank 0 → slot 41, bank 128 → slot 32.
3. Vehicles: bank 138 → slot 19, bank 13 → slot 18, bank 74 → slot 17.
4. Then bank 52 → slot 4, bank 105 → slot 6, bank 51 → slot 31, and bank 52 → slot 4 again (the
   repeat is rejected as a duplicate).

The other fixed banks (59 into slot 0 again after the loading music, 39 into slot 2, 27 into 3,
143 into 5) are requested by their subsystems when first needed. **[D]**

### Locating a sound **[V]**

Given bank ID *b* and sound index *s*:

1. Read record *b* of `BankLkup.dat`: pack *p*, header position *H*, data size *D*.
2. Open pack *p* by its name in `PakFiles.dat`.
3. Read the 4804-byte header at *H*. *N* = its sound count. Valid sounds are 0 ≤ *s* < *N*.
4. Entry *s*: data offset *O*, loop *L*, rate *R*, headroom *h*.
5. The samples are at byte `H + 4804 + O` in the pack, length as given in *Data*.

Worked example (game files): bank 39, sound 5. `BankLkup.dat` record 39 is
`01 cc cc cc ec f6 39 00 22 87 12 00`: pack 1 (`GENRL`), *H* = 3 798 764, *D* = 1 214 242. The
header says *N* = 72; entry 5 is `52 07 02 00 ff ff ff ff 50 46 00 00`: *O* = 132 946, no loop,
18 000 Hz, headroom 0. Entry 6 has offset 164 812, so the sound is 31 866 bytes (15 933 samples,
885 ms) at pack byte 3 798 764 + 4804 + 132 946 = 3 936 514.

### Load requests **[V]**

The loader keeps a queue of **50** request records, used as a ring: a *next free* index (starts at
0, advances by 1 modulo 50 after each new request) and a count of outstanding requests. Each record
holds: bank ID, slot, sound index (−1 for a whole bank), pack, file position, size, and a state
(0 idle, 1 waiting to read the header, 2 header being read, 3 sound data being read).

**Load a whole bank** *b* into slot *n*: ignored if the audio engine has bank loading disabled,
if the loader is not initialised, if *b* > number of banks, if *n* < 0, if *n* > number of slots,
if slot *n* already holds bank *b* (see *Queries*), or if any of the 50 records already has this
bank and slot (in any state, including records that finished: finished records are reset to bank
−1). Otherwise the record at the next free index is filled with bank, slot, sound −1, the bank's
pack, header position and data size from `BankLkup.dat`, state 1; the outstanding count increases.

**Load one sound** *s* of bank *b* into slot *n*: the same, with these differences: also ignored
if *s* ≥ 400; the "already loaded" test is the single-sound test (see *Queries*); the duplicate
test compares sound, bank and slot.

**(original bug)** The range tests use "greater than", so a bank ID equal to the number of banks or
a slot equal to the number of slots passes. For such a bank, the lookup record does not exist and
the original reads through a null reference (crash). No call in the game uses such values.

The ring does not check whether the record at the next free index is still in use: a 51st
outstanding request overwrites the oldest record. **[V]**

### Serving requests **[V]**

Once per audio update (after the channels are serviced; see the audio engine page) the loader
visits all 50 records in index order 0 to 49. The pack reads use one dedicated streaming-reader
channel (channel 4). "Channel idle" means that the previous read on it has completed. Reads are
whole 2048-byte sectors starting at sector `position ÷ 2048` (integer division) of the pack file;
the wanted bytes start `position mod 2048` bytes into the first sector.

- **State 1**, when the channel is idle: allocate a sector buffer and start the read. For a whole
  bank, the read covers the header and all data: `(D + 4804) ÷ 2048 + 2` sectors from the header
  position. For one sound, 4 sectors (8192 bytes, always enough for the 4804-byte header at any
  alignment). Go to state 2.
- **State 2**, when the channel is idle:
  - Whole bank: copy the *D* data bytes into the slot's region of the buffer; copy the 400 sound
    entries (4800 bytes) into the slot's sound table; the slot's bank ID becomes *b*, its sound
    count becomes the header's *N*, its single-sound marker becomes −1. Free the sector buffer,
    reset the record to idle (bank, slot, sound −1), decrease the outstanding count. **The size is
    not checked against the slot size.**
  - One sound: copy the 400 sound entries into the slot's table; set the slot's bank ID to −1
    (empty), its sound count to −1 (single-sound mode) and its single-sound marker to −1. Compute
    the sound's length from the header just read (as in *Data*), move the file position to
    `H + 4804 + O`, free the buffer and start a read of `length ÷ 2048 + 2` sectors. Go to state 3.
- **State 3**, when the channel is idle: copy the sound's bytes to the **start** of the slot's
  region; the slot's bank ID becomes *b*; in the slot's table, sound *s* gets data offset 0 and
  sound `(s + 1) mod 400` gets data offset = the sound's length; the single-sound marker becomes
  *s*. Free, reset the record, decrease the outstanding count.

Because a read is started only when the channel is idle and every record is checked in the same
pass, at most one read is in flight; a request in state 1 starts in the same pass in which the
previous read completed only if its record comes later in index order.

### Queries **[V]**

- **Bank loaded**: slot *n* holds bank *b* if the slot's bank ID equals *b*. Note that a
  single-sound load also sets the slot's bank ID, so this test is true after loading only one
  sound of *b*.
- **Sound loaded**: the slot's bank ID equals *b* **and** its single-sound marker equals *s*.
  After a whole-bank load the marker is −1, so this test is false for every sound of a fully loaded
  bank.
- **Sound data** for (slot *n*, sound *s*), used when a sound starts playing:
  1. Nothing if the slot's bank ID is −1.
  2. If the slot holds a whole bank (count ≠ −1): nothing if *s* ≥ count. If it holds one sound
     (count = −1): nothing unless *s* equals the single-sound marker.
  3. Length = `offset[(s + 1) mod 400] − offset[s]` if the slot holds one sound (and *s* < 400) or
     if *s* < count − 1; otherwise `D − offset[s]`, with *D* the data size of the slot's bank.
  4. Data = slot region start + `offset[s]`; rate = the entry's rate; loop = the entry's loop
     value; headroom = entry headroom (signed) ÷ 100.0, computed in double and stored as single
     precision, in dB.
- **Headroom** and **loop** queries read the slot's table entry directly, without checking that
  the slot holds anything.

### Virtual channel lengths **[V]**

Each audio update, before serving requests, the loader computes for each of the 300 sound
instances of the sound manager (see the audio engine page) the length and loop start of the sound
it refers to, in milliseconds:

- −1 and −1 if the slot or sound index is negative, the slot is empty, or the slot holds a whole
  bank and the index is ≥ its count.
- Length in bytes: `D − offset[s]` if *s* = count − 1, otherwise `offset[s+1] − offset[s]`
  (no wrap at 400).
- Length in ms = ⌊q⌋ with q = bytes ÷ (rate × 0.0020000000949949026). The byte count and the rate
  are taken as unsigned integers; the multiply and divide are done in extended precision with that
  constant (the single-precision value of 0.002 widened to double); q is then **rounded to single
  precision** before the floor. The result is stored in 16 bits.
- Loop start in ms = −1 if the loop value is −1, else the same formula with bytes = loop × 2.
- For a slot that holds one sound, *s* = 399 reads the table entry past the end (the next slot's
  data) **(original bug)**. It affects only that informational length, not playback.

## Interactions

- **Streaming reader** (phase 2): opens the pack files as numbered file handles and reads sectors
  asynchronously on channel 4. A position is "handle number in the top 8 bits, sector in the low
  24 bits", as for IMG archives ([img-archive.md](img-archive.md)).
- **Audio engine** (`audio/engine.md`, to do): calls the loader once per update; plays a sound by
  (slot, sound index), copying its PCM into a hardware buffer, so a slot can be reloaded while
  sounds copied from it still play.
- **Audio entities** (`audio/entities/`, to do): request banks into the slots of the table above
  and wait until the query says they are loaded.
- **Event volumes** ([audio-config.md](audio-config.md)): the base volume of most sounds; the
  headroom of this page is subtracted after it.

## Fidelity notes

- **Loop value is effectively 16-bit.** The playback path passes the loop value as a signed
  16-bit number, then doubles it to get a byte position. Values above 32 767 become negative. In
  the game's files one sound has such a value: bank 65, sound 0, loop 52 191 (of 73 045 samples).
  **(original bug)**: such a value gives a negative loop start of −26 690 bytes. The hardware
  buffer is then sized `length + 26 690` bytes and the original copies about 4 GiB of "intro" data
  into it, which crashes the game. Also, a stored value whose low 16 bits are `0xFFFF` counts as
  "no loop".
- A loop value of 0 builds a plain buffer of the sound and plays it looping. Any other loop start
  builds a buffer of whole loop copies: loop length *l* = length − 2 × loop, buffer =
  (⌊max(length, 24 000) ÷ *l*⌋ + 1) × *l* bytes (integer arithmetic, lengths in bytes); playback
  details are on the audio engine page.
- **Headroom is subtracted**: playback volume in dB = (computed volume) − headroom ÷ 100. A
  positive headroom makes the sound quieter.
- **No slot overflow check.** A bank larger than its slot overwrites the following slots. The game
  never does this with its own data; modded banks can.
- **Single-sound loads** look loaded to the "bank loaded" test. Code that loads one sound into a
  slot must not test it with the bank test (the game does not).
- **Rates above 32 767 Hz** (44 100 Hz sounds exist) are stored unsigned; read the field as
  unsigned 16-bit.
- The engine reads banks only through `BankLkup.dat`. The order of banks in a pack does not
  matter to it.

## Open questions

- Whether the game ever plays bank 65, sound 0 (playing it crashes the original; see *Fidelity
  notes*). A faithful engine should treat the loop value as unsigned 16-bit or as 32-bit there,
  since reproducing a crash has no value.
- Purpose of slots 38, 39, 43 and 44: no code with constant arguments uses them.
- The 8 bytes at offset 8 of a slot record.
- Which subsystem loads bank 59 into slot 0 after the loading music, and when (entity pages).
