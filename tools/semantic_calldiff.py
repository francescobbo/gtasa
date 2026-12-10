#!/usr/bin/env python3
"""Conservative source-aware triage of calldiff's emitted-call differences.

This is not a semantic-equivalence checker. In particular, NEEDS_REVIEW is not
a count of genuine missing/extra operations. The original has no inline debug
provenance, so an absent CALL does not establish an absent operation.

  python3 -I tools/semantic_calldiff.py --input build/calldiff.tsv \
      --output-dir build/semantic-calls --jobs 4

MISSING rows with an exactly resolved call reference in our source are separated
from cases needing binary review. This proves source-level presence only, not
execution, reachability, multiplicity, arguments, or equivalence. Unaddressed
file-local helpers are followed with their full evidence chain. COUNT, EXTRA
and unresolved names are never automatically dismissed as inlining.
"""
import argparse
import collections
import csv
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fieldify
import match

ROOT = Path(match.ROOT)
ADDRESS = re.compile(r"//\s*0x([0-9a-fA-F]{6,8})\b")
FUNCTION_KINDS = {"FUNCTION_DECL", "CXX_METHOD", "CONSTRUCTOR", "DESTRUCTOR", "CONVERSION_FUNCTION"}


def executable_ranges(path):
    data = Path(path).read_bytes()
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    optional_size = struct.unpack_from("<H", data, pe + 20)[0]
    magic = struct.unpack_from("<H", data, pe + 24)[0]
    base = struct.unpack_from("<Q" if magic == 0x20b else "<I", data, pe + 24 + (24 if magic == 0x20b else 28))[0]
    ranges = []
    for i in range(nsec):
        off = pe + 24 + optional_size + i * 40
        vsize, rva, raw_size = struct.unpack_from("<III", data, off + 8)
        flags = struct.unpack_from("<I", data, off + 36)[0]
        if flags & 0x20000000:
            ranges.append((base + rva, base + rva + max(vsize, raw_size)))
    return ranges


def symbol_addresses():
    """Use existing COFFs only; this tool never compiles or modifies source."""
    global_symbols = collections.defaultdict(set)
    local_symbols = collections.defaultdict(set)
    parsed = {}
    for addr, src, target, prefix in match.annotations():
        if src not in parsed:
            rel = os.path.relpath(src, ROOT).replace(os.sep, "_").lower()
            obj = ROOT / "build" / "match" / (os.path.splitext(rel)[0] + ".obj")
            try:
                parsed[src] = match.coff(obj.read_bytes())[1]
            except (OSError, ValueError, struct.error):
                parsed[src] = []
        candidates = [s for s in parsed[src] if s["func"] and s["sec"] > 0 and s["cls"] in (2, 3)
                      and ((target and s["name"] == target) or (not target and prefix and s["name"].startswith(prefix)))]
        if len(candidates) != 1:
            continue
        sym = candidates[0]
        if sym["cls"] == 3:
            local_symbols[(src, sym["name"])].add(addr)
        else:
            global_symbols[sym["name"]].add(addr)
    return dict(global_symbols), dict(local_symbols)


