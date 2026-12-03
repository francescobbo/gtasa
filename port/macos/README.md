# Native macOS port (branch `macos-port`)

Goal: the decompiled game code (`src/`) built natively for arm64 macOS, using the original game's
data files. Not Wine, not Rosetta: macOS cannot run 32-bit x86 code at all, so every byte comes from
source.

## Build

```
python3 -I port/macos/check.py [--errors]          # syntax check of every unit, build/macos/check.tsv
cmake -S port/macos -B build/macos/cmake -G Ninja
ninja -C build/macos/cmake                          # -> build/macos/cmake/libgta_game.a (arm64)
```

## Rules for source changes (the MSVC build must not change)

- `./match` cannot run on a Mac without the exe and MSVC. Every edit in `src/` or `include/` for the
  port must leave the MSVC 2010 output unchanged. Run `./match`, `relocs.py` and `declcheck.py` on the
  decomp machine before merging into `main`.
- Edits that produce the same type for MSVC go in directly: `size_t` for `unsigned int`, `DWORD` for
  `unsigned long`, `|| sizeof(void*) != 4` in the size checks (they check the 32-bit layout only).
- Code that cannot be the same goes behind `#ifdef GTA_PORT` (defined by `compat/msvc.h`, which only the
  port force-includes). Inline asm, `naked` thunks and register-passed arguments are handled this way.
  Keep each `// 0x…` annotation directly above the MSVC signature: the tools read the next line.
- When the port cannot know a value (a register the caller sets up outside our source), the port code
  calls `GTA_PORT_TODO("why")`, which stops at run time. List: `grep -rn GTA_PORT_TODO src`.

## Compat headers (`compat/`)

Minimal `windows.h`, `d3d9.h`, `dsound.h`, `dinput.h`, `Xinput.h`, `ddraw.h`, `wmsdk.h`, `shlobj.h`,
DirectShow (`strmif.h`, `control.h`): only what `src/` uses. Windows types keep their widths on LP64
(`DWORD`/`LONG` = 32 bits, handles = pointers). COM interfaces list only the methods that are called, in
our own order: the port's platform layer implements them, so the vtable does not need the SDK order.

Dialect: the sources are MSVC 2010 C++. `-fms-compatibility` accepts three things that standard C++
rejects: `goto` past an initialised local (18), `false` as a null pointer (26 calls), `&` of a
returned temporary (8). It also defines `_MSC_VER`, which the macOS SDK must not see (`-U_MSC_VER`,
`-fgnuc-version`). Fixing those 52 places in the source would let the flag go.

## Phases

| # | Phase | State |
|---|---|---|
| 1 | Every `src/` unit compiles for arm64 | **done**: 416/416, `libgta_game.a` |
| 2 | 64-bit correctness | ~3,150 pointer→`int` casts, 403 `operator new(0x..)` with 32-bit sizes, 222 `long` |
| 3 | Link: one definition per symbol | 15,573 undefined: ~9.2k data/C names, ~6.4k C++ functions (many are per-unit aliases of one address) |
| 4 | RenderWare: librw (GL3 backend first) instead of the original's RW bytes | not started |
| 5 | Platform layer: SDL3 window/input, OpenAL or SDL audio, file paths, threads | not started |
| 6 | First frame, then Metal (SDL3 GPU) | not started |

### Phase 2 notes

- Pointer truncation: `-Wpointer-to-int-cast` / `-Wvoid-pointer-to-int-cast` list them. Most are
  `(int)ptr` address arithmetic in drafts; use `uintptr_t` or real pointer arithmetic.
- `operator new(0x20)` etc.: replace with `sizeof(T)` (same bytes for MSVC when the size check holds).
- Structs read straight from game files (IPL/COL/IFP/DFF streams, save games) must keep their 32-bit
  layout: no pointers in them, or a load step that converts.
- Pools index objects by fixed strides (`0x7c4` per ped, ...): those become `sizeof(T)`.

### Phase 3 notes

The Windows exe resolves every name through the original's addresses (`tools/exe/build.py`). The port
needs: (a) aliases of one address collapsed to one definition (`tools/dealias.py` helps); (b) globals
defined with their initial values from the original's `.data`/`.rdata` (a generator, like `data.obj`,
but emitting C++ definitions, with pointers in data turned into symbol references); (c) functions not yet
written: none may remain.
