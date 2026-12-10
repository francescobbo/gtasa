# Matching candidates, second batch, 2026-12-10

Starting point: 9,591/14,401 MATCHes from the fight/drive-by batch. This batch
adds 21 matches with no losses, for 9,612. No commits or game run.

## Accepted gains

| Addresses | Reconstruction change |
| --- | --- |
| 0x40f870 | Streaming update tests only AL from IsVeryBusy. The definition still returns int and MATCHes. |
| 0x43ec60 | Conversation-record iteration uses the original signed pointer comparison. |
| 0x442170 | Entry/exit entity search uses vector subtraction and magnitude. |
| 0x4633e0, 0x463450 | Replay deletion records roll over at cursor+4 > 99,984, rather than 100,000. |
| 0x4a7570, 0x4a7890, 0x4a7920, 0x4a79b0 | FX distance gates use vector subtraction/magnitude-squared. Hydrant preserves unordered comparison behavior; three splash limits corrected from 624 to 625. |
| 0x4bcc90 | Vehicle-on-fire eligibility tests AL from IsLeader and uses vector subtraction/magnitude-squared. |
| 0x4bf730, 0x4bf7b0, 0x4bf8b0 | Collision-event constructor movement-state arguments widened to int; stored fields remain byte/short. |
| 0x4c3c00, 0x4c3d40 | Kill-task case precedes duck-task case in source, reproducing EH-state numbering. |
| 0x5d3d30 | SPLASH comparison uses the original strncmp argument order. |
| 0x61af20, 0x61b040 | Derived collision-event clones match after propagating int movement-state constructor arguments. Both five-function units now MATCH completely. |
| 0x6c0880 | Duck animation callback sign-extends the animation ID. |
| 0x70e360 | Vehicle model switch retains explicit 0x1e7/0x1f1 cases sharing value 60 with 0x1a9. |
| 0x76e050 | Shell-effect distance uses vector subtraction/magnitude-squared, preserving retail's reduction order. |

These are matching functions, not 21 independent behavioral bugs. Some changes
recover equivalent source shape or argument promotion; replay rollover, splash
limits and the startup field correction below change behavior.

## Additional behavioral correction and unfinished work

WinMain's 0x77d1c2/0x77d1d2 accesses are D3DCAPS9::DeclTypes (+0xec), clearing
D3DDTCAPS_DEC3N. The draft edited NumberOfAdaptersInGroup (+0xe8). This field
correction is retained; WinMain remains 99.8%, with one store-order difference.
Constructor/expression/layout variants did not remove that difference.

Fight controller 0x6b4150 remains at the prior batch's faithful tested source.
Additional operand-order variants produced identical code and were discarded.

Fire-manager update 0x54ac90 was inspected as another larger candidate: 2,968
bytes, exact 0xc8 frame, 879 exact aligned instructions, and 98.8% slot
agreement. Remaining differences are mostly x87 evaluation around color-byte
scaling and one dot product. Simple operand swaps/DotProduct substitution emit
identical code; no FireUpdate.cpp source change was retained. Private trials and
the disassembly diff are in the evidence directory.

## Verification and evidence

`build/matching-next-2026-12-10/` contains source snapshots, private variants,
before/after diffs, full/per-file match logs, relocation and declaration logs.
`final-match-delta.json` records every gained/lost address.

The single full pass during the batch recorded 9,609 matches. It exposed two
derived forwarding-ctor regressions caused by widening only the base arguments.
Propagating the int arguments restored both; a final hydrant comparison fix
added another match. Complete per-file passes verify the final 9,612 set.
Later per-file passes also cover vector refinements made during the full run.
Final relocation checking recompiles stale objects and independently checks
the matching address set against the starting baseline.

Final results: 9,612 matching functions, 38,904 relocations verified, zero
mismatch, 1,864 unknown; declaration check has zero dangerous differences.
`relocation-match-delta.json` independently confirms all 21 gains and no losses
after recompiling callers of the revised constructors. `git diff --check` passes.