def parse_unit(task):
    src, entry, callers, global_symbols, local_symbols = task
    result = {"source": os.path.relpath(src, ROOT), "status": "ok", "errors": [], "callers": {}}
    if not entry:
        result.update(status="missing_compile_command", errors=["No compile database entry for this source"])
        return result
    try:
        ci = fieldify.load_clang()
        args = list(entry["arguments"][1:])
        args = [a for a in args if a not in ("-c", "-fsyntax-only") and os.path.abspath(a) != src]
        args += fieldify.RESOURCE_ARGS
        tu = ci.Index.create().parse(src, args=args)
        errors = [str(d) for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error]
        if errors:
            result.update(status="parse_error", errors=errors)
            return result
        text_cache = {}

        def lines(path):
            if path not in text_cache:
                try:
                    text_cache[path] = Path(path).read_text().splitlines()
                except (OSError, UnicodeError):
                    text_cache[path] = []
            return text_cache[path]

        def location(cursor):
            loc = cursor.location
            return {"file": os.path.relpath(loc.file.name, ROOT) if loc.file else "", "line": loc.line,
                    "column": loc.column}

        def annotated_addresses(cursor):
            if not cursor.location.file:
                return set()
            path = cursor.location.file.name
            content = lines(path)
            line = cursor.location.line - 1
            found = set()
            # A declaration's own line can carry its trailing address comment.
            if 0 <= line < len(content):
                found.update(int(m.group(1), 16) for m in ADDRESS.finditer(content[line]))
            # Only standalone address annotations immediately before the declaration.
            j = cursor.extent.start.line - 2
            while j >= 0 and (not content[j].strip() or content[j].lstrip().startswith("//")):
                m = match.ANNOT.match(content[j])
                if m:
                    # Explicit mangled targets can describe a generated deleting
                    # destructor, not this source declaration's ordinary destructor.
                    if not m.group(2) or m.group(2) == cursor.mangled_name:
                        found.add(int(m.group(1), 16))
                    break
                j -= 1
            # Multiline declarations often carry the address on the final line.
            end = cursor.extent.end.line - 1
            if end != line and 0 <= end < len(content) and not cursor.is_definition():
                found.update(int(m.group(1), 16) for m in ADDRESS.finditer(content[end]))
            return found

        def addresses(cursor):
            values = annotated_addresses(cursor)
            name = cursor.mangled_name
            local = local_symbols.get((src, name), set())
            values.update(local if local else global_symbols.get(name, set()))
            return values

        # Record definitions in project files, without descending into SDKs.
        definitions = {}
        def collect(cursor):
            if cursor.location.file:
                path = os.path.abspath(cursor.location.file.name)
                if not path.startswith(str(ROOT) + os.sep):
                    return
            if cursor.kind.name in FUNCTION_KINDS:
                if cursor.is_definition():
                    definitions[cursor.mangled_name] = cursor
                return
            for child in cursor.get_children():
                collect(child)
        collect(tu.cursor)

        def inspect_calls(root):
            evidence = collections.defaultdict(list)
            skipped_virtual = 0
            visited = set()

            def walk_function(function, chain, blocked_by=None):
                nonlocal skipped_virtual
                identity = function.get_usr() or function.mangled_name
                visit_key = (identity, bool(blocked_by))
                if visit_key in visited:
                    return
                visited.add(visit_key)

                def walk(cursor, blocked_by=None):
                    nonlocal skipped_virtual
                    if cursor.kind.name in ("LABEL_STMT", "CASE_STMT", "DEFAULT_STMT"):
                        # goto/switch can enter here without traversing an
                        # earlier lexical marker or control transfer.
                        blocked_by = None
                    if cursor != function and (cursor.kind.name in FUNCTION_KINDS or cursor.kind.name == "LAMBDA_EXPR"):
                        return
                    if cursor.kind.name == "CALL_EXPR" and cursor.referenced:
                        target = cursor.referenced
                        if target.kind.name in FUNCTION_KINDS:
                            # A virtual expression identifies the static declaration,
                            # not necessarily the actual runtime implementation.
                            virtual = target.kind.name == "CXX_METHOD" and target.is_virtual_method()
                            if virtual:
                                skipped_virtual += 1
                            else:
                                values = addresses(target)
                                call = {**location(cursor), "callee": target.spelling,
                                        "mangled": target.mangled_name, "via_helpers": chain,
                                        "reachability": "unproved"}
                                if blocked_by:
                                    call["unreachable_after"] = blocked_by
                                if len(values) == 1:
                                    evidence[next(iter(values))].append(call)
                                definition = target.get_definition()
                                if not definition:
                                    definition = definitions.get(target.mangled_name)
                                if (not values and definition and definition.location.file
                                        and os.path.abspath(definition.location.file.name) == src
                                        and definition.storage_class == ci.StorageClass.STATIC):
                                    walk_function(definition, chain + [{**location(cursor), "helper": target.spelling}], blocked_by)
                    for child in cursor.get_children():
                        if child.kind.name in ("LABEL_STMT", "CASE_STMT", "DEFAULT_STMT"):
                            blocked_by = None
                        walk(child, blocked_by)
                        # Only direct unconditional control transfers in this
                        # compound block affect reachability of later statements.
                        if cursor.kind.name == "COMPOUND_STMT":
                            if child.kind.name in ("RETURN_STMT", "CXX_THROW_EXPR", "BREAK_STMT", "CONTINUE_STMT"):
                                blocked_by = {**location(child), "reason": "prior unconditional control transfer in this lexical block"}
                walk(function, blocked_by)
            walk_function(root, [])
            return {"invocations": {hex(a): e for a, e in evidence.items()}, "skipped_virtual_calls": skipped_virtual}

        for name in callers:
            root = definitions.get(name)
            if root:
                result["callers"][name] = {"status": "found", "definition": location(root), **inspect_calls(root)}
            else:
                result["callers"][name] = {"status": "definition_not_found", "invocations": {}}
    except Exception as exc:
        result.update(status="analysis_error", errors=[f"{type(exc).__name__}: {exc}"])
    return result


