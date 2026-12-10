# Call-operation comparison

Run the raw inventory, then the operation comparator:

```sh
python3 -I tools/calldiff.py
python3 -I tools/callops.py
```

`callops.py` compares reachable operations rather than treating every emitted
CALL difference as a behavioral finding. It builds isolated, content-keyed
`/Ob0` invocation objects and normal `/O2` proof objects. It follows bounded
helper boundaries across units, resolves library symbols using archive bodies
and relocation identities, and recognizes supported compiler lowerings and
inline accessor control flow. Source files and `build/match` objects are unchanged.

## Reports

All reports are under `build/callops/` by default:

| File | Contents |
|---|---|
| `summary.json` | Automatic evidence counts, review provenance, unresolved totals and input fingerprints |
| `comparisons.tsv` | Every raw row, its automatic classification, evidence and separate review status |
| `worklist.tsv` | Callers with unreviewed candidates |
| `count-questions.tsv` | Static multiplicity/path questions, including observations after inline recognition |
| `caller-summary.tsv` | Every caller, including resolved and reviewed cases |
| `callers.json` | Recovered original/source inventories and helper chains |

`UNMATCHED_*` means the analyzer has not paired an operation. Unknown dispatch,
incomplete coverage and unsupported effects remain explicit. These categories
are candidates for investigation; the exact global semantic difference remains
unknown.

`CALL_SITES_ALIGN`, `INLINE_ACCESSOR_PRESENT` and `COMPILER_OPERATION_PRESENT`
establish operation presence within their reported scope. Argument equality,
runtime paths, input domains and floating-point side effects require additional
evidence. The `*_COUNT_QUESTION` categories retain differing observed counts;
recognizing an operation does not turn a count difference into equivalence.

Compiler-conversion recognition requires saved-control-word provenance, a
verified chop-mode load, matching result widths and restoration of the untouched
saved word. Overlapping stores, partial copies, unknown stores, calls and stack
rebases invalidate that evidence. Math-wrapper expansion is bounded and keeps
sqrt domain/errno/floating-point-state equivalence unknown.

## Reviewed evidence

The default review layer uses
`docs/bringup/call-operation-audit-2026-12-09.tsv` and its `.context.json` file.
It records the earlier 437-pair review: 331 equivalent cases and 106 corrected
findings. Automatic classifications are preserved in `comparisons.tsv`.
`review_status` and `review_evidence` record the separate human evidence.

An unchanged `REVIEWED_EQUIVALENT` case leaves the action queue. A
`PREVIOUSLY_FIXED` verdict never suppresses a new candidate. Changes to the
review, executable, source tree, included data, headers, compiler, or build flags
invalidate the review context and restore the candidates to the queue. The
context is deliberately conservative: an unrelated source change also requires
review-context revalidation. The analyzer never refreshes that context itself.

Disable reviewed evidence to inspect automatic recognition alone:

```sh
python3 -I tools/callops.py --audit '' --output-dir build/callops-automatic
```

`--reviewed FILE` is a separate optional regression oracle for a matching raw
input snapshot. It does not supply automatic classifications.

## Cache and verification

Diagnostic objects default to `build/callops/noinline/`; normal proof objects
default to `build/callops/normal/`. Their signatures include source contents,
headers, compiler DLLs and flags. Unsupported or unavailable proof bodies cannot
supply an equivalence exclusion. The comparator refuses to publish a new report
if its analyzer or program inputs change during the run.

```sh
python3 -m unittest discover -s tools/tests -p 'test_callops*.py'
```

The test suite includes wrong fields/arguments, extra effects, ambiguous library
identities, invalid conversion lowerings, stale review contexts and cache
invalidation. During the earlier tool-fix validation, nine independently
confirmed omissions were replayed against saved pre-fix source objects using
temporary source markers; each replay retained an original call-site witness.
Those historical artifacts are in `build/call-tool-fix/before-regression.json`
and the adjacent script/log. Current reports no longer use marker-based
omission evidence.
