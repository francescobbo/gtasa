"""Route aligned score differences to checks. No compiler or game required."""
from pathlib import Path
import re

HELP = """c2scope for GTA byte matching

  python3 -I tools/c2.py 421d10              classify one function and suggest commands
  python3 -I tools/c2.py find stack          search symptoms and commands in docs/c2.md
  python3 -I tools/c2.py find                browse the whole diagnostic table
  python3 -I tools/c2.py --help-all          full wrapper reference
  python3 -I tools/c2.py list                native tools in the selected checkout

After the address, choose by symptom
  stack offsets              slots --explain-target
  EBX/ESI/EDI swapped        realize try-regs --top 1 --out DIR
  EAX/ECX/EDX local address  realize why-scratch
  x87 operands reversed      fields, then realize try-x87 --combine --top 1 --out DIR
  repeated memory load       loadcse
  unexpected inline / EH     inline / ehmap

The address alone runs the stock scorer. Suggested traces and candidate searches
are opt-in. Review edits and verify with ./match and tools/relocs.py."""


def find(terms):
    """Use the maintained question table as the index, excluding link targets from searches."""
    doc = (Path(__file__).resolve().parents[1] / "docs/c2.md").read_text()
    section = doc.split("## Choosing a diagnostic\n", 1)[1].split("\n## ", 1)[0]
    found = False
    for line in section.splitlines():
        if not line.startswith("| ") or line.startswith("| Symptom "):
            continue
        question, commands, evidence = line.strip("| ").split(" | ")
        plain = re.sub(r"\[([^]]+)\]\([^)]+\)", r"\1", commands)
        if all(term.lower() in f"{question} {plain} {evidence}".lower() for term in terms):
            print(f"{question}\n  {plain}\n  {evidence}")
            found = True
    if not found:
        raise SystemExit("No diagnostic found. Try fewer words or run c2.py find for all symptoms.")


def suggest(addr, diffs, first_va=None):
    """diffs contains (class, original, ours) with masked relocations and '' for gaps."""
    prefix = f"python3 -I tools/c2.py {addr:x} "
    out = f" --top 1 --out build/candidates/{addr:x}"
    orig = [a for _, a, _ in diffs if a]
    mine = [b for _, _, b in diffs if b]
    kinds = {kind for kind, _, _ in diffs}
    gaps = [s for kind, a, b in diffs if kind in ('unaligned', 'extra') for s in (a, b) if s]
    if not diffs:
        return
    if "slot" in kinds:
        for kind, a, b in diffs:
            frame = re.fullmatch(r"sub\s+esp,(0x[0-9a-f]+)", a)
            ours = re.fullmatch(r"sub\s+esp,(0x[0-9a-f]+)", b)
            if frame and ours and int(ours[1], 16) - int(frame[1], 16) == 12:
                yield "Frame grew by 12 bytes. Check for an extra vector", prefix + "realize try-lifetimes" + out
                break
    regs = ("If EBX/ESI/EDI swap across calls", prefix + "realize try-regs" + out)
    dominant_regs = sum(k == "gp-callee" for k, _, _ in diffs) * 2 > len(diffs)
    if dominant_regs:
        yield regs
    if any(s.startswith("call ") for s in gaps):
        yield "Call count or placement differs. Check unit boundaries and inlining", prefix + "inline"
    if any("fs:0x0" in s for s in gaps):
        yield "Exception registration differs. Compare EH states", prefix + "ehmap"
    for side, other in ((orig, mine), (mine, orig)):
        for ins in side:
            m = re.match(r"cmp\s+.*?(\[.+?\]),0x0$", ins)
            if m and any(s.startswith("mov ") and m[1] in s for s in other):
                yield "Memory test vs explicit load. Check reuse and reloads", prefix + "loadcse"
                break
    for side, other in ((orig, mine), (mine, orig)):
        constants = {s.rsplit(",", 1)[-1] for s in other if s.startswith("cmp ")}
        compared = {s.rsplit(",", 1)[-1] for s in side if s.startswith("cmp ")}
        for ins in side:
            m = re.fullmatch(r"mov\s+(ebx|esi|edi),(0x[0-9a-f]+)", ins)
            if m and not dominant_regs and m[1] in compared and m[2] in constants:
                yield "Check the immediate's allocation benefit", prefix + "imm-why --value " + m[2]
                break
    fp = [s for s in orig + mine if s.startswith("f")]
    if fp and len(fp) == len(orig + mine) and kinds != {"slot"}:
        if any(s.startswith(("fstp ", "fist")) for s in gaps):
            yield "Different FP stores. Check rounding points", prefix + "x87round --why-unpaired"
        if any(re.match(r"fld(?:1|z)$|fld\s+.*\bA\b", s) for s in gaps):
            yield "If a constant loads on both branch arms", prefix + "realize try-constants" + out
        if any(s.startswith(("fld ", "fmul ", "fadd ")) for s in fp):
            yield "Check x87 operand order", prefix + "fields"
            if len(diffs) == 2 and first_va and orig and orig[0].startswith(("fld ", "fmul ", "fadd ")):
                yield "If fields confirms a swap here", prefix + f"realize try-x87 --at {first_va:x}" + out
            else:
                yield "If fields confirms multiple swaps", prefix + "realize try-x87 --combine" + out
        elif "x87" in kinds:
            yield "Compare x87 stack positions", prefix + "x87"
    if gaps:
        yield "Check missing or extra operations before tuning allocation", f"python3 -I tools/shape.py {addr:x} --where"
    if "slot" in kinds:
        yield "Explain stack offsets and interference", prefix + "slots --explain-target"
    if "gp-callee" in kinds:
        if not dominant_regs:
            yield regs
        yield "Map variables to registers", prefix + "regmap"
    if "gp-scratch" in kinds:
        if any(kind == "gp-scratch" and a.startswith("lea ") and "[ebp" in a for kind, a, _ in diffs):
            yield "Trace local address picks", prefix + "realize why-scratch"
            yield "For guarded pointer arguments", prefix + "realize try-scratch" + out
        else:
            yield "Compare scratch register picks", prefix + "scratch --brief"
    if "other" in kinds and not gaps:
        yield "Inspect differing operations and operands", f"python3 -I tools/shape.py {addr:x} --where"
