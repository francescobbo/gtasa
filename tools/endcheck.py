#!/usr/bin/env python3
"""Also: a pointer ordered against a literal address (`(intptr_t)pc > 0xd1624f`): the original's end of a table,
wrong whenever the table is not at the original's address (WeaponProjectiles AddShot scan: every shot landed in slot 0).
Write it relative to the array (`&arr[0].f + N`).

Loops (or tests) that stop at the ADDRESS OF ANOTHER GLOBAL because it sits right after their array.

Usage: endcheck.py [--baseline FILE] [--write-baseline]      exit 1 on any hit not in the baseline

The original's data layout puts gRepeatSectors right after gSectors (0xc2c5f0 = 0xc103f0 + 14400 * 8), so the
original's `for (s = gSectors; s < gRepeatSectors; ...)` really ends at the end of gSectors. Our source copied
that: `(intptr_t)s < (intptr_t)gRepeatSectors`. For MSVC the address is the same; in a normal build the linker
places globals anywhere (macOS: gLodLists before gRepeatSectors), so the loop clears the wrong range or none.
Write the bound from the array that is walked: `&gSectors[120 * 120]`, `&arr[N]`, or an index loop.

Check: for every pinned global N (a `// 0x<addr>` declaration, 32-bit sizes as tools/aliascheck.py), collect
the globals G whose end (address + size) equals N's address. A source line that compares something against
`N` or `&N` (`< N`, `<= N`, `!= N`, `== N`, `> N`, `>= N`, with or without `(intptr_t)`/`(char*)` casts) is
reported when N is such an end-adjacent global: it is probably G's end. Excluded: comparisons of `N` to a
pointer into N itself and lines naming G on the same line (then it is likely G's own end test).
Baseline (tools/endcheck-baseline.txt): `file:text` lines of reviewed hits.
"""
import bisect, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "exe"))
import aliascheck  # noqa: E402

ROOT = os.path.dirname(HERE)
BASELINE = os.path.join(HERE, "endcheck-baseline.txt")
CMP = r"(?:<=|>=|<|>|!=)"  # ordering, and != (a loop end); == is an identity test


def main():
    args = sys.argv[1:]
    files = sorted(os.path.join(dp, f) for top in ("src", "include") for dp, _, fs in os.walk(os.path.join(ROOT, top))
                   for f in fs if f.endswith((".h", ".hpp", ".c", ".cpp")))
    by_file, _ = aliascheck.declarations(files, aliascheck.load_struct_sizes())
    decl = {}
    for (f, n), (a, s, _l) in by_file.items():
        decl.setdefault(n, (a, s))
    ends = {}  # address -> [names whose end is there]
    for n, (a, s) in decl.items():
        if s and s > 4:
            ends.setdefault(a + s, []).append(n)
    adjacent = {n: ends[a] for n, (a, s) in decl.items() if a in ends for n in [n] if n not in ends[a]}
    if not adjacent:
        return 0
    # an address use: `& N`, or N under an intptr/pointer cast (a scalar compared with a number is not one)
    ADDR = r"(?:(?<!&)&\s*(?P<{a}>\w+)\b(?!\s*[\[.(])|\((?:u?intptr_t|[\w:]+\s*\*+)\)\s*&?\s*(?P<{b}>\w+)\b(?!\s*[\[.(]))"
    pats = (re.compile(CMP + r"\s*" + ADDR.format(a="r1", b="r2")), re.compile(ADDR.format(a="l1", b="l2") + r"\s*" + CMP))
    hits = []
    for f in files:
        rel = os.path.relpath(f, ROOT)
        for i, line in enumerate(open(f, errors="replace"), 1):
            code = line.split("//")[0]
            if not re.search(r"\b(for|while)\b|\}", code) or not re.search(CMP, code):
                continue  # loops only (`} while (...)` ends a do-while)
            for m in [m for p in pats for m in p.finditer(code)]:
                n = next(v for v in m.groupdict().values() if v)
                if n in adjacent and not any(g in code for g in adjacent[n]):
                    hits.append((rel, i, n, adjacent[n][0], line.strip()))
    # a pointer (cast or `&x`) ordered against a literal in the exe's data range: the original's address of a table end
    LIT = re.compile(r"(?:\((?:u?intptr_t|unsigned(?: int)?|int|[\w:]+\s*\*+)\)\s*\w+|&\s*\w+[\w\[\].]*|\bp\w*|\bpc\b)\s*" + CMP + r"\s*0x[4-9a-f][0-9a-f]{5}\b|0x[4-9a-f][0-9a-f]{5}\b\s*" + CMP + r"\s*\((?:u?intptr_t|unsigned|int|[\w:]+\s*\*+)\)")
    for f in files:
        rel = os.path.relpath(f, ROOT)
        for i, line in enumerate(open(f, errors="replace"), 1):
            code = line.split("//")[0]
            if LIT.search(code) and re.search(r"\b(if|for|while)\b|\}", code):
                hits.append((rel, i, "literal", "an address literal", line.strip()))
    accepted = set()
    path = args[args.index("--baseline") + 1] if "--baseline" in args else BASELINE
    if os.path.exists(path):
        accepted = {l.rstrip("\n") for l in open(path) if l.strip() and not l.startswith("#")}
    if "--write-baseline" in args:
        with open(path, "w") as fo:
            fo.write("# reviewed hits of tools/endcheck.py (file:text)\n")
            for rel, i, n, g, text in hits:
                fo.write(f"{rel}:{text}\n")
        print(f"wrote {len(hits)} hits to {path}")
        return 0
    new = [h for h in hits if f"{h[0]}:{h[4]}" not in accepted]
    for rel, i, n, g, text in new:
        print(f"{rel}:{i}: bounded by {n}, which starts where {g} ends: {text[:110]}")
    print(f"{len(hits)} hits, {len(new)} not in the baseline", file=sys.stderr)
    return 1 if new else 0


if __name__ == "__main__":
    sys.exit(main())
