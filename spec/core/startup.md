# Start-up, main states, new game, load, shutdown

## Purpose

This page describes everything from process start to the first playable frame: the main-loop
states (start-up, intro movies, loading screens, front end, game initialisation, playing), what
each initialisation stage creates and which data files it reads, what "new game" and "load game"
do before the first frame, and how the game is shut down and restarted. Many systems read their
data once here and keep it for the whole session, and several of them depend on the order (for
example the object definitions must exist before the archives are indexed), so the order is part
of the behaviour.

## Concepts

- **Main state**: a number that tells the main loop what to do on its next idle pass (table
  below).
- **Platform events**: the main program talks to the game through a small set of events
  (initialise, start the graphics engine with the window, plugins, input handlers, select video
  mode, front-end frame, game frame, terminate, shut down). The game handles each event first; if
  it does not, a platform default runs.
- **Graphics engine**: the RenderWare engine (render pages, phase 5): initialised with the
  window, its plugins attached, a video mode selected, then started.
- **Loading screen step**: each named step of the game initialisation draws one loading-screen
  frame with a title and a caption (loading-screen page, phase 4).
- **Menu requests**: the front end requests "start a game" (new game or load) and, separately,
  "load a saved game" (menu page, phase 4).

## Data

### Main states **[V]**

| State | Name used here | What one idle pass does |
|---|---|---|
| 0 | Start-up | → 5 if the selected video mode is 32 bits deep, otherwise → 1. |
| 1 | Logo movie | Play `movies\Logo.mpg` (unless the app was deactivated during start-up), → 2. |
| 2 | Logo playing | Read input; → 3 on any key, pad button, mouse click, or if the app was deactivated. |
| 3 | Title movie | Stop the movie; play `movies\GTAtitlesGER.mpg` when the menu language setting is 7 or 12, otherwise `movies\GTAtitles.mpg`, → 4. |
| 4 | Title playing | As 2, → 5. |
| 5 | Engine data | Stop the movie, show the loading screen, load the engine data (below); on failure set the quit flag. → 6. |
| 6 | Enter front end | Ask the menu to open next frame, mark "front end before a game"; → 7; then show the loading screen for 200 frames and fade it out. |
| 7 | Front end | Run one front-end frame (unless the window is minimised). Stay while the menu is shown and no load is requested; otherwise → 8, and with a load request go on to 8 at once. |
| 8 | Game initialisation | Start the loading tune, initialise the game (below), → 9, clear the "front end before a game" mark, audio post-loading set-up. |
| 9 | Playing | Run one game frame when the frame gate allows it ([frame.md](frame.md)). |

The movie states 1–4 run only with a video mode that is not 32 bits deep. The engine selects an
800 × 600 × 32 mode by default, so the movies are normally skipped. **[O]** (the trace of the
original shows no movie step at start-up.)

### Settings read at start-up **[V]**

| File (folder) | When | Content |
|---|---|---|
| `gta_sa.set` (user files folder) | before the first state step | The menu settings and the control bindings (settings page, phase 4). If the bindings block is invalid, the default bindings are used. |
| `models\coll\peds.col` (game folder) | graphics start-up | Version check (below). |
| `gta3.ini` (game folder) | game initialisation | Two lines, each read as one float (`%f`) and clamped to [0.5, 3.0] **[?]** what they control; absent in the game folder **[O]**. |
| `stream.ini` (game folder) | game initialisation | Keyword lines (below). |

**`stream.ini`** **[V]**: lines starting with `#` and empty lines are skipped; each other line is
split at spaces, commas and tabs into a key and a value; keys compare case-insensitively:

