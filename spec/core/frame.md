# The frame: update and render order

## Purpose

This page gives the order in which the engine runs every system in one frame of play, and what
runs instead while the menu is open, while the game is paused, during a loading screen and during
a cutscene. The order matters: each system reads the state the earlier systems left in the same
frame (the clock before the weather, scripts before the world update, the world update before the
camera), and an engine that changes it gets different results. The page also describes the frame
pacing (frame limiter and minimum frame length), which sets the time step every system uses.

## Concepts

- **Main loop**: the outer loop of the program. It handles window messages and, when there are
  none, runs one step of the current main state ([startup.md](startup.md)). In the playing state
  that step is one **game frame**; in the front-end state it is one **front-end frame**.
- **Game frame**: frame pacing, timer update, the **game step** (all simulation), then rendering.
- **Game step**: the simulation part: input, streaming, menu, then (unless paused) every world
  system in a fixed order.
- **Paused**: the user pause (pause menu open) or the code pause (a modal wait) is set
  ([timer.md](timer.md)).
- **Cutscene flags**: two flags of the cutscene system: *cutscene loading/processing* (set when a
  cutscene starts to load) and *cutscene running* (set when it starts to play). Cutscene page,
  phase 4.
- **Replay playback**: a replay of the last seconds of play is being shown (replay page, phase 4).

## Data

The frame keeps only two values of its own **[V]**:

| Item | Value | Meaning |
|---|---|---|
| Minimum frame length | **10** ms (a constant in the data of the executable; nothing writes it) | Busy-wait limit at the start of the game frame. |
| Last frame mark | unsigned 32-bit ms | The "elapsed since the last timer update" value read when the previous game frame started. |
| Frame-limit rate | **30** (frames per second; set once at start-up, never changed) | Used by the main loop when the frame limiter is on. |

## Behaviour

### Frame pacing **[V]**

"Elapsed" below is the elapsed-milliseconds readout of the timer: the whole milliseconds since the
last timer update, an unsigned 32-bit value ([timer.md](timer.md)).

**Main-loop gate (playing state).** When no window message is waiting and the window is active,
the main loop starts a game frame if the frame event is enabled (it is, from the first
playing-state step on) and

- the frame limiter is **off** (menu option), and no replay is playing back, and the audio engine
  reports no beat data (the rhythm mini-games), **or**
- elapsed (here computed in floating point: counter ticks ÷ ticks per ms, as float) is **greater
  than** 1000 ÷ 30 = 33.33 ms.

So with the limiter on, during replays and in the rhythm mini-games a frame starts only after
more than 33.33 ms since the previous timer update. While the window is inactive the main loop
sleeps 100 ms per pass and runs no frame.

**Busy wait at the start of the game frame.** Then, inside the game frame:

1. Repeat reading elapsed while (elapsed − last frame mark) < 10, the subtraction and the
   comparison in **unsigned** 32-bit.
2. Last frame mark = elapsed (read again).

Because elapsed is measured from the **previous timer update** (which runs right after this wait,
every frame) and the mark is the previous frame's elapsed value, this is not a plain "at least
10 ms per frame" rule. With a steady frame length *e* (in whole ms):

- frame *k* has *e* ≥ mark → it waits until elapsed = mark + 10, and the mark becomes mark + 10;
- frame *k* + 1 then has *e* < mark → the unsigned difference wraps to a huge number → no wait,
  and the mark becomes *e* again.

So every second frame is stretched by up to 10 ms. Derived from these rules (not measured): with
the limiter on and a fast machine the frames alternate about 33.3 ms and 43 ms (about 26 fps,
not 30); without the limiter a frame that takes 20 ms alternates with 30 ms (40 fps); a game
frame never repeats faster than about 10 ms (≤ 100 fps). A faithful engine keeps both rules
exactly, because the time step and every frame-counted cadence depend on them. A simulation:
see the provenance file.

### The game frame **[V]**

Runs once per main-loop step in the playing state (and once per window resize message while
playing). In order:

