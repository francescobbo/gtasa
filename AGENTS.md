# gta-sa-decomp

Matching decompilation of **GTA San Andreas, Steam v3.0** (`gta-sa.exe`, built 2014-12-01).
Goal: C++ source that compiles to byte-identical functions, organised into the
original object files (one `.cpp` per original `.obj`), so that one day the
whole exe can be relinked.

The target exe is not copied here. Tools read `~/Projects/gta-sa/gta-sa.exe`
(override with `GTA_EXE=/path/to/gta-sa.exe`).

## Layout

| Path | What |
|---|---|
| `src/<area>/<Name>.cpp` | Reconstructed source, one file per original object (`unit_<addr>.cpp` until the class is clear). Folders (`audio/` …) are our own grouping; the original layout is unknown. |
| `include/` | Shared headers (class layouts). |
| `match` | `./match [addr]` – compile + byte-compare. No addr = check everything. |
| `decomp` | `./decomp <addr>…` – Ghidra's pseudo-C for a starting draft. |
| `cl` | MSVC 16.00.40219.01 (VS2010 SP1) under Wine. Takes normal `cl` flags; paths must be `Z:\...` form. |
| `tools/match.py` | The matcher (COFF/PE parsing, reloc masking, diff). |
| `tools/libscan.py` | Finds a `.lib`'s functions in the exe (used for the CRT map). |
| `tools/ghidra/Decomp.java` | Headless Ghidra script behind `./decomp`. |
| `tools/ghidra/ExportFunctions.java` | Writes `build/functions.tsv` (every Ghidra function: entry, size, name). |
| `tools/classmap.py` | RTTI → `build/classes.tsv`: class, vtable, bases, vtable writers (ctors/dtors), slots (`*` = inherited). |
| `tools/unitmap.py` | Proposes object boundaries → `units.txt`. |
| `units.txt` | **Curated** unit map (address range → unit). Generated once, then edited by hand as matching proves things. |
| `msvc/` | Compiler, headers, libs (from KB2519277, see below). Not source – don't edit. |
| `prefix/` | Wine prefix for the compiler. |
| `ghidra/` | Analyzed Ghidra project. |
| `docs/` | Reference notes, e.g. `docs/audio-formats.md` (stream XOR key, sfx bank layout). |
| `build/` | Generated `.obj` files and `libcmt_hits.txt` (CRT map). Safe to delete. |

## The loop

1. Pick a function (see *What to work on*).
2. `./decomp <addr>` for a draft. Treat it as a hint about control flow, not as source:
   it renders `bool` returns as `CONCAT31(...)`, structs as raw offsets, etc.
3. Write the function in the right unit, with the annotation comment right above it:
   ```cpp
   // 0x4b2380
   void CThing::SetBit5(bool v) { bit5 = v; }
   ```
   For overloads/operators add the mangled name: `// 0x4b2380 target: ?SetBit5@CThing@@QAEX_N@Z`.
4. `./match <addr>` – prints a side-by-side instruction diff on mismatch, exit code 0 on match.
5. Iterate on the **source shape** first, flags last.
6. Run `./match` (all) before finishing to make sure nothing else broke.

## Conventions

- **Names need evidence.** Use `field_<hexoffset>` and placeholder method names unless a name
  comes from the binary (RTTI class names, strings) or a source we actually checked. Note the
  source next to the name. Don't fill classes in from memory.
- **Layouts come from the binary.** Only declare what a matched function proves; comment the
  offset (`// +0xc`).
- **Units:** functions in a unit go in address order. Rename a unit after its class (`AEWaveDecoder.cpp`) as soon as the class is clear, noting that the name is inferred unless a string proves it. Status lives in `units.txt`: `wip` until every function in the range matches, then `done`.
  contiguous block is probably one original `ClassName.cpp`; rename the unit when known.
- Inline functions used by several units go in `include/`.

## What we know

- **Compiler:** MSVC 16.00.40219.01 (VS2010 SP1). Verified: our `.obj` carries `@comp.id`
  `0x00ab9d1b`, the same as 503 objects in the exe's Rich header.
- **Flags:** `/O2 /Oy- /Gy /EHsc /GS-` (default in `match`). Frame pointers are kept (`push ebp; mov ebp,esp`).
  `/EHsc`: dtors set up `fs:0` EH frames to unwind base dtors. `/GS-`: with `/GS` those frames get a
  `__security_cookie` xor, the original has none (`0x50e040`).
- **No LTCG:** a `/GL` build shows Rich prodid 174/175; the exe has none. Each function depends
  only on its own `.cpp` and headers. Same-file inlining still happens.
- **Linker** does not fold identical functions (`0x451250` and `0x451270` are identical and both exist).
- **Source shape matters:** `return x == 0;` and `if (x) return false; return true;` give
  different code (`0x44ac20`). Try equivalent spellings before touching flags.
- **Frame pointer is not universal:** functions with no stack args and no locals get no
  `push ebp` even under `/Oy-` (`0x50e7e0`, `0x50e810`). Not a flag change – don't chase it.
