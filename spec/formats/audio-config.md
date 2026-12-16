# Audio configuration files

## Purpose

Besides the sound packs, the audio engine reads a few small tables: where banks and tracks are
(covered on the pack pages), the base volume of every audio event (`EventVol.dat`), and which
footstep and impact family each ground surface belongs to (`surfaud.dat`). The folders also hold
two text files that the engine does **not** read but that name the event numbers. This page lists
every file and specifies the ones not covered elsewhere.

## Concepts

- **Audio event**: a number that names *what happened* (a frontend click, a door opening, a line of
  mission dialogue). Audio entities turn events into sounds. Event numbers index the event volume
  table. Scripts use the same numbers for their mission sounds.
- **Event volume**: a base volume in decibels per event, added to the volume a sound is played with.
- **Surface audio family**: one of nine sound families (concrete, grass, sand, gravel, wood,
  water, metal, long grass, tile) that a collision surface type is marked with.

## Data: the files

| File | Read by the engine | Page |
|---|---|---|
| `AUDIO\CONFIG\PakFiles.dat` | yes | [audio-sfx.md](audio-sfx.md) |
| `AUDIO\CONFIG\BankLkup.dat` | yes | [audio-sfx.md](audio-sfx.md) |
| `AUDIO\CONFIG\BankSlot.dat` | yes | [audio-sfx.md](audio-sfx.md) |
| `AUDIO\CONFIG\StrmPaks.dat` | yes | [audio-streams.md](audio-streams.md) |
| `AUDIO\CONFIG\TrakLkup.dat` | yes | [audio-streams.md](audio-streams.md) |
| `AUDIO\CONFIG\EventVol.dat` | yes | this page |
| `AUDIO\CONFIG\AudioEventHistory.txt` | **no** | this page |
| `DATA\AudioEvents.txt` | **no** | this page |
| `DATA\surfaud.dat` | yes | this page |

The engine has no other audio data file. The executable contains no reference to the two text
files. **[V]** (string search of the executable)

### `AUDIO\CONFIG\EventVol.dat`: event volumes

A flat array of signed 8-bit integers, no header. Byte *e* is the base volume of audio event *e*,
in **decibels**. **[V]**

| Value | Meaning |
|---|---|
| −128 | The event is unused (the value is so low that anything played with it is inaudible). |
| other | Base volume in dB. The game's values range from −28 to +20. |

The game's file has 45 402 bytes **[O]**. The engine reads exactly **45 401** bytes (events 0 to
45 400); the last byte of the file (−128) is never read. **[V]**

Event number ranges in the game's file **[O]**:

| Events | Content |
|---|---|
| 0–165 | Engine events (frontend, peds, vehicles, weapons, …). 149 of them have a value other than −128. |
| 166–999 | Unused: all −128. |
| 1000–45 400 | Script and mission events (the numbers in `AudioEvents.txt`). Not contiguous: numbers that `AudioEvents.txt` does not list are −128. |

Use **[D]**: almost every audio entity starts a sound's volume (dB) from the event volume of its event
plus a per-sound offset; mission audio uses the event volume of the script sound number. The exact formulas are
on the audio entity pages (`audio/entities/`, to do). The sound's headroom
([audio-sfx.md](audio-sfx.md)) is subtracted later.

### `AUDIO\CONFIG\AudioEventHistory.txt` (not read)

A text file with CR LF line ends, 14 476 lines = 7238 pairs of lines **[O]**:

1. an event name (upper case, no prefix);
2. its event volume as a decimal integer.

The pairs are, in order: the 166 engine events 0 to 165 in event order (their values equal
`EventVol.dat` bytes 0 to 165); then one pair for each line of `AudioEvents.txt`, in the same order
and with the same names without the `SOUND_` prefix (values equal `EventVol.dat` at that event's
number); then a final pair `END_OF_EVENTS`, −128. It is thus a readable copy of `EventVol.dat` and
the only source of names for engine events 0–165. An implementer can rebuild `EventVol.dat` from
it, or use it to name events in tools.

### `DATA\AudioEvents.txt` (not read)

A text file with CR LF line ends. Non-empty lines alternate with empty lines. Each non-empty line
is `<NAME> <number>`: a name starting with `SOUND_` and an event number in 1000 to 45 400.
7071 entries, each number once, in increasing order **[O]**. These are the numbers that mission
scripts pass to the script sound commands; they are audio event numbers, so they index
`EventVol.dat` directly. Which bank and sound each number plays is fixed in the executable (script
audio page, `audio/music.md` / `audio/entities/`, to do), not in this file.

### `DATA\surfaud.dat`: surface audio families **[V]**

A text file read line by line with the engine's common line reader: every character below space
(including tabs and line ends) and every comma becomes a space, and leading spaces are skipped.

1. A line that is then empty or starts with `#` is skipped.
2. Otherwise the line is read as one word and nine integers: surface name, then the flags CON,
   GRS, SND, GRV, WOD, WTR, MTL, LGS, TIL (concrete, grass, sand, gravel, wood, water, metal, long
   grass, tile).
3. The surface name is mapped to a surface type number with the fixed name list of the surface
   system (the same names as `surfinfo.dat`; see the surface page, phase 3). An **unknown name maps
   to surface 0** (`DEFAULT`), so its line overwrites the flags of surface 0. **(original
   behaviour)**
4. Only the lowest bit of each integer counts (`2` is false, `3` is true). The nine bits replace
   that surface's audio family flags; its other properties are kept.

Lines are processed in file order; a later line for the same surface wins. The file is read once,
after `surface.dat` and `surfinfo.dat`.

The game's file has 179 surface lines, one per surface type, and names no unknown surface
**[O]**. 176 lines set exactly one flag; `MUD_WET`, `EMPTY1` and `EMPTY2` set none. A surface may
legally have several flags; users test the flags in their own fixed order (the ped footstep code
tests concrete first, then grass or long grass, sand, gravel, wood, tile, metal, …: ped audio page).

## Behaviour

### Loading `EventVol.dat` **[V]**

During audio engine start-up, after the sound manager starts and before any audio entity
initialises:

1. Allocate 45 401 bytes.
2. Open `AUDIO\CONFIG\EVENTVOL.DAT` in **text mode**.
3. Read 45 401 bytes. If the file cannot be opened, or fewer bytes are read, the audio engine
   fails to start.

Values are read as **signed** bytes everywhere they are used.

## Interactions

- **Audio entities** (`audio/entities/`, to do): read event volumes.
- **Script audio** (`audio/music.md`, to do): uses the `AudioEvents.txt` numbers.
- **Surfaces** (phase 3, to do): own the surface name list and the other surface files; the ped
  footstep and collision sounds read the audio family flags.

## Fidelity notes

- `EventVol.dat` is opened in text mode by a Windows C runtime. In that mode a byte `0x1A`
  (+26 dB) ends the file early and a `0x0D 0x0A` pair (+13 dB followed by +10 dB) is read as the
  single byte `0x0A`, so a file with those values makes the read come up short and audio start-up
  fail. The game's file contains no `0x1A` and no `0x0D`, so a binary read gives the same bytes.
  A faithful engine reads it as binary; only a file editor needs to know the limitation.
- The engine reads 45 401 bytes, not the file size: a longer file is accepted, a shorter one is
  not.
- `surfaud.dat` flags are single bits: `1`/`0` only in practice, but any odd number is true.

## Open questions

- None for the file formats. The meaning of each event number and its sounds belongs to the audio
  entity pages.
