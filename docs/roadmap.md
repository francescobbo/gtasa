# Roadmap and open questions

Per-unit status lives in `units.txt`; the current state and next steps are in `handoff.md`.

## Milestones (our exe)

| Milestone | Status |
|---|---|
| Boot, window, RenderWare, front end, menu | done |
| New game: init, level/scene load, streaming, player created | done |
| Mission script running (lazy interpreter) | done (469/472 intro opcodes; ~95 streamed-script ones left) |
| First in-game frame / first presented frame | reached once (684 frames, grey sky only); currently regressed, see `handoff.md` |
| Airport title screen ("Francis Intl. Airport") | not yet: HUD text drawing is written, shims still to drop |
| Intro cutscene visible (airport interior) | not yet |
| Cutscene audio, subtitles | code written, never run |
| CJ rides a BMX | far |

## Longer-term tracks

1. **Matching:** ~2,500 behavioural functions to bring to MATCH (sort `./match` output by score for
   near-miss lists). Polishing is safe to parallelise by file.
2. **One declaration per function:** move per-file alias declarations into per-unit headers
   (`declcheck --strict` per directory), unit by unit.
3. **Object boundaries:** split the remaining large `units.txt` rows (`tools/objmap.py`).
4. **Library code** (RenderWare, D3DX, libpng, QuickTime glue) stays copied from the original.

## Open questions

- Why ambient population peds appear at game start in our run (the original only at ~118 s).
- Why we draw an outdoor sky where the original shows black, then the airport interior (area/interior state?).
- The 9 old-MASM objects; natural source for the shared-zero-register pattern.
