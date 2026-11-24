# Matching patterns (MSVC 16.00.40219.01, `/O2 /Oy- /Gy /EHsc /GS-`)

Source shapes that change the generated code. When a function almost matches, walk this list
before touching flags (flags are settled project-wide). Addresses are examples where the
pattern was proven.

## Comparisons and zero

- `return x == 0;` ≠ `if (x) return false; return true;` (`0x44ac20`): the first gives
  `xor reg,reg; cmp mem,reg`, the second `cmp mem,0`.
- **Constant on the left** changes code: `noErr == err`, `IID_IUnknown == riid` (argument order,
  zero kept in a register) vs `err == noErr` (`test ax,ax`). `0x4f2d40`, `0x4f2e40`, `0x4e6e70`.
- **Zero in a register** (`xor ebx,ebx` up front, `push ebx`, `cmp [..],bl`, `mov al,bl`; or
  `xor edx,edx` just before a store): try constant-on-left first. A zero-initialised local
  aggregate used for the zeros (`struct { T v; } zero = {};`) produces it and has now matched twice
  (`0x50e130`, `0x4e6da0` – there a one-member aggregate; a scalar zero gave an immediate, a full
  struct added a stack store). Unidiomatic, so the real source is likely some other construct with
  the same effect (macro? helper?) – keep the comment, and record any natural form found.

## Register allocation (which variable gets esi/edi/ebx)

- Priority is cumulative **use weight inside loops**; uses before the loop count for (almost)
  nothing, and a parameter reloaded from its stack slot in the loop doesn't count as a register
  candidate at all. When two variables swap registers, it's a contest between their loop weights.
- **Measure it with a probe:** add N external calls `sink(var)` inside the loop and see at which N the
  registers flip; that tells you how many loop uses the original's source had in excess
  (`0x5123d0`: the gap was between one and two uses of `left`).
- Levers that add weight without adding code: a definition of a variable inside the loop (half a
  use), and a min/clamp written through a copy (`n = left; if (length < n) n = length;`) instead of a
  ternary. Plain copies or extra mentions of a variable that the optimizer folds do **not** count.

## Control flow

- **Loop rotation:** plain `while (i < n)` gets its test duplicated. An un-rotated original
  (single test at the top) comes from e.g. `HRESULT hr = S_OK; while (SUCCEEDED(hr) && i < n)`
  (`0x5123d0`).
- **Branch layout:** `if (ok) {...} else {...}` vs early return changes block order; nested
  success-ifs merge all failure returns into one block (`0x512720`, `0x512870`).
- Equivalent `if`/ternary/early-return spellings can each give different layouts – script variants.

## Statement order and locals

- **Member store order** mostly follows the source. When only store order differs, brute-force the
  permutations with a script against `./match` (ctor `0x50e300`). Ctors often match with a
  member-initialiser list in declaration order (`0x4e7030`, `0x4e7100`).
- **Local sizes shift the frame:** unused locals must have their original size (a struct padded to
  0x44 for `ExtendedSoundComponentData`, `0x4f2ff0`).
- **Calling an inline helper ≠ writing its body:** `Seek(0, SEEK_SET)` matched, the equivalent
  direct `SetFilePointer` didn't (`0x4e6cc0`). Prefer calling the helper.

- **Stack slot sharing:** locals and temps with disjoint lifetimes share frame slots, but a local
  whose address is passed to a call and that is read afterwards never shares (scope blocks don't
  help). `__declspec(noalias)` on the callee lifts that (`0x77ce70`, `argc` from `0x77a520`).
  Locals declared outside a loop can land differently from ones declared inside.
- **Adjacent member stores merge:** `o.a = 0; o.b = 0;` on adjacent byte members becomes one
  `mov WORD PTR` (using the zero register if there is one). Separate globals are never merged, so a
  word store over two byte flags means they are members of one object (`0x77ce70`, 0xc33995).

## Types and floating point

- **Unsigned → x87:** `fild` + `jns` + `fadd 2^32`. Constant width gives the target type:
  `fadd DWORD` = `(float)u`, `fadd QWORD` = `(double)u` (`0x50e870`). x87 temporaries are not
  rounded to float in between.
- `bool` returns are `mov al,..`; Ghidra shows them as `CONCAT31(...)`.

## Functions the compiler generates

- Virtual dtor → `??1X` (real dtor) + `??_GX` (scalar deleting dtor, the vtable slot). `??_G` also
  appears for non-virtual dtors. Annotate with `// 0x... target: ??_GX@@...` and no body.
- **Out-of-line copies of inlines** are emitted even when every call is inlined: Windows SDK inlines
  (`IsEqualGUID`, `HRESULT_FROM_WIN32`), implicit ctors of COM interfaces (`mov eax,ecx; ret`),
  inline ctor/dtor of a file-scope global, inline functions called from an inline virtual. These are
  the "unreferenced trivial functions" inside units. Recreate them by defining the right inline.
- An inline virtual from a base-class header is emitted in the **first** object that needs it
  (`CAEStreamingDecoder` slot 8 lives in the QT decoder's range, `0x4f2a70`).
- **Static functions get custom conventions** even without /GL: a `static` callee in the same file
  can take arguments in registers (`0x77ce10` gets `hInstance` in esi from WinMain). If a callee reads
  a register it was never given, define it `static` in the same file.
- Functions with no stack args and no locals get no `push ebp` even under `/Oy-` – not a flag.
- `/EHsc`: dtors with base dtors to unwind set up `fs:0` frames.

- **Trivial virtual overrides match in bulk:** `mov eax,N; ret`, `xor al,al; ret 4`, `fld [const]; ret`,
  `mov eax,[ecx+K]; ret` compile 1:1 from one-line bodies once the base declares the slot with the right
  signature (`ret imm` = arg bytes; `al` = bool, `eax` = int/pointer, `fld` = float). 156 CEvent slots
  matched first try from a generator (`build/lowhang/gen.py`, `0x4b3370–0x4b9905`).
- **A derived dtor that is only `mov [ecx],<base vtable>; ret`** (e.g. `0x4b3c80`) means the base dtor
  is inline and empty (`virtual ~CEvent() {}`); an out-of-line base dtor would be called instead. (Inferred, not yet proven by a match.)

## Idioms seen in this codebase

- COM release: `if (p) p->Release(); p = NULL;` (NULL store outside the if).
- Original bugs are reproduced and marked `// sic` (uninitialised handle `0x4f2d40`, wrapping clamp
  `0x4e6be0`).

## Imports and third-party calls

- DLL imports via import-lib thunks (`call rel32` → `jmp [iat]`, e.g. vorbisfile at ~`0x84c83c`):
  declare plain `extern "C"`, not `dllimport`.
- Windows API: real SDK headers (`dllimport` → `call [iat]`), as the original.
- QuickTime: cdecl glue stubs (`mov eax,selector; jmp [dispatcher]`), declared in `include/qtml_min.h`.