1. Frame pacing busy wait (above).
2. **Timer update** ([timer.md](timer.md)): new time step, game ms, frame counter + 1.
3. Per-frame reset of the 2D sprite state, then of the text-drawing state.
4. The count of point lights for this frame = 0.
5. **The game step** (next section).
6. Audio engine service (audio pages).
7. Scene lights from the time cycle (ambient and directional colours; render page, phase 5).
8. Rendering, unless the frame was started without the render flag (never in practice):
   - If neither "start a game / load a game" request of the menu is pending:
     - If the menu is not shown and the screen fade is not complete (fade status ≠ 2): **the
       world render** (below), then the **2D pass**.
     - Otherwise (menu shown, or screen completely faded out): a cleared frame is begun (view
       window from the field of view, cleared, begin drawing). If it cannot begin, the frame ends
       here.
   - If the menu is shown: the front end is drawn.
   - The final overlays: render state reset, the screen fade rectangle (and its timed fades),
     a front-end overlay pass, the on-screen text queue (not the big texts), the text drawing;
     the credits are drawn (when credits are on and the menu is hidden) once, and a second time if
     the credits are still on afterwards.
   - If no start/load request is pending: end drawing and present the frame.

### The game step **[V]**

Order of one game step. Lines marked *always* run also when paused.

1. *always* Read the pads, keyboard and mouse ([input.md](input.md)).
2. *always* Load monitor: begin the frame's counters.
3. *always* **Streaming update**, timed in whole ms as *dt* ([../streaming/world-streaming.md](../streaming/world-streaming.md),
   [../streaming/streaming.md](../streaming/streaming.md)).
4. *always* If a cutscene is active (cutscene state ≠ 0): the cutscene update (phase 4).
5. **Menu processing**, only when the cutscene-loading flag is clear and the code pause is clear
   (it runs before the user-pause test, so the menu can open and close itself).
6. *always* Zones: every 5000 game ms while outside interiors, the player's level and visited map
   squares ([../world/zones.md](../world/zones.md)).
7. *always* Cover points and nearby-entity bookkeeping for ped attacks (dropping stale records,
   refreshing on frame-counter phases) (ped AI pages, phase 3).
8. *always* Audio zones at the camera position (audio pages).
9. *always* The count of water-spray records of this frame = 0.

If the user pause or the code pause is set, the step jumps to step 61. Otherwise:

10. Sprite and text per-frame resets (as in the game frame; a second time).
11. **Cheats**: keyboard cheat input (cheats page, phase 4).
12. **Game clock** update ([timer.md](timer.md)).
13. **Weather** update (render/weather page, phase 5).
14. **Scripts**: all running script threads ([../formats/scm.md](../formats/scm.md); script pages,
    phase 4).
15. (an empty step in this version)
16. Path-node streaming: load and release path areas around the player
    ([../formats/path-nodes.md](../formats/path-nodes.md); paths page, phase 3).
17. (empty)
18. Police helicopters: spawn and dismiss by wanted level.
19. Kill-frenzy (rampage) state and timer.
20. Skid marks.
21. Falling glass panes.
22. A wanted-level flag (set when the wanted state is not a plain level 3–6).
23. Fire-grid cells cool down (one cell per frame, by frame counter).
24. One eighth of a list of effect entries (by frame counter & 7).
25. **Fire manager**.
26. **Ped population**: if *dt* < 4 ms, with generation on, and *dt* is replaced by the duration
    of this call in whole ms; otherwise with generation off and *dt* unchanged.
27. Weapons: weapon effect records, explosions, projectiles, bullets.
28. Car generators, only when no cutscene is running.
29. (empty, skipped during replay playback)
30. Cloud drift with the wind.
31. Escalators and object groups.
32. Water cannons.
33. The pause-map zone name, the on-screen timers and counters, one more on-screen display
    process.
34. **Replay** recording or playback (phase 4).
35. **World update**: events, animation, control, collision of every moving entity
    ([../world/world.md](../world/world.md), *The per-frame update*).
