# Class cleanup review and acceptance

Version: 2. Target: GTA San Andreas Steam v3.0, executable built 2014-12-01.

This specification defines what we mean when we say a class has been cleaned up.
It also defines the evidence needed to accept an incremental cleanup without
claiming that the whole class is finished. It applies to the class, its unit(s),
shared layouts, globals, helpers and affected callers. Repository instructions in
`AGENTS.md` remain authoritative.

## Verdicts

Record these conclusions separately:

| Conclusion | Acceptance condition |
| --- | --- |
| **Pass accepted** | The declared changes satisfy the applicable rules below; no unexplained regression or new defect remains. Existing debt is enumerated. |
| **Class cleaned** | The entire declared class scope satisfies all applicable rules, including naming and typed access. No outstanding required finding remains within that scope. |
| **Original unit ownership established** | Original object boundaries and membership have supporting evidence. Logical grouping alone is insufficient. |
| **Unit byte-complete** | Every expected function matches and required data/relocation checks pass. Only then may its `units.txt` status become `done`. |

A class can be cleaned while its unit remains `wip`. A useful pass can be accepted
while the class remains unfinished. Unknown unit ownership must remain explicit.
None of these conclusions alone establishes runtime correctness.

Each conclusion is `accepted`, `rejected` or `incomplete`. Missing evidence means
`incomplete`, not a pass. Existing failures may be recorded as debt for an
incremental pass; they cannot be silently waived to claim **class cleaned**.

## Review scope and baseline

Before editing, record the source revision plus dirty-file content hashes, target
executable hash, compiler/options and explicit owned paths. A Git revision alone
does not identify a dirty workspace. Include affected consumers of changed shared
headers, prototypes and globals, even when they are outside Audio.

Capture an address-keyed inventory of expected functions and data, source owners,
match statuses and existing findings. Include dead functions, deleting destructors,
inline emissions, static initialisers, tables and vtables where applicable. Use
`units.txt`, disassembly of the whole claimed range and available object evidence;
Ghidra drafts and the current source are not a complete inventory by themselves.

State whether the review covers a whole class or a named subset. List residual
work with addresses and paths; “other stuff remains” is not a reviewable scope.
Never compare only total MATCH counts: a gain can conceal a regression elsewhere.

## Required rules

All rules are required when applicable. Automated checks may identify candidates;
they do not establish semantic names or original ownership on their own.

### Ownership and identity

| ID | Acceptance criterion | Evidence / checking method |
| --- | --- | --- |
| OWN-01 | Every expected function/data item remains accounted for, with no accidental deletion, duplicate address or reassignment. | Before/after address inventory; inspect changed annotations and emitted objects. |
| OWN-02 | File and class ownership claims distinguish established facts from provisional grouping. Splits follow evidence of original objects, not file length or convenient subclasses. | Range disassembly, object-boundary evidence and explicit confidence/limitations; update `units.txt`. |
| OWN-03 | Methods have the correct receiver/class; free/static functions are not made instance methods merely to fit a layout. | Callers' ECX/arguments, body accesses, RTTI/vtables and construction context. Do not inflate a class to accommodate a misplaced method. |
| OWN-04 | Address annotations, address order and required mangled targets remain valid. Overloaded addressed functions have distinct resolvable names under the current build tooling. | Source inventory and compile/build address resolution. |
| OWN-05 | Each `.cpp` contains the function implementations that reasonably belonged together in the original source/object unit, including its helpers and initialisers. No arbitrary aggregation, class-only split or misplaced implementation remains in a completed unit review. | Explicit membership inventory supported by range disassembly, references and object evidence. One original unit may contain several classes. Uncertain membership is recorded as incomplete, not asserted as fact. |
| OWN-06 | Implementations follow the reconstructed original source order. Address order is the repository default where no stronger evidence exists; departures require an explanation. | Compare the ordered source address inventory with the original unit; distinguish compiler-emitted inline bodies, destructor variants and other generated code from ordinary source definitions. Do not claim machine-code order proves exact original source order. |
| OWN-07 | The unit defines the static data, globals, class static members and tables that belonged to it, with correct type, linkage, size, initial contents and initialisation behaviour. An `extern` resolved to original data by `tools/exe/build.py` does not replace an owned definition. | Inventory owned data alongside functions; inspect emitted symbols, sections, initialisers and relocations. Distinguish genuinely external data and compiler-generated data. Missing owned definitions prevent completed unit acceptance even when the patched executable runs. |

### Includes and declaration ownership

| ID | Acceptance criterion | Evidence / checking method |
| --- | --- | --- |
| SRC-01 | Declarations of functions, classes and globals owned by other units come from their owning shared headers, rather than handwritten `extern` declarations or copied prototypes in the `.cpp`. | Inspect declarations and include provenance; compare with the owning definition. Unit-private forward declarations may remain local. Header declarations do not replace the owned definitions required by OWN-07. |
| SRC-02 | All `#include` directives are grouped at the top of the file, after any leading comments and necessary preprocessor configuration, before declarations and implementations. | Source/preprocessor review, including conditional includes. No includes interspersed with function bodies or data definitions. Preserve required include ordering and configuration semantics. |