| Key | Effect |
|---|---|
| `memory` | streaming memory limit = value × 1024 bytes, unless `devkit_memory` was seen before |
| `devkit_memory` | streaming memory limit = value × 1024; later `memory` lines are ignored |
| `vehicles` | the desired number of streamed vehicle models |
| `dontbuildpaths` | (no value) a path-building flag |
| `pe_lightchangerate`, `pe_lightingbasecap`, `pe_lightingbasemult` | float values of the ped lighting |
| `pe_leftx`, `pe_rightx`, `pe_topy`, `pe_bottomy` | integer post-effect values |
| `pe_bRadiosity` | radiosity post effect on (value ≠ 0) |
| `def_brightness_pal` | the menu's default brightness |

The game's file sets `memory 13500`, `devkit_memory 13500`, `vehicles 12`, the five `pe_` values
and `dontbuildpaths` **[O]**. Users of the values: streaming, render and menu pages.

**Version check** **[V]**: the engine opens `models\coll\peds.col`, and starting at byte offset
100 reads one byte every 100 bytes, adding 0xE9 to each (mod 256), until a byte becomes 0 or 128
bytes are read. The result must start with `grandtheftauto3`; the rest (up to 64 characters) is
kept as the version string. Otherwise the loading screen shows "Invalid version" and the engine
hangs forever.

## Behaviour

### Before the main loop **[V]**

1. Global objects get their initial values (static initialisation; each system's page gives the
   values it relies on).
2. Ask the system for an instant foreground lock time-out. If another copy of the game is
   running (a named semaphore with the window class name exists), its window is brought to the
   foreground and this copy exits.
3. **Initialise event**: the working folder is remembered; the file streaming channels are set up
   (5 channels; the archives' sector size picks buffered or unbuffered reads, probed on
   `MODELS\GTA3.IMG`); both pads are cleared; the platform defaults are set: window title
   "GTA: San Andreas", 640 × 480, frame-limit rate **30**, quit flag 0.
4. Register the window class; parse the command line (split at unquoted characters ≤ space,
   quotes removed); each argument after the program name goes to the command-line handler (the
   only option is `-vms`, which clears one platform flag **[?]**).
5. Create the window. Set the default control bindings (pad, keyboard, mouse). Create the
   DirectInput devices (mouse, up to two joysticks; XInput pads are read when present).
