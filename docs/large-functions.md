# Matching a large function: what to hunt, in what order

Written after `CBike::ProcessControl` (`0x6e7b10`, 14,484 bytes, 4,297 instructions) reached MATCH on
2026-12-03. From "exact size" to MATCH took 3 days 16 hours of wall clock and about 85 commits. Most of that
time went into working stages in the wrong order and into the last 1.5%. This is the order to use next time.
Details of each pattern are in `matching-patterns.md`; the diary is in `handoff.md` and
`git log --grep ProcessControl`.

## The one rule

The compiler works in stages, and each stage's decisions are computed from function-wide counts made by the
stage before it. **Fix the stages in the compiler's order, score only the current stage, and accept that
later-stage scores fall while you do.** Every time we broke this rule the work was redone:

- Slots went from 16% to 64% on 11-29, then the shape pass on 11-30 put them back at 13%.
- Key pads for operand orders were searched three times on 12-02, because loop and aliasing fixes kept
  landing after them. The spring-loop rewrite alone took the count from 4,263 to 4,250 and needed a new search.

## Phases

| # | Phase | Hunt this number | Until | Tool | Ignore |
|---|---|---|---|---|---|
| 0 | Behaviour | call-target multiset, relocation targets, constants | all equal | `calldiff.py`, `score.py --relocs`, reading the asm between call anchors | everything else |
| 1 | Shape | order-free instruction multiset: missing / extra | 0 / 0 (a handful left is fine) | `shape.py --where`, `variants.py` | exact count, slots, bytes |
| 2 | Frame | frame size, then stack-slot agreement | exact size, 100% | `stackmap.py`, `c2.py slotscore / want / colours` | registers, operand order |
| 3 | Registers and order | exact aligned instructions, by window | only commutative operand swaps and their consequences left | `c2.py regmap`, `schedwant.py`, `score.py --at` | positional bytes |
| 4 | Operand order | the list of non-exact instructions | empty | `symkeys.py sites`, `c2solve.py sorts` | |
| 5 | Confirm | `./match`, `score.py --relocs` | MATCH, 0 differ | | |

Where this function stood at each boundary: phase 0-1 ended at 3,676 exact (zero shape, 13% positional
bytes); phase 2 at 4,214 (100% slots); phase 3 at about 4,263; phase 4 closed the last 34.

### Metrics, and when each one lies

- **Positional bytes:** useless until size is exact and nearly everything matches (13% at 3,710 exact, 42% at
  4,058, 95% at 4,277). One short instruction early shifts all later bytes. Use it only as the last check.
- **Size:** a weak early signal. An 18-byte-short candidate looked better than it was. Always compare the same
  original extent for every variant.
- **Mnemonic alignment %:** good in phase 0 only. It sat at 97-98% for two days while 500 instructions differed.
- **Shape diff (missing / extra):** the phase 1 target. It is the only score an allocation change cannot move.
- **Slot agreement %:** the phase 2 target. It is meaningless before shape is zero and before the frame size is
  exact: one missing 4-byte colour shifts every colour after it.
- **Exact aligned instructions:** the main score from phase 3 on. Always read gained / lost, not the net: a
  correct structural fix often scores negative because it flips unrelated operand orders (see phase 4).
- **Per-window exact:** from phase 3 on, judge a candidate on its own address window (the non-exact originals
  there plus our extra instructions). "Zeroes its window" is the test for a source fact.

## Phase notes

### 0. Behaviour

Ghidra's draft is wrong in ways no later tool reports: wrong member offsets, wrong constants (`0.35` vs
`0.35f`), missing branches, repeated calls attributed to the wrong site. `relocs.py` only checks matched
functions, so use `score.py --relocs` on the function itself. Anchor on calls and compare block by block.

This is the only phase that parallelises well: split the function into 4 to 8 address windows, one agent per
window (87% to 95% aligned in one afternoon). After this phase every change is coupled function-wide, and
parallel agents only help as independent investigators of one question each.

### 1. Shape

Each remaining item is a real source difference: a staged vector, a `?:` against an `if`, a tail merge, one
pointer plus an index against two pointers, `pow(float, float)` against `(float)pow(double, double)`. Read the
original at the place `shape.py --where` names, write five to fifty spellings with `variants.py`, score them
all. A tail or head merge that the original has and we lack is shape, however it looks: one fixed here was
worth 102 instructions.

### 2. Frame

Get the frame size first, then colours from the top. The packer sorts by use counts taken *before* flow
optimisation, so the questions are always "which locals share a slot" and "how many uses did the compiler
count". The answers were source facts each time: one local reused across exclusive branches, a per-pass copy,
a `CVector axles[2]`, an address-taken float. Ask the trace why (`c2.py want`, `colours --elem`), do not
guess. 16% to 100% took about ten such facts.

### 3. Registers and instruction order

