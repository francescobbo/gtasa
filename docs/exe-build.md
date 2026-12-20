# Our own exe: build, run, iterate

`./next` builds `build/exe/gta-sa-decomp.exe` from our sources, runs it in the game folder and
prints the first function the run needs that we haven't written. Implement it in `src/`, run
`./next` again.

```
$ ./next                    # build (incremental) + run + report
$ ./next --no-build         # rerun the last build
$ ./next --timeout 120      # default 60 s; wineserver -k runs afterwards either way
$ ./next --no-watchdog      # run until the game exits
$ python3 -I tools/exe/build.py [-v]   # build only; -v lists every unresolved name
```

With `--no-watchdog`, only an explicit `--timeout SEC` sets a time limit.

If a worktree symlinks its build directory to another checkout, its executable,
map, and object cache use a worktree-specific subdirectory under
`build/exe/worktrees/`. The shared build metadata and pending sources remain
available. Use a separate directory per worktree if setting `GTA_EXE_BUILD_DIR`.

Report (milestone 1, first run):
```
MISSING 0x4fec30 ?InitKey@CStreamXorTransform@@QAEXXZ   <- original address + the name our code uses
  region: game code
  ghidra size: 70, our names: ?InitKey@CStreamXorTransform@@QAEXXZ
  units.txt: 004fe3e2 004fef00     21  ?     unit_4fe3e2
  called from 0x4785ba ??__EgStreamXorTransform@@YAXXZ+0xa [audio_AEDataStream.obj]
    0x461016 ___tmainCRTStartup+0xed [LIBCMT:wincrt0.obj]      <- EBP walk, symbolized with our .map
```
Annotated functions on the stack also show `(original 0x...)`; at the end `next` prints how many
original static initializers were skipped.
A crash prints `CRASH <code> at <addr>` plus the same stack walk. A CRT invalid-parameter report
(`_invoke_watson`, which under Wine would start a debugger and hang) is logged as `CRASH c0000417`
with the caller's frames. A hang is caught by a watchdog thread: `next.py` sets `GTA_WATCHDOG`
(timeout - 10 s); when it fires, the main thread is suspended and logged as `HANG at <eip>` plus
the EBP walk. A freeze in play is caught too: `GTA_STALL` (default 10, set by `next`) logs `HANG` when no
frame ends for that many seconds. `./next --fpe` (`GTA_FPE=1`) unmasks the x87 invalid-operation exception
once frames run, so the first instruction that makes a NaN stops the game as `CRASH c0000090` plus
`FPU fault at <addr>` (Wine needs the FXSAVE area set too, else it reports SSE traps). Raw log:
`~/Projects/gta-sa/gta-sa-decomp.log`.

## What goes into the exe

| Piece | From | Notes |
|---|---|---|
| our code | every `src/**/*.c*`, project flags, into `build/exe/obj/` | a unit that fails to compile stops the build (`COMPILE FAILED`, nothing is linked) |
| `runtime.obj` | `tools/exe/runtime.c` | stub handlers, crash filter, log; DirectInput GUIDs (`INITGUID`, SDK 7.1 has no dxguid.lib) |
| `stubs.obj` | generated COFF | one stub per function in `build/functions.tsv` we don't define (CRT range excluded), plus every code address the data references |
| `data.obj` | generated COFF | the original `.rdata`, `.data` (+ `.bss` as zero fill) (`_rwcseg` and `_rwdseg` come from `third_party/rw-asm`, `_TEXT_HA` from `third_party/hasp`, assembled by `./ml6`) with the `.reloc` entries turned into COFF relocations |
| `gta.res` | original `.rsrc` | icon, manifest etc.; linked with `/MANIFEST:NO` |
| CRT | real `libcmt.lib` | its `WinMainCRTStartup` calls our `WinMain` |
| imports | SDK 7.1 import libs; generated `vorbisfile.lib`, `xinput1_3.lib`, `ddraw.lib` (lib /DEF) | xinput by ordinal 2 as the original; not the SDK's Xinput.lib (xinput9_1_0). SDK 7.1 has no ddraw.lib. Stdcall names (`_DirectDrawCreateEx@16`) get import name type UNDECORATE patched into the generated lib (`undecorate_stdcall`), else the DLL is asked for `DirectDrawCreateEx@16` |
| library code | the original's own bytes, sections `LIB0..LIB3` in `data.obj` | see "Library code" below |
| staged functions | `build/exe/pending/**.cpp` | see "Staged functions" below |