36. Load monitor: end the frame (once a second, averages and the load level).
37. The following block always runs (its guard flag is never set: [timer.md](timer.md)):
    1. Pickups.
    2. The two kept-car slots expire after 3 minutes (every 64 frames).
    3. Garages.
    4. Entry/exits (interior doors).
    5. Unique stunt jumps.
    6. Birds.
    7. Moving markers and checkpoints.
    8. Chains of effects records.
38. Post-effect state (rain flag; the camera raster made once).
39. **Time cycle** colours at the camera position (phase 5).
40. Ped population zone and time tables (weekend flag, hour, the zone under the player below
    950 m height).
41. Interesting-events scan for peds (only when its enable bit is set).
42. **Camera**: if no replay is playing back, the full camera update; otherwise only the screen
    fade is processed (camera page, phase 4).
43. Cull-zone attributes at the camera and at the player (every 8 frames, on phases 2 and 6).
44. **Game logic** (wasted, busted, two-player rules, restart) and **gang wars**, not during
    replay playback (phase 4).
45. Conversations records.
46. Ped-to-player conversations.
47. (empty)
48. Sun coronas and the sun's screen position.
49. Coronas.
50. Permanent shadows.
51. Plant (grass) manager at the camera position.
52. Building render pipeline: day/night balance.
53. Stencil-shadow light direction: the vector (2·*a*, 2·*b*, −1.5), normalised, where *a* and *b*
    are the sun direction values of the current time-cycle entry (single precision, multiplied
    in double).
54. Stencil shadows for this frame at the camera position.
55. If no replay is playing back: random car generation (only if *dt* < 4 ms, with *dt* from
    step 26), road blocks, removal of distant cars, removal of a car when the vehicle pool is
    nearly full.
56. **Effects system** update with *t* ÷ 50 seconds (the division in double, rounded to float).
57. Breakable objects (pieces) with *t*.
58. Procedural interiors manager.
59. (an empty step of the procedural objects in this version)
60. Water creatures with *t* ÷ 50 seconds.

61. *always* **Water** update (visible water blocks, wave values).

Consequences:

- *dt* is real time, not game time: on a slow machine (or a frame with heavy streaming) peds
  and random cars are generated less often.
- Pickups, garages, entry/exits, markers, game logic and the camera run **after** the world update
  in the same frame; the scripts run **before** it.

### The world render **[V]**

Only an outline is given here; each pass belongs to the render pages (phase 5).

1. Screen centre set for the mouse.
2. Build the render lists from the camera (visibility, model requests, LOD).
3. Pre-render step of every visible entity.
4. Every moving ped's intelligence "after pre-render" step.
5. Real-time shadows update; mirror render into its raster.
6. Begin the 3D frame (clear; the sky colours are passed but unused; during a lightning flash the
   current sky-bottom colour becomes white first). If it cannot begin, the frame ends.
7. Default render states; far clip plane and fog start from the time cycle.
8. Draw the mirror raster.
9. **Scene**: world lights; then the sky and the plane trails (unless mirrors are on); opaque
   entities, corona reflections, more entities, breakable objects (first pass), more entities;
   the water here when the camera is **not** under water; transparent entities; then, unless a
   mirror is being rendered, static shadows with the near clip plane pulled in to
   near + (far − near) × *k* × (1 − 0.75 × *s*), *k* = 2.0 × 5.9604645e-8 (single precision),
   *s* = max(−(camera front z), 0); breakable objects (second pass); grass; then (unless mirrors
   are on) cloud bottoms, rain streaks and the sun reflection; the water here when the camera is
   under water; stencil shadows.
10. Peds' weapons; then the effects after the scene: birds, skid marks, effect chains, glass,
    plane trails, sorted transparent entities, coronas, the effects system, water cannons, water
    fog, low fog, volumetric clouds, search lights (only when there are any), weapon effects,
    the aimed-at-ped marker (not in replays), markers, a pickup pass, the fog effect, entity
    corona pass, post effects.
11. Motion blur: if the camera's blur type is 0 or 2 and the screen reduction is above 0 (the
    cinematic borders are moving in), the blur alpha is set to 150; then motion blur is rendered.
