# Handoff (end of 2026-11-25)

Read `AGENTS.md` first (map + how to operate), then this file, then `docs/runtime-bugs.md` before
touching the exe. Everything below is committed (last commit: see `git log -1`).

## Where things stand

**Goal:** our own `gta-sa.exe` (src/ + stubs + original data), built by `tools/exe/build.py` and run by
`./next`, follows the original from boot to "CJ rides a BMX". Next visible target: the black airport
title screen ("Francis Intl. Airport", intro text), then the intro cutscene inside the airport.

**Numbers:** `./match` 4924 of 7480 annotated functions MATCH (byte-identical); the rest are
behavioural (written faithfully from the asm, not matched). 20,797 functions in the exe, ~13,200 in game
code. Of the 1,936 game functions the original runs up to 40 s into New Game (`build/trace/coverage.tsv`),
1,931 are written.

**Runs:**
- Boot → menu → New Game → loading → game init → level/scene load → player created → mission script
  running: all work (scripted Enter presses via `GTA_AUTOKEYS`).
- Best run so far (before the last fixes): `FIRST_FRAME` at ~17 s, `FIRST_PRESENT` then **684 frames**
  presented up to 43.6 s. The screen showed only a black top bar and a **grey sky gradient**, no world,
  no text (screenshot `build/exe/first_frames_25s.png`, may be gone: build/ isn't in git).
- After the resolver/settings fixes (109 mislinked globals fixed, settings now load), the run **stops
  earlier, ~14.7–15 s, before FIRST_FRAME**, in population-ped code (latest stops: `0x4b6630`
  CEventChatPartner, then `0x4f0fb0` ped speech, now shimmed). Correct globals opened code paths the
  run never took before.

## Next steps, in priority order

1. **Population peds at game start.** Our run creates ambient peds at attractors around the player at
   game start (`0x633af0 → 0x6337f0 → 0x631fc0`); the original creates none before ~118 s. Each such ped
   pulls in post-118 s code (events, speech, collisions). `0x6337f0` is currently a FORCED shim as a
   workaround. Find the real difference: compare the inputs of `0x6337f0`/`0x630b50` (objects/2dfx found,
   a game-state flag, the clock/time-of-day, population density) with the original. Notes:
   `docs/bringup/integrator.md`.
2. **Drop the HUD shims.** All HUD draws needed for the intro are written now (script texts `0x5985a0`,
   subtitles `0x598790`, help box `0x597b40`, `0x5998d0`, big messages `0x5992a0` and the sub-draws of
   `0x59c440`). The non-forced ones are already dropped; remove the FORCED `0x59c440` entry from
   `FORCED_SHIMS`/`SHIMS` in `tools/exe/build.py` too, then run. Expect the title text.
3. **Sky vs airport interior.** The original shows black + title text, then the airport *interior*; we
   drew an outdoor sky. Check area/interior state, the cutscene's area and camera position. Re-check
   after the resolver fix (the time-cycle index and render-list count were among the mislinked globals,
   so the grey sky / missing geometry may already be different).
4. **The fade.** The world only renders when the screen isn't fully faded (`0x517530` reads the fade at
   `CCamera+0xbfc`; see `docs/bringup/cammode.md`). The intro script fades out first; the fade-in comes
   later from the intro (mission cleanup `0x46d390` and `0x46a080` are written now).
5. Missing bottom widescreen border; remaining stubs (`gta_missing_at` sites, SHIMS list in build.py).

## How to work (what worked)

- **One integrator** runs `./next` in a loop and fixes crashes; everyone else writes code without
  running the game (one window, one Wine prefix, one `build/exe`). The integrator pauses for
  screenshots (`grim` of the game window, only while it is the active window).
- **Work lists from the trace:** `python3 -I tools/trace/run.py` traces the unmodified original (one-shot
  breakpoints) → `build/trace/coverage.tsv` (every function, first-hit ms, ours or not). Write in
  first-hit order. Script opcodes: decode with `tools/scm/` instead of one run per opcode.
- **Before reporting, every agent runs:** full `./match` (no MATCH lost, no LITERAL), `relocs.py`,
  `declcheck.py` (0 dangerous), `vtcheck.py` (0 fatal), `abicheck.py` (0 FATAL),
  `sizecheck.py --cached`, `aliascheck.py`. These caught every runtime bug class we hit
  (`docs/runtime-bugs.md`).
- Parallel agents: ownership by address range, a shared brief (`docs/bringup/brief.md`), Edit tool only
  in shared files, at most 2 sub-forks each. Cost note: a full day with 6–10 agents is expensive;
  most value came from the trace-ordered work lists and the static checks.

## Files worth knowing

| Path | What |
|---|---|
| `docs/exe-build.md` | build.py, SHIMS/FORCED_SHIMS, MARKS milestones, GTA_AUTOKEYS/GTA_DUMP/GTA_WATCH/GTA_POLL, tracer |
| `docs/runtime-bugs.md` | bug classes in behavioural code, which check catches each, debugging recipe |
| `docs/bringup/` | integrator notes, camera/fade analysis, review findings, brief, slices, progress log (steps 1–99) |
| `tools/exe/build.py` | SHIMS (line ~70), CRT_MANUAL, MARKS |
| `tools/scm/` | main.scm decoders and opcode lists (scratch-grade; fix hard-coded paths) |
| `build/trace/coverage.tsv` | regenerate with `tools/trace/run.py` if build/ was wiped (~5 min, needs the game window focused) |

## Known risks

- ~2,500 behavioural functions have never run; expect more crashes as the run gets further.
- `src/unit_47a1b1.cpp` and `src/menu/unit_586ad0.cpp` were edited by several agents at once; all
  checks pass, but a lost concurrent edit can't be fully ruled out.
- Static initializers: 66 of 455 still skipped (`SKIPPED_INITS` in the run log).
