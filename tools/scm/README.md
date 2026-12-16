# Script (main.scm) and bring-up helper scripts

Saved as-used from the bring-up session (2026-11-25); not polished. Several still have a hard-coded
scratch path near the top (`S = ...` / `D = ...`): point it at this folder (and at the game's
`data/script/main.scm` / `script.img`) before use.

| File | What |
|---|---|
| `pc6.py` → `pcount6.json` | Per-opcode parameter counts derived from the original's command handlers (max over every branch, with helper-read counts and the two loop commands handled). |
| `flow2.py` | Flow-following decoder of main.scm (main thread, START_NEW_SCRIPT and mission roots) using `pcount6.json`; lists the opcodes a path reaches. |
| `ops_intro.json` | Opcodes reachable from New Game through the intro (472). |
| `linear_rem.json`, `streamed_ops.json`, `written.json` | Linear decode of all of main.scm (+135 missions) and script.img: opcodes still unwritten / used by streamed scripts / already written, at the end of the session. |
| `calltree.py` | Lists unwritten callees under a function, recursively (static call graph). |
| `gen_straightline.py` | Turns straight-line store/call asm into C++ (draft generator). |

## Checking the Steam dispatchers

Run `python3 -I tools/scm/dispatch.py` from the repository root to compare all
2,700 jump table entries with the current objects. Pass decimal opcodes such as
`175 540 2521` to print the original case addresses and check just their units.
The tool reuses fresh objects the same way as `relocs.py`.

Each entry is either the default or a set of reachable direct calls to the
script variable, label, parameter and comparison helpers listed in the tool.
The check follows both sides of direct branches. It recognises literal counts
and scope arguments, including an immediate moved into a register just before
a push. A computed argument can show up as `None`. Nested indirect jumps end
the search. Equal sets do not establish call order, multiplicity, branch
conditions, helper internals or byte equality. Use `./match` and `relocs.py`
for the final comparison.
