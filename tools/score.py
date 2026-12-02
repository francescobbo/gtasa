#!/usr/bin/env python3
"""Every score of one non-matching function at once, for comparing source variants.

Usage: score.py <addr> [--end ADDR] [--try FILE ...]     one row per variant (first FILE = base; default: the unit itself)
       score.py <addr> --sync [--src FILE]  where our instruction boundaries drift from the original's
       score.py <addr> --at ADDR [--src FILE]  one original instruction: our aligned one, the source names in
                                             both slots, disp8/disp32, and the later drift that cancels it
       score.py <addr> --relocs [FILE]       aligned instructions (same mnemonic) whose relocation target differs from the
                                             original's: swapped globals / float literals that ./match masks
       score.py <addr> --pairs [--limit N] --try BASE V1 V2 ...   merge variant pairs (git merge-file) whose
                                             gains/size deltas complement each other, compile and score them

Row: size, frame, bytes (positional byte match, as ./match), mnem (instruction alignment), full (operands,
stack offsets ignored), exact (aligned instructions identical including stack offsets), slots (stack operands
at the original's offset). With 2+ files, each variant is also compared with the first by original address:
`+N/-M` = original instructions that became / stopped being exact, then the addresses (first 12 of each).

--sync walks the aligned instructions in order and prints each point where (our offset - original offset)
changes, with the instruction pair whose lengths differ there (e.g. a stack operand on the other side of
-0x80: disp8 vs disp32). Bytes after a drift only count for ./match once something compensates.

The original's extent is Ghidra's size, run on to the int3 padding when that stops mid-code (0x6e7b10);
--end ADDR overrides it.
"""
import collections, concurrent.futures, os, re, struct, sys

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


def at(r, addr):
    off = addr - SM.ADDR
    pairs = {}
    for op, i1, i2, j1, j2 in r["sm"].get_opcodes():
        if op == "equal":
            for k in range(i2 - i1):
                pairs[r["orig"][i1 + k][0]] = (i1 + k, j1 + k)
    if off not in pairs:
        sys.exit(f"{addr:#x}: no aligned instruction starts there")
    i, j = pairs[off]
    sym = SM.our_syms(r)
    (ao, ai), (bo, bi) = r["orig"][i], r["ours"][j]
    ln = lambda L, n: (L[n + 1][0] if n + 1 < len(L) else 0) - L[n][0]
    print(f"orig {addr:#x}  {ai}   ({ln(r['orig'], i)} bytes)")
    print(f"ours +{bo:#x}  {bi}   ({ln(r['ours'], j)} bytes)  {sym.get(j, (0, '?', 0))[1]} line {sym.get(j, (0, 0, '?'))[2]}")
    x, y = SM.EBP.findall(ai), SM.EBP.findall(bi)
    if len(x) == 1 and len(y) == 1:
        xo, yo = int(x[0], 16), int(y[0], 16)
        w = lambda o: "disp8" if -0x80 <= o < 0x80 else "disp32"
        print(f"slot: orig {xo:#x} ({w(xo)}), ours {yo:#x} ({w(yo)})")
        names = collections.Counter((n, l) for o, m, n, l in SM.slot_pairs(r) if o == xo)
        print(f"  our names the original keeps at {xo:#x}: " + ", ".join(f"{n}@{l}x{c}" for (n, l), c in names.most_common(12)))
        here = collections.Counter((n, l) for o, m, n, l in SM.slot_pairs(r) if m == xo)
        print(f"  our names at {xo:#x} in our build:        " + ", ".join(f"{n}@{l}x{c}" for (n, l), c in here.most_common(12)))
    # drift before this instruction and the first later point where it comes back
    d0 = bo - ao
    seq = sorted((r["orig"][a][0], r["ours"][b][0] - r["orig"][a][0]) for a, b in pairs.values())
    before = [d for o, d in seq if o < ao]
    prev = before[-1] if before else 0
    after = [(o, d) for o, d in seq if o > ao]
    print(f"drift: {prev:+d} before, {d0:+d} here, {after[0][1] if after else d0:+d} after")
    nd = after[0][1] if after else d0
    if nd != prev:
        back = next(((o, d) for o, d in after if d == prev), None)
        print(f"  returns to {prev:+d} at {SM.ADDR + back[0]:#x}: whatever is just before it compensates"
              if back else f"  never returns to {prev:+d}")


