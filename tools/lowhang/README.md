# tools/lowhang: generators for bulk trivial matches

Run everything from the repo root with `python3 -I`. All generators skip functions that are already
annotated in `src/`, so they are safe to re-run. `build/` is generated; these scripts are the exception
worth keeping.

| Script | What |
|---|---|
| `cands.py [maxsize]` | Classify small game-code functions (leaf / api / calls / thunk, vtable evidence, strings). `> build/lowhang/candidates.tsv`. The other scripts read its `asm` column, so regenerate it after big changes. |
| `slots.py <root>` | Per-slot summary (`ret imm` / `al` / `eax` / `fld`) over all trivial overrides of a family: the basis for a signature file. |
| `gen.py <lo> <hi> <sig>[@<base>]... [--out f --include h]` | One-line virtual overrides (`mov eax,N`, `xor eax,eax`, `mov eax,[ecx+K]`, `fld [c]`, `fldz`, `mov al,1`, `xor al,al`, `ret`) for classes whose immediate base is `<base>` (or, without `@`, whose root has a size line). `--out` merges into an existing unit file or creates one. |
| `dtors.py <root> <lo> <hi> <file> <sig>` | Destructors of a family with an **inline** root dtor (CEvent): trivial `mov [ecx],<root vt>; ret` and `fs:0` dtors made of `RemoveReference` / `AddReference` (0x568cf0/0x568e60) / `delete field` steps, plus `??_G` targets for classes whose vtable the file emits. |
| `cdtors.py <root> <dir> <sig> <inc.h> [--rows prefix]` | Families with **out-of-line** base ctors/dtors (CTask): `X::X() {}` from `call <base ctor>; mov [esi],vt`, inline `~X() {}` + `target:` for `mov [ecx],vt; jmp <base dtor>` (only next to a ctor), `??_G` targets next to ctors. Each function goes to `<dir>/unit_<rowstart>.cpp`. |
| `leaf.py [--lo h --hi h] [--dry] [--kinds leaf,calls,...]` | **Generic lifter** (with `lift.py`): every candidate (≤ `cands.py` maxsize) that the symbolic model covers is written as C++ in a few variants (return eax/al/st0 or void, float stores, operand order); each variant round compiles each unit file once (4 in parallel) and keeps only what MATCHes *and* passes the relocation check. Placeholders: `Func_<addr>`, class `CUnk_<rowstart>` (`_2`.. when field types clash), `field_<off>`, `g_<addr>` (`// 0x` decl comments). Own virtual slots of RTTI classes whose base is in a header are lifted with the header's slot signature (`slotsig.py`), ctors of classes with an annotated out-of-line base ctor (CTask family) as `X::X(..)` + inline `~X() {}`. Safe to re-run (a second run recovers items that failed only because a neighbour's layout clashed). |
| `lift.py` | The model behind leaf.py: registers/args/fields/globals/locals, ALU, x87, cmp/test+setcc, forward branches (if/else, shared epilogues, `\|\|`/`&&` chains to one target), direct calls (cdecl with deferred `add esp`/`pop ecx`, stdcall, thiscall on this/global/field/arg objects; callee convention from its body), tail `jmp`s, virtual calls through a header class's vtable, a few CRT calls (`operator new/delete`, `rand`, `mem*`/`str*`, `_ftol2_sse`), calls to annotated free functions and `CUnk_` members (declaration rebuilt from their definition).; 2026-11 harvest2: float args via `sub esp,N; fstp [esp+K]`, struct arrays from affine addresses (`g_<a>[i].field_K` with element class `SUnk_<a>` / `CUnk_<row>_e<off>x<stride>`, size in the class comment), simple loops (induction registers -> `for (i..)`, exits = `break` or inlined return; variants `u` unsigned counter, `p` pointer walk `E* p = arr; ..., p++`), jump-table `switch`; 2026-11 harvest3: CRT callees from tools/exe CRT_MANUAL + libcmt byte matches (`delete[]` via `<new>`, `memcpy`/`memmove`, `strchr`, `_stricmp`, `fopen`.., `__CI*` x87 intrinsics `sqrt`/`sin`/`atan2`.. with FPU-stack args), x87 register forms (`fld st(i)`, `fxch`, `fop st(i),st`, `fXXXp`, `fstp st(0)`), `(float)(..)` casts for rounded temporaries, pointer differences (`int n = p1 - p0; .. n * sizeof(int)`), fields that a header member (`CReferenced::RemoveReference`) or a placeholder member is called on get the pointer type first, and CTask-family **dtors** with an `fs:0` frame (`X::~X() { body }`, base `??1` annotated; `dtor_info`). |
| `family.py <root> <Header.h> [--area d] [--dry]` | A family without a header: writes `include/<Header.h>` (root + every class with children; slots `Vfunc<i>` with arg counts from `ret imm`, return types from trivial overrides, `= 0` for `_purecall`) and the trivial overrides of all its classes (verified, per row file). Used for CPlaceable, CBaseModelInfo, CAEAudioEntity, CPedAttractor, CTaskAllocator, CPedGroupDefaultTaskAllocator, FxInfo_c, CAEAudioChannel, CEntitySeekPosCalculator, CBugstarInterface. |
| `clone.py [--dry]` | CTask Clone slots (Vfunc1) `return new X(field_..)` for classes whose plain ctor (`field_K = aI;` only) is annotated **in the same file**: the ctor gets inlined and `new` brings the EH frame and `CTask::operator new` (0x4986e0, 120 bytes, first try). Declares the class's overrides of pure slots so it is not abstract. |
| `clone2.py [--dry]` | Same for classes with no out-of-line ctor anywhere in src/: the ctor is rebuilt from the copy inlined in the clone and declared inline in the class block. |
| `clone3.py [--dry]` | CTask Clone slots that call their own class's ctor **out of line** (`push size; call 0x639c00; ...; mov ecx,eax; call <ctor>`): `return new X(field_a, &field_b, field_c_b0, 1.0f);`, the ctor only declared (`X(int, int*, unsigned char, float); // 0x<ctor>`, placeholder types), the class padded to the pushed size with a trailing `char field_<size-1>`. Arguments: fields, field addresses, 1-7-bit fields of a byte, immediates, float fields/constants via `push ecx`/`sub esp` + `fstp [esp+K]`. |
| `clone4.py [--dry]` | CTask Clone slots whose own ctor is **inlined** but calls a **base ctor with arguments** out of line (`X(int a0) : CBase(0, 143, 4.0f, a0, "Cower", 0) { field_K = .. }`): base block created when missing (ctor declared with `// 0x`, parameter types from the base ctor's own `[ebp+8+4i]` reads, the header root's pure slots), X padded to the pushed size; parameter-order variants. Uses `clone3.parse_args`. |
| `slotsig.py <class>..` | Slot table / inherited fields / size of header classes, parsed from `include/*.h`. |
| `try.py <addr> [variant]` | Debug one lift: the function's asm, every variant's source, and the `./match` diff. |
| `drop.py <reason> <addr>..` | Remove annotated functions (definition + class declaration) and log them in skipped.tsv (e.g. after a relocs MISMATCH). |
| `logmatch.py <files>` | Append not-yet-logged annotated functions of those files to `log.tsv` (addr, size, file, symbol, MATCH or %). |
| `lowhang.py` | Shared helpers: `classes()`, `body(addr)`, `units()`/`row_of()`, `header_classes()`, `ensure_file()`, and `merge()` (insert member decls, fields with padding, externs and definitions in address order into a unit file). `rowfile(a)` = the unit file of a's units.txt row (existing file, units.txt name, else `src/<area>/unit_<rowstart>.cpp`); `claim()`/`claimed_by_other()` use `build/claims.txt` (never touch another owner's file); `verify_and_merge(path, row, items)` merges into a scratch copy (`$HARVEST_SCRATCH`), compiles, compares, runs the relocation check (`reloc_mismatch`), bisects compile errors and keeps a compatible set, and writes only MATCHes. |
| `gen.py ... --rows [--area d]` / `cdtors.py ... --any-row` | As below, but every function goes to its own row's file through `verify_and_merge` (used for the CEvent/CTask leftovers outside `class` rows). |

