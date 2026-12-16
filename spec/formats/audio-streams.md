# Stream packs (music, radio, ambience, cutscene audio)

## Purpose

Long sounds (radio songs, DJ talk, adverts, news, ambient music, cutscene and mission music, the
dance and lowrider minigame tracks) are Ogg Vorbis files. They are packed into sixteen **stream
packs** in `AUDIO\STREAMS\` and played by decoding them while they play, never loading them
whole. Each track in a pack has a fixed-size **track header** that holds beat data for the
rhythm minigames. The packs are obfuscated with a simple XOR. Two tables in `AUDIO\CONFIG\` locate
the tracks: `StrmPaks.dat` (pack names) and `TrakLkup.dat` (one record per track).

## Concepts

- **Track**: one playable stream, numbered in one global space, **track ID 0 to 1921**. All
  subsystems (radio, ambience, cutscenes, scripts) refer to tracks by ID.
- **Stream pack**: one file in `AUDIO\STREAMS\`, without extension. It is the concatenation of its
  tracks; it has no header of its own.
- **Track header**: 8068 bytes in front of every track's Ogg data. Its first 8000 bytes are a
  table of up to 1000 beats.
- **Beat**: a moment in the track (milliseconds from the start of the track's audio) with a type
  number. Used by the dance and lowrider minigames.
- **Obfuscation key**: 16 bytes. Every byte of a pack file is XORed with a key byte chosen by the
  byte's position in the file.

## Data: file layouts

All integers are little-endian.

### `AUDIO\CONFIG\StrmPaks.dat`: pack names **[V]**

An array of 16-byte records, no header. Record *p* names stream pack *p*.

| Offset | Size | Content |
|---|---|---|
| 0 | 16 | File name inside `AUDIO\STREAMS\`, ASCII, terminated by a zero byte. |

Number of packs = file size ÷ 16, rounded down (the file size shifted right by 4).

The game's file (272 bytes) has 17 records **[O]**:

| Pack | Name | Track IDs | Tracks | Used for **[D]** |
|---|---|---|---|---|
| 0 | `AA` | 0–65 | 66 | Radio system, index 0 (its tables use only tracks 60 and 63 as music) |
| 1 | `ADVERTS` | 66–134 | 69 | Radio adverts, shared by all stations |
| 2 | *(empty name)* | – | 0 | Unused record |
| 3 | `AMBIENCE` | 135–174 | 40 | Ambient music (interiors, zones) |
| 4 | `BEATS` | 175–184 | 10 | Minigame tracks with beat data; also cutscene tracks |
| 5 | `CH` | 185–314 | 130 | Radio station 1 |
| 6 | `CO` | 315–469 | 155 | Radio station 2 |
| 7 | `CR` | 470–625 | 156 | Radio station 3 |
| 8 | `CUTSCENE` | 626–766 | 141 | Cutscene and mission music |
| 9 | `DS` | 767–945 | 179 | Radio station 4 |
| 10 | `HC` | 946–1060 | 115 | Radio station 5 (no music tracks: talk station) |
| 11 | `MH` | 1061–1212 | 152 | Radio station 6 |
| 12 | `MR` | 1213–1359 | 147 | Radio station 7 |
| 13 | `NJ` | 1360–1489 | 130 | Radio station 8 |
| 14 | `RE` | 1490–1650 | 161 | Radio station 9 |
| 15 | `RG` | 1651–1820 | 170 | Radio station 10 |
| 16 | `TK` | 1821–1921 | 101 | Radio station 11 |

The station numbers are the radio system's internal indices, read from its fixed tables of track
IDs (music, idents) **[D]**. The station names, the order of stations on the dial and how tracks are
chosen belong to the radio page (`audio/radio.md`, to do). Track ID 1922 (one past the last) is
used in those tables as "no track".

### `AUDIO\CONFIG\TrakLkup.dat`: track directory **[V]**

An array of 12-byte records, no header. Record *t* describes track ID *t*.

| Offset | Size | Content |
|---|---|---|
| 0 | 1 | Stream pack index (row of `StrmPaks.dat`). Unsigned. |
| 1 | 3 | Padding (`0xCD` in the game's file). Ignored. |
| 4 | 4 | Position of the track's **header** in the pack file, in bytes. Unsigned 32-bit. |
| 8 | 4 | Size of the track's **Ogg data** in bytes, not counting the 8068-byte header. Unsigned 32-bit. |

Number of tracks = file size ÷ 12. The game's file has 1922 records (23 064 bytes).

Observed **[O]**: tracks of a pack are in ID order, the first starts at byte 0, and each next track
starts at `position + 8068 + size` of the previous one, **except** in some ranges where the size
field wrongly *includes* the 8068 header bytes (next start = position + size):

| Pack | Track IDs with the inflated size |
|---|---|
| `AA` | 60–65 |
| `CO` | 365–469 |
| `HC` | 981–1060 |
| `NJ` | 1399–1489 |
| `TK` | 1829–1921 |

For those tracks the engine's data window runs 8068 bytes past the end of the Ogg data: into the
next track's header, or past the end of the file for the last track of the pack. The track's own
header (offset 8000, below) has the correct size. See *Fidelity notes*.

### Obfuscation **[V]**

Every byte of a stream pack file, headers included, is stored XORed with a 16-byte key. The byte at
file position *x* (counted from the start of the pack file, not of the track) is decoded as

`plain[x] = stored[x] XOR key[x mod 16]`

with the key (hexadecimal, index 0 first):

`EA 3A C4 A1 9A A8 14 F3 48 B0 D7 23 9D E8 FF F1`

The executable does not store the key in this form. It stores a 16-byte table and builds the key
at start-up as `key[i] = table[i] XOR i` for *i* = 0 to 15; the table is

`EA 3B C6 A2 9E AD 12 F4 40 B9 DD 28 91 E5 F1 FE`.

The SFX packs (see [audio-sfx.md](audio-sfx.md)) are not obfuscated. User tracks (the player's own
music files) are not either.

### Track layout **[V]** (layout) / **[O]** (values)

At the track's position in the pack (after decoding):

| Offset | Size | Content |
|---|---|---|
| 0 | 8068 | Track header |
| 8068 | *size* | One Ogg Vorbis stream (one logical bitstream, starting with its first page) |

Track header:

| Offset | Size | Content |
|---|---|---|
| 0 | 8000 | 1000 beat entries of 8 bytes |
| 8000 | 68 | Authoring data, **not read by the engine** (see below) |

Beat entry:

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Time of the beat, milliseconds from the start of the track's audio. Signed 32-bit. |
| 4 | 4 | Beat type. Signed 32-bit. **A type ≤ 0 ends the list.** |

A track without beat data has every entry equal to time −1, type 0. The engine treats a track as
having beats if the first entry's time is ≥ 0, and stops reading entries at the first type ≤ 0
or after 1000 entries. **[D]** (from the beat query, not yet verified)

Observed beat data **[O]**: only six tracks have beats, all in `BEATS`: tracks 175, 177, 178, 179
(types 1–4, 144–174 beats) and 180, 181 (types 9–16, 76–136 beats). In every one, times increase
strictly, and the last entry before the terminator has type **33**. The meaning of the types belongs
to the minigame pages; type 33 marks the end of the beat sequence.

The 68 bytes at offset 8000 are not used by the engine. In the game's files they hold
`(Ogg data size, 32-bit; a rate-like value 48000, 24000 or 0, 32-bit)` followed by `0xCD` fill;
in the six tracks with beats these two values are shifted to offset 8008. **[O]**

Ogg Vorbis data **[O]**: every track is stereo; tracks in `AMBIENCE` are 24 000 Hz, all others
32 000 Hz (the header's "rate-like value" does not match and must not be used). Encoder string
"Xiph.Org libVorbis I 20030909". 127 tracks have a 4429-byte Ogg stream: short placeholders (for
example tracks 294–300 in `CH`). One unused engine routine treats a track with size < 5000 as not
present.

## Behaviour

### Start-up **[V]**

After the SFX loader (see [audio-sfx.md](audio-sfx.md)), the stream loader:

1. Reads `StrmPaks.dat` whole. Fails if the file cannot be opened.
2. Reads `TrakLkup.dat` whole. Fails if the file cannot be opened.
3. Checks that the packs are reachable: it opens `AUDIO\STREAMS\<pack 0 name>` (text mode; the file is
   only opened and closed, never read here). If
   that works, tracks are read from the game folder. Otherwise it looks for the game disc in a
   drive and tries `<drive root>AUDIO\STREAMS\<pack 0 name>` there; if that works, all tracks
   are read from the disc, else the audio engine fails to start.

The tables are not validated further (a short read is not detected).

### Opening a track **[V]**

To play track *t*:

1. Fail if *t* ≥ number of tracks.
2. *p* = the record's pack. Fail if *p* > number of packs **(original bug: *p* equal to the count
   is accepted and reads past the name table; no record of the game does this)**.
3. Path = (disc root, if reading from disc) + `AUDIO\STREAMS\` + name of pack *p*.
4. Open the file. Fail if it cannot be opened.
5. Read the 8068-byte header at the record's position, decoding it as above, and keep it with the
   stream (it is the beat table of *Track layout*).
6. From now on the stream is the byte window that starts at `position + 8068`, with length = the
   record's size. "Position 0" of the stream is the first Ogg byte. Rewind to position 0.
7. Give the stream to the Ogg Vorbis decoder (libvorbisfile, with seek and tell support, so the
   stream is treated as seekable). Seeking to "end" means `start + length`.

Reads decode each byte by its **absolute file position**, so a read that starts in the middle of a
track uses the right key bytes.

### Decoding **[V]**

The decoder outputs signed 16-bit little-endian PCM. The track length in ms is the decoder's total
time × 1000, truncated to an integer. Play position in ms is the decoder's current time × 1000,
truncated. Seeking to *ms* uses page-granular time seek to *ms* ÷ 1000 seconds (so the start point
is the start of the Ogg page containing that time, not the exact sample). Game tracks have no
minimum length; user tracks shorter than 7000 ms are rejected (user tracks belong to the radio
page).

## Interactions

- **Radio** (`audio/radio.md`, to do): fixed tables of track IDs per station (music, idents,
  intros, outros, DJ talk, news, adverts).
- **Beat queries** (`audio/engine.md`, to do): while a game track plays, the engine looks up the
  previous and next beats around the play position for the minigames. The beat table above is its
  only input.
- **Ambience, cutscene and mission music** (`audio/music.md`, to do): play tracks by ID.
- **Streaming channel** (`audio/engine.md`): one stereo output that plays the decoded PCM.

## Fidelity notes

- The XOR key index is the position **in the pack file**, not in the track. A track at file
  position 1 000 003 starts with key byte 3.
- **Reads are not clipped at the end of the track window.** The original's read routine limits a
  read only after the position has already passed the end (its limit computation wraps around), so
  the decoder may read into the following bytes. Vorbis decoding still stops at the end of the
  track: the following bytes are the next track's header (no Ogg pages) and then the next track's
  first page, whose different serial number ends decoding. An engine that clips reads at the end
  of the window plays the same audio.
- Because of the inflated sizes (see the table under `TrakLkup.dat`), the window of those tracks
  ends exactly at the next track's first Ogg page, or up to 8068 bytes past the end of the pack.
  A decoder must tolerate trailing non-Ogg bytes and a window longer than the file.
- Do not take the sample rate from the track header; use the Ogg stream's own header.

## Open questions

- The meaning of beat types 1–4, 9–16 and 33 (minigame pages).
- Why the six tracks with beats have the authoring values at offset 8008 instead of 8000 (no
  effect on the engine).
