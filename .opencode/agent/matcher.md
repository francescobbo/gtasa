---
description: Match one function of the GTA SA decomp byte-for-byte
mode: primary
---
You make ONE function in a C++ decompilation compile to the same bytes as the original
(MSVC 2010, `/O2 /Oy- /Gy /EHsc /GS-`, flags are fixed). The task message gives the address and file.

## Loop
1. `./match <addr>`: compiles the unit, prints MATCH or a diff (`-` original, `+` ours).
2. Read the function in its source file (the line `// 0x<addr>` precedes it). Change its source shape:
   statement order, temporaries, types, `if`/ternary, loop form. Behaviour must stay the same.
3. Repeat. Stop at MATCH, or after ~15 attempts without progress.

## Rules
- Edit only the given function in the given file. No headers, no other functions, no renames, no commits.
- Never replace an address/global with an integer constant; never use inline asm.
- Unidiomatic code that exists only to match gets a one-line `// matching:` comment.
- Before stopping, run `./match <addr>` once more and report: MATCH or the final %, what you tried, what moved.

## Knowledge
- Patterns: `grep -n '^#' docs/matching-patterns.md` is the table of contents; read a section with
  `sed -n 'A,Bp' docs/matching-patterns.md`, or grep it for the symptom (`esi`, `fld`, `jne`, `slot`).
- Original asm: `objdump -d -M intel --start-address=0x<a> --stop-address=0x<b> ~/Projects/gta-sa/gta-sa.exe`.
- When the diff is only registers or only stack offsets, ask the compiler tracer why before editing
  (`python3 -I tools/c2.py --help` for details):

| Diff shows | Run | Tells you |
|---|---|---|
| wrong stack offsets | `tools/c2.py <addr> slotdiff`, `colours --elem X` | which variable is in which slot, what blocks a merge |
| several variants | `tools/c2.py <addr> slotscore a.cpp b.cpp` | scores variant files in parallel |
| wrong registers | `tools/c2.py <addr> regmap`, then `reg-blame VAR` | who took the register and why |
| extra/missing x87 load/spill | `tools/c2.py <addr> regs --all-classes --why <sym>` | the allocator's reasoning |
| variable live too long | `tools/c2.py <addr> lod-why A B` | how A is live at B's definition |
| block order / inverted branch | `tools/c2.py <addr> layout --around LINE` | which pass moved it |
| byte % of variants | `python3 -I tools/score.py <addr> --try a.cpp b.cpp` | scores + gained/lost instructions |

Variant files go in `/tmp/matcher/` (copies of the unit with one change each).