Signature files (`sig_*.tsv`): `slot<TAB>ret<TAB>args[<TAB>name]` (args only count for `ret imm`, 4 bytes
each) and `CLASS<TAB>size` lines for field padding. `sig_event.tsv` (CEvent),
`sig_task.tsv` / `sig_tasksimple.tsv` / `sig_taskcomplex.tsv` (the three task bases).

## Recipes

```sh
# CEvent row (overrides, then dtors and ??_G)
python3 -I tools/lowhang/gen.py 4b3370 4b9905 build/lowhang/sig_event.tsv --out src/events/unit_4b3370.cpp
python3 -I tools/lowhang/dtors.py CEvent 4b3370 4b9905 src/events/unit_4b3370.cpp build/lowhang/sig_event.tsv

# every `class CTask...` row of units.txt
S=tools/lowhang
awk '$4=="class" && $5 ~ /^CTask/ {print $1, $2}' units.txt | while read s e; do
  python3 -I $S/gen.py $s $e $S/sig_task.tsv@CTask $S/sig_tasksimple.tsv@CTaskSimple \
    $S/sig_taskcomplex.tsv@CTaskComplex --out src/tasks/unit_$(printf %x 0x$s).cpp --include Task.h
done
python3 -I $S/cdtors.py CTask src/tasks $S/sig_taskcomplex.tsv Task.h --rows CTask

./match && python3 -I tools/relocs.py      # then: python3 -I tools/lowhang/logmatch.py <new files>
```