Link: `tools/exe/link` (Wine wrapper like `./cl`, also `link /lib`), `/SUBSYSTEM:WINDOWS
/DYNAMICBASE:NO /FIXED:NO /SAFESEH:NO /OPT:NOREF /MAP`. No `/DEBUG`: link.exe fails on
mspdb100.dll under Wine (LNK1101), so `next` symbolizes with the `.map`.

### Library code (carried over from the original)

Not copied, linked from the vendor's own library (`ORIG_LIBS` in `build.py`, addresses -> symbols through
`build/<lib>_hits.txt`): D3DX `0x799830–0x7f8dd8` (`msvc-dx9sdk/Lib/d3dx9.lib`), the DirectInput tables and the
import thunks `0x84bd20–0x84c8a2` (`dinput8.lib` of the same SDK + import libraries), `std::_X…` throw helpers
(`libcpmt.lib`). Still copied:
RenderWare (no SDK) and the QuickTime glue (the 7.3 SDK matches the 697 stubs, not the loader).

Statically linked third-party code we have neither source nor a `.lib` for is copied from the
original exe as-is, one code section per range (`LIBCODE` in `build.py`):

| Range | What | Evidence |
|---|---|---|
| `0x77d704–0x7986b0` | RenderWare 3.6 world/plugins/toolkits | no frame pointers, no imports called, RW plugin-attach shape (`0x784590`, `0x77d760`) |
| `0x7f8dd8–0x840ca0` | RenderWare 3.6 plugins, toolkits, core + D3D9 driver (not copied: libpng, zlib, built from `third_party/`; D3DX before it is linked from `d3dx9.lib`) | `//RenderWare/RW36Active/rwsdk/...` id strings; `0x8279b0` is RW's engine init |
| `0x841eb0–0x852efd` | QuickTime glue + CPU detection | units.txt |

All RenderWare code is copied, including `0x840ca0–0x841eb0` (baresamp, ssematml) and `0x8801f0–0x882780`
(d3d9dxttex, among the CRT objects). Library code
calls CRT functions by address; they map to libcmt through `build/libcmt_hits.txt`, with two fixes:
narrow/wide wrapper pairs that the first libscan could not tell apart (fopen/_wfopen, printf/wprintf,
_getcwd/_wgetcwd) resolve to the narrow name (the section-based libscan tells them apart by callee chain,
so this no longer fires), and `CRT_MANUAL` in `build.py` names the short wrappers
the first libscan skipped as ambiguous (the current one finds all but `??_V`, `??_U`, `__CIfmod`, `__CIatan2`) (fread, operator delete, floor, ceil, `_CI*` intrinsics, atoi/atol,
atof, strtod, _vsnprintf, memmove, strlen; evidence in the comment there). An unidentified CRT
address shows up as `MISSING` in region CRT: identify it (masked bytes plus the call target) and
add it to `CRT_MANUAL`. Relocations:
- `.reloc` sites inside the ranges go through the data-relocation rules (below), plus: targets in a
  library range → section-relative; IAT slots (`call [__imp_X]`) → the SDK import lib's `__imp_`
  symbol (looked up by undecorated name).
- `call`/`jmp`/`jcc rel32` leaving a range are found by an objdump sweep (cached in
  `build/exe/rel32_*.txt`; candidates overlapping a `.reloc` site or with an implausible target are
  skipped as mis-decoded data) and get REL32 relocations: our annotated function, a libcmt function,
  an import thunk (SDK lib), another library section, or a `Func_<addr>` stub. So library code calling
  back into game code reports `MISSING` like any other caller.
- Our externs whose decl address lies in a library range become labels into that section, so our
  code calls the library directly. No stubs are made for library functions.

Known: RenderWare's D3D9 raster code calls game functions that Rockstar substituted (RW's
`0x82a7a0` is a `jmp 0x4d3e60`), so game functions show up as callees of library code.

### Stub audit

`build.py` writes `build/exe/stub-refs.tsv`: one row per reference to a stub (`data` = a site in the
original's bytes in `data.obj`, `library-code` = a call in carried-over library code, `our-code` = a name
our objects use that nobody defines, `none` = emitted, nothing references it). `python3 -I
tools/exe/stubcheck.py` exits 1 while a game-code stub (0x403d60-0x77d704) is referenced; `--all` lists
the unreferenced ones too. Most stubs are not holes: the 4,450 `data` rows in the EH range are the
original's unwind tables, and a `none` row is typically a `static` function we did define.

