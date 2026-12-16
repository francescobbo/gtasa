# GTA San Andreas engine specification

A behavioural specification of the GTA San Andreas engine (PC, Steam v3.0). Its purpose: an
implementer who has **only this folder and a legal copy of the game's asset files** can build a new
engine that plays the game **faithfully**: same physics feel, same AI reactions, same sound, same
script results.

This folder is exported on its own. Nothing in it may depend on the rest of the repository.

## Rules for writers

A writer reads the decompiled source, the original executable and runtime traces, and describes
what they do. A writer never copies them.

### Allowed, and expected where fidelity needs it

- **Exact constants**, with units and meaning: "the suspension spring force is scaled by 0.35",
  "a ped turns at most 8 degrees per frame at 30 fps". Give the value with the precision the
  original uses (a single-precision float is written with enough digits to round-trip).
- **Exact logic**, as math or as numbered steps in prose: formulas, state machines, decision tables,
  the order of operations, edge cases, clamps, and the original's bugs (marked **(original bug)**:
  a faithful engine reproduces them).
- **Order of updates** inside a frame, where it changes results.
- **Numeric behaviour** that changes results: single-precision arithmetic, integer truncation,
  fixed-point formats, random number generator and how often it is called.
- **File formats**, byte for byte.
- Diagrams (Mermaid, or plain-text byte and bit layout diagrams), tables, worked examples with numbers.
- **Identifiers** the engine needs to find or bind data: file names, animation and bone names,
  model names, text keys, section keywords, surface names. They are interfaces, not game text,
  and are copied as they are (even when they are crude).
- **Numbers that are data in the files**: script command numbers, chunk IDs, type tags, key hashes.
  They are part of the file format, not addresses.
- **Dead code paths** of the original only when they explain data (for example a table that is
  never selected): one or two sentences, marked **(dead in the original)**. Unused features (for
  example mission packs) are named in *Open questions*, not described.
- **Files that ship with the game but the engine never reads**, when they are the only source of
  names or IDs an implementer needs: their layout, marked **(not read by the engine)**.
- **Data tables built into the exe** (hard-wired lists the engine cannot get from the asset files),
  read from the exe's data and checked against the files where possible. A short table goes in
  the page. A long one goes in an appendix after *Open questions*, or in a separate file next to
  the page (`<page>.data.md`, or `.tsv` for pure tables) that the page links.

### Not allowed

- Source code or pseudo-code that mirrors the code line by line: no C/C++, no Ghidra output, no
  "`if (x) { ... }`" blocks. Write what happens, in sentences, steps or equations.
- Addresses, mangled names, struct offsets of runtime classes, our decomp's function or field names.
  (Offsets inside **file formats** are allowed: they describe data, not code.)
- Text, art or audio from the game.

Test for a sentence: *does it describe what the game does, or how this source code is written?*
Only the first kind belongs here.

### Confidence marks

Each page states where its facts come from, with one mark per section (or per fact where it differs):

| Mark | Meaning |
|---|---|
| **[V]** verified | The behaviour is confirmed against the original: the function compiles byte-identical, or a verifier checked the described behaviour against the original's machine code (see *Verification*). |
| **[D]** draft | From a non-matching reconstruction or a decompiler draft, not yet verified. Probably right, not proven. |
| **[O]** observed | Measured in the running original game or in its files. |
| **[?]** open | Not known. Say what is missing. |

### Verification (writers' process, not exported)

Byte matching is not needed for the spec. Behaviour matching is. Many functions in the
reconstructed source do not match byte for byte yet; they can still be behaviourally right or wrong.

1. When a section depends on a function that does not match, the writer agent starts a verifier
   subagent (Sonnet is usually enough) for that function or group of functions.
2. The writer gives the verifier: the function's address, the reconstructed source, and the spec
   claims that depend on it (as a numbered list). Not the writer's conclusion.
3. The verifier compares the claims with the original's disassembly (`objdump`, Ghidra) and returns,
   for each claim: **confirmed**, **wrong** (with the correct behaviour), or **unclear**. It also
   reports behaviour of the original that the reconstruction misses: branches, constants, order of
   operations, float vs double, signed vs unsigned, original bugs.
4. The writer amends the spec. Confirmed claims become **[V]**; unclear ones stay **[D]** or become
   **[?]** with a note.
   A writer may check a **small** function itself (up to about 30 instructions, or a single
   constant or call site) in the disassembly instead of starting a verifier, and records it as
   "writer-read" in the provenance file. Anything larger goes to an independent verifier.
