# gta-sa-decomp

Matching decompilation of **GTA San Andreas, Steam v3.0** (`gta-sa.exe`, built 2014-12-01):
C++ source that compiles to byte-identical functions, one `.cpp` per original object file,
so that the whole exe can eventually be relinked.

The exe is not in the repo. Tools read `~/Projects/gta-sa/gta-sa.exe` (override: `GTA_EXE=...`).

## Map

| Path | What |
|---|---|
| `src/<area>/<Name>.cpp` | Reconstructed units, one per original object (`unit_<addr>.cpp` until the class is clear). Folders are our own grouping. |
| `src/<area>/<Name>.h` | The header of a class sits next to its unit (`Ped.h` beside `Ped.cpp`). Every folder under `src/` that holds a header is on the include path: `#include "Ped.h"` works from anywhere. |
| `include/` | Headers without a unit of their own name yet (classes whose unit is still `unit_<addr>.cpp`, families such as `tasks/TaskComplexClasses.h`), minimal third-party declarations (`vorbisfile_min.h`, `qtml_min.h`). When a unit gets its class name, move the header next to it. |
| `units.txt` | **The unit map and status**: address range → unit, kind (`done`/`wip`/`class`/`?`/`lib`/`crt`/`eh`), notes. Curated by hand. |
| `match` | `./match [addr]` – compile + byte-compare one function (diff on mismatch) or all. Exit 0 = all match. `PREFIX` = ours is shorter; `LITERAL` = the original relocates an address that our source has as an integer constant (use an extern). |
| `decomp` | `./decomp <addr>…` – Ghidra pseudo-C, a draft only. |
| `next` | `./next` – build **our own exe** (src/ + stubs for every unwritten function + the original's data), run it in the game folder, report the first missing function with its call stack. See `docs/exe-build.md`. |
| `cl` | MSVC 16.00.40219.01 + Windows SDK 7.1 under Wine. Paths must be `Z:\...`. |
| `cl6` | MSVC 6.0 SP5 + Processor Pack under Wine, for `third_party/zlib-1.1.3` and `libpng-1.0.12` only (`match.py` `THIRD_PARTY_CC` picks it, flags `/O2 /Ob2`). Setup: `docs/setup.md`. |
| `ml6` | MASM 6.15.8803 (Processor Pack `ml.exe`) under Wine, for `third_party/rw-asm` (the RenderWare hand-written assembly of `_rwcseg`) and `third_party/hasp` (the unused Aladdin HASP API, `0x401000–0x403d5f` + `_TEXT_HA`) (`match.py` `THIRD_PARTY_CC`, flags `/c /coff /Cp`; annotation `; 0x89f000 target: _name`). Setup: `docs/setup.md`. |
| `cl2` | Visual C++ 2.0 (cl 9.00, 1994) under Wine, for the C of `third_party/hasp` only (`md5.c`): `match.py` `THIRD_PARTY_LISTING` compiles `/Od /Fa` to a listing and `ml6` assembles it, as the original build did. Setup: `docs/setup.md`. |
| `ml614` | MASM 6.14.8444 under Wine. No unit uses it now (the D3DX assembly it built is linked from `d3dx9.lib`); kept for `tools/masmgen.py` (machine code range -> MASM source with the same bytes) and version tests. Setup: `docs/setup.md`. |
| `tools/` | `lowhang/` (bulk generators for small functions, see its README; data in `build/lowhang/`), `match.py`, `relocs.py` (checks every relocation in matched functions points at the original's target), `constcheck.py` (the same for float constants of NON-matching functions, which relocs skips: a value the original never reads, e.g. a Ghidra `3.689349e+19f` / `0.0f` / `1.4013e-45f` draft constant, or a float literal spelled as a double — a true double the original never loads, e.g. `0.1` for `0.1f`; `build/constcheck.tsv`, column 3 = `DRAFT` / `value` / `PRECISION`), `declcheck.py` (every name our code uses for one address has the definition's signature: return width/signedness, arguments, calling convention, data types), `vtcheck.py` (every vtable our objects emit vs the original's, slot by slot: `_purecall` or another function where the original has a real one = exit 1), `abicheck.py` (non-matching functions vs the original: other `ret`/`ret N` = FATAL, smaller stack frame / local buffer, `this` (ecx) use; `build/parallel/abicheck.txt`), `sizecheck.py` (structs with addressed methods smaller than the original's methods touch, used by value: stack/member overruns; `build/parallel/sizecheck.txt`), `aliascheck.py` (functions using two names for overlapping pinned data, which the compiler assumes don't alias: write vs write/clear = WRITE; `build/parallel/aliascheck.txt`), `permute.py` (random source permuter for one function), `calldiff.py` (call targets of non-matching functions vs the original's: inlined, missing or wrong callees; `build/calldiff.tsv`), `stackmap.py` (`<addr>`: which of our named locals/temps (from the /FAs listing) sit in each of the original's stack slots, with source lines; `--try FILE...` scores variant copies of the unit in parallel: size, frame, alignment, slot agreement), `score.py` (`<addr> --try FILE...`: every score of variants at once (byte %, alignment, exact instructions, slots) and which original instructions each variant gains/loses vs the first; `--sync`: where our instruction boundaries drift from the original's and the length difference that causes it; `--at ADDR`: one original instruction's slot, disp8/disp32, the source names in both slots and the later drift that cancels it; `--pairs`: merges complementary variants with `git merge-file` and scores the pairs; `--classify`: non-exact instructions by kind of difference and the `docs/large-functions.md` phase that suggests; `--nonexact [--window LO-HI]`: list them, score a window only), `togglesearch.py` (`<addr> BASE SPEC.py`: compiled search over combinations of source toggles and pad counts; reports failed compiles), `shape.py` (`<addr> [FILE...] [--vs]`: order-free shape diff vs the original, registers/slots/x87/branch direction canonicalised, the stage-1 score for big functions; `--where`: the places it differs; `--dump LO HI`: our code at original addresses), `variants.py` (BASE OUTDIR SPEC.py: write source variants from an OLD/V spec for `--try` lists), `c2.py` (c2scope in ~/Projects/c2scope by address: `slots`/`want`/`what`/`regmap`/`regs`; `slotscore FILE... [-e RE]`: frame colours and elements at the original's offset per variant; `scan --from <./match output>`: near-misses whose aligned code differs only in stack offsets or only in registers, `build/c2/scan.tsv`), `fieldrename.py` (`-f renames.txt [--apply]`, lines `Class::field new_name`: renames fields from the parsed code (libclang), all in one pass; use it for fields instead of `rename.py Class::member`, whose clangd index goes stale in batches), `rename.py` (rename without changing a byte: address-tagged placeholders as whole words, `Class::member` via clangd incl. overrides; `--baseline`/`--verify` = every address keeps its `./match` status), `fieldify.py` (raw-offset field accesses `*(T*)((char*)p + K)`, accessor macros like `AF(T, off)` -> `p->field` from clang's 32-bit MSVC layout; report by default, `--apply` keeps only what still compiles, `--exact` only where the field has the read's type (no new puns); `--why`: offsets that need a field; `build/fieldify/sites.tsv`), `dealias.py` (one name per address: collapses the per-unit aliases of globals/free functions, except where one unit sees two names), `unifydecl.py` (callers' declarations of a defined function -> the definition's prototype), `layout64.py` (pool slots vs clang's i686 and x86_64 layouts of every class each pool of `include/PoolClasses.h` holds: a class larger than its slot on 64-bit = exit 1), `layouts.py` (every copy of a class compared via clang's record layouts: fields where two copies disagree, `build/layouts/families.txt`; families come from shared method addresses, global types and name stems, so check a family before trusting it), `retypevar.py` (a local `char*`/`void*`/`int` whose initializer is a class pointer gets that class type, its uses become `(char*)v`; run `fieldify.py --apply --exact` after it; report by default, `--apply`), `castlint.py` (type-aware cast lint via libclang, ratchet in `tools/castlint-baseline.txt`: `object-as-bytes` = `(char*)ped`, `pointer-as-int` = `(int)p`, `int-as-pointer`, `bytes-as-typed` = `*(float*)(p + 0x10)`, `byte-array-pun` = `*(int*)&bytes[4]`, `pad-index` = `slot->pad[712]`; `--rule NAME` lists), `floatlit.py` (float literals with excess digits -> shortest spelling with the same bits; `--angles`: PI macros; report by default, `--apply`), `clangdb.py` (clang/clangd compile db + Windows header shim in `build/clang/`; `--check` = every unit parses), `classmap.py` (RTTI → `build/classes.tsv`), `fixfunctions.py` (applies `tools/functions_fixes.txt` to `build/functions.tsv`: false function starts in Ghidra's list, each with its proof), `unitmap.py`, `libscan.py`, `ghidra/*.java`, `trace/run.py` (coverage trace of the original exe: which functions run, in order, ours or not; see `docs/exe-build.md`). |
| `docs/` | `matching-patterns.md` (**read when stuck**), `large-functions.md` (**read before a function over ~2 KB**: phases, which score to hunt when), `runtime-bugs.md` (**read before debugging the exe**: bug classes and the check for each), `binary-facts.md` (what's where and why we believe it), `exe-build.md` (our exe: build, shims, milestones, tracer), `roadmap.md`, `setup.md`, `audio-formats.md`, `bringup/` (notes and work lists from the parallel bring-up). |
| `spec/` | Clean-room behavioural spec of the engine for a reimplementation, exported on its own. **Read `spec/README.md` before writing in it** (no code, no addresses; exact constants and logic allowed; verify non-matching functions behaviourally). Writer-only provenance: `docs/spec-provenance/`. |
| `handoff.md` | Where the work stands and what to do next. **Read first.** |
| `build/` | Generated: `.obj`s, `functions.tsv`, `classes.tsv`, `libcmt_hits.txt`. Safe to delete (see `docs/setup.md` to regenerate). |
| `msvc/`, `prefix/`, `ghidra/` | Toolchain, Wine prefix, Ghidra project. Not in git, don't edit. |

Address space at a glance: the unused HASP library `0x401000–0x403d60` (`third_party/hasp`), game code `0x403d60–0x77d704` (ends with `WinMain` `0x77ce70`), then RenderWare 3.6,
D3DX, libpng/zlib, QuickTime glue, CRT (`0x85325f–`), EH funclets (`0x883308–`). Only game code is decompiled;
details in `docs/binary-facts.md`.

## Verification scope

**Use the smallest check that covers the change.** Repository-wide checks are slow and expensive.
Finishing a task, reporting progress, reaching MATCH or committing does not trigger a full run.

- While iterating, use `./match <addr>` or a targeted variant scorer. Once a function matches,
  run `python3 -I tools/relocs.py <addr>`. The byte comparison masks relocation targets, so
  it can miss a wrong callee, global, string or float constant.
- For a unit merge, inline change or shared header edit, check affected units and callers.
  Use `./match --file <src>` and `python3 -I tools/relocs.py --file <src>` where appropriate.
  Compare with the previous results so existing matches stay matched.
- For tooling edits, run the relevant tests. For documentation edits, review the diff and
  check links. Reuse results while the relevant inputs are unchanged.
- Run a repository-wide check only when the user requests it or when a concrete cross-unit
  risk cannot be assessed with narrower checks. In the latter case, explain the risk first.
  Batch changes and run only the necessary check once at integration. Avoid tools that
  implicitly launch a full build or scan when saved results or scoped inputs will do.
- Choose diagnostics by risk. Use `declcheck.py` for conflicting signatures across units
  (e.g. a caller reads EAX when the callee returns AL). For vtable, ABI, layout or aliasing
  risks, see `vtcheck.py`, `abicheck.py`, `sizecheck.py --cached` and `aliascheck.py` in
  `docs/runtime-bugs.md`. The same scope rule applies to these tools.

## Working on a unit

1. Pick a unit from `units.txt` (a `class` or `wip` row). Read its whole range with
   `objdump -d -M intel --start-address=… --stop-address=… ~/Projects/gta-sa/gta-sa.exe`:
   Ghidra misses functions, and every function in the range belongs to the unit, dead or not.
2. Class info: `grep '^CName\b' build/classes.tsv` (vtable, bases, ctors/dtors, slots; `*` = inherited).
3. `./decomp <addr>` for drafts; write real C++ in address order, each function annotated:
   ```cpp
   // 0x4b2380
   void CThing::SetBit5(bool v) { bit5 = v; }
   ```
   The annotation line is the address alone, optionally `target: <mangled>` (for `??_G`,
   overloads, operators, header-defined inlines – those take no body below).
4. `./match <addr>` until MATCH. Change source shape first; flags are fixed
   (`/O2 /Oy- /Gy /EHsc /GS-`). Stuck → `docs/matching-patterns.md`.
   **Before searching variants**, classify the remaining differences with
   `python3 -I tools/score.py <addr> --classify --nonexact` and use the
   [c2scope diagnostic table](docs/c2.md#choosing-a-diagnostic).
   For an integer constant taking a register across calls, run
   `python3 -I tools/c2.py <addr> imm-why --value INT`. For unexplained stack
   offsets or unpaired x87 rounding points, try [`slots --explain-target`
   or `x87round --why-unpaired`](docs/c2.md#explaining-immediates-stack-slots-and-rounding).
   For an unexpected exception state or a possibly inlined task factory, run
   `python3 -I tools/c2.py <addr> ehmap`. For an address-taken output that
   conflicts with earlier locals, try `realize try-scopes --top 2 --out DIR`.
   For a direct field read that changes register allocation, try
   `realize try-accessors --getters HEADER --out DIR`.
   See the [task and vehicle replays](docs/c2.md#task-factories-scopes-and-accessors).
   For consecutive x87 pops with wrong stack indices, [replay the edge](docs/c2.md#replaying-x87-edge-pops)
   from its first pop. For reversed loads in a binary expression with a shared base, [compare the
   operand-order passes](docs/c2.md#comparing-operand-order-across-passes) before trying wider reads.
   For a swap of callee-saved registers across calls, start with
   `python3 -I tools/c2.py <addr> realize try-regs --top 1 --out build/candidates/<addr>`.
   For a repeated x87 constant load on both arms of a branch, try
   `python3 -I tools/c2.py <addr> realize try-constants --top 1 --out build/candidates/<addr>`.
   If fixing one x87 swap breaks others, try
   `python3 -I tools/c2.py <addr> realize try-x87 --protect --top 1 --out build/candidates/<addr>`.
   For optimizer temporaries (`$o`), use [`try-x87 --walk --top 1`](docs/c2.md#replaying-optimizer-temporaries)
   to balance edits in compiler visit order and compare aligned losses.
   If a scalar must sort between two fields allocated in different compiler phases, try
   [`try-x87 --pools --top 1`](docs/c2.md#replaying-x87-symbol-pools) before searching constant combinations.
   Save the expensive full trace with `--bundle` and check the candidate with `score.py --relocs`.
   For an extra 12-byte vector slot or a saved pointer swapping slots with a reused output, try
   `python3 -I tools/c2.py <addr> realize try-lifetimes --top 1 --out build/candidates/<addr>`.
   Check for escaped references and verify the full overwrite before accepting reuse.
   For a proposed split, verify that the calls write independent outputs without retaining their addresses.
   See the [FollowPed replays](docs/c2.md#recovering-registers-and-constant-loads).
   For reversed x87 loads, adds or multiplies, run `python3 -I tools/c2.py <addr> fields`.
   Try `python3 -I tools/c2.py <addr> realize try-x87 --at VA --out build/candidates/<addr>`
   for one site. For multiple swaps, **start with** `python3 -I tools/c2.py <addr> realize try-x87 --combine --top 1 --out build/candidates/<addr>`.
   Shared operands make isolated edits interfere. See the [six-swap replay](docs/c2.md#solving-the-six-swaps-together).
   For inlined vector arguments or dot products, try [`realize try-x87 --inline`](docs/c2.md#recovering-inline-vector-arguments).
   Supply the accessor header with `--getters` and check the whole-function gain even on a site hit.
   If only EAX/ECX/EDX differ when passing local addresses, run
   `python3 -I tools/c2.py <addr> realize why-scratch` to locate the first wrong pick.
   For a guarded member call taking addresses of same-typed pointer locals, try
   `python3 -I tools/c2.py <addr> realize try-scratch --out build/candidates`.
   Review semantics and whole-function gains and losses before applying a candidate. Verify with `./match <addr>` and
   `python3 -I tools/relocs.py <addr>`. See the [CamControl example](docs/c2.md#trying-source-changes-for-scratch-registers).
   If the targeted rules miss, inspect the trace and test a small set of changes tied to the
   unexplained difference. Reserve `permute.py` for early shape work and audit its results.
5. Follow [Verification scope](#verification-scope) above. Report what you checked and any regressions.
6. Update the unit's row in `units.txt`; add general new patterns to `docs/matching-patterns.md`
   and new facts to `docs/binary-facts.md`.

## Conventions

- Declare one global/function per line, each with its own `// 0x`.

- **Names need evidence:** RTTI class names, strings, a real API/SDK, or clear behaviour (say so in a
  comment). Otherwise `field_<offset>` / placeholders. Never fill in names from memory.
- **Layouts come from the binary:** declare only what matched code proves; comment offsets (`// +0xc`).
  One shared header per class or family (`include/Placeable.h`, `Entity.h`, `Physical.h`, `Ped.h`, `PlayerPed.h`, `Object.h`, `Vehicle.h`, `Automobile.h`, `Bike.h`, `Building.h`, `Dummy.h` for the entity hierarchy, each including its base;
  `Matrix.h`, `Vector.h`, `Rect.h`, `Weapon.h`, `include/tasks/`, `include/events/`, `include/AE*.h`) with a size check
  (`typedef char X_size_check[sizeof(X) == 0x38 || sizeof(void*) != 4 ? 1 : -1];`: the 32-bit layout; the
  64-bit macOS port on branch `macos-port` skips it). No per-file copies of a class.
- **Keep the source 64-bit-clean where it costs no bytes** (branch `macos-port` builds `src/` for arm64):
  a pointer goes to an integer as `(intptr_t)p` / `(uintptr_t)p`, never `(int)p` / `(unsigned)p` (for MSVC
  x86 they are `int` / `unsigned int`: same code); `operator new(size_t)`; Win32 values as `DWORD`, not
  `unsigned long`; fields by name, not `*(T*)((char*)p + K)` (`tools/fieldify.py`). Port-only code
  (`#ifdef GTA_PORT`) stays on `macos-port`: main holds plausible original source only.
- `tools/exe/build.py` resolves addresses by name: overloaded functions need distinct names.
- Prefer real ctors/dtors (+ `// 0x… target: ??_GX@@…` for the deleting dtor) over hand-written vtable stores.
- **Unit files** are named after their class once it's clear (`AEWaveDecoder.cpp`, "name inferred"
  comment unless a string proves it). `wip` until every function in the range matches, then `done`.
- Unidiomatic code that only exists to match gets a comment saying so; original bugs get `// sic`.
- **A call the original makes and our build inlines is usually a unit boundary**, not a case for `__declspec(noinline)`,
  `#pragma inline_depth(0)` or a view that calls by address: the caller could not see the callee's body (it also
  reloads `this` after the call instead of keeping it in `ecx`). Move the callee to its own `.cpp`, add the
  `units.txt` row with the proof, and expect neighbours to start matching.
- Don't reconstruct library code (CRT, D3DX, libpng, QuickTime glue): it gets linked.

## Bringing up our exe (the current main track)

The goal is our own exe running the original game path ("until CJ rides a BMX"). Loop:
`GTA_AUTOKEYS="wait:8000,enter,wait:1500,enter" ./next --timeout 240` → read the stop (`MISSING`,
`CRASH`, `HANG`, milestones `FIRST_FRAME`/`FIRST_PRESENT`) → write the function / fix the bug → repeat.
- What the original runs, in order: `build/trace/coverage.tsv` (`python3 -I tools/trace/run.py`). Write
  functions in first-hit order; Ghidra drafts: `./decomp` (or pre-generate into `build/drafts/`).
- Behavioural code is fine while bringing up; implement its branches faithfully from the asm, including
  original bugs (with `// sic`), and preserve behavior. Unneeded subsystems can be SHIMmed in
  `tools/exe/build.py` (listed, logged), never stubbed in `src/`.
- Script commands: the interpreter is lazy (each dispatcher keeps the original case labels); decode which
  opcodes a path needs with `tools/scm/` instead of discovering them one run at a time.
- Only one agent runs the game at a time (window, Wine prefix, `build/exe` are shared).

## Working in parallel

- One owner per file. Shared headers have a single owner at a time; others read only.
- Stage explicit paths (`git add <files>`), never `git add -A`, while others work in the tree.
- Agents don't commit unless told; report results instead.
- Scratch files go in a per-agent subfolder of the scratchpad (it is shared).
- Ownership by address range (`build/claims.txt`), a shared brief (`docs/bringup/brief.md`) and one
  integrator who alone builds/runs the exe worked well for 5–8 agents. Use the Edit tool in shared files
  (no read-modify-write of whole files).
- Each agent runs scoped checks and shares the results. Only the designated integrator runs
  any necessary repository-wide check, following [Verification scope](#verification-scope).
