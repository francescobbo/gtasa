# Data list files (DEFAULT.DAT, GTA.DAT)

## Purpose

Two small text files tell the engine which map and object files make up the world, and in which
order to read them: `DATA\DEFAULT.DAT` (the objects the game always needs: vehicles, peds, weapons)
and `DATA\GTA.DAT` (the map: archives, object definitions, placements). Reading `GTA.DAT` is also
what triggers the main part of the engine's start-up: the first placement line in it starts the
object data, vehicle data, streaming and collision systems. The order of lines in these files is
therefore part of the start-up order of the whole game.

## Concepts

- **Data list**: a text file with one command per line, a keyword followed by a file path.
- **Keyword**: compared at the start of the line, **case-sensitive**, upper case.
- **Global texture dictionary**: one texture dictionary that is "current" while the lists are read.
  At start-up the engine creates an empty texture dictionary slot named `generic` and makes it
  current; `TEXDICTION` lines add textures to it.
- **Late set-up**: the group of start-up steps that run when the first `IPL` line of a list is met
  (see *Behaviour*). They need all object definitions, so every `IDE` line must come before the
  first `IPL` line.

## Data: file layout **[V]**

Plain text. The file is opened in text mode, so CR LF line ends become one line end. Each line goes
through the engine's common line clean-up (shared by the IDE and IPL readers):

1. A line is read with a limit of **511 characters** (a 512-byte buffer). A longer line is split:
   the rest is read as the next line.
2. Every byte below 0x20 (this includes the line end itself, tab and CR) and every comma `,` is
   replaced by a space.
3. Leading bytes of value 0x01–0x20 are skipped. **Trailing spaces are not removed.** Because the
   line end became a space, every line read from a file with line ends **keeps one trailing space**
   (see *Fidelity notes*).

The command is then recognised by comparing the start of the line with a keyword. The file path is
taken **at a fixed character offset** from the start of the (cleaned) line, not by splitting on
spaces:

| Keyword | Path starts at character | Action |
|---|---|---|
| `#` (first character) | – | Comment: the line is skipped. |
| `EXIT` | – | Stops reading the file. The rest is ignored. |
| `TEXDICTION` | 11 | Load a texture dictionary file and add its textures to the global dictionary. |
| `IMG` | 4 | Add an IMG archive (see [img-archive.md](img-archive.md)). |
| `COLFILE` | 10 | Load a collision file into collision slot 0. |
| `MODELFILE` | 10 | Load a model file of simple (atomic) models now. |
| `HIERFILE` | 9 | Load a model file of hierarchical (clump) models now. |
| `IDE` | 4 | Read an item definition file (see [ide.md](ide.md)). |
| `IPL` | 4 | Read a text placement file (see [ipl.md](ipl.md)); the first one also runs the late set-up. |
| `SPLASH` | – | Recognised and ignored. (Earlier games changed the loading screen picture here.) |
| anything else | – | Ignored silently. Empty lines fall here. |

Keywords are tested in the order of this table, each with the length of the keyword only. A line
`IDEX…` is therefore an `IDE` line with the path starting at `X…`'s fourth character, and so on.

`COLFILE` is written `COLFILE <n> <path>` in the files. The engine **does not read the number**: it
skips the 10 characters `COLFILE n ` and always uses collision slot 0. A number with more than one
digit breaks the path.

## Behaviour

### When the lists are read **[V]**

During game start-up, after the pools, the `generic` and `particle` texture dictionaries and the
archives `MODELS\GTA3.IMG` and `MODELS\GTA_INT.IMG` are set up, the engine reads:

1. `DATA\DEFAULT.DAT`,
2. `DATA\GTA.DAT`.