### Staged functions

Functions that belong to a file another agent owns are written to
`build/exe/pending/<unit>/<addr>.cpp` (same annotation format, may share a local `.h`). `build.py`
compiles them into the exe (objects `pending_*.obj`) and scans them (and their `.h` files) for
annotations and `// 0x...` declaration comments; `./match` ignores them. Merge them into the unit file once it is free.

### Partly written functions

The script command dispatchers `ProcessCommandsNtoN+99` are lazy: a run only executes the opcodes
reached by `main.scm`. Implement every case needed by the path being brought up before running it;
keep unrelated cases outside that path until they are needed. Earlier bring-up used a temporary
runtime stop at an unwritten opcode's original jump-table label. Current runtime reports missing
functions through the ordinary missing-function stub.

### Temporary shims

`SHIMS` in `build.py` lists original functions replaced by a no-op so a later part of the run can be
reached; they are not decompilation and stay out of `src/`. Each entry gives the callee-popped
argument bytes, the return kind (`v` none, `i` eax = value, `f` fldz) and a one-line reason. The stub
is `push rec; call _gta_shim; add esp,4; [mov eax,v | fldz]; ret n`; `gta_shim` (runtime.c) logs
`SHIM <addr> <name>` on the first call of each. A shim whose address gets a definition in `src/`
is overridden by it (build warning). Menu settings changes write `gta_sa.set` in the Windows user files
directory. For menu tests, isolate that directory as well as the Wine prefix.
The HUD draw at 0x59c440 and its sub-draws run during the New Game intro. The temporary
ped speech shim at 0x4f0fb0 still applies. `FORCED_SHIMS` still applies to attractor
ped creation at 0x6337f0. For those entries `force_shims` patches a copy of the defining
object so the function returns immediately, without a SHIM log line.

### Milestones (test only)

`MARKS` in `build.py` maps an original address to a label (now `0x56b890: FIRST_FRAME`, the first
in-game world render, and `0x637290: FIRST_PRESENT@FIRST_FRAME#2`: a dependent label only counts calls
after its dependency fired and logs at the n-th; it stays armed (int3 restored by a single step) and its
count is logged as `MARKCOUNT <name> <n> <ms>` with every DUMP, i.e. on a stop: the frames presented).
`0x5cac20: FIRST_CUTSCENE_CLEANUP` marks entry into cleanup after the first cutscene.
Lines
carry the ms since start. `stubs.obj` exports `_gta_marks` ({our function or its stub, label} pairs); at
startup `runtime.c` replaces the first byte of each with `int3`, and a vectored handler logs
`<label> <addr> <ms>` at the first call, puts the byte back and resumes there (behaviour unchanged).
`next` prints it as `MILESTONE`.

### Scripted input (test only)

`GTA_AUTOKEYS` (opt-in, read by `runtime.c`) is a comma list of `wait:<ms>` and key names (`enter`,
`esc`, `space`, `up`, `down`, `left`, `right`). A thread posts `WM_KEYDOWN`, then after 100 ms
`WM_KEYUP`, to the game's visible window, so the keys go through the real window procedure and
keyboard state; nothing in the game is set directly. Each key is logged as `AUTOKEYS <key>`.
While it runs, the cursor is parked at the window's top-left corner every 50 ms (`SetCursorPos`), so
mouse hover cannot change the menu selection the keys act on (it moves the real cursor during a run).
`next.py` passes the environment through, e.g. to start a new game from the front end:
`GTA_AUTOKEYS="wait:8000,enter,wait:1500,enter" ./next` (main menu → Start Game → New Game, which
starts directly from the main menu; keys sent before the menu has opened, about 5 s in, are lost).

`./next` uses the game's native D3D9 DLL by default. To select Wine's built-in D3D9 for a
resolution-change test, run `WINEDLLOVERRIDES=d3d9=b ./next`. The two backends may enumerate
different video modes. Use an isolated user files directory when comparing them, since
`gta_sa.set` stores the selected mode as an index.

`GTA_EXE_BUILD_DIR` sets where both the build and runner look for generated executable files.
Use a separate path when another worktree shares the normal build directory.

### Memory dumps and write watch (test only)

