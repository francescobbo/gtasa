#!/usr/bin/env python3
"""Two DEFINED globals whose 32-bit byte ranges overlap (same address, or one inside the other).

Usage: overlapcheck.py [--baseline FILE] [--write-baseline]      exit 1 on any pair not in the baseline

Our data is pinned to original addresses (`int gFoo; // 0xabc`). The exe links by address, so two names for
bytes of one object (`CColData* gPlayerColData; // 0x9e09cc` while `CColModel gColModel_9e09a0; // 0x9e09a0`
holds that pointer at +0x2c) hide each other there. In a normal (non-pinned) build they are two variables:
one is written, the other read forever (null). Only definitions count (not `extern`): the exe's pinning
makes every extern name resolve to the same bytes, which is the intended single-definition setup.
Sizes are the 32-bit ones (tools/aliascheck.py: scalar/pointer size, struct size from `X_size_check`, times
array extents). A declaration of unknown size counts as 1 byte (so an unknown struct hides overlaps).
Baseline (tools/overlapcheck-baseline.txt): `nameA nameB` lines of pairs reviewed and accepted.
"""
import bisect, collections, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "exe"))
import aliascheck  # noqa: E402

ROOT = os.path.dirname(HERE)
BASELINE = os.path.join(HERE, "overlapcheck-baseline.txt")


def definitions():
    files = sorted(os.path.join(dp, f) for top in ("src", "include") for dp, _, fs in os.walk(os.path.join(ROOT, top))
                   for f in fs if f.endswith((".cpp", ".c")))
    probed = aliascheck.load_struct_sizes()
    defs = {}  # name -> (addr, size, file, line)
    for f in files:
        depth = 0
        for i, l in enumerate(open(f, errors="replace")):
            code = l.split("//")[0]
            if depth == 0 and not re.match(r"\s*extern\b", l):
                for name, a, size in aliascheck.parse_decl(l.rstrip("\n"), probed):
                    defs.setdefault(name, (a, size, os.path.relpath(f, ROOT), i + 1))
            depth += code.count("{") - code.count("}")
            depth = max(depth, 0)
    return defs


def main():
    args = sys.argv[1:]
    defs = definitions()
    flat = sorted((a, s or 1, n) for n, (a, s, _, _) in defs.items())
    starts = [x[0] for x in flat]
    pairs = []
    for a, s, n in flat:
        for b, t, m in flat[bisect.bisect_right(starts, a):bisect.bisect_left(starts, a + s)]:
            if m != n:
                pairs.append((n, m))  # n starts first (or same address), m starts inside n
    pairs = sorted(set(pairs))
    accepted = set()
    path = args[args.index("--baseline") + 1] if "--baseline" in args else BASELINE
    if os.path.exists(path):
        accepted = {tuple(l.split()[:2]) for l in open(path) if l.strip() and not l.startswith("#")}
    if "--write-baseline" in args:
        with open(path, "w") as f:
            f.write("# pairs of defined globals with overlapping 32-bit ranges, reviewed (tools/overlapcheck.py)\n")
            for n, m in pairs:
                f.write(f"{n} {m}\n")
        print(f"wrote {len(pairs)} pairs to {path}")
        return 0
    new = [p for p in pairs if p not in accepted]
    for n, m in new:
        (a, s, f1, l1), (b, t, f2, l2) = defs[n], defs[m]
        print(f"{n} [{a:#x}+{s or '?'}] {f1}:{l1}  contains  {m} [{b:#x}+{t or '?'}] {f2}:{l2}  (+{b - a:#x})")
    print(f"{len(defs)} defined globals, {len(pairs)} overlapping pairs, {len(new)} not in the baseline", file=sys.stderr)
    return 1 if new else 0


if __name__ == "__main__":
    sys.exit(main())
