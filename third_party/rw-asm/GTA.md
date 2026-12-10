# RenderWare hand-written assembly (`_rwcseg`)

The PE section `_rwcseg` (`0x89f000–0x89f451`) is x87 assembly from RenderWare 3.6, with its two data
words in the section `_rwdseg` (`0xd3b000`). We have no RenderWare source: these three files are
reconstructed from the machine code. Every routine is byte-identical (`./match 0x89f000` … `0x89f432`).

| File | Original | Routines |
|---|---|---|
| `x87_1_vec.asm` | `0x89f000–0x89f1c2` | V3d through a matrix: points (n), vectors (n), one point, one vector |
| `x87_2_mat.asm` | `0x89f1c4–0x89f403` | matrix multiply: loop variant `0x89f1c4`, unrolled variant `0x89f2a0` |
| `x87_3_fpu.asm` | `0x89f404–0x89f451` | FPU control word: set single precision (with and without save), restore |

The digit in a file name only fixes the link order (the exe build links objects in name order): the
original order is vec, mat, fpu. The original file names are unknown.

## Assembler

MASM 6.15.8803 (`./ml6 /nologo /c /coff /Cp`), the `ml.exe` of the Visual C++ 6.0 Processor Pack; setup in
`docs/setup.md`. Why this version: the exe's Rich header lists 3 objects of product id 42 build 8803 and 6
of product id 18 build 8444 (MASM 6.14). `_rwcseg` is 3 to 5 objects of one library, which fits the 3 of
build 8803 best. `/Cp` keeps the case of the segment names: the PE sections are `_rwcseg` / `_rwdseg`, and
MASM writes `_RWCSEG` without it. Likely, not proven: the code has no instruction that the two versions encode differently.

## What is known and what is a guess

- **Bytes:** known. `./match` compares every routine; `python3 -I tools/relocs.py` checks the 10 references
  to the two data words.
- **File split:** partly known. The linker pads between objects with `int3`: `0x89f1c2–0x89f1c3` and
  `0x89f403`, so new objects start at `0x89f1c4` and `0x89f404`. `0x89f160` and `0x89f2a0` are 4-aligned
  already, so an object could also start there with no pad: 3 objects at least, 5 at most. The segments
  are `DWORD` aligned (`0x89f1c4` is not 16-aligned).
- **Names:** ours, by behaviour. No symbol or string in the exe names them.
- **Source form:** a guess. The four V3d routines are one body with and without the loop and the
  translation, and the matrix rows repeat, so the files use macros (`V3DBODY`, `MULROW`, `MULROWM`).
  The original may have used other macros, `PROC` arguments or `REPT`; the bytes cannot tell.
- **`mov eax, [esp+8]` before `ret`** in the V3d routines returns the second argument (the input pointer),
  not the output pointer: as in the original.

## Callers

No routine has a direct caller in game code. The D3D9 driver's system function (`0x82a7c0`, stored at
`0x959ddc`) installs them as function pointers:

| Routine | Reference |
|---|---|
| `_rwX87SetSinglePrecisionSave` `0x89f404` | `call` at `0x82b138`, before the installs below |
| `_rwX87MatrixMultiply` `0x89f2a0` | `push` at `0x82b15f` → `0x825ad0` (sets the matrix multiply function) |
| the four V3d routines | `push` at `0x82b1db–0x82b1ea` → `0x821e00`, only when the SSE flag `0xd23be4` is 0; with SSE the routines at `0x8418a0–` or `0x841c70–` are installed |
| `_rwX87RestoreControlWord` `0x89f42b` | `call` at `0x82b97e` (in `0x82b950`, called from `0x82b0d9`) |
| `_rwX87SetSinglePrecision` `0x89f432` | `call` at `0x82d777` (in `0x82d770`, whose address is taken at `0x82bb59`) |
| `_rwX87MatrixMultiplyLoop` `0x89f1c4` | none: dead code |

So on a CPU with SSE, which is every CPU that can run this exe today, the four V3d routines are
never called.