`GTA_DUMP="9e0cb0,9e0cb4"` (hex addresses in our exe, see the `.map`) logs each dword as
`DUMP <addr> <value>` on a HANG, CRASH or MISSING. `GTA_WATCH="9e0cb0"` makes that address's page read-only
from startup; every write to the dword is logged as `WATCH write by <eip>` plus an EBP walk (first
16), other writes to the page are let through by unprotecting it for one single step. (Hardware
debug registers did not fire under Wine, hence the page trick.) Found the stray `memset` of a literal
original address that cleared the pool pointers (`0x43a850`).

### Duplicate definitions

Before linking, `localize_duplicates` resolves functions defined in several objects where one
definition is not a select-any COMDAT (the original inlines many ctors/dtors into several units, so
our sources have `inline` copies or `~X() {}` bodies of a `target: ??_G` next to the real one): the
definition whose source annotates that symbol stays external, every other copy is made static in a
patched object (`build/exe/localized/`), so its unit uses its own copy like the original. No owner
and identical bytes: the first copy is used silently; otherwise a `duplicate ...` warning.

A symbol defined in two objects (LNK2005) fails the link: `build.py` prints the first 20 and stops. Keep one definition (in the
unit that uses or owns it) and declare it `extern` in the other. There is no `/FORCE:MULTIPLE` relink any more (the port's
clang/ld64 refuses duplicates too).

### Stubs

`push <record>; jmp _gta_missing`, record = original address + our name. The handler logs
`MISSING`, the caller and an EBP walk, and exits with code 0x4d. Each stub is `Func_<addr>`; if
our code calls the function under a mangled name, that name is an alias at the same stub.
`build/exe/symbols.tsv` lists them (address, Ghidra size, our names).

### Symbol resolution (our undefined externs)

In order: defined by another unit → libraries (`libcmt`, SDK libs: their symbol tables are read)
→ `// 0x...` declaration comments (`relocs.decl_addresses`) (also `extern T a, b, c; // 0x.. 0x.. 0x..` paired in order (before, the last name got the first address), a one-line `struct X { R F(...); }; // 0x...` with exactly one method, and member `operator new` / `operator delete` / `new[]` / `delete[]`) → vtables from `build/classes.tsv`
→ relocation analysis: for each annotated function that matches byte-for-byte, the original's
bytes at each relocation give the target → `_<hex>` name suffix. An address that is an
original `jmp [IAT]` thunk becomes an import (our headers declare e.g. `ov_read` without
dllimport). Code addresses → stub aliases; data addresses → labels inside `data.obj` at the
right offset. Names without an address: code → a named stub with address 0, data → a 256-byte
zero placeholder (warning in `build/exe/build.log`).

Several names for one address: when our code defines the function at an address (annotated)
and other units call it under another name (a placeholder `Func_<addr>`, a different signature),
those names become `jmp` thunks to our definition in `stubs.obj` instead of stubs.

### Signatures across names (`tools/declcheck.py`)

Because names resolve by address, the same function can be declared in several units under
different names and signatures, and neither compiler nor linker compares them (a definition
returning `char` called through an `int` declaration crashed the run: garbage upper bits became an
array index). `python3 -I tools/declcheck.py [-v]` collects, from `build/exe/obj` (stale units are
compiled first, as here), every defined and every external symbol, maps each to its original address
with the same resolver as `build.py` (`resolver()`), demangles all names in one `undname.exe` run and
compares every name at an address with our definition there (without one: with each other,
reported as `undefined`, not fatal). Each line shows `file:line` and whether the uses are inside
byte-identical functions (then the original does the same; the types are still wrong).

| Class | Meaning | Fatal |
|---|---|---|
| `RETURN` | caller reads more than the callee sets (`char` vs `int`), other signedness, int vs float (`eax` vs `st0`), value from a `void` function | yes |
| `PARAMS` | callee reads an argument the caller doesn't pass, a narrower or other-kind argument | yes |
| `CALLCONV` | an argument in another place (`ecx` vs stack: member vs free function) or another number of bytes popped | yes |
| `DATA` | one address declared as scalars (or arrays of scalars) of another size or int vs float (a `char` array counts as a byte view) | yes |
| harmless | name only, pointer/class spellings, the caller ignores or narrows the result, extra arguments to a cdecl function, compatible conventions, functions whose address is only taken (callbacks) | no (`-v` lists them) |