- Global registers (`esi / edi / ebx`): which value is live across what. Usually a pointer local kept too long
  or a `bool` that needs a byte register.
- Instruction order of independent loads and stores: aliasing the compiler assumed. `schedwant.py` names the
  dependence; every verdict it gave was a source fact (reference local against direct member, `extern` against
  file-static, a pointer bound in its own statement).
- Counted loops: get the counter type and the form (`for` with `unsigned short`, source pointer or index)
  right here, not later.

Finish this phase completely, with loops and aliasing settled, before touching phase 4.

### 4. Operand order

What is left is which operand of a commutative operation is evaluated first. The compiler sorts by a weight
whose low bits are a hash of symbol keys, and keys depend on how many symbols and temporaries exist. So any
edit anywhere flips 20 to 100 of these sites. Three consequences:

1. Never do this before phase 3 is final.
2. Read the weights. `symkeys.py sites --line L --pass 1|2` prints both operands' weights for one site, and
   the hash rules are in `matching-patterns.md` ("Operand order: parentheses and early keys"). Then compute
   which key must move and by how much, and use the cheapest lever: redundant float parentheses, an early
   first reference, a position swap of two existing pads, a dead reference. The last seven instructions fell
   in three hours this way after a night of search had stalled on them.
3. Several sites sharing one operand are one fix. Look for the shared operand before fixing sites one by one.

`c2solve.py sorts --n 1..8` is worth one run at the start of the phase: its source-expressible edits compiled
as predicted (+28 in one go). Its default `--n` stops at 4 and misses shifts of 5 to 6.

## Brain or search

| Situation | Use |
|---|---|
| Any phase 0-3 difference | Brain plus compiler trace. Each one had a cause that could be read off. |
| Five to fifty spellings of one window | Enumerate with `variants.py`, score at once. Directed, not random. |
| Several fixes that each zero their window but lose elsewhere | Compiled combination search over toggles (process pool, about 12 variants in 2 s). This is the one place search was necessary. |
| Pad counts in inline helpers | Search, but only once, at the very end of phase 3. |
| One stubborn site | Never search. 900 spellings of the rest-tilt clamp and 19 of the blend found nothing; the cause was a compiler rule each time (constant hoisting per symbol; a key threshold). |
| Random permuter (`permute.py`) | Early only, and audit every result: it kept candidates that changed behaviour (an unbraced store, swapped operator precedence, a disabled test). |

Search results expire. A search answers "which pads suit this exact symbol count", so the next structural
edit invalidates it. Negative results expire too: a de-hack sweep of 10k compiles found nothing, and the same
sites fell later to a different lever.

## Tools

Essential, in the order they earn their keep:

1. `score.py` (`--try`, gained / lost lists, `--relocs`, `--at`): the scoreboard for everything.
2. `shape.py --where`: made phase 1 possible. Before it, shape and allocation differences were indistinguishable.
3. `variants.py`: cheap directed enumeration.
4. `stackmap.py` and `c2.py slotscore / want / colours` (c2scope slot replay): phase 2.
5. `schedwant.py` (c2scope): instruction order as aliasing verdicts.
6. `symkeys.py sites` (c2scope): phase 4. Had it existed on 12-01, phase 4 would have been a few hours.

Useful once or twice: `c2.py regmap`, `c2.py il`, `c2solve.py sorts`, `score.py --sync`.

Did not pay back here: `c2force.py` (forcing derived choices did not converge), `lift.py`, `permute.py` after
the first day, the positional-bytes score, about forty compiler-flag trials.

## Traps that cost hours

- Comparing variants over different extents (use the original's return address for all).
- A toggle harness that adds a pad on top of an existing one redeclares it: 50 to 80% of compiles silently
  failed in two searches. Count failed compiles in every search report.
- Searching while someone else renames across the tree.
- Non-exact listings that count a short relocation placeholder as a difference. Confirm with `--relocs`.
- Parking a known structural fix because it scores negative. Apply it, then recover the operand orders.
- `c2solve` edits are model knobs. Check each one compiles to its prediction before building on it.

## A budget for the next one

For a function of this size, with the tools as they now are. These are estimates, not measurements:

| Phase | Aim |
|---|---|
| 0 Behaviour (parallel windows) | half a day |
| 1 Shape | half a day |
| 2 Frame | half a day |
| 3 Registers and order | half a day |
| 4 Operand order | a few hours |

If a phase runs over twice its aim, the usual cause is an unfinished earlier phase. Go back and check its
number before pushing on.

**Open decision:** phase 4 fixes are mostly matching-only (pads, parentheses, early references) and say
nothing about the original source. For the remaining few hundred large functions it may be right to stop at
the end of phase 3 (shape 0, slots 100%, 0 relocation differences, only operand swaps left), record that as
its own status, and do phase 4 in bulk later when the tooling can derive the pads.