Here an external **declaration** (for example `extern int gCounter;`) belongs in
the owning header; the storage-providing **definition** belongs in its original
unit. The review must check both sides. Class cleanup does not establish unit
completion when related implementations or owned data are still elsewhere.

### Names and readable source

| ID | Acceptance criterion | Evidence / checking method |
| --- | --- | --- |
| NAM-01 | Files, classes, methods, free functions, helpers, parameters, locals, fields and globals have names describing their role where recoverable. | Review declarations and bodies, including unused/dead functions. No unexplained `Func_<address>`, `CUnk*`, `g_<address>` or decompiler temporary names in a fully cleaned scope. |
| NAM-02 | Names have an evidence basis: RTTI, strings/API, reference implementation correlated to v3.0, clear behaviour, or a stated provisional inference. | Record the source, address and reasoning for non-obvious identifications. Provisional descriptive names are welcome; do not present them as recovered original symbols. |
| NAM-03 | Genuine unknowns remain honest and specific, such as `field_24`, rather than invented semantics. | Record unresolved fields/functions as debt. Unknown field placeholders are permitted when layout is proved; unresolved function/global roles prevent claiming their naming work complete. |
| NAM-04 | The file reads as ordinary C++ rather than renamed pseudo-C. Related operations, locals and control flow are understandable. | Human review: remove pointless casts/aliases, misleading comments and redundant scaffolding, while retaining documented shapes required for matching. Avoid unrelated stylistic churn. |

The v1.0 `../gta-reversed` project is a valuable naming reference, not authority
for v3.0 addresses, layouts, signedness, prototypes or algorithms. Correlate by
behaviour and call relationships. A similar name is not proof of equivalence.

### Typed access and shared layouts

| ID | Acceptance criterion | Evidence / checking method |
| --- | --- | --- |
| LAY-01 | Object fields use named members. No raw `this` offset arithmetic, untyped field-access macros, or helpers that conceal those operations remain. | `tools/fieldify.py` report plus source/AST review. Follow aliases of `this`; a clean text search alone is insufficient. |
| LAY-02 | Accesses to other understood objects and parameter records use their shared types and named members. | Inspect byte pointers, integer offsets and fake local class views. Unrecovered external layouts are explicit debt, not silently counted as cleaned. Actual byte buffers and serialization cursors are not object-field violations. |
| LAY-03 | Each class/family has one shared layout; consumers agree on it. | Shared headers and `tools/layouts.py`; no per-unit copies or unions invented to reconcile contradictory owners. |
| LAY-04 | Every introduced field has proved offset, width, signedness, array stride/count and applicable alignment. Class size and embedding boundaries agree with the binary. | Offset comments, fresh 32-bit layout probes, neighbouring members and original loads/stores. `sizecheck.py` is supplementary evidence, not proof of layout correctness. |
| LAY-05 | Size checks cover shared records and permit the established 64-bit build convention. | For example `sizeof(X) == 0x38 || sizeof(void*) != 4`. Check offsets as well as total size; padding can conceal a misplaced field. |
| LAY-06 | Typing does not add construction, clearing, copying, destruction or initialisation side effects. | Review POD/triviality changes and emitted code. Preserve original partial initialisation and padding treatment. |
| LAY-07 | Aliases, flags and bit representations preserve the original accesses. | Check overlapping globals, signed/unsigned comparisons and bit-preserving copies. A necessary explicit unsigned view is preferable to a prettier but incorrect comparison. |

Legitimate representation operations may need casts. They need a concrete purpose
and correct width, not blanket cast removal. Matching accommodations must explain
why they exist. A remaining raw object-field cursor is recorded debt; moving it
into a helper does not satisfy LAY-01 or LAY-02.

### Behaviour, ABI and object contents

| ID | Acceptance criterion | Evidence / checking method |
| --- | --- | --- |
| BIN-01 | No previously matching address loses MATCH. No expected address disappears. | Compare complete before/after address sets and statuses, then run full `./match` before completion. Attribute concurrent unrelated changes separately with evidence. |
| BIN-02 | Changes to already nonmatching functions are identified and justified individually. | Compare compiled code; inspect original disassembly, ABI and affected call/data paths. Remaining nonmatches do not excuse unreviewed behaviour changes. |
| BIN-03 | Relocated references still target the correct functions/data; tables and static data retain required contents and sizes. | `tools/relocs.py`, before/after object data and relocation inspection. Masked byte matching alone cannot establish this. |
| ABI-01 | Definitions and every affected declaration agree on return width/signedness, arguments, calling convention and global type. | `tools/declcheck.py` and original callers/callees. One addressed external declaration per line with its own address comment. |
| ABI-02 | Virtual slots, inheritance and destructor variants retain original targets and conventions. | `tools/vtcheck.py`, RTTI and emitted vtables. No placeholder `_purecall` replacing a real method. |
| ABI-03 | Stack cleanup, receiver use, local buffers, object sizes and overlapping data remain safe. | `tools/abicheck.py`, `tools/sizecheck.py --cached`, `tools/aliascheck.py` where relevant; inspect changed nonmatching bodies. Ensure disassembly checks cover the whole function. |
| SEM-01 | Cleanup preserves original behaviour, including odd algorithms, bugs, evaluation/call order and partial writes. | Human review against v3.0 assembly. Do not substitute a tidier reference algorithm; mark confirmed original bugs `// sic`. Behaviour fixes require separately identified scope/evidence. |
| SEM-02 | Constants and arithmetic retain intended precision, signedness and representation. | Inspect float versus double literals, rounding boundaries, narrowing, bit masks, comparisons and relocated constants. |
| PORT-01 | Source stays 64-bit-clean where this costs no x86 bytes. | Pointer conversions use `intptr_t`/`uintptr_t`; allocation sizes use `size_t`; Win32 values use `DWORD`. No port-only `GTA_PORT` branches added to main. Recheck x86 code. |