A deliberate second view of the same data (e.g. 4 shorts cleared as 2 ints because the original does)
gets `declcheck-ok` and the reason in the declaration's comment. Exit 1 on any fatal difference.
Limits: only names that reach an object file are seen (unused declarations aren't); a class
returned by value and a struct argument are compared by name only.

### Data relocations

Every `.reloc` site inside the data blob:
- points to code we define (annotated) → our symbol; to a libcmt function known from
  `build/libcmt_hits.txt` (`__purecall`, `type_info` methods…) → that libcmt symbol; any other
  code address (game, libraries, CRT, `.text$x` funclets, mid-function) → `Func_<addr>` stub.
- points to data that one of our units defines with a known address → our symbol.
- an address exactly at the end of the original `.data` raw part is the start of `.bss`: labels
  resolve to the section that contains the address first (fixed: a label for `0x95bc00` used to
  land at the end of our `.data` contribution, on top of the next object's data).
- else → section-relative relocation into the blob (keeps the original layout; blob sections
  are 4096-aligned, so page offsets equal the original's).

### Pinned data (our definitions at original addresses)

A data definition of ours with a known original address (decl comment or `_<hex>` suffix, not
COMDAT: vtables and strings keep their own) is *pinned*: `build.py` links a patched copy of the object
(`build/exe/pinned/`) in which that symbol is an undefined external, so it resolves to the label in
the data blob like any extern. Every unit, whatever name or type it declares for the address, and
every blob pointer then sees one object in the original layout, and our dynamic initializers fill
the original storage (`pinned_data` in the build stats). The object's static initial value comes from
the blob (the original's), not from our source.

`python3 -I tools/contribcheck.py src/Audio` audits raw source-data definitions and
compiler contributions before this replacement. It checks declared type extents,
padding and pointer relocations, and inventories unmapped generated artifacts.
See [audio-contributions.md](audio-contributions.md) for coverage limits and reports.

### Excluded data ranges (zeroed in the blob, their relocations dropped)

| Range | What | Why |
|---|---|---|
| `0x8a0000–0x8a03ac` | IAT | the linker builds its own |
| `0x8a03ac–0x8a0b10` | `.CRT$XC*`/`XI*`/`XP*`/`XT*` tables | libcmt has its own; the game's C++ initializers are re-emitted (below) |
| `0x9128ec–0x913ce0` | import directory, ILTs, hint/name table, DLL names | linker-made |

### Function COMDAT selection

Select-any function COMDATs with one annotated owner keep that owner's definition.
The builder discards other copies and their associated sections, changing their
external definitions to references to the retained copy. Ambiguous owners are
reported and left unchanged. Strong duplicate definitions still use the existing
localization path. `comdat-selection.json` records selections; after linking, the
builder checks the map's owner and the retained body against its object code
(relocation fields excluded). This prevents a matching annotated destructor from
being replaced by a different generated wrapper at link time.

### Static initializers

The original `.CRT$XCU` table (`0x8a03b0–0x8a0ad0`, 456 entries, all in
`0x898fa0–0x89d130`, i.e. `.text$yc` after the EH funclets) is re-emitted as `.CRT$XCU` in `data.obj`, so libcmt's `_cinit`
runs them in the original order. Entries we haven't implemented point to `Init_<addr>` stubs
that log `SKIPINIT` and **return** (they are `void f(void)`), so the run reaches `WinMain`.
Compiler-generated `??__E…` functions are exported as `GtaInit_<addr>` in patched
objects. Their object-local `.CRT$XCU` contributions are removed, and each function
is placed in the reconstructed table at its original slot. Hand-written annotated
initializers use the same table. Unmapped generated initializers fail the build:
they must be identified or eliminated at source rather than run at an arbitrary
early position. `initializer-order.tsv` records the ordered original addresses and
linked symbols. Post-link verification checks every pointer, table size and order;
`layout-verification.json` records the result. No game execution is needed for this check.

### Compile failures

`build.py` exits non-zero when any unit fails to compile (it prints `COMPILE FAILED <file>` and
the last errors, and links nothing): a unit left out would silently turn all its functions into
`MISSING` stubs. `./next` then reports `BUILD FAILED (nothing run)` with those errors and does
not start the game.

## Known limitations

- **Data inside library code is only reachable if the library range is carried over.** E.g.
  dinput8.lib's `c_dfDIMouse2` (original `0x8d161c`) points into `.text` at `0x84bd40`; our code
  uses the SDK's `c_dfDIMouse2` / `GUID_SysMouse` instead (unit_77ab10.cpp).

- **CRT data is duplicated, inert.** The original CRT's data stays in the blob (zero-cost to
  keep the layout): `.rdata ~0x911da8–0x9128ec`, `.data ~0x95a550–0x95bb00`, bss around
  `0xd2670c–0xd296b8`, plus scattered pieces (CRT RTTI near `0x8eed40`, locale tables near
  `0x8d4e00`). Nothing live uses it: our code resolves CRT names to libcmt, the blob exports no
  CRT names, and relocation analysis shows the only non-CRT references into the CRT-only data
  come from code (stubbed) or from other CRT data. A clean cut needs name→address for libcmt's
  data (relocation analysis of libcmt objects against the CRT functions in libcmt_hits.txt).
- **Skipped initializers leave globals zero** (vtable pointers of global objects included). A
  later crash on such a global means: implement its initializer (`grep SKIPINIT` in the log).
- EBP walk: frame-less (FPO) functions on the stack (CRT `_initterm`, platform layer) are
  skipped or shown wrong.
- A stdcall function imported by name from a generated import lib would keep its `@N`
  decoration (none yet; `build.py` has a `shortcut:` note).
- Static (file-local) annotated functions can't be targets of data relocations: data pointing at
  them gets a stub.
- Link errors (duplicate symbols between units) stop the build; they're shown and in
  `build/exe/build.log`.

## Files

`tools/exe/build.py` (everything above), `tools/declcheck.py` (signature check), `tools/exe/runtime.c`, `tools/exe/link`,
`tools/exe/next.py`, `./next`. Output in `build/exe/` (safe to delete). In the game folder only
`gta-sa-decomp.exe` and `gta-sa-decomp.log` are written.

## Coverage tracer

`tools/trace/` records which game functions the **original** `gta-sa.exe` executes, in first-hit
order, so we know what our exe needs next (it runs the original unmodified; nothing in the game
folder is written except through the game itself).

```
$ python3 -I tools/exe/build.py              # refreshes build/exe/ours.tsv ("ours" column)
$ python3 -I tools/trace/run.py [--timeout 300] [--keys KEYS] [--all]
$ python3 -I tools/trace/run.py --no-run     # redo the report from the last trace.log
```

- `tracer.exe` (built by `run.py` with `./cl` when `tracer.c` is newer) is a minimal Win32 debugger (`DEBUG_ONLY_THIS_PROCESS`, works under Wine 11; no
  winedbg involved). On process creation it writes `int3` at every address of
  `build/trace/addrs.txt`; on a hit it logs `addr ms thread`, restores the byte and rewinds EIP
  (also for a second thread trapped on the same byte). Every other exception goes back to the game
  (`DBG_EXCEPTION_NOT_HANDLED`), only the loader breakpoint is swallowed. Events are logged as
  `#KEY`, `#THREAD`, `#EXC`, `#ODS` (OutputDebugString), `#MARK`, `#TIMEOUT`, `#EXIT`.
  At the timeout it terminates the game; `run.py` also runs `wineserver -k` on the game prefix.
- `run.py` takes the function starts of `build/functions.tsv` in game code (`0x401000–0x77d704`;
  `--all` = every range), minus addresses that are `.reloc` sites (data inside code), and starts the
  game with scripted input: `--keys` uses the `GTA_AUTOKEYS` syntax, default
  `wait:8000,enter,wait:1500,enter` (Start Game → New Game; the menu is up ~5 s in, the movies are
  skipped by this prefix's settings). The cursor is parked at the window corner while keys run.
- A file `build/trace/trace.log.mark` created during a run is logged as `#MARK <its text>` and
  splits the `game` phase (`game:<text>`), e.g. `echo cutscene > build/trace/trace.log.mark`.
- The game window needs focus: unfocused, WinMain just sleeps. Don't run `wineserver -k` on the
  game prefix (`./next` does) while a trace runs.

Output in `build/trace/`: `trace.log` (raw), `coverage.tsv` (`addr ms thread phase size ours file
unit` = first hit, our `src/` file if annotated or the unit's file, the `units.txt` row),
`summary.txt` (counts per phase, a 10 s timeline, `units.txt` rows sorted by missing functions hit:
the work list to split between agents). Phases: `boot` until the last key, `load` until the first
call of `0x56b890` (the game-world branch of the idle handler `0x54ecc0`, which WinMain state 9
reaches through `0x637a10` → `0x54f000`; it runs only when the menu is off), then `game`.

Limits: only first hits (no counts, no callers); functions Ghidra missed are not traced (their
callers are); timings are slowed by the traps only during the first seconds of each new code path.
