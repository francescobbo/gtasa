# Runtime bug classes in behavioural code (and the tool that catches each)

Matching functions are byte-identical, so they can't be wrong. Everything below comes from
*behavioural* (non-matching) code, which compiles and links fine but misbehaves at runtime.
`./match` and `relocs.py` only check matched functions; these bugs need the other checks.
Each was hit at least once while bringing up our exe (2026-11-24/25).

| Bug class | Symptom | Caught by |
|---|---|---|
| **Integer instead of a symbol**: `Func(0xac12d0)`, `*(double*)0x8b0130` | reads/writes the original's address, which in our exe holds something else (pinned data excepted) | `./match` reports `LITERAL` (matched functions only); grep `\)\s*0x[0-9a-f]{6}` |
| **One function, several declarations with different signatures** (`char` definition, `int` caller; missing `this`; cdecl vs thiscall; argument count) | garbage upper bits, unbalanced stack, wrong object | `tools/declcheck.py` (exit 0 = clean) |
| **Wrong `ret n` / calling convention**, especially for functions only called through a vtable (declcheck can't see those): e.g. 0x494140 missing its unused argument | caller's callee-saved registers (ESI…) clobbered, crash far away | `tools/abicheck.py` (FATAL) |
| **Variadic draft declarations** `extern int DraftCall_X(...); // 0x…` for a `ret n` (stdcall/thiscall) callee: the caller pops the args again and never sets `ecx`; a `float` argument is pushed as an 8-byte `double`. 142 such declarations (417 call sites) in `Unk_unit_70ad60.h` / `Unk_unit_516ff4.h` were fixed on 2026-11-28: thiscall callees are members of `CDraftObj_<unit>` called on the object the original puts in `ecx` (paired by call order with the original function), the rest `__stdcall`/`__cdecl`; arguments are `DArg` (`include/DraftArg.h`: 4-byte slot, ints keep their bits, floats stay floats). Where the draft lost the object or an argument the call is `DRAFT_NO_THIS(addr)` / `DRAFT_LOST_ARG(addr)`, which stops our exe at that call (154, none on the traced path). Still variadic: ~198 declarations of cdecl callees, where only float arguments (pushed as doubles) are wrong | unbalanced stack, garbage `this`, wrong float values | not checked by declcheck/abicheck: grep `(\.\.\.); // 0x`, compare the callee's `ret n` |
| **Vtable slot not declared** in our class → compiler puts `_purecall` / the base's function there | silent `_purecall` abort, or the base behaviour instead of the override | `tools/vtcheck.py` (0 fatal required) |
| **Placeholder struct smaller than the object** (e.g. `struct CRGBA_46d { void Set(...); }` = 1 byte, used as a stack temporary while the real ctor writes 4) | stack corruption: a caller's saved EBP / locals overwritten (`0x00ff80ff` garbage) | `tools/sizecheck.py` |
| **Local array smaller than the original's** / loop one past the end (0x4dd630 wrote `list[12]` of 12) | stack corruption | `tools/abicheck.py` (buffer WARN, review by hand) |
| **Two names for overlapping pinned data in one function** (array + separately named element): the compiler assumes no alias and reorders (InitStats wrote max health before the `rep stos` clear) | values silently 0 / stale | `tools/aliascheck.py` (WRITE) |
| **Data declared with the wrong size/extent** (an array declared longer than the original's, clear loop one entry too far) | neighbouring globals wiped | `tools/aliascheck.py` (shows as overlap), asm |
| **Tool resolution bugs**: multi-declarator `extern T a, b, c; // 0xA 0xB 0xC` used to give the last name the first address (109 lines); one-line structs with several methods; overloads with two addresses | variables silently linked to the wrong global; name-only stubs `MISSING 0x0` | fixed in `tools/relocs.py`; keep **one declaration per line** with its own `// 0x` |
| **Skipped static initializers** | zero globals: black HUD colours, NULL ped groups, missing vtables | `SKIPPED_INITS` in the run log; write the `??__E` |
| **Races with game threads** (CdStream, audio) | ~1 run in 4 hangs | timed waits / `volatile` as in the original |
| **Stale-pointer writes** (a stack object registered somewhere and written after return) | corruption with no direct call | `GTA_WATCH` write watch, `GTA_POLL` |

## Checking downcasts

Run `python3 -I tools/downcastcheck.py src/Tasks src/Events src/Entity/Ped --report build/downcasts.tsv`
or pass individual source files. The tool uses the compile database from
`tools/clangdb.py`. It reads constant task and event IDs across the database
and parses only the selected units with libclang. Parse failures give a
nonzero exit status. Findings require review and leave the source untouched.

- `wrong-task-cast` and `wrong-event-cast` use local type checks with unique
  literal IDs. Simple getters that check and return the same secondary slot
  also provide evidence. Verify which object the original passes.
- For a manual audit, add `--audit` to include `sibling-cast` candidates.
  These casts are omitted by default because generic pool slots and shared
  entity views are common. The declared classes share a base and neither derives
  from the other. Check for an earlier cast from a generic entity and for
  original bugs marked `sic`.
- `layout-divergence` identifies direct field accesses whose matching offsets
  on x86 separate on x64. The x64 MSVC layout is a proxy. Verify the actual
  port layout before diagnosing a crash. At 0x63f120, writing a gun-control
  command through a use-gun task hits +0x38 on x86. On arm64 the incorrect
  cast writes +0x48 (weapon info) instead of +0x54 (command).

The analysis handles local pointer initializers and simple branches. It can
miss mutations through calls, switch cases, inline header bodies, and casts
where either class definition is unavailable. A clean report does not prove
that a downcast is valid.

## Debugging a crash in our exe (what worked)

1. `./next` log: `CRASH` with registers, or `MISSING`, or `HANG`; `GTA_DUMP=<addrs>` dumps dwords on any stop.
2. Map our-exe addresses with `build/exe/gta-sa-decomp.map` (data is relocated: our addresses ≠ original's).
3. Garbage values that look like packed data (colour, two shorts) usually mean a struct/array overrun.
4. Record `ebp`/`[ebp]` into globals (no new locals, so the layout stays) to bisect where a saved
   frame pointer changes; checks that change the stack layout can make the bug vanish.
5. Run the static checks above first: every crash in the session was one of these classes.