Call-target comparisons must resolve names using each snapshot's own declarations
and addresses. Static call-site counts can change through unrolling or compiler
duplication; explain such changes against control flow rather than treating equal
counts as proof, or different counts as an automatic behavioural failure.

## Verification workflow and tool limits

1. Capture the baseline and scope once. Batch naming/layout work before expensive
   checks; use focused compiles/layout probes while iterating.
2. Compare the affected address inventory, MATCH set, changed nonmatching bodies,
   data and relocations. Expand scope whenever a shared declaration/layout changes.
3. Run full `./match`, then `python3 -I tools/relocs.py` and
   `python3 -I tools/declcheck.py` before completion, as required by repository
   instructions. For code used in our exe, also run the vtable, ABI, cached size
   and alias checks listed above. Reuse an existing run only if its inputs cover
   the final source and tool versions being accepted.
4. Review source-quality and evidence rules manually. Automated absence of a
   pattern cannot establish a semantic name, layout or original object boundary.
5. Update the acceptance record, `units.txt` and `handoff.md` as appropriate.
   Add durable binary discoveries to `docs/binary-facts.md`.

Record exact commands, input identities, scope, exit status and artifact paths.
Do not invent per-file options for tools that only support whole-tree runs.
Existing global failures must be compared with the baseline and triaged by
affected scope; a nonzero global check is not reported as “passed.” Cached reports
need a freshness check. Unknown relocation targets, skipped checks, timeouts and
unfinished scans remain visible. A runtime smoke test supplements these checks;
it does not replace them or prove unexecuted branches.

For documentation-only changes to this specification, validate the document and
diff; no C++ rebuild is needed.

## Acceptance record for future automation

Use stable rule IDs above. A finding identifies a rule, location/address, reason,
evidence and disposition. Keep the report schema version separate from this
document's version. The following is an illustrative report, not a claim about a
current class and not yet a validator implementation:

```json
{
  "schema_version": 1,
  "specification": "docs/cleanup-acceptance.md@2",
  "subject": "CExample",
  "scope_kind": "incremental",
  "scope_paths": ["src/Audio/Example.cpp", "include/Example.h"],
  "baseline_manifest": "artifacts/before-manifest.json",
  "candidate_manifest": "artifacts/after-manifest.json",
  "conclusions": {
    "pass": "accepted",
    "class_cleaned": "incomplete",
    "original_unit_ownership": "incomplete",
    "unit_byte_complete": "incomplete"
  },
  "checks": [
    {
      "rule": "BIN-01",
      "result": "pass",
      "evidence": ["artifacts/match-address-comparison.json"]
    },
    {
      "rule": "LAY-02",
      "result": "fail",
      "disposition": "existing_debt",
      "locations": [{"path": "src/Audio/Example.cpp", "address": "0x500000"}],
      "reason": "Unchanged external record still uses a byte-offset view.",
      "evidence": ["artifacts/layout-review.md"]
    }
  ]
}
```

Check results are `pass`, `fail`, `unknown`, `not_run` or `not_applicable`.
`not_applicable` needs a reason. Findings use `new`, `regression`, `existing_debt`
or `resolved` dispositions. A disposition is not a passing result. Existing debt
needs baseline evidence; unresolved new failures block pass acceptance. Missing
required results or untriaged findings block a conclusive verdict. Human-reviewed
rules record the reviewer and rationale in their evidence artifact.

The manifests identify the executable, compiler/options, source/header/tool
hashes, function/data inventory and baseline findings. Evidence artifacts must
remain available to a later reviewer; scratch `build/` paths alone are not a
durable acceptance record. Publish/archive the relevant artifacts with their
hashes, or record reproducible commands and retained inputs.

An initial automated reviewer should produce findings and evidence, not rename
symbols or silently approve uncertain cases. Start with address inventory,
match-set regression, prohibited access candidates, declaration/layout consistency
and missing review evidence; retain explicit human decisions for semantic naming,
behaviour and original unit ownership.
