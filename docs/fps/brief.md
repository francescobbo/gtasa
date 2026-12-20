# Brief: frame-rate-dependent game logic (read-only scan)

## Context
Repo: /Users/francescoboffa/projects/gtasa-macos-port (branch macos-port). It is a decompilation of
GTA San Andreas PC (2005 engine) rebuilt as a native macOS arm64 port. The original PC game was tuned for
its frame limiter: about 30 fps (time step 50/30 = 1.667). The port runs at 120-165 fps
(time step about 0.3-0.4). Code that changes game state by a FIXED AMOUNT PER FRAME, without the time
step, runs 4-5.5x faster/stronger/more often at those rates. We want a list of these sites so we can fix
them port-only (`#ifdef GTA_PORT`, scale to the 30 fps step).

Time variables (src/platform/Timer.h):
- `gTimeStep` (also `CTimer::GetTimeStep()`, 0xc0fd50): frame time in units of 20 ms (1.0 = 50 fps), clamped to [1e-5, 3].
- `gTimeStepNonClipped` (0xc0fd4c): the same, unclamped.
- `gTimeMs` (0xc0fd74): game time in ms; `gPrevTimeInMs`; `GetTimeElapsedInMilliseconds()`.
- `CTimer::m_FrameCounter` (0xc0fd40): frames. `gFlashFrame` (port macro, time-based) replaces it for HUD flashes.

## Already handled (skip these)
- Particles added by game code: gate in `FxEmitter_c::AddParticle/AddParticleMat` (src/Fx/FxEmitterParticles.cpp).
- Swim stroke speed (`SWIM_TS`, src/Tasks/TaskTypes/TaskSimpleSwim.cpp).
- Coasting wheel drag (`PortCoastScale`, src/Entity/Vehicle/Vehicle.cpp ProcessWheel/ProcessBikeWheel).
- HUD/wanted/timer flashes (`gFlashFrame`).
- Anything already inside `#ifdef GTA_PORT` handling the time step.

## What to look for (per-frame code: Process*, Update*, ProcessControl, Render paths, task ProcessPed, camera Process)
1. Fixed increments/decrements of state without the time step: `x += 0.05f`, `speed *= 0.98f`,
   `m_fHealth -= 1.0f`, `angle += k`, `counter++` used as a duration. (Correct forms: `x += k * gTimeStep`,
   `x *= pow(k, gTimeStep)`.)
2. Exponential smoothing / damping per frame: `v = v * 0.9f + target * 0.1f`, `lerp(a, b, 0.1f)`.
3. Frame counters used as timers: `CTimer::m_FrameCounter % N`, `& N`, `if (++m_count > 30)` as a delay,
   comparisons of frame counts to durations.
4. Per-frame random chances: `if (rand() % 100 < 5)` run every frame -> 5x more events at 150 fps
   (spawns, sounds, sparks, AI decisions).
5. Velocity / impulse applied per frame without the time step (forces, `ApplyMoveForce(k * dir)` with no
   gTimeStep, speed clamps that assume a 30 fps step).
6. Values that ARE scaled by gTimeStep but wrongly (e.g. scaled twice, or a per-frame displacement
   (root motion of one frame, proportional to gTimeStep) used as a speed: the swim bug).

## What NOT to report
- Code already scaled correctly (multiplied by gTimeStep, pow(k, gTimeStep), timers on gTimeMs).
- One-shot events (on collision, on button press, on state change) - they don't repeat per frame.
- Pure rendering that only depends on current state (no accumulated state).
- Init/load/save code.

## How
- Read-only. Do NOT edit files, build, run ./match, or run the game. Use grep/sed/Read.
- Concentrate on the call sites that run every frame. Check the caller if unsure whether it runs per frame.
- Optional, only for high-impact findings where the source may be a decompilation error: compare with the
  original asm: `objdump -d -M intel --start-address=0xADDR --stop-address=0xEND ~/Projects/gta-sa/gta-sa.exe`
  (the function address is the `// 0x...` line above it). Note `gTimeStep` is at 0xc0fd50, m_FrameCounter 0xc0fd40.
- Rank by what a player would notice at 165 fps (gameplay first: movement, damage, AI, driving, timers;
  then visuals/audio).

## Output
Write your findings to /private/tmp/claude-501/s/579978421620/scratchpad/fpsscan/<your-group>.md, one entry per site:
```
### <rank>. <file>:<line> <function> (0x<addr>)
- Pattern: <1-6 from the list> — <the code, one line>
- Effect at 165 fps: <what the player sees>
- Impact: HIGH (gameplay, obvious) / MED / LOW (subtle, visual)
- Confidence: high/med/low (is it really per frame and unscaled?)
- Fix: <scale, e.g. "multiply by gTimeStep/(50/30)" or "pow(k, gTimeStep/(50/30))" or "timer on gTimeMs">
```
Then reply with a short summary: count of findings by impact, and the top 5 (one line each).
Keep the list to real findings; quality over quantity. Up to ~40 entries.