12. **2D pass**: replay text, pickup texts, cinematic borders (if on and not widescreen), black
    scope bars (two weapon types in six aiming camera modes), the radio station name, the HUD,
    screen effects, the on-screen timers, the big texts, the rampage messages, garage messages,
    text drawing.

### While the menu is open **[V]**

- **Before a game is loaded** (front-end state): the main loop runs the **front-end frame** instead
  of the game frame: timer update, sprite and text resets, input, then menu processing; if the
  menu asked to quit the frame ends; audio service; a cleared frame; the front end; the debug
  overlay, the fade rectangle, the front-end overlays, the on-screen texts, the credits; present.
  No game step runs. There is no frame pacing in this state (no gate, no busy wait).
- **During play** (pause menu): the game frame runs as usual, so the timer still updates (with
  zero game time: [timer.md](timer.md)), input, streaming, the cutscene update and the menu run,
  steps 1–9 and 61 of the game step run, and the paused systems do not. The world is not
  rendered: a cleared frame with the front end on it is drawn.
- Opening the pause menu sets the user pause; closing it clears the user pause and runs a timer
  update at once (menu page, phase 4).

### While paused by code **[V]**

The code pause is set while the engine waits in a modal loop for the audio disc after it was
removed. That loop draws its own message screen and pumps window messages; no game frame runs.
If a game frame runs with the code pause set, the menu is not processed and the paused systems
are skipped.

### During loading screens **[V]**

Loading (start-up, a new game, a loaded save) runs **inside one main-loop step**, without game
frames and without timer updates. Each loading step draws one loading-screen frame directly
(phase 4 loading screen page). Window messages are not handled during this time, except where a
loading step itself pumps them (the failed-load message loop, [startup.md](startup.md)). The
first game frames after a load run with the screen faded out (fade status 2), so the world is
simulated but not drawn until the script fades in. **[O]** in the trace of the original:
the game steps start about 3 s before the first world render.

### During cutscenes **[V]**

- The cutscene update runs every frame, before the pause test (step 4).
- While the cutscene is loading or processing, the menu is not processed (step 5), and the
  entry/exits do nothing.
- While a cutscene is running, the car generators do not run (step 28) and the random car
  generation marks itself as blocked; the world update moves only the cutscene objects when both
  cutscene flags are set ([../world/world.md](../world/world.md), step 6 of its update).
- The cutscene object animations use the normal time step.

### Frame skipping and catch-up **[V]**

There is none. Each game frame runs exactly one timer update and one game step. A slow frame gives
a larger *t* (at most 3.0) and at most 300 game ms. Frame-counter cadences ("every 8th frame",
"1/32 of the pickups per frame") are counted in frames, so their real-time rate follows the frame
rate.

## Interactions

- [timer.md](timer.md): the timer update and the elapsed-ms readout used here.
- [startup.md](startup.md): the main states and when the game frame starts running.
- [input.md](input.md): the input update at step 1.
- [../streaming/streaming.md](../streaming/streaming.md), [../streaming/world-streaming.md](../streaming/world-streaming.md): step 3.
- [../world/world.md](../world/world.md): step 35; [../world/zones.md](../world/zones.md): step 6.
- Every system named above: their pages (phases 3–5).

## Fidelity notes

- The busy-wait rule and the limiter gate together produce an alternating frame length (about
  26 fps with the limiter on), not a steady 30 fps. An engine that "limits to 30 fps" plays
  faster in game time and changes every frame-counted cadence.
- The menu is processed before the pause test, the clock after the cheats and before the weather,
  the scripts before the world update, the camera after the world update and before rendering.
- Population and random-car generation are skipped when the streaming update (or the population
  update itself) took 4 ms or more in real time. Fast machines generate more often than slow ones.
- The water update and the menu run even when paused; most other systems do not.
- The credits can be drawn twice in one frame.
- The first frames after any load run unseen behind a full fade.

## Open questions

- The exact roles of several small per-frame steps (7, 22, 24, 33, 41, 45) belong to their
  system pages; this page names them only by behaviour.
- The loading-screen frame (how often it redraws, the screen changes every 5.5 or 6 s) is owned by
  the loading-screen page (phase 4).