- **Unsigned → floating point:** `fild` + `jns` + `fadd 2^32` is an unsigned conversion. The
  constant's width tells the target type: `fadd DWORD` = `(float)u`, `fadd QWORD` = `(double)u`.
  Float math is kept on the x87 stack without rounding stores (default `/fp:precise` is fine).
- **Destructors:** a virtual dtor yields `??1X` (real dtor) plus compiler-generated `??_GX`
  (scalar deleting dtor, the vtable slot). Annotate `??_G` with `target:` and no body.
- **Ghidra misses functions** that are only reached by `jmp` or through vtables not yet typed
  (e.g. dtor `0x50e7f0`). Always disassemble the whole unit range, not just `functions.tsv` entries.
- **Shared constants:** `__real@` constants (e.g. `1000.0`, `2^32`) are merged across objects;
  constants unique to a unit sit next to its vtable/data (`44.0` at `0x8ad708`).
- **No `/OPT:REF`:** unreferenced functions are linked in (`0x50e0b0`, `0x50e3d0`: no call, no pointer
  anywhere). Every function in a unit's range must be written, dead or not.
- **Statement order matters for stores:** the compiler keeps much of the source order of member
  stores. When only store order differs, brute-force the permutations (see `build/try3.py` pattern).
- **Imports:** Vorbis/Ogg are DLLs next to the exe (`vorbis.dll` = libVorbis I 20030909), called via
  import-lib thunks (`call rel32` to `jmp [iat]` stubs at ~`0x84c83c`). Declare them plain `extern "C"`,
  not `dllimport`. Nothing to decompile there.
- **Shared zero register** (`0x50e130` CAEVorbisDecoder::Initialise): original keeps 0 in `ebx`
  (`xor ebx,ebx`, `push ebx`, `cmp [..],bl`). Flags, control-flow shapes, bool/char types and plain
  result variables don't produce it. A zero-initialised local aggregate used for every zero does
  (matches) – unidiomatic, so the natural source is still unknown. Watch for this pattern elsewhere.
- **Parallel agents:** stage explicit paths (`git add <files>`), never `git add -A`, while another
  agent works in the tree.
- **Unreferenced functions are usually out-of-line copies of inlines.** MSVC emits a COMDAT copy of
  an inline function even when every call is inlined: Windows SDK inlines (`IsEqualGUID`,
  `HRESULT_FROM_WIN32`), implicit ctors of COM interfaces (`mov eax,ecx; ret`), inline ctor/dtor of a
  file-scope global, and inline getters called from an inline virtual. Explains the "dead" trivial
  functions inside units. A `??_G` appears even for a non-virtual dtor.
- **Calling an inline vs writing its body differs:** `Seek(0, SEEK_SET)` matched where the inlined
  `SetFilePointer` call didn't (`CAEDataStream::Initialise`). Prefer calling the helper.
- **Constant on the left matters:** `noErr == err`, `IID_IUnknown == riid` produce different code
  (zero in a register, argument order) than `err == noErr`. Same "materialised zero" family as the
  Vorbis `ebx` case – try it before aggregate tricks.
- **Loop rotation:** a plain `while (done < size)` gets its test duplicated; the original kept one test
  at the top. `HRESULT hr = S_OK; while (SUCCEEDED(hr) && done < size) { hr = ...; }` reproduces the
  un-rotated shape (`0x5123d0`).
- **Branch layout:** `if (SUCCEEDED(x)) {...} else {...}` vs early return changes block order; nested
  success-ifs merge all `return false` paths into one.
- **Release idiom used throughout:** `if (p) p->Release(); p = NULL;` (the NULL store is outside the if).
- **Local sizes shift the frame:** an unused local struct must have its exact original size (0x44 for
  `ExtendedSoundComponentData`) or every other local moves.
- **Original bugs are kept** (uninitialised handle in `CAEQTDecoder::GetSoundDescriptionInfo`, wrapping
  clamp in `CAEDataStream::FillBuffer`) – mark them `// sic`.
- **Third-party APIs:** QuickTime calls go through static glue stubs (cdecl, `mov eax,selector; jmp
  [dispatcher]`), declared in `include/qtml_min.h` with real names where evidence exists.
  `CAEQTDecoder` is Apple's "ConvertMovieSndTrack" sample nearly verbatim. Windows Media: real
  `wmsdk.h` interfaces; `wmvcore.dll` is loaded dynamically (`0x512720`, handle `0xbfb098`).
- **Audio units so far** (`src/audio/`): AEWaveDecoder, AEStreamingDecoder (done); AEVorbisDecoder,
  AEDataStream, AEQTDecoder, AEWMADecoder (wip, see `units.txt`). 93/95 functions match.
- **Symbols:** none shipped (PDB path only: `F:\GTASA_PC\sa\sa_pc\sa_PC_fin_d3d9.pdb`).
  ~557 RTTI class names: vtable[-1] → Complete Object Locator → +0xc type descriptor → name at +8.
  Ghidra applies these (e.g. `CEventInWater::vftable`).
