# Matching a large function: what to hunt, in what order

Written after `CBike::ProcessControl` (`0x6e7b10`, 14,484 bytes, 4,297 instructions) reached MATCH on
2026-12-03. It took about a week of calendar time: two days of drafting and hand passes, then 3 days 16 hours
and about 85 commits from "exact size" to MATCH. Much of that went into working stages in the wrong order and
into the last 1.5%. This is the order to use next time. Details of each pattern are in `matching-patterns.md`;
the diary is in `handoff.md` and `git log --grep ProcessControl`.

### Returning to the bike after the CVector changes

The cleaned-up function reached MATCH again on 2026-12-16 with the shared
vector operators and Android's inline getters. All 14,484 bytes and 351
relocations match. The Steam build computes the speed twice at 0x6eb000 and
0x6eb030, where Android reuses one result. Preserve both evaluations.

At `e94a81d3`, 4,294 of 4,297 instructions matched. Three store displacements
differed in the damping copy and three corresponding loads differed in
`score.py --relocs`.
Check indexed array accesses manually because
`python3 -I tools/c2.py 6e7b10 want --diag` misses them.

At commit `35d9ade6`, MSVC's exception handling model made the two stoppie vectors
live at the earlier speed divisions. Use `pas-why` on the world-up local and the
division result temporary from `slots`. The last scope with an address-taken
local also brings in address-taken locals from its enclosing scopes. Ending the
world-up scope before binding the final force point frees its slot for both
division results. Starting that scope just before the rest branch keeps enough
conflicts for world up to get its own slot. In `slots`, look for four world-up
uses and two single-use division results together at -0xd8. Keep ordinary CVector
division here. Spelling out the hidden result pointer would tie the source to
the x86 return ABI.

| Value | Previous EBP offset | Current and Steam EBP offset |
|---|---:|---:|
| Rotated centre at 0x6e7f82 and 0x6e7ff9 | -0xd8 | -0x38 |
| Division results at 0x6e81ce and 0x6e8240 | -0x44 | -0xd8 |

Use separate scopes for the two turn offsets. Each rotation writes directly
into the vector that becomes the force offset. This gives MSVC two seven-use
locals sharing -0x38. The pre-wheel velocity and later rotated centre also
share a slot (-0x98). Taking the centre's address changes the scheduling of
the earlier velocity copy. A local `__restrict` handling pointer lets MSVC
read the flags between the x and y stores at 0x6e94da.

The provisional steering branches give the AI flags eleven uses at stack allocation
and ten in the final listing. MSVC merges the tests at 0x6e85f6. Collapsing them in
source swaps the flags at -0x88 with the suspension temporary and drive at -0x8c,
losing 19 instructions. The simplified version ties at ten uses apiece. Five
come from the suspension loop temporary and five from `drive`. MSVC's
unstable sort puts the shared slot first on this layout. Recheck this after
changing other lifetimes. The inline
planner accepts a jump outside the edited block. For planners that reject `goto`,
a scratch copy wrapping the steering block in `do { ... } while (false)` with two
`break`s instead produced identical instructions and relocations.

```sh
python3 -I tools/c2.py 6e7b10 slots
python3 -I tools/c2.py 6e7b10 what 'uses:_flags=10'
```

The two front-wheel projections are sensitive to when the normal reference is bound.
Keep the direct field read in the second dot product. At 0x6eb09b the x87 operands
are a scalar and the x component of an inline vector result. When `try-x87` has no
plan, inspect their first sort in `fields --all`. Initializing the speed local before
the alignment branches changes its compiler symbol order without moving either
square root. A declaration alone did not change the order.