5. The writer records in the provenance file which functions were verified, when, and the result.
   A wrong reconstruction is reported (in the provenance file), not fixed by the writer.

A buffer overflow of the original (for example an over-long name) is described as
**(original behaviour: overflows)**, with the largest length that is safe. The implementer
rejects or truncates longer input and does not reproduce the memory corruption.

A field whose meaning is unknown keeps a neutral name (`field 3`, `byte at offset 12`, or the
logical slot number) and gets **[?]**. Do not guess a name.

Public standards (Direct3D 9 texture formats, DXT/S3TC, Ogg Vorbis, CRC-32, IEEE 754) are
cited by name and not re-described; describe only how the game uses them and where it departs
from them.

Library code without a reconstruction in `src/` (RenderWare, the C runtime) is verified the same
way: a verifier reads the original's disassembly. A confirmed claim is **[V]**.

Standard parsing rules may be named by reference: "numbers are read as C `sscanf` `%d`/`%f` read
them" is allowed, as it describes a public standard, not this source.

**Values left over in memory.** A value the original keeps from the previous line or record (a
field the parser does not reset) is deterministic: describe it exactly ("keeps the value of the
previous line") and the implementer reproduces it. A value read from memory that was never
written (uninitialised) is marked **[?]**, with what is known about it, until someone measures it
in the running game.

**Other evidence.** A fact taken from a comment inside a game file is **[O]** and says so. A fact
proven by running the same compiler's runtime library (not the exe) is **[D]** until checked in the
exe.

**Runtime flags** (entity, vehicle, ped flags) are named by their role on
[core/entities.md](core/entities.md) and the pages of their subsystem; other pages use those
names and link there. The floating-point precision mode the game runs in is described once, on
[core/math.md](core/math.md) ("x87 precision mode"); pages that depend on it link there.

**Section headings that other pages link to** (for example "x87 precision mode") are stable:
do not rename them; if one must change, update every link.

**Shared mechanisms have one owner page.** The common text-line reader and clean-up is described in
[formats/data-lists.md](formats/data-lists.md). Other pages link to it and describe only how
their reader differs.

A section whose parts have different confidence carries one mark per part, each with its scope:
"**[V]** (bit values) / **[D]** (summary of uses)".

A consequence **derived** from verified rules (by calculation or simulation, not measured in the
running game) keeps the rules' mark and says "derived, not measured" next to the result. It moves
to **[O]** once someone measures it.

An observed statistic (for example "99 % of links have flag X") is marked **[O]** and gives the
count it comes from ("in 17 412 of 17 588 links").

Runtime behaviour that sits next to a format (how loaded data is switched, streamed or patched at
run time) is described briefly on the format page, with a link to the later page that owns it.

Scripts that check facts against the asset files go in `docs/spec-provenance/scripts/<topic>/`
(not the scratchpad, which is not durable), and the provenance file cites them there.

Provenance (which functions a section comes from) goes in `docs/spec-provenance/<same path>.md`,
outside this folder. It is for writers and reviewers only and is not exported.

## Page structure

Each subsystem is one folder. Each page has these sections, in this order (omit the empty ones):

1. **Purpose**: one paragraph. What the part does for the game.
2. **Concepts**: the ideas and terms, for a reader who learns how engines work.
3. **Data**: what state exists, with types, ranges and units (a logical model, not a memory layout).
4. **Behaviour**: the exact logic. Steps, formulas, constants, timing.
5. **Interactions**: what the part reads from and writes to other parts. Link the pages.
6. **Fidelity notes**: what an implementer could easily get wrong, original bugs, precision traps.
7. **Open questions**.

## Contents

Phases follow dependency order. Each phase gives the implementer something that runs.

| Phase | Folder | Result for the implementer | Status |
|---|---|---|---|
| 1 | `formats/` | Load every asset file: a model and map viewer | done (draft review pending) |
| 2 | `core/`, `world/`, `streaming/` | Main loop, timing, input, entities, world sectors, streaming: fly through the city | done (draft review pending) |
| 3 | `physics/`, `vehicles/` | Collision, rigid bodies, handling, suspension, tyres: drive a car | started |
| 3 | `peds/`, `ai/`, `paths/` | Ped movement, tasks and events, traffic and pedestrians | started |
| 3 | `weapons/` | Firing, projectiles, explosions, fire, damage | started |
| 4 | `script/`, `game/` | Script VM and commands, missions, cutscenes, camera, HUD, menus, saves | – |
| 5 | `render/` | Renderer, lighting, time cycle, weather, water, effects | – |
| 5 | `audio/` | The audio engine (see below) | – |

### Phase 2 pages

- [core/startup.md](core/startup.md): start-up stages, game states, the collision cache.
- [core/frame.md](core/frame.md): the order of each frame.
- [core/timer.md](core/timer.md): time step, millisecond counters, frame limiter, game clock.
- [core/conventions.md](core/conventions.md): units, axes, heading, matrices, time-step scaling.
- [core/math.md](core/math.md): the game's maths helpers, the x87 precision mode.
- [core/random.md](core/random.md): random number sources and seeding.
- [core/hash.md](core/hash.md): name hashes.
- [core/pools.md](core/pools.md): object pools and handles.
- [core/entities.md](core/entities.md): entity types, flags, lifecycle, references.
- [core/model-info.md](core/model-info.md): model definitions and reference counts.
- [core/input.md](core/input.md) and [core/input-bindings.md](core/input-bindings.md): input devices, pad, default bindings, cheat hashes.
- [world/sectors.md](world/sectors.md), [world/world.md](world/world.md), [world/queries.md](world/queries.md), [world/zones.md](world/zones.md): the world.
- [streaming/streaming.md](streaming/streaming.md), [streaming/world-streaming.md](streaming/world-streaming.md): streaming.

### Audio

Audio is a large and important part of this game. It gets its own deep track, in this order:

1. `formats/audio-*`: SFX banks, stream packs, lookup tables, bank slots.
2. `audio/engine.md`: channels, voices, priorities, volume and distance model, Doppler, 3D placement.
3. `audio/entities/`: one page per audio entity type (vehicle engine, ped, weapon, weather, ambience,
   collision, scripted, frontend), with the exact parameters each sound is played with.
4. `audio/radio.md`: stations, track choice, DJ and advert sequencing, beat data, user tracks.
5. `audio/speech.md`: ped speech contexts, voice selection, cooldowns, police scanner sentence assembly.
6. `audio/music.md`: mission audio, cutscene audio, ambient music zones.

### Phase 1 pages

- [formats/img-archive.md](formats/img-archive.md): IMG archives (VER2).
- [formats/rw-stream.md](formats/rw-stream.md): the RenderWare chunk stream, plugin IDs.
- [formats/dff.md](formats/dff.md): models and every Rockstar model extension.
- [formats/txd.md](formats/txd.md): texture dictionaries, the PC native texture.
- [formats/data-lists.md](formats/data-lists.md): `DEFAULT.DAT` and `GTA.DAT`, the load order.
- [formats/ide.md](formats/ide.md): item definition files.
- [formats/ipl.md](formats/ipl.md): item placement files, text and binary.
- [formats/ifp.md](formats/ifp.md): animation packages.
- [formats/anim-config.md](formats/anim-config.md): animation groups, `ANIMGRP.DAT`, `CUTS.IMG`.
- [formats/scm.md](formats/scm.md): compiled scripts and instruction encoding.
- [formats/gxt.md](formats/gxt.md): text tables, character set, text tokens.
- [formats/path-nodes.md](formats/path-nodes.md): path-node areas and other path files.
- [formats/vehicle-recordings.md](formats/vehicle-recordings.md): vehicle recordings.
- [formats/audio-sfx.md](formats/audio-sfx.md): SFX banks and bank slots.
- [formats/audio-streams.md](formats/audio-streams.md): stream packs (music, radio, cutscene audio).
- [formats/audio-config.md](formats/audio-config.md): other audio files, event volumes.
- [formats/col.md](formats/col.md): collision files, and collision inside vehicle models.
- [formats/surface-data.md](formats/surface-data.md): surface types, adhesion, `surfinfo.dat`.
- [formats/handling.md](formats/handling.md): `handling.cfg`, every vehicle class.
- [formats/vehicle-config.md](formats/vehicle-config.md): colours, mods, car groups.
- [formats/ped-config.md](formats/ped-config.md): ped types, stats, groups, clothes, melee, decision makers.
- [formats/weapon-config.md](formats/weapon-config.md): `weapon.dat`.
- [formats/world-config.md](formats/world-config.md): time cycle, water, zones, objects, plants and other world files.
- [formats/config-misc.md](formats/config-misc.md): small files, and files the engine never reads.
