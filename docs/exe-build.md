# Our own exe: build, run, iterate

```
$ ./game                              # build (incremental) -> build/exe/gta-sa-decomp.exe
$ ./game --to DIR                     # build and copy the exe to DIR
$ ./game run                          # build, run, report a crash or a freeze
$ ./game run --no-build               # run the last build
$ ./game run --timeout 120            # stop after 120 s and report where the game was
```

`run` plays from `build/exe/` with the game folder (`GTA_DIR`, default `~/Projects/gta-sa`) as the working
directory, and writes nothing there except what the game itself writes. Wine finds a native `d3d9.dll` only next to
the exe, so `run` links the game folder's copy into `build/exe/`. With `--to DIR` the exe is copied to DIR and DIR is
the game folder. There is no time limit without `--timeout`. The build stops when our code calls a function that
nobody defines.

If a worktree symlinks its build directory to another checkout, its executable,
map, and object cache use a worktree-specific subdirectory under
`build/exe/worktrees/`. The shared build metadata remains available. Use a separate directory per worktree if setting `GTA_EXE_BUILD_DIR`.

## Reports

- **Crash:** `CRASH <code> at <address>`, registers and the call stack: our symbol, its object file and the original address. A CRT invalid-parameter report
  (`_invoke_watson`, which under Wine would start a debugger and hang) is logged as `CRASH c0000417`.
- **Freeze:** `HANG at <address>` and the call stack, when no frame ends for `GTA_STALL` seconds (default 10), and at
  the end of `--timeout` (`game.py` sets `GTA_WATCHDOG` to 10 s less).
- **NaN:** `./game run --fpe` (`GTA_FPE=1`) unmasks the x87 invalid-operation exception once frames run. The first
  instruction that makes a NaN stops the game as `CRASH c0000090` plus `FPU fault at <address>` (Wine needs the FXSAVE
  area set too, else it reports SSE traps).

The raw log is `gta-sa-decomp.log` next to the exe. Functions without a frame pointer (parts of the CRT, the platform
layer) are missing from the stack or shown wrong.

## What goes into the exe

`tools/exe/build.py` compiles what changed and links. Nothing is patched in or resolved by address: a function or a
global that nobody defines is a link error.

| Piece | From | Notes |
|---|---|---|
| our code and data | `src/**`, project flags, into `build/exe/obj/` | our definitions are the storage of every global; a unit that fails to compile stops the build |
| libpng, zlib, libjpeg, RenderWare's assembly | `third_party/` | the unused HASP library stays out |
| RenderWare, QuickTime glue | `build/libs/*.obj` | `tools/extract_libs.py`, below |
| icon, manifest | `build/libs/gta.res` | the same script; linked with `/MANIFEST:NO` |
| CRT, Windows, D3DX | `libcmt.lib`, SDK 7.1, DirectX 9.0 SDK | the CRT's `WinMainCRTStartup` calls our `WinMain` |
| vorbisfile, xinput1_3, eax, ddraw | import libraries made from `DLLS` in `build.py` | no SDK here has them. xinput by ordinal 2, as the original. Stdcall names lose their `@N` in the import (`undecorate_stdcall`) |
| `runtime.obj`, `marks.obj` | `tools/exe/runtime.c`, `MARKS` in `build.py` | crash and freeze reports, test helpers; DirectInput GUIDs (SDK 7.1 has no dxguid.lib) |

For Wine runs, `build.py` defines `GTA_WINE_CDSTREAM_WORKAROUND` for `CdStream.cpp` only: `CdStreamSync` and
`SyncAllChannels` recheck completion every 10 ms to handle a missed semaphore signal during loading. The default
source and `./match` use the original infinite wait.

No `/DEBUG`: link.exe fails on mspdb100.dll under Wine (LNK1101), so reports are symbolized with the `.map`.

### The extracted libraries

We have neither source nor a `.lib` for RenderWare 3.6 and the QuickTime glue. `tools/extract_libs.py` takes their
code and data out of `gta-sa.exe` into relocatable objects (`LIBS` there and `LIBCODE` in `tools/exe/original.py` hold
the address ranges). `build.py` runs it when the objects are missing or `tools/library_names.txt` is newer.

`tools/library_names.txt` names every address through which the libraries and the rest of the game touch each other:
library functions and data that we use, and what the libraries use of ours, the CRT, D3DX, libpng and Windows.

- **"unresolved external symbol" for a library function:** find its address, add a line. An address can have several
  names, because our headers declare some functions with more than one signature.
- **A function that RenderWare calls was renamed in `src/`:** change its line.
- **A global that RenderWare writes** belongs to the library: declare it `extern` in `src/`, do not define it.

`tools/tests/test_extract_libs.py` relocates the objects back to their original addresses and compares every byte and
every name.

### Second names

A few callers match the original only when they call a function under another name or signature, for example to stop
the compiler from merging two calls. `tools/exe/second_names.txt` lists these names, and the linker joins them
(`/ALTERNATENAME`). Another linker needs its own way to do that.

### Functions defined in several units

The original inlines many constructors and destructors into several units, so our units define them again as `inline`.
Microsoft's linker refuses an inline copy next to a normal definition, and between two inline copies it takes the
first. `select_comdats` (`tools/exe/object_selection.py`) keeps the definition that the source annotates with the
address, and turns the other copies into references to it, in patched objects (`build/exe/selected/`). Two normal
definitions are an error in `src/` (LNK2005): keep one, declare it `extern` in the other unit.

