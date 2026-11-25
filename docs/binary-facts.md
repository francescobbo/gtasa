# What we know about gta-sa.exe (and how we know it)

## Build

- **Compiler:** MSVC 16.00.40219.01 (VS2010 SP1). Our `.obj` carries `@comp.id` `0x00ab9d1b`
  (prodid 171 = C++, build 40219), the same as 503 objects in the exe's Rich header
  (171 C objects: prodid 170).
- **Flags:** `/O2 /Oy- /Gy /EHsc /GS-`.
  - `/Oy-`: 80–99% of game functions start with `push ebp; mov ebp,esp`.
  - `/EHsc`: dtors set up `fs:0` EH frames. `/GS-`: with `/GS` those frames get a
    `__security_cookie` xor; the original has none (`0x50e040`).
- **No LTCG:** a `/GL` build shows Rich prodid 174/175; the exe has none.
- **Linker:** no identical-function folding (`0x451250` = `0x451270`, both present); no `/OPT:REF`
  (unreferenced functions are linked in).
- **Symbols:** none shipped. PDB path only: `F:\GTASA_PC\sa\sa_pc\sa_PC_fin_d3d9.pdb`.
  ~557 RTTI class names: vtable[-1] → Complete Object Locator → +0xc type descriptor → name at +8.
  Only classes with vtables have RTTI.
- Ghidra finds 20,797 functions but misses some reached only by `jmp`/untyped vtables
  (e.g. `0x50e7f0`). Disassemble whole ranges.

## Address space

Link order: game objects → static libraries → CRT → `.text$x`.

| Range | Funcs | What |
|---|---|---|
| `0x401000–0x77d704` | ~15k | Game code (`/Oy-`). Ends with the `WinMain` file (`0x77c230–0x77d704`, `WinMain` = `0x77ce70`). |
| `0x77d704–0x7986b0` | | **RenderWare 3.6** (static, no frame pointers, calls no imports). |
| `0x7986b0–0x7f5b85` | | D3DX (static), incl. HLSL compiler/assembler. No shader sources anywhere. |
| `0x7f5b85–0x840ca0` | | libpng 1.0.12 + zlib, and more RenderWare (D3D9 driver: engine init `0x8279b0`, raster create `0x82fa80`). Split not mapped. |
| `0x841eb0–0x852efd` | | QuickTime static glue (QTMLClient: selector stubs, dispatcher `0x95a34c`) + CPU detection. |
| `0x85325f–0x883308` | 1,038 | CRT (`libcmt.lib`, same compiler; 666 identified in `build/libcmt_hits.txt`). Link, don't decompile. |
| `0x883308–0x89df32` | 4,471 | `.text$x` EH funclets, generated from game functions. |
| `_rwcseg` `0x89f000` | 8 | Section named after RenderWare; candidate for old-MASM objects. |

- **Frame-pointer test:** share of functions starting with `55 8b ec` per region separates `/Oy-`
  game code from libraries.
- **RTTI clusters:** a class's own vfuncs + ctors cluster in its unit. 1–3 function "class units" are
  usually inline virtuals emitted elsewhere. `CEvent*` = one ~361-function block `0x4b3370–0x4b9905`.
- Data follows the same per-object grouping: unit-local constants sit next to the unit's vtable
  (`44.0` at `0x8ad708`); `__real@` constants are merged across objects.

## Entry point

- PE entry `0x858ea8` = CRT `WinMainCRTStartup` → `__security_init_cookie` (`0x86d940`) → CRT startup
  `0x858d3b`, which calls `WinMain(0x400000, NULL, cmdline, nShow)` at `0x858e50`.
- `WinMain` `0x77ce70` (2,148 bytes, 106 calls, one jump-table switch): window/system setup, loads
  `gta_sa.set`, then the message loop with a state machine on the global at `0xd19020`:
  0 start → 1 `movies\Logo.mpg` → 2/4 play until key/pad pressed → 3 `GTAtitles(GER).mpg`
  (GER when language is 7 or 12) → 5 game init / front end → 6–9 front end and game loop.

## Libraries and imports

- C++ standard library (`libcpmt.lib`): effectively unused (3 functions, also in libcmt).
- Vorbis/Ogg: DLLs next to the exe (`vorbis.dll` = libVorbis I 20030909, likely 1.0.1).
- Windows Media: `wmvcore.dll` loaded dynamically (`0x512720`, handle `0xbfb098`, `WMCreateSyncReader`).
- QuickTime: loaded via the static glue; `CAEQTDecoder` is Apple's "ConvertMovieSndTrack" sample.
- User Tracks feature (`\User Tracks\`, `sa-utrax.dat`, `.mp3 .wma .ogg .wav .m4a .aac`) is what the
  WMA/QT decoders are for.

## Hand-written assembly

- 67 VS2010 MASM objects: all appear to be CRT (71 asm functions found from libcmt).
- 9 objects from MASM 6.14/6.15 (VC6 era, build ids 8444/8803 – mapping from memory): third-party,
  not located. Inline `__asm` in game code not checked.
- Other old objects (VC6 / VS2003 / VS2008 builds) are prebuilt third-party libraries.

## RenderWare

- RW 3.6 is statically linked: 90 `$Id: //RenderWare/RW36Active/rwsdk/<dir>/<file>.c#1 $` strings
  (e.g. at file offset `0x4be2c8`) give real RW source file names.
- Rockstar patched some RW functions into jumps into game code (`0x82a7a0` = `jmp 0x4d3e60`), and
  RW calls game functions back (`0x82fa80` → `0x4d6fd0`).
- Not decompiled: the exe build copies its machine code (`docs/exe-build.md`).

## CRT callees of game code (not in libcmt_hits.txt)

Identified by masked bytes against `msvc/lib/libcmt.lib` plus what the ambiguous candidates call, or by the
callers inside located libcmt functions (2026-11 harvest3; also in `tools/lowhang/lift.py` `CRT`/`FCRT`):

| Address | Function | Evidence |
|---|---|---|
| `0x8533b5` | `operator delete[]` (`??_V`) | `mov edi,edi; push ebp; mov ebp,esp; pop ebp; jmp ??3`; also tools/exe CRT_MANUAL |
| `0x855f40` / `0x856580` | `memcpy` / `memmove` | identical bytes; libcmt functions calling `_memcpy` (6 sites) reach 0x855f40, `_memmove` (3) 0x856580 |
| `0x8533d0` | `strchr` | `_strchr` callers in libcmt reach it |
| `0x8559f4` | `_stricmp` | same bytes as `_wcscoll`; its callee 0x8558fb matches only `___ascii_stricmp` |
| `0x853d40` | `__CIsqrt` | 20-byte `_default` stub shape shared by 6 `_CI*`; the game calls it 842 times and has no `fsqrt`; MSVC 10 compiles `sqrt` to `call __CIsqrt` |
| `0x854700` | `__CIatan` | SSE2 dispatcher jumps to 0x861570 = `__CIatan_pentium4` (unique) |
| `0x858970` | `__CIlog` | dispatcher; the x87 fallback uses `fldln2; fyl2x` (log10 is 0x855090) |
| `0x8547ea` | `__CIatan2` | `mov edx,<descriptor "atan2">; jmp 0x861910` = `__cintrindisp2` (unique) |

## Not found yet

- Real file names (no `__FILE__` strings); unit names are inferred from classes.
