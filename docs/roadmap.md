# Roadmap and open questions

Per-unit status lives in `units.txt`; this file is for work that spans units.

## Next

1. **Audio units to 100%:** remaining misses and unreferenced inline copies are listed in
   `units.txt` (`wip` rows).
2. **More audio:** ~1,000 functions between `0x4e1ae0` and `0x512cae`, ~half in `?` gaps (likely
   audio classes without vtables). Large known blocks: `CAEPedSpeechAudioEntity`, `CAEStreamingChannel`,
   `CAEAudioChannel`, `CAEStaticChannel`.
3. **Verify relocations:** `match` ignores relocated bytes, so a reference to the wrong global still
   matches. Needs a symbol map of globals.
4. **Refine `units.txt`:** data-reference clustering for `?` gaps; the class-less gap
   `0x70a21d–0x77c230`.

## Open questions

- Where is RenderWare? What are the 9 old-MASM objects?
- Platform layer `0x77c230–0x7986b0`: which flags/language?
- Natural source for the shared-zero-register pattern (see `docs/matching-patterns.md`).
- `CEvent*` block: one file or several?