Both names are fixed in the executable. After both, the collision/bounds cache step runs; it never writes a file in
this exe (dead in the original, see [core/startup.md](../core/startup.md#collision-cache-cinfobin)). Then the rest of the start-up runs (particles, paths, water,
streaming requests, animations, scripts).

`DATA\GTA_QUICK.DAT` exists in the game folder but the executable never refers to it. **[O]**

### Reading one list **[V]**

1. If no texture dictionary is current, an empty one is created and made current. Remember it.
2. Open the file. Process each line as described in *Data* and below, in file order.
3. At `EXIT` or at end of file, close the file and make the remembered dictionary current again.
4. If the late set-up ran during this file (step *IPL* below), run the **end steps**, in this order:
   1. compute the bounds of every streamed placement file that has none yet
      (see [ipl.md](ipl.md), *Bounds*);
   2. set up the collision file bounds;
   3. initialise the train tracks;
   4. release collision data that is not needed.

### The actions **[V]**

- **TEXDICTION**: the loading screen shows "Loading <file name>" (the text after the last `\`).
  The file is opened as a RenderWare stream; if it has a texture dictionary chunk, the dictionary is
  read. If the file cannot be opened or read, an empty dictionary is used instead. Every texture of
  the read dictionary is **moved** into the global dictionary, then the read dictionary is destroyed.
  (Not used by the game's files: the lines in `DEFAULT.DAT` are commented out.)
- **IMG**: the path is added as a streamable archive, unless it equals `MODELS\GTA_INT.IMG`
  exactly (case-sensitive, no trailing characters), which is already open. See the trailing-space
  note below: with the game's files this comparison never matches.
- **COLFILE**: the loading screen shows the file name; the collision file is read entry by entry and
  each entry is given to the model with that name. See *Collision file entries* below.
- **MODELFILE**: the loading screen shows the file name; the file is read as a RenderWare stream;
  for each clump in it, every atomic is matched by its frame name to a model definition (a frame name
  ending in `_dam` is the damaged version of the model; a name ending in `_L0` or `_l0` has that ending
  removed). A matched atomic is removed from the clump and becomes the model's (damaged) atomic. The
  rest of the clump is destroyed. (Not used by the game's files.)
- **HIERFILE**: the loading screen shows the file name; every clump in the stream is matched by the
  name of its root frame to a model definition and becomes that model's clump; a clump without a
  model is destroyed. (Not used by the game's files.)
- **IDE**: the loading screen shows the file name, then the file is read (see [ide.md](ide.md)).
- **IPL**: before the first `IPL` line of **this file**, the late set-up runs (next section). Then
  the loading screen shows the file name and the text placement file is read
  (see [ipl.md](ipl.md)).

### The late set-up (first IPL line of a list) **[V]**

In this order:

1. Look up, by name, the model IDs of about 150 special models the code refers to (fire hydrant,
   traffic lights, lamp posts, pickups, cranes, beach items, fish, and so on). A name without a
   model gives "no model" (−1). (The list belongs to the pages of the systems that use it.)
2. Read the object physics data `DATA\OBJECT.DAT` (loading screen text "Object Data").
3. Vehicle data (loading screen "Setup vehicle info data"): car colours `DATA\CARCOLS.DAT`, car
   modifications `DATA\CARMODS.DAT`, the `white` texture from the `particle` dictionary, the shared
   vehicle texture dictionary `MODELS\GENERIC\VEHICLE.TXD` (into a slot named `vehicle`, which the
   vehicle definitions already use as their dictionaries' parent), and its textures
   `vehiclelights128` and `vehiclelightson128`.
4. Streaming start-up (loading screen "Streaming Init"): this is where **the directories of all
   IMG archives are read** (see [img-archive.md](img-archive.md)). Archives added by `IMG` lines after
   this point are never indexed.
5. Collision start-up (loading screen "Collision"): the collision files listed in the archives are
   loaded (or their data taken from the cache).
6. Every model definition converts its animation file name into an animation block number. Animation
   blocks are registered by step 4, so this must come after it.

The late set-up is remembered **per list file**, not globally. `DEFAULT.DAT` has no `IPL` line, so
with the game's files it runs exactly once, at the first `IPL` line of `GTA.DAT`
(`IPL DATA\MAP.ZON`). A list file that has `IPL` lines would run it again.

### Collision file entries (COLFILE) **[V]**

The file is a sequence of entries, read until an 8-byte read fails: a 4-byte tag (`COLL`, `COL2`,
`COL3` or `COL4`, which selects the collision format version 1–4; see the collision format page), a
32-bit body size, a 24-byte model name, then the body (size − 24 bytes, read into a 32 KiB buffer
without a check). An unknown tag keeps the version of the previous entry (undefined for a first entry). For each entry:

1. Find the model by name (case-insensitive hash). If there is none, skip the entry.
2. If the model does **not own** its collision, skip the entry. A model owns its collision by
   default; a model that was given a shared collision model (all weapon models, see
   [ide.md](ide.md) `weap`; also peds and `hier` models) does not.
3. If the model already has a collision model, parse the body into it. Otherwise create a new,
   empty collision model and attach it as owned, **but parse the body into the collision model of
   the last entry that was applied (original bug)**; the new one stays empty.
4. Set the collision slot number of the parsed collision model to 0.

**[O]** `WEAPONS.COL` holds five `COLL` entries (molotov, grenade, TearGas, missile, satchel). All
five name weapon models, which do not own their collision (step 2), so **the `COLFILE` line of
`DEFAULT.DAT` has no effect** in the original. A faithful engine can load and discard the file.

The collision data layout is described on the collision page (`formats/col.md`, by another writer).

### The game's files **[O]**

`DEFAULT.DAT`: three IDE files (`DATA\DEFAULT.IDE`, `DATA\VEHICLES.IDE`, `DATA\PEDS.IDE`) and one
collision file (`MODELS\COLL\WEAPONS.COL`).

`GTA.DAT`, in order: three archives (`DATA\PATHS\CARREC.IMG`, `DATA\SCRIPT\SCRIPT.IMG`,
`MODELS\CUTSCENE.IMG`); 53 IDE files (generic, the four map regions, interiors, level design, props,
vehicle upgrades, and `DATA\TXDCUT.IDE` last); then `DATA\MAP.ZON` and `DATA\INFO.ZON` (zone files in
IPL syntax, which must come first: a comment in the file says so); then 47 map IPL files (regions,
interiors, level design, the five path files, cull, tunnels, occlusion, audio zones).

## Interactions

- [img-archive.md](img-archive.md): `IMG` lines add archives; the late set-up reads all directories.
- [ide.md](ide.md), [ipl.md](ipl.md): the files these lists name.
- Collision format (`formats/col.md`), object data (`formats/object-dat.md`), car colours and
  modifications (`formats/carcols.md`, `formats/carmods.md`): read during the late set-up (pages by
  other writers).
- Streaming (phase 2): its start-up is step 4 of the late set-up. A cache file `MODELS\CINFO.BIN`
  (collision and placement bounds) could replace the bounds computations, but the cache is never used in this exe: see [core/startup.md](../core/startup.md#collision-cache-cinfobin).

## Fidelity notes

- **Trailing space.** The path of every command ends with one space (the converted line end). The
  original relies on the Windows file API, which ignores trailing spaces in file names. An engine on
  another system must strip it **for opening files** but should keep the consequences:
  - the `MODELS\GTA_INT.IMG` exception of `IMG` never matches a line that has a line end;
  - the occlusion reader's "interior file" test reads the name from its end, and the space shifts it
    (see [ipl.md](ipl.md), `occl`): **(original bug)** no occluder from `GTA.DAT` is marked interior.
- Keywords are case-sensitive. `ide data\…` is ignored silently.
- An `IDE` line after the first `IPL` line defines models after the archives were indexed: those
  models never get an archive location and cannot stream.
- `IMG` lines after the first `IPL` line are lost (step 4).
- `COLFILE`'s number is ignored and must be one digit.

## Open questions

- None for the list syntax. The collision file entry rules are on the collision page.