def semantic_verdicts(rows, reviewed_path, executable_path, input_sha256):
    """Keep human-reviewed semantics separate from syntactic triage evidence."""
    allowed = ("CONFIRMED_MISSING", "CONFIRMED_EXTRA", "EXCLUDED_EQUIVALENT_OPERATION",
               "MEASUREMENT_ERROR", "UNREVIEWED")
    def key(row):
        return row["addr"], row["target"], row["kind"]
    raw_keys = {key(row) for row in rows}
    if len(raw_keys) != len(rows):
        raise ValueError("Input contains duplicate caller,target,kind keys")
    reviewed = {}
    ledger_metadata = None
    if reviewed_path:
        ledger = json.loads(Path(reviewed_path).read_text())
        entries = ledger["entries"]
        ledger_metadata = {k: v for k, v in ledger.items() if k != "entries"}
        if ledger.get("input_sha256") and ledger["input_sha256"] != input_sha256:
            raise ValueError("Reviewed ledger input SHA-256 does not match the current raw report")
        sha = hashlib.sha256(Path(executable_path).read_bytes()).hexdigest()
        if ledger.get("binary_sha256") and ledger["binary_sha256"] != sha:
            raise ValueError("Reviewed ledger binary SHA-256 does not match the selected executable")
        for entry in entries:
            k = entry["caller"], entry["target"], entry["kind"]
            if k not in raw_keys:
                raise ValueError(f"Reviewed entry has no exact input caller,target,kind key: {k}")
            if k in reviewed:
                raise ValueError(f"Duplicate reviewed caller,target,kind key: {k}")
            if entry["verdict"] not in allowed or entry["verdict"] == "UNREVIEWED":
                raise ValueError(f"Unsupported reviewed verdict: {entry['verdict']}")
            if not entry.get("evidence") or not entry.get("reasoning"):
                raise ValueError(f"Reviewed entry needs evidence and reasoning: {k}")
            reviewed[k] = entry
    counts = dict.fromkeys(allowed, 0)
    semantic = []
    for row in rows:
        entry = reviewed.get(key(row))
        if row["classification"] == "NON_EXECUTABLE_ORIGINAL_TARGET":
            if entry and entry["verdict"] != "MEASUREMENT_ERROR":
                raise ValueError(f"Reviewed semantic verdict conflicts with non-executable target: {key(row)}")
            verdict = "MEASUREMENT_ERROR"
            provenance = "manual_and_PE_sections" if entry else "PE_sections"
            evidence = entry["evidence"] if entry else {"target": row["target"], "original_count": row["orig"]}
            reasoning = entry["reasoning"] if entry else row["reason"]
        elif entry:
            verdict, provenance = entry["verdict"], "manual_review"
            evidence, reasoning = entry["evidence"], entry["reasoning"]
        else:
            verdict, provenance = "UNREVIEWED", "no_semantic_review"
            evidence, reasoning = {}, "Automatic source-reference inventory is not a semantic verdict or an exclusion"
        counts[verdict] += 1
        semantic.append({**row, "semantic_verdict": verdict, "verdict_provenance": provenance,
                         "review_evidence": evidence, "review_reasoning": reasoning})
    summary = {"input_finding_rows": len(rows), "counts": counts,
               "global_exact_count": None,
               "confirmed_count_lower_bound": counts["CONFIRMED_MISSING"] + counts["CONFIRMED_EXTRA"],
               "confirmed_callers_lower_bound": len({r["addr"] for r in semantic if r["semantic_verdict"].startswith("CONFIRMED_")}),
               "reviewed_ledger": str(reviewed_path) if reviewed_path else None,
               "reviewed_ledger_metadata": ledger_metadata,
               "unit_of_count": "raw caller,target,kind finding rows; not dynamic invocation counts",
               "limitations": ["Confirmed missing/extra counts are lower bounds from bounded manual review, not global exact totals.",
                               "All automatic source-reference and lexical-unreachability classifications remain UNREVIEWED unless supported by a manual ledger verdict.",
                               "Only the PE executable-section check supplies an automatic MEASUREMENT_ERROR verdict; other raw boundary/table errors may remain unreviewed.",
                               "Coverage is limited to the input raw calldiff report, which excludes matching/unextracted/unannotated functions and does not exhaustively model indirect calls."]}
    return semantic, summary


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--input", default="build/calldiff.tsv")
    parser.add_argument("--output-dir", default="build/semantic-calls")
    parser.add_argument("--compile-db", default="build/clang/compile_commands.json")
    parser.add_argument("--reviewed", help="JSON manual evidence ledger; exact caller,target,kind keys are validated")
    parser.add_argument("--jobs", type=int, default=min(4, os.cpu_count() or 1))
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    input_path = Path(args.input)
    with input_path.open() as stream:
        rows = list(csv.DictReader(stream, delimiter="\t"))
    commands = {os.path.abspath(e["file"]): e for e in json.loads(Path(args.compile_db).read_text())}
    global_symbols, local_symbols = symbol_addresses()
    by_source = collections.defaultdict(set)
    for row in rows:
        if row["kind"] == "MISSING":
            by_source[str(ROOT / row["src"])].add(row["function"])
    tasks = [(s, commands.get(s), sorted(names), global_symbols, local_symbols) for s, names in sorted(by_source.items())]
    units = {}
    if args.jobs == 1:
        results = map(parse_unit, tasks)
        for result in results:
            units[result["source"]] = result
    else:
        with ProcessPoolExecutor(max_workers=args.jobs) as pool:
            for result in pool.map(parse_unit, tasks):
                units[result["source"]] = result
    ranges = executable_ranges(match.EXE)
    categories = collections.Counter()
    for row in rows:
        row["classification"] = "NEEDS_REVIEW"
        row["evidence"] = []
        row["reason"] = "No verified inline-equivalence or semantic-difference evidence"
        try:
            target = int(row["target"], 16)
        except ValueError:
            target = None
        if target is not None and int(row["orig"]) > 0 and not any(lo <= target < hi for lo, hi in ranges):
            row["classification"] = "NON_EXECUTABLE_ORIGINAL_TARGET"
            row["reason"] = "Original target is outside executable PE sections; investigate data decoding, boundaries or target resolution"
        elif row["kind"] == "MISSING":
            unit = units.get(row["src"], {})
            caller = unit.get("callers", {}).get(row["function"], {})
            evidence = caller.get("invocations", {}).get(hex(target), []) if target is not None else []
            if unit.get("status") == "ok" and evidence:
                row["classification"] = ("UNREACHABLE_SOURCE_REFERENCE" if all(e.get("unreachable_after") for e in evidence)
                                         else "SOURCE_REFERENCE_PRESENT")
                row["evidence"] = evidence
                row["reason"] = "Exact target reference exists in parsed source; this is triage evidence only, never a proved exclusion or semantic finding count"
            elif unit.get("status") != "ok":
                row["reason"] = "Source analysis unavailable: " + unit.get("status", "not_analyzed")
            elif caller.get("status") != "found":
                row["reason"] = "Caller source definition not found (may be compiler-generated)"
        categories[row["classification"]] += 1
    limitations = [
        "The input covers only calldiff's nonmatching extracted annotated functions, not all original or reconstructed functions.",
        "SOURCE_REFERENCE_PRESENT is source syntax evidence only, not a proved exclusion or proof of inlining, execution, reachability, count, argument equivalence or complete behavior; dead code may contain these references.",
        "UNREACHABLE_SOURCE_REFERENCE detects only calls after a direct control-transfer statement in the same lexical compound block; other reachability questions remain unproved.",
        "EXTRA and COUNT require original binary/body review. Absence of a direct CALL is never treated as proof of a genuine extra operation.",
        "Virtual dispatch, indirect calls, implicit allocation/destruction, lambdas and unresolved/ambiguous targets are not exhaustively modeled.",
        "Only unaddressed static helpers defined in the caller's source file are followed; their complete helper chains are recorded.",
        "Address evidence comes from exact declaration annotations and exact mangled symbols in existing match objects; stale objects/declarations can limit accuracy.",
        "Non-executable targets identify suspect raw measurements; executable-target jump-table artifacts and incorrect boundaries can remain in NEEDS_REVIEW.",
        "NEEDS_REVIEW is an unaudited candidate count, not the number of genuine semantic findings. No global semantic total has been established.",
    ]
    summary = {"input": str(input_path), "input_sha256": hashlib.sha256(input_path.read_bytes()).hexdigest(),
               "input_findings": len(rows), "input_callers": len({r["addr"] for r in rows}),
               "categories": dict(categories), "confirmed_semantic_findings": None,
               "unit_statuses": dict(collections.Counter(u["status"] for u in units.values())),
               "limitations": limitations, "units": units}
    out = Path(args.output_dir)
    out.mkdir(parents=True, exist_ok=True)
    with (out / "triage.tsv").open("w") as stream:
        fields = list(rows[0]) if rows else ["classification", "reason", "evidence"]
        writer = csv.DictWriter(stream, fieldnames=fields, delimiter="\t")
        writer.writeheader()
        writer.writerows({**r, "evidence": json.dumps(r["evidence"], sort_keys=True)} for r in rows)
    (out / "summary.json").write_text(json.dumps(summary, indent=2, sort_keys=True) + "\n")
    semantic, semantic_summary = semantic_verdicts(rows, args.reviewed, match.EXE, summary["input_sha256"])
    with (out / "semantic-verdicts.tsv").open("w") as stream:
        fields = list(semantic[0]) if semantic else ["semantic_verdict", "verdict_provenance", "review_evidence", "review_reasoning"]
        writer = csv.DictWriter(stream, fieldnames=fields, delimiter="\t")
        writer.writeheader()
        writer.writerows({**r, "evidence": json.dumps(r["evidence"], sort_keys=True),
                         "review_evidence": json.dumps(r["review_evidence"], sort_keys=True)} for r in semantic)
    semantic_summary["input_sha256"] = summary["input_sha256"]
    (out / "semantic-summary.json").write_text(json.dumps(semantic_summary, indent=2, sort_keys=True) + "\n")
    print(json.dumps({k: v for k, v in summary.items() if k not in ("units", "limitations")}, indent=2))
    print(json.dumps({k: v for k, v in semantic_summary.items() if k not in ("reviewed_ledger_metadata", "limitations")}, indent=2))
    print("No global semantic finding count established. See triage.tsv and summary.json for evidence and coverage.")


if __name__ == "__main__":
    main()