6. **Start the graphics engine** with the window: engine initialise, attach plugins, install the
   input handlers, open, select the video device and mode (the saved mode if valid; otherwise the
   first mode of 800 × 600 × 32 full screen; if there is none, the message "Cannot find
   800x600x32 video mode" and failure), start, enable mip-mapping. Then the game's start-up with
   the engine (next section). On failure the window is destroyed and the program exits.
7. Set the window style to pop-up (always with a single graphics subsystem; with several, only
   when the chosen mode is full screen), pass the arguments to the handler again, size the camera to the
   screen, turn off the screen saver, low-power and power-off timers and the sticky-keys hot key
   (the old settings are restored at exit), show the window.
8. Read `gta_sa.set` from the user files folder.

### The game's start-up with the graphics engine **[V]**

1. Version check (above).
2. Graphics resource pools; the texture dictionary pool (**5000** slots); the transparent render
   lists.
3. The main camera: frame buffer and depth buffer of the screen size, far clip **2000**, near
   clip **0.9**, view window **0.7**, aspect 4:3. The camera is attached to the main camera
   object (camera page, phase 4).
4. The world container with bounds ±10000 on every axis; the scene lights are added (render
   page).
5. Fonts, the HUD textures (`MODELS\HUD.TXD`), the skin dictionary, the post-effect rasters,
   two scratch matrices, and a device-restore callback (on a lost device the mirrors and real-time
   shadows are flagged for re-creation).

### Main loop **[V]**

Each pass of the outer loop enables the frame gate, centres the mouse cursor, resets the gamma control and reads the device capabilities (gamma
support; one vertex declaration type is masked out of the capabilities). The inner loop then
repeats while the quit flag is clear and the menu has not requested to start a game:

1. If a window message is waiting: handle it (a quit message ends the inner loop).
2. Else, if the window is active: one step of the current main state (table above).
3. Else: sleep 100 ms.

When the inner loop ends, the frame gate is disabled and the menu releases its textures. If no
start was requested, the program shuts down (below). Otherwise:

1. Reset all cheats (and the weather they force; time scale 1.0); stop the timer
   ([timer.md](timer.md)).
2. If a **load** was requested: shut down for restart, initialise when restarting (both below),
   clear the load request.
3. Else, if this is the **first** start of a game in this session (the start came from the
   front end in state 7): stop the timer again and set the state to **8** (or to 6 when a further
   menu flag equals 1 **[?]**). The game itself is initialised by state 8.
4. Else (a new game while playing): reset cheats again, shut down for restart, stop the timer,
   initialise when restarting.
5. Clear the start request and the further menu flag. Back to the outer loop.

### Stage A: engine data (state 5) **[V]**

After the loading screen is loaded and faded in (50 frames):

1. Load the text table for the selected language ([../formats/gxt.md](../formats/gxt.md)).
2. Initialise three custom render pipelines (vehicles, an always-successful one, buildings); if
   one fails the game quits.
3. Initialise the timer ([timer.md](timer.md)).
4. Build the temporary collision models (unit spheres and boxes of radius 2 used before real
   collision is loaded).
5. Read `DATA\HANDLING.CFG` ([../formats/handling.md](../formats/handling.md)); then five handling
   constants are set: 0.1, 0.9, 1.0, 0.8, 0.98 **[?]** (their meaning belongs to the vehicle
   pages).
6. Surface information ([../formats/surface-data.md](../formats/surface-data.md)).
7. Ped stats: 43 entries with defaults (flee distance 20, heading change rate 15, fear, temper,
   lawfulness and sexiness 50, attack strength and defend weakness 1.0), then
   `DATA\PEDSTATS.DAT`; then the default decision makers (`RANDOM.ped`, `m_norm.ped`,
   `m_plyr.ped`, `RANDOM.grp`, `MISSION.grp`, then `GangMbr.ped`, `Cop.ped`, `R_Norm.ped`,
   `R_Tough.ped`, `R_Weak.ped`, `Fireman.ped`, `m_empty.ped`, `Indoors.ped`, `RANDOM.grp`,
   `RANDOM2.grp`) ([../formats/ped-config.md](../formats/ped-config.md)).
8. `DATA\TIMECYC.DAT`, then `DATA\POPCYCLE.DAT` ([../formats/world-config.md](../formats/world-config.md)).
9. Vehicle recording slots cleared.
10. Audio engine initialise; breakable-object manager; bone pool; inverse kinematics manager.
    A failure of the first three ends the stage early. The stage's result is ignored by the main
    loop (and is inverted: it reports failure on success **(original bug)**, without effect).

### Stage B: game initialisation (state 8 and the first start) **[V]**

The steps, in order, with the loading-screen caption of each part (title "Loading the Game"):

1. Sine and cosine tables (256 entries); remember the level list name (`DATA\GTA.DAT`).
2. **Pools** ([pools.md](pools.md)); matrix links (**900**); `gta3.ini`.
3. Graphics resource reuse off; current area 0 (outside).
4. Texture dictionaries: an empty `generic` (made current) and `particle` from
   `MODELS\PARTICLE.TXD` ([../formats/txd.md](../formats/txd.md)).
5. Game logic, gang wars, conversations reset; collision quad-tree pool (**400** nodes).
6. Plants: `DATA\PLANTS.DAT`, the grass textures and models; licence plates. If either fails the
   initialisation fails.
7. Entity references (**3000**), crimes, effect counters, weather, cover points, cull zones,
   occluders, collision planes, birds, entry/exits (quad tree over ±3000 m, 4 levels, pool of
   400), unique stunt jumps (pool of 256), zones ([../world/zones.md](../world/zones.md)), wanted
   and on-screen timers, message queues and previous briefs, scripted playback state, restart
   points, world variables.
8. Animations: counters reset, the animation cache (50 entries), `DATA\ANIMGRP.DAT`
   ([../formats/anim-config.md](../formats/anim-config.md)), the animation block `ped`
   registered; cutscene state reset; car counts; special ids reset.
9. **Model definitions** cleared (all 20000 slots), then 8 generic atomic models
   ([model-info.md](model-info.md)); pickups; car generators; garages; audio zones.
10. Archives: the archive list cleared, `MODELS\GTA3.IMG` and `MODELS\GTA_INT.IMG` added
    ([../formats/img-archive.md](../formats/img-archive.md)); `stream.ini`.
11. Path-finding state; `DATA\melee.dat`; cheats reset; the effects system (`models\effects.fxp`).
12. Buffers of the collision cache (see *Collision cache (CINFO.BIN)*; inactive).
13. **`DATA\DEFAULT.DAT`, then `DATA\GTA.DAT`**: object definitions, archives, placements and
    the late set-up (streaming and collision start-up) as on
    [../formats/data-lists.md](../formats/data-lists.md). Then the collision cache is ended: its
    buffers are freed (it is never written: next section).
14. "Add Particles" (empty in this version); link entry/exits by name.
15. "Setup paths": path finding; both player records cleared; the player's skin texture.
16. "Setup water": clothes (`MODELS\PLAYER.IMG`, clothes rules); water levels; field of view
    **120**; a draw distance value **500** **[?]**; licence plate textures (failure ends the
    initialisation).
17. "Setup streaming": request two sets of special models and load them; "Load animations":
    the animation files; "Setup streaming": more required models, loaded.
18. "Ped Init": ped relationships, interior animation offsets.
19. "Setup game variables": radar and its textures; then (captions unchanged) weapon data
    (`DATA\WEAPON.DAT`, [../formats/weapon-config.md](../formats/weapon-config.md)) and weapon
    effects, road blocks, population, player index 0, coronas, shadows, weapon effects, skid
    marks, lights, garages.
20. "Load scripts": the script system and the main script
    ([../formats/scm.md](../formats/scm.md)); gang weapons.
21. "Setup game variables": **game clock initialise (1000 ms per minute)**
    ([timer.md](timer.md)); helicopter search lights; object groups; kill-frenzy state; grid
    references; statistics; clouds; checkpoints; effect chains; script sounds; script markers;
    two event lists; credits off; replay state; shop prices.
22. Stencil shadow objects.
23. "Start script": the main script thread is started at the start of the script space and all
    scripts run once (the main script's first instructions run now, before any frame).
24. One full camera update.
25. "Load scene": both pads cleared, graphics resource reuse on; "Procedural Interiors":
    procedural interiors, procedural objects, water creatures, real-time shadows.
26. Audio engine restart. If a load is requested, the menu's start request is set so that the
    main loop runs the load path at once.

Then state 9: the game frames start. The first frames run with the screen faded out until the
script fades in ([frame.md](frame.md)).

### Collision cache (CINFO.BIN)

**Status in this version [V]: dead in the original.** The engine contains a cache of the
collision start-up work, file `MODELS\CINFO.BIN`, but the cache is never active: its mode starts
at "off" and no code ever sets it to "building" or "reading". Therefore:

- the file is **never read** (no code opens it for reading);
- the file is **never written** (the only writer runs only in "building" mode);
- every "is the cache being read?" test of the collision store, the placement (IPL) store and the
  IPL loader is false, so the engine **always** builds the collision information from the COL
  files and computes the collision and placement bounds itself
  ([../formats/col.md](../formats/col.md), [../formats/ipl.md](../formats/ipl.md),
  [../streaming/streaming.md](../streaming/streaming.md)).

An implementer can ignore the file. What the code would do, for reference only:

- **Mode** (off / building / reading). Off is the only value that occurs.
- **When**: buffers are allocated just before `DEFAULT.DAT` and `GTA.DAT` are read (stage B,
  step 12); while the lists load, "building" mode would record each collision model's bounds,
  each collision file's and IPL file's bounds and some per-placement LOD decisions, and "reading"
  mode would take them from the buffers instead of loading COL files; after both lists the cache
  is ended (step 13): in "building" mode the file is written, and in every mode the buffers are
  freed and the mode is set to off.
- **Layout** (as the writer would produce it; little-endian) **[V]** for the order and sizes, **[D]**
  for the meaning of the record fields:

  | Part | Size | Content |
  |---|---|---|
  | 1 | 4 | *N*: number of collision model records |
  | 2 | *N* × 48 | per record: box minimum (3 floats), box maximum (3 floats), bounding sphere centre (3 floats) and radius (float), model id (int32), collision file slot (byte), a collision flag (byte, bit 0), 2 bytes padding |
  | 3 | 4 | *F*: number of IPL files seen |
  | 4 | *F* × 4 | per IPL file: the running count of part-8 records at the end of that file (int32) |
  | 5 | 13312 | 256 IPL-file bounds records of 52 bytes; each starts with a rectangle of 4 floats (an empty rectangle is ±1000000); the other 36 bytes **[?]** |
  | 6 | 4 | *C*: number of collision-file bounds records |
  | 7 | *C* × 24 | rectangle (4 floats), first and last model id (2 × int16), procedural flag (byte), interior flag (byte), 2 bytes padding |
  | 8 | 4 | *R*: number of placement records |
  | 9 | *R* × 20 | entity index in its IPL file, index of its LOD entity, model id, LOD model id, action bits (int32 each): bit 0 flag the LOD entity, bit 1 give the LOD model this model's collision, bit 2 draw distance 400 for the model, bit 3 a model flag |

  The format has no header, version or checksum.

### New game while playing and loading a save **[V]**

**Shut down for restart** (before a new game or a load):

1. Graphics resource reuse off; scripts, pickups and similar per-game state released; both player
   records cleared; a 100-byte table cleared; building swaps undone; script objects restored;
   procedural interiors, procedural objects and water creatures exit; world cleared for a new
   game ([../world/world.md](../world/world.md)); timer suspension disabled; game logic state
   left; streamed models removed; radar; menu textures; effect entries; conversations; decision
   makers; checkpoints; fires; effects; breakable objects; bones; inverse kinematics; real-time
   shadows; entry/exits of the level; and more per-game state.

**Re-initialise the game objects** (part of initialise when restarting):

1. Camera reset (twice, the second time with the graphics camera); game logic; gang wars; wanted
   limits; skid marks cleared; weather; cover points; wanted and on-screen timers; message
   queues; restart points; scripted post effects off; HUD on; radar; car counts; path-finding
   switches; `DATA\TIMECYC.DAT` and `DATA\POPCYCLE.DAT` read **again**; field of view 120;
   draw value 500; current area 0; ped relationships; weapon data **again**; population; player
   records cleared; player index 0; lights; scripts reset; script menus; gang weapons; **timer
   initialise**; **game clock initialise (1000)**; car generators; helicopter search lights;
   object groups; kill frenzy; statistics; garages; road blocks; a streaming flag cleared;
   checkpoints; effect chains; script sounds; default decision makers removed; scripted playback;
   fires; procedural interiors, procedural objects, water creatures and real-time shadows
   initialised; ped model slots released; audio statistics reset.
2. **Only for a new game**: car generators (empty step), the main script started and all scripts
   run once, one camera update, the trains initialised.
3. Both pads cleared.

**Initialise when restarting**:

1. Timer initialise. A flag cleared.
2. For a load: the message "FELD_WR" (text key) is shown.
3. Re-initialise the game objects (above). Time-cycle state, weapon effects and plane state reset.
4. For a load: clear the load request, then **load the save** (save page, phase 4). On success
   the trains are initialised. On failure: 50 times pump the window messages and show "FES_LOC"
   (the save has another version) or "FED_LFL" (the load failed); then the mission-pack number is
   cleared, the camera restored, **shut down for restart**, stop the timer, timer initialise,
   re-initialise the game objects as a new game (the main script starts), a flag cleared, and the
   collision around the camera loaded.
5. Timer update (this discards the loading time only up to the usual limits:
   [timer.md](timer.md)).
6. Audio: effects reset, restart, then the menu's music and effects volumes, bass enhance, radio
   auto-retune and the radio station.
7. Graphics resource reuse on.

The first start from the front end does not use this path: state 8 initialises the game, and a
load requested in the front end is then handled by the load path above.

### Player death and arrest

The restart of the player after being wasted or busted (passing time, respawn at a hospital or
police station) is part of the game logic (game page, phase 4). It moves the clock with
"passing time" ([timer.md](timer.md)).

### Shutdown **[V]**

When the main loop ends (quit flag, quit message, or the menu's exit):

1. If the game was playing (state 9): **game shutdown**: breakable objects, procedural interiors
   and objects, water creatures; graphics resource reuse off; every per-game system released
   (vehicle recordings, plants, building pipelines, scripts, pickups, trains, birds, garages
   audio, effects, players' peds removed from the world and deleted, entry/exits, bones, IK,
   real-time shadows, model definitions, animations, cutscene animations, streaming, texture
   dictionaries, collision, water, clouds, shadows, coronas, skid marks, weapon effects, time
   cycle, groups, events, pools, licence plates, the `generic` and `particle` dictionaries,
   attractors, script textures; the stream channels synchronised).
2. Audio engine shutdown; the video mode names freed.
3. **Terminate event**: the graphics objects of the game (matrices, sprites, fonts, the player
   textures, the world and its lights, camera, resource pools) are destroyed; the saved gamma is
   restored; the graphics engine is stopped, closed and terminated.
4. The window is destroyed. **Shutdown event**: path data, shared collision, the texture
   dictionary pool, ped stats and the text are freed; the stream channels closed.
5. The system settings changed at start-up are restored; exit with the quit message's code.

### Window activation **[V]**

- Losing activation pauses all sounds and stops the frames (the main loop sleeps). Getting it
  back resumes the sounds and hides the cursor; both pads are cleared in both cases.
- Getting the focus asks the menu to open next frame, unless the menu is already shown or the
  game is still before its first start.
- Because the timer is not stopped while inactive, the first frame after reactivation measures
  the whole time away, limited to +300 game ms and *t* = 3.0 ([timer.md](timer.md)), before the
  menu opens and pauses the game.

## Interactions

- [frame.md](frame.md): what runs in the playing and front-end states.
- [timer.md](timer.md): timer and clock initialise, stop and update.
- [pools.md](pools.md), [entities.md](entities.md), [model-info.md](model-info.md), [../world/world.md](../world/world.md),
  [../world/zones.md](../world/zones.md), [../streaming/streaming.md](../streaming/streaming.md):
  systems created here.
- [../formats/data-lists.md](../formats/data-lists.md) and the other format pages: the files read.
- [input.md](input.md): pads and bindings set up here.
- Menu, save, loading screen, script and render pages (phases 4 and 5).

## Fidelity notes

- `TIMECYC.DAT`, `POPCYCLE.DAT` and `WEAPON.DAT` are read again at every new game or load; edits
  between games take effect.
- The main script runs once inside the initialisation (before any frame), and once more inside
  every restart of a new game.
- The game clock is reset to 12:00, day 1 of month 1, weekday 4 at every new game; a load then
  overwrites it.
- A failed load falls back to a new game, not to the menu.
- With a non-32-bit video mode the two intro movies play and can be skipped with any input.

## Open questions

- The meaning of the two `gta3.ini` values and of the "further menu flag" that sends the first
  start to state 6 instead of 8.
- The five handling constants set after `HANDLING.CFG`, and the value 500 set with the field of
  view.
- The `-vms` command-line option.
