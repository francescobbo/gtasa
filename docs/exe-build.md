# Our own exe: build, run, iterate

`./next` builds `build/exe/gta-sa-decomp.exe` from our sources, runs it in the game folder and
prints the first function the run needs that we haven't written. Implement it in `src/`, run
`./next` again.

```
$ ./next                    # build (incremental) + run + report
$ ./next --no-build         # rerun the last build
$ ./next --timeout 120      # default 60 s; wineserver -k runs afterwards either way
$ python3 -I tools/exe/build.py [-v]   # build only; -v lists every unresolved name
```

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
A crash prints `CRASH <code> at <addr>` plus the same stack walk. Raw log:
`~/Projects/gta-sa/gta-sa-decomp.log`.

## What goes into the exe

| Piece | From | Notes |
|---|---|---|
| our code | every `src/**/*.c*`, project flags, into `build/exe/obj/` | a unit that fails to compile is excluded (warning); its functions become stubs |
| `runtime.obj` | `tools/exe/runtime.c` | stub handlers, crash filter, log; DirectInput GUIDs (`INITGUID`, SDK 7.1 has no dxguid.lib) |
| `stubs.obj` | generated COFF | one stub per function in `build/functions.tsv` we don't define (CRT range excluded), plus every code address the data references |
| `data.obj` | generated COFF | the original `.rdata`, `.data` (+ `.bss` as zero fill), `_TEXT_HA`, `_rwdseg` with the `.reloc` entries turned into COFF relocations |
| `gta.res` | original `.rsrc` | icon, manifest etc.; linked with `/MANIFEST:NO` |
| CRT | real `libcmt.lib` | its `WinMainCRTStartup` calls our `WinMain` |
| imports | SDK 7.1 import libs; generated `vorbisfile.lib`, `xinput1_3.lib` (lib /DEF) | xinput by ordinal 2 as the original; not the SDK's Xinput.lib (xinput9_1_0) |

Link: `tools/exe/link` (Wine wrapper like `./cl`, also `link /lib`), `/SUBSYSTEM:WINDOWS
/DYNAMICBASE:NO /FIXED:NO /SAFESEH:NO /OPT:NOREF /MAP`. No `/DEBUG`: link.exe fails on
mspdb100.dll under Wine (LNK1101), so `next` symbolizes with the `.map`.

### Stubs

`push <record>; jmp _gta_missing`, record = original address + our name. The handler logs
`MISSING`, the caller and an EBP walk, and exits with code 0x4d. Each stub is `Func_<addr>`; if
our code calls the function under a mangled name, that name is an alias at the same stub.
`build/exe/symbols.tsv` lists them (address, Ghidra size, our names).

### Symbol resolution (our undefined externs)

In order: defined by another unit → libraries (`libcmt`, SDK libs: their symbol tables are read)
→ `// 0x...` declaration comments (`relocs.decl_addresses`) → vtables from `build/classes.tsv`
→ relocation analysis: for each annotated function that matches byte-for-byte, the original's
bytes at each relocation give the target → `_<hex>` name suffix. An address that is an
original `jmp [IAT]` thunk becomes an import (our headers declare e.g. `ov_read` without
dllimport). Code addresses → stub aliases; data addresses → labels inside `data.obj` at the
right offset. Names without an address: code → a named stub with address 0, data → a 256-byte
zero placeholder (warning in `build/exe/build.log`).

### Data relocations

Every `.reloc` site inside the data blob:
- points to code we define (annotated) → our symbol; to a libcmt function known from
  `build/libcmt_hits.txt` (`__purecall`, `type_info` methods…) → that libcmt symbol; any other
  code address (game, libraries, CRT, `.text$x` funclets, mid-function) → `Func_<addr>` stub.
- points to data that one of our units defines with a known address → our symbol.
- else → section-relative relocation into the blob (keeps the original layout; blob sections
  are 4096-aligned, so page offsets equal the original's).

### Excluded data ranges (zeroed in the blob, their relocations dropped)

| Range | What | Why |
|---|---|---|
| `0x8a0000–0x8a03ac` | IAT | the linker builds its own |
| `0x8a03ac–0x8a0b10` | `.CRT$XC*`/`XI*`/`XP*`/`XT*` tables | libcmt has its own; the game's C++ initializers are re-emitted (below) |
| `0x9128ec–0x913ce0` | import directory, ILTs, hint/name table, DLL names | linker-made |

### Static initializers

The original `.CRT$XCU` table (`0x8a03b0–0x8a0ad0`, 456 entries, all in
`0x898fa0–0x89d130`, i.e. `.text$yc` after the EH funclets) is re-emitted as `.CRT$XCU` in `data.obj`, so libcmt's `_cinit`
runs them in the original order. Entries we haven't implemented point to `Init_<addr>` stubs
that log `SKIPINIT` and **return** (they are `void f(void)`), so the run reaches `WinMain`.
Our own units' initializers (compiler-generated `??__E…`) run too, before the original ones
(link order), and they stop at missing functions like any other code.

## Known limitations

- **CRT data is duplicated, inert.** The original CRT's data stays in the blob (zero-cost to
  keep the layout): `.rdata ~0x911da8–0x9128ec`, `.data ~0x95a550–0x95bb00`, bss around
  `0xd2670c–0xd296b8`, plus scattered pieces (CRT RTTI near `0x8eed40`, locale tables near
  `0x8d4e00`). Nothing live uses it: our code resolves CRT names to libcmt, the blob exports no
  CRT names, and relocation analysis shows the only non-CRT references into the CRT-only data
  come from code (stubbed) or from other CRT data. A clean cut needs name→address for libcmt's
  data (relocation analysis of libcmt objects against the CRT functions in libcmt_hits.txt).
- **Skipped initializers leave globals zero** (vtable pointers of global objects included). A
  later crash on such a global means: implement its initializer (`grep SKIPINIT` in the log).
- Order of our initializers vs. the original ones differs (ours run first).
- EBP walk: frame-less (FPO) functions on the stack (CRT `_initterm`, platform layer) are
  skipped or shown wrong.
- A stdcall function imported by name from a generated import lib would keep its `@N`
  decoration (none yet; `build.py` has a `shortcut:` note).
- Static (file-local) annotated functions can't be targets of data relocations: data pointing at
  them gets a stub.
- Link errors (duplicate symbols between units) stop the build; they're shown and in
  `build/exe/build.log`.

## Files

`tools/exe/build.py` (everything above), `tools/exe/runtime.c`, `tools/exe/link`,
`tools/exe/next.py`, `./next`. Output in `build/exe/` (safe to delete). In the game folder only
`gta-sa-decomp.exe` and `gta-sa-decomp.log` are written.