- **Static CRT** (`libcmt.lib`, same compiler) occupies ~`0x853000–0x8833ff`: 666 functions
  identified (`build/libcmt_hits.txt`, regenerate with `python3 -I tools/libscan.py msvc/lib/libcmt.lib`).
  Never reconstruct these; link the lib.
- **Hand-written assembly:** the 67 VS2010 MASM objects all appear to be CRT. 9 more objects
  from old MASM (6.14/6.15 era, likely third-party such as RenderWare) – not located yet.
  Inline `__asm` in game code not yet checked.
- Other old objects (VC6 / VS2003 / VS2008 builds in the Rich header) are prebuilt third-party
  libraries – match last, if ever.

### Address space (what is where)

Ghidra finds 20,797 functions. Link order is game objects → static libraries → CRT → `.text$x`:

| Range | Funcs | What |
|---|---|---|
| `0x401000–0x77c230` | ~15k | Game code. 80–99% of functions have `push ebp; mov ebp,esp` (`/Oy-`). |
| `0x77c230–0x7986b0` | | Game platform layer (WinMain-ish: movies, CD check, `gta_sa.set`), **no frame pointers** – different flags, maybe C (RW skeleton?). Unconfirmed. |
| `0x7986b0–0x7f5b85` | | D3DX (static): includes the HLSL compiler/assembler. No shader sources exist in exe or game dir. |
| `0x7f5b85–0x840ca0` | | libpng 1.0.12 + zlib. |
| `0x841eb0–0x853000` | | CPU detection (`GenuineIntel`…), maybe RenderWare. |
| `0x85325f–0x883308` | 1,038 | CRT (libcmt). |
| `0x883308–0x89df32` | 4,471 | `.text$x` EH funclets: generated by the compiler from game functions with C++ EH. Never hand-written; they match when their parent matches. |
| `_rwcseg` `0x89f000` | 8 | Separate code section named after RenderWare; candidate for the old-MASM objects. |

- **Frame-pointer test**: share of functions starting with `55 8b ec` per region separates our
  `/Oy-` game code from libraries/other flags. Cheap and reliable for finding boundaries.
- **RTTI clusters**: a class's own vfuncs + ctors cluster in its unit. The `CEvent*` classes
  form one ~361-function block at `0x4b3370–0x4b9905` (probably one original file).
  Tiny "class" units of 1–3 functions are usually inline virtuals emitted into whatever object
  used them first – not real units.
- RenderWare itself not located yet.

## Next steps

Done: git, class map, first unit map.

1. **More whole units.** First done: CAEWaveDecoder. Next: sibling decoders (CAEVorbisDecoder, CAEWMADecoder, CAEQTDecoder) and CAEStreamingDecoder. Pick small clean blocks and match every function in
   it, in address order. Expect to learn: same-file inlining, `/GS`, float model.
2. **Settle open flags** (`/GS`, floating point model) as soon as a function needs them.
3. **Verify relocations.** `match` currently ignores relocated bytes, so a reference to the wrong
   global still matches. Once we have a symbol map, check that each reloc points at the right address.
4. **Refine `units.txt`**: data-reference clustering for the `?` gaps; the big class-less gap
   `0x70a21d–0x77c230`; locate RenderWare.

Regenerate the maps (only needed after re-analysis):
```
/opt/ghidra/support/analyzeHeadless ghidra gta-sa -process gta-sa.exe -noanalysis -readOnly \
  -scriptPath tools/ghidra -postScript ExportFunctions.java "$PWD/build/functions.tsv"
python3 -I tools/libscan.py msvc/lib/libcmt.lib > build/libcmt_hits.txt
python3 -I tools/classmap.py > build/classes.tsv
python3 -I tools/unitmap.py > units.txt   # overwrites curation – diff first
```

## Setup from scratch

- Wine (`pacman -S wine`), `7zip`, `msitools`, `ghidra`.
- Compiler: download `VC-Compiler-KB2519277.exe`
  (https://download.microsoft.com/download/7/5/0/75040801-126C-4591-BCE4-4CD1FD1499AA/VC-Compiler-KB2519277.exe),
  `7z x` it, `msiextract vc_stdx86.msi`, copy `VC/bin`, `VC/include`, `VC/lib` into `msvc/`
  and the DLLs from `Common7/IDE` into `msvc/bin/`. Check with `./cl` → `Version 16.00.40219.01 for 80x86`.
- Windows SDK 7.1 headers/libs (windows.h, objidl.h, wmsdk.h, kernel32.lib…): download
  `GRMSDK_EN_DVD.iso` (https://download.microsoft.com/download/F/1/0/F10113F5-B750-4969-A255-274341AC6BCE/GRMSDK_EN_DVD.iso),
  `7z x` it, `msiextract Setup/WinSDKBuild/WinSDKBuild_x86.msi`, copy `Microsoft SDKs/Windows/v7.1/Include`
  to `msvc/winsdk/Include` and the top-level `Lib/*.lib` (x86) to `msvc/winsdk/Lib`. `./cl` adds both paths.
- Ghidra project: `/opt/ghidra/support/analyzeHeadless ghidra gta-sa -import ~/Projects/gta-sa/gta-sa.exe` (~2.5 min).
