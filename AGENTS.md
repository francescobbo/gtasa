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
| `src/unit_<addr>.cpp` | Reconstructed source, one file per original object. `<addr>` = first known address until the real file name is known. |
| `include/` | Shared headers (class layouts). |
| `match` | `./match [addr]` – compile + byte-compare. No addr = check everything. |
| `decomp` | `./decomp <addr>…` – Ghidra's pseudo-C for a starting draft. |
| `cl` | MSVC 16.00.40219.01 (VS2010 SP1) under Wine. Takes normal `cl` flags; paths must be `Z:\...` form. |
| `tools/match.py` | The matcher (COFF/PE parsing, reloc masking, diff). |
| `tools/libscan.py` | Finds a `.lib`'s functions in the exe (used for the CRT map). |
| `tools/ghidra/Decomp.java` | Headless Ghidra script behind `./decomp`. |
| `msvc/` | Compiler, headers, libs (from KB2519277, see below). Not source – don't edit. |
| `prefix/` | Wine prefix for the compiler. |
| `ghidra/` | Analyzed Ghidra project. |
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
- **Units:** functions in a unit go in address order. A class whose methods sit in one
  contiguous block is probably one original `ClassName.cpp`; rename the unit when known.
- Inline functions used by several units go in `include/`.

## What we know

- **Compiler:** MSVC 16.00.40219.01 (VS2010 SP1). Verified: our `.obj` carries `@comp.id`
  `0x00ab9d1b`, the same as 503 objects in the exe's Rich header.
- **Flags:** `/O2 /Oy- /Gy` (default in `match`). Frame pointers are kept (`push ebp; mov ebp,esp`).
  `/GS` (security cookie) not yet determined – watch the first function with a local array.
- **No LTCG:** a `/GL` build shows Rich prodid 174/175; the exe has none. Each function depends
  only on its own `.cpp` and headers. Same-file inlining still happens.
- **Linker** does not fold identical functions (`0x451250` and `0x451270` are identical and both exist).
- **Source shape matters:** `return x == 0;` and `if (x) return false; return true;` give
  different code (`0x44ac20`). Try equivalent spellings before touching flags.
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

## Next steps

1. **Class map.** Script that walks all RTTI vtables and lists class → vtable address →
   virtual function addresses. Gives us named address clusters.
2. **Unit map.** From the class map plus data-reference clustering, propose object boundaries
   (`units.txt`: address range → unit name). Mark the CRT range as excluded.
3. **First whole unit.** Pick a small class whose methods form one block (e.g. an event class near
   `0x4b8c80`) and match every function in it, in order.
4. **Settle open flags** (`/GS`, floating point model) as soon as a function needs them.
5. **Verify relocations.** `match` currently ignores relocated bytes, so a reference to the wrong
   global still matches. Once we have a symbol map, check that each reloc points at the right address.
6. **Git.** `git init`, ignore `msvc/ prefix/ ghidra/ build/`.

## Setup from scratch

- Wine (`pacman -S wine`), `7zip`, `msitools`, `ghidra`.
- Compiler: download `VC-Compiler-KB2519277.exe`
  (https://download.microsoft.com/download/7/5/0/75040801-126C-4591-BCE4-4CD1FD1499AA/VC-Compiler-KB2519277.exe),
  `7z x` it, `msiextract vc_stdx86.msi`, copy `VC/bin`, `VC/include`, `VC/lib` into `msvc/`
  and the DLLs from `Common7/IDE` into `msvc/bin/`. Check with `./cl` → `Version 16.00.40219.01 for 80x86`.
- Ghidra project: `/opt/ghidra/support/analyzeHeadless ghidra gta-sa -import ~/Projects/gta-sa/gta-sa.exe` (~2.5 min).
