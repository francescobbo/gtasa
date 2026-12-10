# Parallel bring-up brief (all slice agents + integrator)

Goal: our rebuilt exe (tools/exe/build.py → ./next) should run the original's new-game path up to and
through the intro airport cutscene. build/trace/coverage.tsv lists every game function the ORIGINAL runs
(first-hit ms); build/parallel/slices.tsv assigns the ones we lack (up to 40 s) to 5 slices.
Ghidra drafts: build/drafts/<addr>.c (a DRAFT: signatures/types are often wrong; check the asm).

Read first: AGENTS.md, docs/exe-build.md, docs/matching-patterns.md, build/refactor-rules.md (rules on
names/headers still apply).

Ownership (build/claims.txt):
- Slice N owns every unit file whose units.txt row starts inside its range, plus new files it creates there.
- Shared headers (include/*.h, include/tasks, include/events, ...): anyone may ADD declarations/fields
  proven by the binary; re-read right before editing, keep edits small, never reorder/rename existing
  members, and run full ./match afterwards (a header change affects everyone).
- A function you need that lives in another slice: don't write it; declare it with its `// 0x` address
  comment (exactly the definition's signature — check the asm; run tools/declcheck.py) and move on.

Per function: implement in its unit (address order), MATCH if cheap (≤ ~15 min), else behaviourally
correct, faithful to the asm (no shortcuts that change behaviour). For a dispatcher, implement the
command cases needed by the requested path and preserve lazy dispatch so unrelated cases remain
outside it. Names need evidence. Don't write functions that aren't in your list unless a listed one
needs a same-unit helper.

Checks before reporting and every ~1h: full ./match (no MATCH lost vs your start, no LITERAL),
python3 -I tools/relocs.py (0 mismatch), python3 -I tools/declcheck.py (exit 0), python3 -I tools/vtcheck.py (no FATAL class of yours: declare
every virtual the original's vtable has, see build/parallel/vtcheck.txt),
python3 -I tools/abicheck.py (no FATAL of yours: a `ret`/`ret N` other than the original's breaks the caller's stack; read the WARN buffer/this lines of your files in build/parallel/abicheck.txt),
python3 -I tools/sizecheck.py (no TOO SMALL of yours: a struct you instantiate must have the bytes its original methods write; add fields or a sized pad),
python3 -I tools/aliascheck.py (no non-MATCH WRITE of yours: use one name for overlapping pinned data, index the array instead of a second extern),
(NOT tools/exe/build.py: only the integrator builds the exe; concurrent builds clobber build/exe/obj). Other agents edit concurrently: a transient compile error in
another slice's file is theirs; re-run.
Slice agents don't run ./next or the game (the integrator does). Never modify ~/Projects/gta-sa except
gta-sa-decomp.exe/.log. No git commit/stash/reset/checkout. Scratch files in your own scratchpad
subfolder.

Report (every ~3h or when your list is done): functions written (MATCH/behavioural/skipped and why),
header changes, cross-slice declarations you added, check results, what's left.
