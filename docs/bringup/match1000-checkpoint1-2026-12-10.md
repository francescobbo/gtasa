# +1,000 campaign: checkpoint 1

Frozen-source verification reaches **10,158/14,724 MATCHes**, **+157/-0** from the
10,001 baseline. This is an intermediate checkpoint; the +1,000 goal is unfinished.

| Gain category | Count |
|---|---:|
| Existing implementations brought to MATCH | 148 |
| Newly annotated/recovered routines | 5 |
| Boundary confirmations (already exact prefixes) | 4 |

These counts are function matches, not a count of behavioral bugs. Further live-tree
gains after the snapshot are excluded. The initial integration exposed a FileLoader
compile failure after ObjectInfo::fxOffset became CVector; six consumers were updated
to x/y/z without changing offsets. It also rejected 6d41c0's wrong case-18 jump-table
target; the explicit zero assignment/shared return now matches the native target.

Normal matcher/compiler flags and relocation checker rules are unchanged. All 662
annotated units were built in an isolated source/header snapshot while workers
continued in the live tree. Only the two documented integration repairs were applied
to that snapshot. All 10,001 baseline addresses remain MATCHes. Source and object
hashes are retained under the checkpoint evidence directory.

Relocations: **41,402 automatically verified, zero mismatches, 344 automatic UNKNOWN
sites** globally. Ten UNKNOWN sites in four newly matched functions were independently
confirmed: the timer callback slot, a menu function's local float/initialization guard,
WS2_32 ordinal 16 (recv, checked against SDK import-library bytes), and the known CRT
atan2 intrinsic entry. Manual confirmations remain separate from automatic results;
this does not claim the other UNKNOWN sites have been resolved. Declaration check:
**zero dangerous differences**, 49 harmless differences across 31 aliased addresses.

Evidence: `build/match1000-2026-12-10/checkpoint1/`: `match-final.log`,
`relocs-final.log`, `declcheck.log`, `gain-ledger.tsv`, `final-summary.json`,
`manual-new-relocations.json`, and the input/object hash manifests. No game run,
commit, or push was performed.