### C++ initializers

The original runs 456 initializers (`0x898fa0–0x89d130`), in address order. Ours are the same 456, generated by the
compiler from the definitions of our globals. A plain function with an initializer's address is an error: nothing would
call it.

The order is the link order, and in a file the order of the definitions. `build.py` links the units in the order of
their first initializer. That differs from the original in some places, because some of our files hold several original
objects (each has its own `gGameAccelerationConstX10_*`). It does not matter for these: no pair in another order writes
data that the other one uses. Keep `gCamera` before `gIdleCam`, and `gWaterCannons` before `gWeatherAudio`.

### Data bugs that `./match` cannot see

- Code that reaches one global through its neighbour (`&gFirst + 1`, an array declared too short) has the right bytes,
  but in our exe the neighbour is somewhere else.
- A wrong initial value of a global: `tools/contribcheck.py` compares them with the original
  ([audio-contributions.md](audio-contributions.md) has its limits).

### Signatures across names (`tools/declcheck.py`)

The same function can be declared in several units under different names and signatures (a definition
returning `char` called through an `int` declaration crashed the run: garbage upper bits became an
array index). `python3 -I tools/declcheck.py [-v]` collects, from `build/exe/obj` (stale units are
compiled first, as here), every defined and every external symbol, maps each to its original address
with `resolver()` of `tools/exe/addresses.py` (annotations, `// 0x...` comments, and the relocations of matching functions), demangles all names in one `undname.exe` run and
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

## Test helpers

### Milestones (test only)

`MARKS` in `build.py` maps an original address to a label (now `0x56b890: FIRST_FRAME`, the first
in-game world render, and `0x637290: FIRST_PRESENT@FIRST_FRAME#2`: a dependent label only counts calls
after its dependency fired and logs at the n-th; it stays armed (int3 restored by a single step) and its
count is logged as `MARKCOUNT <name> <n> <ms>` with every DUMP, i.e. on a stop: the frames presented).
`0x5cac20: FIRST_CUTSCENE_CLEANUP` marks entry into cleanup after the first cutscene.
Lines
carry the ms since start. `marks.obj` exports `_gta_marks` ({our function, label} pairs); at
startup `runtime.c` replaces the first byte of each with `int3`, and a vectored handler logs
`<label> <addr> <ms>` at the first call, puts the byte back and resumes there (behaviour unchanged).
`./game run` prints it as `MILESTONE`.

### Scripted input (test only)

`GTA_AUTOKEYS` (opt-in, read by `runtime.c`) is a comma list of `wait:<ms>` and key names (`enter`,
`esc`, `space`, `up`, `down`, `left`, `right`). A thread posts `WM_KEYDOWN`, then after 100 ms
`WM_KEYUP`, to the game's visible window, so the keys go through the real window procedure and
keyboard state; nothing in the game is set directly. Each key is logged as `AUTOKEYS <key>`.
While it runs, the cursor is parked at the window's top-left corner every 50 ms (`SetCursorPos`), so
mouse hover cannot change the menu selection the keys act on (it moves the real cursor during a run).
`game.py` passes the environment through, e.g. to start a new game from the front end:
`GTA_AUTOKEYS="wait:8000,enter,wait:1500,enter" ./game run` (main menu → Start Game → New Game, which
starts directly from the main menu; keys sent before the menu has opened, about 5 s in, are lost).

`./game run` uses the game's native D3D9 DLL by default. To select Wine's built-in D3D9 for a
resolution-change test, run `WINEDLLOVERRIDES=d3d9=b ./game run`. The two backends may enumerate
different video modes. Use an isolated user files directory when comparing them, since
`gta_sa.set` stores the selected mode as an index.

`GTA_EXE_BUILD_DIR` sets where both the build and runner look for generated executable files.
Use a separate path when another worktree shares the normal build directory.

### Memory dumps and write watch (test only)

`GTA_DUMP="9e0cb0,9e0cb4"` (hex addresses in our exe, see the `.map`) logs each dword as
`DUMP <addr> <value>` on a HANG or CRASH. `GTA_WATCH="9e0cb0"` makes that address's page read-only
from startup; every write to the dword is logged as `WATCH write by <eip>` plus an EBP walk (first
16), other writes to the page are let through by unprotecting it for one single step. (Hardware
debug registers did not fire under Wine, hence the page trick.) Found the stray `memset` of a literal
original address that cleared the pool pointers (`0x43a850`).

## Files

`./game` → `tools/exe/game.py` (build, copy, run, report) → `tools/exe/build.py`. `tools/exe/runtime.c` is linked into the
exe; `tools/exe/link` runs the linker under Wine. Output in `build/exe/` (safe to delete).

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
  game prefix (`./game run` does) while a trace runs.

Output in `build/trace/`: `trace.log` (raw), `coverage.tsv` (`addr ms thread phase size ours file
unit` = first hit, our `src/` file if annotated or the unit's file, its row from `tools/units.py`),
`summary.txt` (counts per phase, a 10 s timeline, units sorted by missing functions hit:
the work list to split between agents). Phases: `boot` until the last key, `load` until the first
call of `0x56b890` (the game-world branch of the idle handler `0x54ecc0`, which WinMain state 9
reaches through `0x637a10` → `0x54f000`; it runs only when the menu is off), then `game`.

Limits: only first hits (no counts, no callers); functions Ghidra missed are not traced (their
callers are); timings are slowed by the traps only during the first seconds of each new code path.