At 0x6eaf23, computing the wheelie offset first and then the scalar torque gives
the vector component the first x87 load. That also fixes the copy schedules at
0x6eafd2 and 0x6eb0bd. Reuse the speed local for the earlier limit test. In the
stoppie dot product, the inlined `CMatrix::GetRight()` supplies a temporary for the
operand sort at 0x6eb2b9. The [inline replay](c2.md#recovering-inline-vector-arguments)
recreates both fixes with `try-x87 --inline`.

First-use order also resolves six wheel force operand swaps. Initialize the rear brake
bias and grip before the suspension normal, and wheel adhesion before the front brake
bias. Check both front wheel paths as well as the rear wheel.

At 0x6e97f0, keep a candidate that fixes the projection even if the total drops.
Moving the first front projection's initialization into the wheel adhesion slot
fixed two instructions but reversed all three grip products (4,274 exact).
Initialize both locals before the biases, reuse the axle matrix pointer and
bind the front surface by reference after the projection. Reading `m_matrix`
directly in the rotation call still swapped EAX and EDX (4,276). Refreshing
the pointer before the call restored those four instructions (4,280).
The reference preserves the separate surface reads across calls.

At 0x6e8b19, naming the skid-mark array after the wheel index puts ESI in
the base field and EDX in the index field. Remove the earlier line length
pointer to compensate for the new local. That still reversed the x and z
adds at 0x6e91e8 and 0x6e9205. Removing the parentheses around
`gTimeStep * wheelieLean` restored both without changing the grouping
or any relocations. This took the score from 4,280 through 4,227 and
4,277 to 4,281. Check the exact operand order even on a shape tie.

The [joint replay](c2.md#replaying-x87-frame-allocations) fixed 0x6e83ad,
0x6e92ae and 0x6eb354 together at 4,256 exact. Keep that intermediate
result. Using the reference-returning matrix accessor on the forward speed
and inlining the suspension, axle and front wheel rotations retained those
orders with a component constructor for the last stoppie force (4,280).
MSVC creates `_forward+4.f4` after inlining the **whole** function.
At 0x6e97b1, compare its weight with the normal's in `fields --all`.
Initialize the normal pointer before the two trig calls and take the actual
address after the rotation. Parenthesizing the steering product restored
the first projection but disturbed the rear one. Using compound assignment
for the first adhesion penalty restored the rear projection too (4,290).

Initializing `restWeight` before the damping branch fixes the blend at 0x6e85c3.
Move the wheelie lean reference past the two damping forces to preserve the
load order at 0x6e7fea. This can leave the same instruction score while
silently swapping the two globals at 0x6eb0d0. Android's by-value
`CTimer::GetTimeStep()` in the two damping powers lets MSVC see the
wheelie multiplier before the first direct time step reference. This gives
the original time step load followed by the multiplier.

Check `python3 -I tools/score.py 6e7b10 --relocs` as well as instruction order.
To inspect the three damping copy differences at 0x6e7ca8, first run
`git show e94a81d3:src/Entity/Vehicle/BikeControl.cpp > build/bike-before.cpp`.
`python3 -I tools/c2.py 6e7b10 copies --src build/bike-before.cpp --name gBikeAngular --at 6e7ca8`
traces the single 12-byte assignment at IL offset 44. MSVC creates moves
at offsets 0, 4, 8 and retains that order through emission. Steam reads
and writes offsets 8, 0, 4. Direct initialization, assignment, construction
from the RenderWare base, a const reference and whole-vector `memcpy` all
followed the same 0, 4, 8 path in ProcessControl. MSVC 16's ordinary
unrolled copy loop increments the offset by the transfer width. Look for
a different input to Lower before adjusting the scheduler.
`python3 -I tools/c2.py 6e7b10 sched --all` shows the three load/store
pairs already ordered x/y/z before scheduling (region 13, lexical positions
4–9). The scheduler interleaves them with the damping scale and matrix setup.

One diagnostic variant gets **all six accesses** right. Move `damping` before
`restWeight`, use it for the later `wheelSpeed` calls, and declare a separate
`CVector turnForce` after the first damping matrix pointer for the two forces.
At the original copy site, copy z with a four-byte `memcpy` and then the first
eight bytes with another. Taking the vector's address for the wheel calls keeps
the otherwise dead z store. This experiment gives zero relocation differences
with `python3 -I tools/score.py 6e7b10 --relocs FILE.cpp`, but only 4,186
exact instructions. The split creates two extra field symbols before `angular`
(`_damping+8.b4` and `_damping+0.b8`). The separate force adds another local
before the first rotation.

The [split-copy fixture](../tools/tests/bike_split.patch) recovers **4,279 of
4,297** instructions with the correct 14,484 bytes, 0x198 frame and no missing
or extra instructions by shape. Reproduce it on a copy of the unit:

```sh
mkdir -p build/bike-split
file=build/bike-split/BikeControl.cpp
cp src/Entity/Vehicle/BikeControl.cpp "$file"
patch -l -s -f "$file" tools/tests/bike_split.patch
python3 -I tools/score.py 6e7b10 --nonexact --try "$file"
python3 -I tools/score.py 6e7b10 --relocs "$file"
```

Removing the bike flags, centre and compression aliases compensates for the
three extra early symbols. Bind the wheel speed reference immediately before
the axle array. A value local for stoppie speed, the front rotation call,
the rear right-axis accessor and the scalar order in the burnout force also
affect earlier x87 choices. Compare the allocation streams after inlining.

The five remaining x87 sites are the second turn offset (0x6e804c), averaged
turn speed (0x6e8225), ground normal (0x6e924f), first front projection
(0x6e97c2, first visible difference at 0x6e97b1) and stoppie damping
(0x6eb2dc). Only the last one produces a relocation diagnostic, at 0x6eb2e2.
Frame replay alone cannot change the two optimizer temporaries at 0x6e8225.
Replacing the early wheelie lean reference with a turn speed reference for
the x component gets 4,281 but reverses the two global loads at 0x6eb0d0
and 0x6eb0d6. Keep checking those targets even on an improved score.
The successful route starts with the 4,279 fixture. Run [optimizer replay](c2.md#replaying-optimizer-temporaries)
to group the first angular product and use compound subtraction for rear wheel
speed. MSVC visits the airborne front-wheel update **before** the first
projection and the airborne rear-wheel update **between** the two projections.
The first candidate fixed both 0x6e804c and 0x6e97c2 with no aligned x87 losses
(4,288). Its seven-byte shortening made positional agreement fall below 49%.

Writing `inverseCount * m_groundNormal` restored the size (4,291). The remaining
optimizer keys at 0x6eb2dc and 0x6e8225 needed shifts of +1 and +2 respectively.
Group the y damping product and the y sum in the second turn offset, then
remove the two groups in brake and front brake bias to cancel the shift before
the wheels. That left just 0x6e92ae (4,295). Use `Multiply3x3_MV` directly for
the suspension end point and `RotateVectorTo` for the first front wheel.
Moving those inline allocations across the dot product fixed the final pair
without disturbing the other sites.

## The one rule

The compiler works in stages, and each stage decides from function-wide counts made by the stage before it.
**Fix the stages in the compiler's order, score only the current stage, and accept that later-stage scores
fall while you do.** Every time we broke this rule the work was redone:

- **Slots before shape.** Slot agreement went from 16% to 64% on 11-29. The shape pass on 11-30 put it back
  at 13%.
- **Operand orders before the frame.** On 11-29, at 60% slots, a dozen operand orders were tuned one by one
  by moving reference declarations ("fixed x, reversed y and z"). None of it survived the next two days.
- **Pads before structure.** Key pads were searched three times on 12-02, because loop and aliasing fixes
  kept landing after them. The spring-loop rewrite alone took the count from 4,263 to 4,250.
- **A hack kept because it scored.** On 11-29 the four `!= 1.0f` compression tests got mixed literal sides,
  because that moved a call back into place. The consistent form was known to be right on 11-30 and parked
  because it cost 40 instructions. It was the last-day blocker on 12-03, and by then it was free.

The opposite also happened and is the model to follow: the zero-shape candidate was merged on 11-30 although
it dropped the exact count from 3,737 to 3,676. The count was back above 3,700 within the hour and never
looked back.

## Phases

| # | Phase | Hunt this number | Until | Tools | Ignore |
|---|---|---|---|---|---|
| 0 | Behaviour | call-target multiset, relocation targets, FP constants in order, size of each interval between call anchors | all equal, size within about 1% | `calldiff.py`, `score.py --relocs`, reading the asm | everything else |
| 1 | Shape | order-free instruction multiset: missing / extra | 0 / 0 (two or three left is fine) | `shape.py --where`, `variants.py` | exact count, slots, bytes |
| 2 | Frame | frame size, then stack-slot agreement | exact size, 100% | `stackmap.py`, `c2.py slotscore / want / colours`, `c2slots.py what` | scratch registers, operand order |
| 3 | Registers and order | exact aligned instructions, by address window | only commutative operand swaps and their consequences left | `c2.py regmap`, `schedwant.py`, `score.py --at` | positional bytes |
| 4 | Operand order | the list of non-exact instructions | empty | `symkeys.py sites`, `c2solve.py sorts` | |
| 5 | Confirm | `./match`, `score.py --relocs` | MATCH, 0 differ | | |

Where this function stood at each boundary: phases 0-1 ended at 3,676 exact (zero shape, 13% positional
bytes); phase 2 at 4,214 (100% slots); phase 3 at about 4,263; phase 4 closed the last 34.

### Which phase am I in

Classify the non-exact instructions by their first difference. The mix says where the work is:

| Remaining differences are mostly | You are in |
|---|---|
| outside any matching mnemonic run; missing or extra instructions | phase 0 or 1 |
| stack offset alone | phase 2 |
| callee-saved register (`esi / edi / ebx`), or one load / store sitting earlier or later | phase 3 |
| swapped operands of `fmul / fadd / add`, `eax / ecx / edx` rotated in a two-instruction pair, `fxch` | phase 4 |

At 3,710 exact the split was 225 stack-only, 85 register, 14 x87, 115 other operands, 148 unaligned: a phase 2
function, whatever the 97% mnemonic score suggested. The 88 scratch-register rotations listed then were never
worked on directly. They went away as consequences of frame, aliasing and operand-order fixes.

### Metrics, and when each one lies

- **Positional bytes:** useless until size is exact and nearly everything matches (13% at 3,710 exact, 42% at
  4,058, 67% at 4,220 with exact size, 95% at 4,277). One short instruction early shifts all later bytes. A
  day was spent tracking where disp8 / disp32 and 5 / 6-byte loads drift apart; every one of those was a slot
  or register difference that the later phases fixed anyway.
- **Total size:** a weak signal. An 18-byte-short candidate looked better than it was, and extra code in one
  place hides missing code in another. Size *between two call anchors* is a good phase 0 lead.
- **Mnemonic alignment %:** phase 0 only. It sat at 97-98% for two days while 500 instructions differed.
- **Shape diff (missing / extra):** the phase 1 target, and the only score an allocation change cannot move.
- **Slot agreement %:** the phase 2 target. Meaningless before shape is zero and the frame size is exact: one
  missing 4-byte colour shifts every colour after it. It counts plain `ebp` operands only, so check indexed
  arrays (`[ebp+edi-0x138]`) by hand.
- **Exact aligned instructions:** the main score from phase 3 on. Read gained / lost, never the net: a
  correct structural fix often nets negative because it flips unrelated operand orders.
- **Per-window exact:** judge a candidate on its own address window (non-exact originals there plus our
  extra instructions). "Zeroes its window" is the test for a source fact.

## Phase notes

### 0. Behaviour

Ghidra's draft is wrong in ways no later tool reports: wrong member offsets (`centre + right` for
`centre + up`), wrong constants (`* 2.0` where the original has `(double)0.075f`), one loop where the original
has three passes, repeated calls attributed to the wrong site. `relocs.py` only checks matched functions, so
run `score.py --relocs` on the function itself.

- Check the function's real end in the disassembly first. `functions.tsv` was six bytes short here.
- Count call sites by resolved target, repeats included, and use them as anchors. Tell repeated calls apart
  by what consumes their result. Then compare block by block between anchors.
- Compare the float constants loaded, in order.
- **A callee the original calls from some functions and inlines in others is an inline function, not a unit boundary.**
  `tools/inlinetrial.py` marks each `[unit]` callee `noinline` and reports which callers' calls become equal; that is
  necessary, not sufficient. Of 32 callees moved to their own file on that evidence, 8 cost MATCHes or near-matches elsewhere
  (`CTaskSimpleKillPedWithCar` ctor into `Clone`, `CPickup::Remove` into `ReInit`, `ScaleX`/`ScaleY` into `0x5883c0`,
  `CPedList::FillUpHoles` into `0x6c8310`...) because the original inlines them at those sites. After a move, compare every
  function of the old file against its earlier status, and undo the move when a MATCH or an 80%+ function falls.
- This is the only phase that parallelises: 4, then 8 address windows, one agent each on its own copy, scored
  on its window, merged three-way. The merge kept about 90% of the summed gains (87% to 95% aligned in one
  afternoon). From phase 1 on every change is coupled function-wide; extra agents only help as independent
  investigators of one question each.
- `permute.py` is usable here and nowhere later, and every result needs a behaviour audit: it kept an
  unbraced second store, `x / 1000.0 * 50.0` for `x / 50.0 * 1000.0`, and `!8 & flags`. All compiled and
  scored better.

### 1. Shape

Each remaining item is a real source difference: a vector staged or scaled in place, a `?:` against an `if`,
a call written once or in both branches, one pointer plus an index against two pointers, `pow(float, float)`
against `(float)pow(double, double)`, a value rounded through an inline getter. Read the original at the
place `shape.py --where` names, write five to fifty spellings with `variants.py`, score them together.

A tail or head merge the original has and we lack is shape. One (the pad-shake call written in both
branches) was worth 102 instructions.

### 2. Frame

How the packer works (replayed for all 347 elements here, so trust it): elements are visited by increasing
size, then decreasing use count; each joins the newest compatible colour; colours are laid out by
`1000 * uses / size`. Declaration order and symbol numbers play no part. What follows from that:

- **Use counts are taken before flow optimisation.** A call or test written in two branches counts twice
  even when the final code has it once. Several slots only fell into place by writing code in both branches
  that the compiler later merged, or by testing a flag on both paths.
- **Lifetimes decide sharing.** The source facts were of four kinds: one local reused across exclusive
  branches (a shared `weight`, a shared `speed`); one local per pass instead of one for all; an array where
  we had two locals (`CVector axles[2]`); an address-taken local. Scope braces matter: a call keeps its
  whole scope's address-taken locals live.
- **Read storage reuse off the original.** The pointer arguments at each call site and the stores before it
  show which values share an address. Do this before asking the model.
- **Aggregate by colour, not by symbol or displacement.** A 12-byte colour's uses are the sum over its three
  words. Per-displacement counts made colours look out of order for hours.
- **The loop:** frame size first, then colours from the top. For each wrong colour ask the trace why
  (`c2.py want`, `colours --elem`), predict the edit (`c2slots.py what`), compile it, trace again. A
  prediction that the compile does not confirm is a model knob, not a source edit.
- A single use is often the whole difference (`53` against `52` moved 26 elements). Equal keys go through an
  unstable sort; do not try to tune a tie, change a count.

16% to 100% took about fifteen such facts over a day and a half. With the loop above from the start it is a
half-day job.

### 3. Registers and instruction order

Try `realize try-lifetimes --top 1` before reordering locals when the frame
has an extra 12-byte vector slot or a shared output pointer swaps slots with
a spill. When a local x87 fix introduces swaps elsewhere, use
`realize try-x87 --protect --top 1` to balance grouping in optimizer order.
See the [FollowPed examples](c2.md#protecting-x87-sorts-and-reusing-vector-storage).

For a callee-saved register swap, try `realize try-regs`. For an x87 constant loaded
on both sides of a branch, try `realize try-constants`. The [FollowPed replays](c2.md#recovering-registers-and-constant-loads)
show how to test the first proposal with stock MSVC before exploring more variants.

- **Callee-saved registers:** which value is live across what. A pointer local kept alive too long took
  `edi` here; a `bool` needed a byte register and so could not have `edi`.
- **Order of independent loads and stores = aliasing the compiler assumed.** `schedwant.py` names the
  dependence. Every verdict was a source fact: a reference local against direct member access, `extern`
  against file-static, a pointer bound in a statement of its own.
- **Counted loops:** settle counter type and form here (`for` with `unsigned short`, which pointer is
  source-level, which is an index).
- **Constant loads:** a named constant is its own symbol and gets hoisted on its own; a literal shares one
  candidate with every equal literal in the function.
- **Keep the symbol count constant from here on.** An edit that adds a local should remove one nearby. Edits
  made that way (reusing an existing `CMatrix*`, trading one reference for another) scored `+14 / -0`,
  `+8 / -0`; edits that changed the count scored like `+90 / -61`.
- **Do not use live reference locals as padding.** Six of them were added for their key effect on 12-01 and
  removed on 12-02, because a reference that is read through changes aliasing. A pad must be dead.

Finish this phase completely, loops and aliasing included, before phase 4.

### 4. Operand order

**Try the source tools first.** For several reversed x87 operations, run
`python3 -I tools/c2.py <addr> realize try-x87 --combine --top 1 --out build/candidates/<addr>`.
Use `fields` to see shared producers and `realize try-x87 --at VA` to isolate one pair.
For scratch-register rotations on local addresses, use `realize why-scratch` and
`realize try-scratch`. See [the diagnostic table](c2.md#choosing-a-diagnostic) and
[the six-swap replay](c2.md#solving-the-six-swaps-together). Compare the whole function.
If the first plan misses, inspect the remaining sites before widening the search.

The manual fallback below describes the original case study.

What is left is which operand of a commutative operation is evaluated first. The compiler sorts by a weight
whose low bits hash the operands' symbol keys, and keys depend on how many symbols and temporaries precede
them. So any edit anywhere flips 20 to 100 sites.

1. Run `c2solve.py sorts --classes frame,tmp,glob --kinds add,sub,swap --n 1,2,3,4,5,6,7,8` once. Its
   source-expressible edits compiled as predicted (+28 in one go). The default `--n` stops at 4 and misses
   shifts of 5 to 6.
2. For each site left, read the weights: `symkeys.py sites --line L --pass 1|2` prints both operands'. The
   hash rules are in `matching-patterns.md` ("Operand order: parentheses and early keys"). Compute which key
   must move and by how much.
3. Use the cheapest lever with no side effects, in this order: swap the positions of two existing pads;
   redundant float parentheses (each shifts later temporaries by one, four are neutral); an early first
   reference for a named local; a dead reference. Check where an inline helper binds its reference, too.
4. Several sites sharing one operand are one fix. Look for the shared operand first.

The last seven instructions fell in about three hours this way, after a night of search had stalled on them.

## Brain or search

| Situation | Use |
|---|---|
| Any phase 0-3 difference | Brain plus compiler trace. Every one had a cause that could be read off. |
| Five to fifty spellings of one window | Enumerate with `variants.py`, score together. Directed, not random. |
| Several fixes that each zero their window but lose elsewhere | `togglesearch.py`: compiled combination search over toggles (process pool, about 12 variants in 2 s, about 10k compiles). The one place search was necessary. |
| Pad counts in inline helpers | Search, once, at the very end of phase 3. |
| One stubborn site | Never search. 900 spellings of the rest-tilt clamp, 19 of the blend and 16 orientations of the compression tests found nothing. Each cause was a compiler rule (per-symbol constant hoisting; a key threshold; consistency across four tests). |
| Random permuter | Phase 0 only, with a behaviour audit. |

Search results expire: a search answers "which pads suit this exact symbol count", and the next structural
edit changes the count. Negative results expire too: a de-hack sweep of 10k compiles found nothing, and the
same sites fell later to another lever.

## Tools

**c2scope is what made this possible.** It traces the real compiler back end (`c2.dll`) while it compiles our
source, and replays its decisions. Without it a difference is a guess about source spelling; with it, the
question "why did the compiler put this here" has an answer. `tools/c2.py <addr> <mode>` is our wrapper (it
finds the source, the mangled name and the flags); the rest are run from `~/Projects/c2scope/tools`.

| Phase | Question | Ask |
|---|---|---|
| 1 | What does the IL look like at pass X? Why was this block moved? | `c2.py il --at PASS --grep RE`, `c2.py layout` |
| 1 | Why is this float constant loaded twice / not hoisted? | `c2.py regs --all-classes --why _real@...` |
| 2 | Which colours are at the wrong offset, and what is in them? | `c2.py slots`, `slotdiff`, `colours` |
| 2 | Why did element A not join colour C? Why is A live at B's definition? | `c2.py colours --elem A`, `lod-why A B`, `pas-why A` |
| 2 | How many uses did the packer count, against what the listing shows? | `c2.py use-audit --off / --elem` |
| 2 | What edit gives the wanted offsets? What does one edit move? | `c2.py want`, `c2.py what EDIT` (no compile) |
| 2 | Which of these variants has the best frame? | `c2.py slotscore FILE...` |
| 3 | Which variable sits in which register / x87 position, against the original? | `c2.py regmap` |
| 3 | Why did this variable miss `esi / edi / ebx`? | `c2.py reg-blame VAR` |
| 3 | Why is this load before that store? | `schedwant.py --asm-vs` |
| 4 | Which operand sorts are swapped, and what are both weights? | `symkeys.py sites [--line L --pass N]` |
| 4 | Which key shifts fix the most sorts at once? | `c2solve.py sorts --n 1..8` |

Our own tools, in the order they earn their keep:

1. `score.py` (`--try`, gained / lost lists, `--relocs`, `--at`, `--sync`): the scoreboard throughout.
2. `shape.py --where`: made phase 1 possible. Before it, shape and allocation differences looked alike.
3. `variants.py`: cheap directed enumeration.
4. `stackmap.py`: our locals against the original's slots, from the listing alone.

The IL lifter (`lift.py`, c2scope) reads the original's machine code back into compiler IL to diff against
ours. It was ported to 16.00 during this work (self-check 27% to 89% on this function) and by then reported
no IL difference: the function was already past phase 1. It gave no fix here. Where it should pay is at the
start of phase 1 on the next function, as a second opinion to `shape.py`; that is untested.

Did not pay back here: `c2force.py` (forcing the derived register, slot, scratch and order choices did not
bring the function closer), `x87vals.py`, `permute.py` after the first day, the positional-bytes score, about
forty compiler-flag trials, reverse-engineering the frame sort's tie-breaking.

c2scope's 16.00 support from this work (the `lift.py` port, `c2force.py`, `x87vals.py`, `regalloc.md` 3.7) is
uncommitted there and tested on 16.00 only.

Added after this function, from what had been scratch scripts:

- `score.py <addr> --classify [--list]`: the table under "Which phase am I in", counted, with the phase it
  suggests. Works per `--try` variant.
- `score.py <addr> --nonexact [--window LO-HI]...`: the non-exact instructions (original | ours, source line,
  class). `--window` also limits the exact / gained / lost scoring to those original addresses.
- `score.py` now masks an operand only when its bytes are really relocated. Before, short relocation
  placeholders showed as false differences (10 of them at `4b112de`).
- `togglesearch.py <addr> BASE.cpp SPEC.py`: the compiled combination search. It checks that every edit
  applies exactly once, replaces a helper's pads instead of adding to them, compiles each alternative alone
  first, and reports the share of failed compiles.

## Working habits that paid

- Commit every state that beats the last, with the score in the subject. Backtracking was needed often.
- Report every change as `+gained / -lost` with addresses, not as a new total.
- After each commit, list what remains by address cluster and by class. That list is the plan.
- Verify a model prediction on both sides: what-if on the trace, then a real compile, then a new trace.
- Every matching-only construct gets its comment when added. They are the first suspects later.
- The unit's other matches must hold after every commit. Inline helpers are shared.

## Traps that cost hours

- Comparing variants over different extents. Use the original's return address for all.
- A toggle harness that adds a pad on top of an existing one redeclares it: 50 to 80% of compiles silently
  failed in two searches.
- Searching while someone else renames across the tree.
- Parking a known structural fix because it nets negative. Apply it, then recover the operand orders.
- A sequence aligner pairing two similar blocks 228 bytes apart. Check the call opcodes before believing a
  large drift.
- Inferring a local's type from a frame-size change. Look at the emitted spills.
- A local struct inside the function hides the function from the tracer's `--func`. Keep helpers at file scope.

## A budget for the next one

For a function of this size, with the tools as they are now. These are estimates, not measurements:

| Phase | Aim |
|---|---|
| 0 Behaviour (parallel windows) | half a day |
| 1 Shape | half a day |
| 2 Frame | half a day |
| 3 Registers and order | half a day |
| 4 Operand order | a few hours |

If a phase runs to twice its aim, the usual cause is an unfinished earlier phase. Check its number again
before pushing on.

**Open decision:** phase 4 fixes are mostly matching-only (pads, parentheses, early references) and say
nothing about the original source. For the remaining few hundred large functions it may be right to stop at
the end of phase 3 (shape 0, slots 100%, 0 relocation differences, only operand swaps left), record that as
its own status, and do phase 4 in bulk later when the tooling can derive the pads.