def relocs(r, src):
    """Aligned instruction pairs whose relocated operand points elsewhere than the original's (relocs.py's checker)."""
    import relocs as R
    exe = R.Exe(M.EXE)
    ck = R.Checker(exe)
    obj = open(os.path.join(os.path.dirname(r["lst"]), "unit.obj"), "rb").read()
    unit = type("U", (), dict(src=src, parsed=M.coff(obj), syms=R.obj_symbols(obj), flags=R.sec_flags(obj)))
    fsym = next(s for s in unit.syms.values() if s["name"] == r["name"] and s["sec"] > 0 and s["func"])
    fn = dict(fsym, addr=SM.ADDR)
    sec = unit.parsed[0][fsym["sec"] - 1]
    rels = sorted((va - fsym["value"], si, t) for va, si, t in sec["rels"] if fsym["value"] <= va < fsym["value"] + r["size"])
    based = M.base_relocs(exe.data)
    name_of = {}
    for k, addrs in sorted(ck.decl.items(), key=lambda kv: -bool(re.search(r"_[0-9a-f]{6}$", kv[0][1]))):
        name_of.update((a, "::".join(k[0] + (k[1],))) for a in addrs)  # a real name beats a gX_<addr> placeholder
    ends = lambda L, n: L[n + 1][0] if n + 1 < len(L) else 1 << 30
    print(f"{'orig':>8}  original (target)  |  ours (our symbol): why")
    n = 0
    for op, i1, i2, j1, j2 in r["sm"].get_opcodes():
        if op != "equal":
            continue
        for k in range(i2 - i1):
            i, j = i1 + k, j1 + k
            (ao, ai), (bo, bi) = r["orig"][i], r["ours"][j]
            mine = [(o, si, t) for o, si, t in rels if bo <= o < ends(r["ours"], j)]
            if not mine:
                continue
            theirs = sorted(a - SM.ADDR for a in based if ao <= a - SM.ADDR < ends(r["orig"], i))
            if len(mine) != len(theirs) and all(t == R.DIR32 for _, _, t in mine):
                print(f"{SM.ADDR + ao:#8x}  {ai}  |  {bi}: {len(theirs)} relocated operand(s) in the original, {len(mine)} in ours")
                n += 1
                continue
            for x, (o, si, t) in enumerate(mine):
                # DIR32: the original's own base relocation (same order); REL32: the same place in the instruction
                fo = theirs[x] if t == R.DIR32 and len(theirs) == len(mine) else ao + o - bo
                for status, text in ck.check(unit, fsym["sec"], o + fsym["value"], t, si, SM.ADDR + fo, fn, f"+{o:#x}"):
                    if status != "MISMATCH" or ">" in text.split()[0]:
                        continue
                    tgt = exe.u32(SM.ADDR + fo)
                    tgt = (SM.ADDR + fo + 4 + tgt) & 0xffffffff if t == R.REL32 else tgt
                    base = max((a for a in name_of if tgt - 0x40 < a <= tgt), default=None)
                    nm = (name_of[base] + (f"+{tgt - base:#x}" if tgt != base else "") if base is not None else
                          f"bytes {exe.read(tgt, 4).hex()}" if exe.read(tgt, 4) else "?")
                    add = struct.unpack_from("<i", sec["data"], o + fsym["value"])[0]
                    sym = unit.syms[si]["name"] + (f"+{add:#x}" if add else "")
                    ours = re.sub(r"0x[0-9a-f]{5,}", sym, bi, count=1)  # our slot holds the original's bytes, misplaced
                    print(f"{SM.ADDR + ao:#8x}  {ai}  ({nm})  |  {ours}: "
                          f"{text.split(': ', 1)[-1]}")
                    n += 1
    print(f"{n} relocation(s) differ")


def pairs(files, res, limit, target, prefix):
    import itertools, subprocess, tempfile
    base = res[0][0]
    orig_size = len(SM.ORIG)
    info = []
    for f, (r, _) in zip(files[1:], res[1:]):
        if r:
            info.append((f, r["size"] - base["size"], r["exact"] - base["exact"], base["exact"] - r["exact"]))
    cands = []
    for (f1, d1, g1, l1), (f2, d2, g2, l2) in itertools.combinations(info, 2):
        if not (g1 - g2 and g2 - g1):
            continue  # one variant's gains contain the other's: nothing to combine
        fit = abs(base["size"] + d1 + d2 - orig_size) < min(abs(base["size"] + d - orig_size) for d in (d1, d2))
        cands.append((len(g1 | g2) - len(l1 | l2) + (50 if fit else 0), f1, f2))
    cands.sort(reverse=True)
    d = tempfile.mkdtemp(prefix="pairs", dir=SM.OUT)
    merged = []
    for _, f1, f2 in cands[:limit]:
        p = subprocess.run(["git", "merge-file", "-p", f1, files[0], f2], capture_output=True, text=True)
        if p.returncode:
            continue  # conflicting edits
        out = os.path.join(d, f"{os.path.basename(f1)}+{os.path.basename(f2)}")
        open(out, "w").write(p.stdout)
        merged.append(out)
    print(f"\n{len(cands)} complementary pairs, {len(merged)} merged cleanly of the top {limit}:")
    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        got = list(ex.map(lambda ft: run(ft[0], target, prefix, ft[1]), [(m, f"pair{i}") for i, m in enumerate(merged)]))
    for m, (r, err) in sorted(zip(merged, got), key=lambda x: -len(x[1][0]["exact"]) if x[1][0] else 0):
        if r:
            print(f"{r['size']:6d} {r['frame']:#6x} {r['bytes']:6.2f} {r['mnem']:6.2f} {r['full']:6.2f} "
                  f"{len(r['exact']):6d} {r['slots']:6.1f}  +{len(r['exact'] - base['exact'])}/-{len(base['exact'] - r['exact'])}  {m}")


def main():
    a = sys.argv[1:]
    if not a:
        sys.exit(__doc__)
    SM.ADDR = int(a[0], 16)
    src, target, prefix = SM.find(SM.ADDR)
    SM.ORIG = SM.orig_bytes(SM.ADDR, a)
    if "--relocs" in a:
        k = a.index("--relocs")
        if k + 1 < len(a) and not a[k + 1].startswith("--"):
            src = os.path.abspath(a[k + 1])
        r, err = run(src, target, prefix, "score_relocs")
        if err:
            sys.exit(err)
        return relocs(r, src)
    if "--sync" in a or "--at" in a:
        if "--src" in a:
            src = os.path.abspath(a[a.index("--src") + 1])
        r, err = run(src, target, prefix, "score_sync")
        if err:
            sys.exit(err)
        return sync(r) if "--sync" in a else at(r, int(a[a.index("--at") + 1], 16))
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
    if "--pairs" in a:
        pairs(files, res, int(a[a.index("--limit") + 1]) if "--limit" in a else 12, target, prefix)


if __name__ == "__main__":
    main()
