#!/usr/bin/env python3
"""Every score of one non-matching function at once, for comparing source variants.

Usage: score.py <addr> [--try FILE ...]     one row per variant (first FILE = base; default: the unit itself)
       score.py <addr> --sync [--src FILE]  where our instruction boundaries drift from the original's

Row: size, frame, bytes (positional byte match, as ./match), mnem (instruction alignment), full (operands,
stack offsets ignored), exact (aligned instructions identical including stack offsets), slots (stack operands
at the original's offset). With 2+ files, each variant is also compared with the first by original address:
`+N/-M` = original instructions that became / stopped being exact, then the addresses (first 12 of each).

--sync walks the aligned instructions in order and prints each point where (our offset - original offset)
changes, with the instruction pair whose lengths differ there (e.g. a stack operand on the other side of
-0x80: disp8 vs disp32). Bytes after a drift only count for ./match once something compensates.
"""
import concurrent.futures, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match as M  # noqa: E402
import stackmap as SM  # noqa: E402

RAW = lambda s: re.sub(r"0x[0-9a-f]{5,}", "A", re.sub(r"^(j\w+|call|loop\w*)\s+0x[0-9a-f]+$", r"\1 T", s))


def run(src, target, prefix, tag):
    r, err = SM.analyse(src, target, prefix, tag=tag)
    if err:
        return None, err
    obj = os.path.join(SM.OUT, tag, "unit.obj")
    got = M.extract(SM.ADDR, M.coff(open(obj, "rb").read()), target, prefix, SM.EXE)
    mine = bytes(got[0])  # relocation slots already carry the original's bytes, as in ./match
    r["bytes"] = 100 * sum(a == b for a, b in zip(mine, SM.ORIG)) / len(SM.ORIG)
    exact = set()
    for op, i1, i2, j1, j2 in r["sm"].get_opcodes():
        if op == "equal":
            for k in range(i2 - i1):
                if RAW(r["orig"][i1 + k][1]) == RAW(r["ours"][j1 + k][1]):
                    exact.add(r["orig"][i1 + k][0])
    r["exact"] = exact
    p = SM.slot_pairs(r)
    r["slots"] = 100 * sum(o == m for o, m, _, _ in p) / max(len(p), 1)
    return r, None


def sync(r):
    prev = 0
    print(f"{'orig':>8} {'ours':>6} {'drift':>6}  where the lengths differ (orig | ours)")
    for op, i1, i2, j1, j2 in r["sm"].get_opcodes():
        if op != "equal":
            continue
        for k in range(i2 - i1):
            (ao, ai), (bo, bi) = r["orig"][i1 + k], r["ours"][j1 + k]
            d = bo - ao
            if d != prev:
                # the instruction just before this point is where the length changed (or an unaligned gap)
                po = r["orig"][i1 + k - 1] if i1 + k else (0, "")
                pm = r["ours"][j1 + k - 1] if j1 + k else (0, "")
                print(f"{SM.ADDR + ao:#8x} {bo:#6x} {d:+6d}  {po[1]}  |  {pm[1]}")
                prev = d


def main():
    a = sys.argv[1:]
    if not a:
        sys.exit(__doc__)
    SM.ADDR = int(a[0], 16)
    src, target, prefix = SM.find(SM.ADDR)
    size = next((int(l.split("\t")[1]) for l in open(os.path.join(M.ROOT, "build", "functions.tsv"))
                 if l.startswith(f"{SM.ADDR:08x}\t")), None)
    SM.ORIG = bytes(M.exe_bytes(SM.EXE, SM.ADDR, size))
    if "--sync" in a:
        if "--src" in a:
            src = os.path.abspath(a[a.index("--src") + 1])
        r, err = run(src, target, prefix, "score_sync")
        sys.exit(err) if err else sync(r)
        return
    files = [os.path.abspath(f) for f in a[a.index("--try") + 1:]] if "--try" in a else [src]
    tags = [f"score{i}" for i in range(len(files))]
    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        res = list(ex.map(lambda ft: run(ft[0], target, prefix, ft[1]), zip(files, tags)))
    base = res[0][0]
    print(f"{'size':>6} {'frame':>6} {'bytes':>6} {'mnem':>6} {'full':>6} {'exact':>6} {'slots':>6}  vs first  file")
    for f, (r, err) in zip(files, res):
        if err:
            print(f"{'':>6} {err.splitlines()[0] if err else '?'}  {f}")
            continue
        vs = ""
        if base and r is not base:
            gain, loss = sorted(r["exact"] - base["exact"]), sorted(base["exact"] - r["exact"])
            vs = f"+{len(gain)}/-{len(loss)}"
        print(f"{r['size']:6d} {r['frame']:#6x} {r['bytes']:6.2f} {r['mnem']:6.2f} {r['full']:6.2f} "
              f"{len(r['exact']):6d} {r['slots']:6.1f}  {vs:>8}  {os.path.relpath(f, M.ROOT)}")
    for f, (r, err) in zip(files[1:], res[1:]):
        if r and base:
            gain, loss = sorted(r["exact"] - base["exact"]), sorted(base["exact"] - r["exact"])
            if gain or loss:
                h = lambda xs: " ".join(f"{SM.ADDR + x:#x}" for x in xs[:12]) + (" ..." if len(xs) > 12 else "")
                print(f"\n{os.path.basename(f)}:\n  better: {h(gain)}\n  worse:  {h(loss)}")


if __name__ == "__main__":
    main()