```sh
# the generic harvest (run from the repo root; ~1 min per pass)
export HARVEST_SCRATCH=/tmp/harvest; mkdir -p $HARVEST_SCRATCH
python3 -I tools/lowhang/cands.py 200 > build/lowhang/candidates.tsv
python3 -I tools/lowhang/family.py CPlaceable Placeable.h --area entities    # once per header-less RTTI family
python3 -I tools/lowhang/leaf.py; python3 -I tools/lowhang/leaf.py           # second pass recovers layout clashes
python3 -I tools/lowhang/cdtors.py CTask src/tasks build/lowhang/sig_taskcomplex.tsv Task.h --any-row  # ??_G next to new ctors
./match && python3 -I tools/relocs.py; python3 -I tools/lowhang/logmatch.py $(awk '$1=="harvest"{print $2}' build/claims.txt | grep cpp$)
```

For a new family: write its base header (`include/`), derive slot signatures with `slots.py`, write a
sig file, dry-run `gen.py` without `--out`, then use `--out`. Anything that fails goes into
`skipped.tsv` (addr, size, best %, reason) and is removed from the source.

## Notes from the 2026-11 harvest run

- **One definition per symbol across units** (the exe build links everything): never put an inline
  definition of a function into one unit's class block while another unit defines it out of line
  (LNK2005). `clone.py` therefore skips clones whose ctor lives in another unit (25 such clones were
  removed); a shared header with the inline ctor plus a `target:` annotation would be the real fix.
- `verify_and_merge` checks relocations per function (relocs.py's checker) but not cross-function
  consistency: run `tools/relocs.py` after a batch (the `delete[]` -> `??3` case only showed up there).
- Placeholder classes are per row (`CUnk_<rowstart>`); a function whose field types clash goes to
  `CUnk_<row>_2`.. . Field types are guesses that compile to the same bytes (char/short/int/float,
  pointers to the same placeholder); rename them when a real class is identified.

## Notes from the 2026-11 harvest4 run (~71 functions)

- lift.py: x87 compares (`FCC` table, variant `y` = operands swapped), x87 stack values joined by branches (`c ? a : b`,
  `u2f` for the unsigned->float idiom), `||` chains through x87 compares and with an inverted last test (`if (a || b || c) body`),
  common tails of both branches hoisted after the `if` (void functions also when only the ret state differs).
- leaf.py: an fs:0 dtor whose class already has an inline `~X() {}` replaces it with `~X();` (item `replace`) and re-checks
  `??_GX` (item `recheck`, both handled by `verify_and_merge`); a `void*` field may be retyped to a pointer type.
- clone2.py: frame-slot spills across the base ctor call, `if (field_K) field_K->AddReference(&field_K);`, and a second
  pass with member stores and parameters in offset order (the natural member-init order, matched where the asm order did not).
- Most remaining x87-compare candidates sit in files the bring-up agent owns (51 of 85 liftable).

