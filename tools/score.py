#!/usr/bin/env python3
"""Every score of one non-matching function at once, for comparing source variants.

Usage: score.py <addr> [--end ADDR] [--try FILE ...]     one row per variant (first FILE = base; default: the unit itself)
       score.py <addr> --sync [--src FILE]  where our instruction boundaries drift from the original's
       score.py <addr> --at ADDR [--src FILE]  one original instruction: our aligned one, the source names in
                                             both slots, disp8/disp32, and the later drift that cancels it
       score.py <addr> --relocs [FILE]       aligned instructions (same mnemonic) whose relocation target differs from the
                                             original's: swapped globals / float literals that ./match masks
       score.py <addr> --classify [--list] [--try ...]   non-exact original instructions by first difference (unaligned/slot/x87/
                                             gp-callee/gp-scratch/other) and the large-functions.md phase that suggests
       score.py <addr> --nonexact [--window LO-HI]... [--try ...]   list them (orig | ours L<line>); --window limits the
                                             exact/gained/lost scoring and the listing to those original addresses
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

def RAW(s, vals=()):
    """Instruction text with branch targets and the operands that are really relocated masked (`vals`: the
    4-byte values sitting in the instruction's relocation slots), not guessed by digit count."""
    s = re.sub(r"^(j\w+|call|loop\w*)\s+0x[0-9a-f]+$", r"\1 T", s)
    for v in vals:
        s = re.sub(rf"0x{v:x}\b", "A", s)
    return s


def reloc_vals(ins, slots, blob):
    """Per instruction of `ins` ((offset, text) list): the values of the relocation slots (offsets) inside it."""
    ends = [o for o, _ in ins[1:]] + [1 << 30]
    return [[struct.unpack_from("<I", blob, k)[0] for k in slots if o <= k < e and k + 4 <= len(blob)]
            for (o, _), e in zip(ins, ends)]


def run(src, target, prefix, tag):
    r, err = SM.analyse(src, target, prefix, tag=tag)
    if err:
        return None, err
    obj = os.path.join(SM.OUT, tag, "unit.obj")
    got = M.extract(SM.ADDR, M.coff(open(obj, "rb").read()), target, prefix, SM.EXE)
    if isinstance(got, str):  # match.py's extract() reports "function not found / ..." as a string
        return None, got
    mine = bytes(got[0])  # relocation slots already carry the original's bytes, as in ./match
    r["mine"] = mine
    ov = reloc_vals(r["orig"], [a - SM.ADDR for a in M.base_relocs(SM.EXE)], SM.ORIG)
    mv = reloc_vals(r["ours"], sorted(got[3]["relstarts"]), mine)
    r["rawo"] = [RAW(t, v) for (_, t), v in zip(r["orig"], ov)]
    r["rawm"] = [RAW(t, v) for (_, t), v in zip(r["ours"], mv)]
    r["bytes"] = 100 * sum(a == b for a, b in zip(mine, SM.ORIG)) / len(SM.ORIG)
    exact = set()
    for op, i1, i2, j1, j2 in r["sm"].get_opcodes():
        if op == "equal":
            for k in range(i2 - i1):
                if r["rawo"][i1 + k] == r["rawm"][j1 + k]:
                    exact.add(r["orig"][i1 + k][0])
    r["exact"] = exact
    p = SM.slot_pairs(r)
    r["slots"] = 100 * sum(o == m for o, m, _, _ in p) / max(len(p), 1)
    return r, None


CALLEE = r"\b(esi|edi|ebx|si|di|bx|bl|bh)\b"
SCRATCH = r"\b(eax|ecx|edx|ax|cx|dx|al|cl|dl|ah|ch|dh)\b"
STAGES = [("slot", lambda t: re.sub(r"\[ebp[+-]0x[0-9a-f]+\]", "[ebp-S]", t))]
STAGES.append(("x87", lambda t: re.sub(r"st\(\d\)", "st(N)", STAGES[0][1](t))))


def classify1(a, b):
    """Class of the first difference between two same-mnemonic instruction texts (relocations already masked)."""
    for name, f in STAGES:
        if f(a) == f(b):
            return name
    a, b = STAGES[1][1](a), STAGES[1][1](b)
    sub = lambda rx, t: re.sub(rx, "R", t)
    if sub(SCRATCH, a) == sub(SCRATCH, b):
        return "gp-scratch"
    if sub(CALLEE, sub(SCRATCH, a)) == sub(CALLEE, sub(SCRATCH, b)):
        return "gp-callee"
    return "other"


def inwin(off, wins):
    return not wins or any(lo <= SM.ADDR + off <= hi for lo, hi in wins)


def nonexact(r, wins):
    """Yield (orig index or None, our index or None, class) for every non-exact original instruction and every extra of ours."""
    for op, i1, i2, j1, j2 in r["sm"].get_opcodes():
        if op == "equal":
            for k in range(i2 - i1):
                i, j = i1 + k, j1 + k
                if r["rawo"][i] != r["rawm"][j] and inwin(r["orig"][i][0], wins):
                    yield i, j, classify1(r["rawo"][i], r["rawm"][j])
        else:
            anchor = r["orig"][min(i1, len(r["orig"]) - 1)][0]
            if inwin(anchor, wins):
                for i in range(i1, i2):
                    yield i, None, "unaligned"
                for j in range(j1, j2):
                    yield None, j, "extra"


def show_nonexact(r, wins, limit=None):
    sym = SM.our_syms(r)
    for n, (i, j, c) in enumerate(nonexact(r, wins)):
        if n == limit:
            print(f"... full diff: python3 -I tools/score.py {SM.ADDR:x} --nonexact")
            break
        o = f"{SM.ADDR + r['orig'][i][0]:#x}  {r['orig'][i][1]:44s}" if i is not None else f"{'':8s}  {'':44s}"
        m = f"{r['ours'][j][1]:44s} L{sym.get(j, (0, 0, '?'))[2]}" if j is not None else ""
        print(f"{o} | {m}  [{c}]")


PHASE = {"unaligned": "phase 0/1 (shape/alignment)", "slot": "phase 2 (stack slots)", "gp-callee": "phase 3 (callee-saved registers)"}


def classify(r, wins, lst, guide=False):
    cnt = collections.defaultdict(list)
    for i, j, c in nonexact(r, wins):
        cnt[c].append(r["orig"][i][0] if i is not None else None)
    order = ["unaligned", "slot", "x87", "gp-callee", "gp-scratch", "other"]
    print(f"unaligned {len(cnt['unaligned'])} (missing {len(cnt['unaligned'])}, extra {len(cnt['extra'])})  "
          + "  ".join(f"{c} {len(cnt[c])}" for c in order[1:]))
    if lst:
        for c in order:
            if cnt[c]:
                print(f"  {c}: " + " ".join(f"{SM.ADDR + o:#x}" for o in cnt[c]))
    top = max(order, key=lambda c: len(cnt[c]) + (len(cnt["extra"]) if c == "unaligned" else 0))
    tot = sum(len(cnt[c]) for c in order) + len(cnt["extra"])
    # a swapped operand pair also breaks the mnemonic run, so near the end "unaligned" is not shape
    late = 0 < tot * 50 <= len(r["orig"]) and top == "unaligned"
    print("suggests: " + ("phase 3/4 (under 2% left: shape.py says whether the unaligned ones are shape)" if late else
                          PHASE.get(top, "phase 4 (final operand orders)") if tot else "nothing left (exact)")
          + (f"  [{top} dominant of {tot}]" if tot else ""))

    if guide and tot:
        import c2guide
        diffs = [(c, r["rawo"][i] if i is not None else "", r["rawm"][j] if j is not None else "")
                 for i, j, c in nonexact(r, wins)]
        seen = set()
        first_va = min((SM.ADDR + o for c in order for o in cnt[c]), default=None)
        for why, command in c2guide.suggest(SM.ADDR, diffs, first_va):
            if command not in seen:
                print(f"{why}\n  {command}")
                seen.add(command)
                if len(seen) == 3:
                    break
        print("More symptoms: python3 -I tools/c2.py find")


def diagnose(addr):
    """Bounded first look for c2.py ADDR. Keep concurrent agents' listings separate."""
    SM.ADDR = addr
    src, target, prefix = SM.find(addr)
    SM.ORIG = SM.orig_bytes(addr)
    r, err = run(src, target, prefix, f"diagnose-{addr:x}")
    if err:
        sys.exit(err)
    print(f"{addr:#x}  {r['name']}  {os.path.relpath(src, M.ROOT)}  {r['bytes']:.2f}% bytes")
    show_nonexact(r, [], limit=6)
    classify(r, [], False, guide=True)
    if not any(nonexact(r, [])):
        print(f"Check byte identity with ./match {addr:x} and targets with python3 -I tools/relocs.py {addr:x}")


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
                names = ", ".join(unit.syms[si]["name"] for _, si, _ in mine)
                print(f"{SM.ADDR + ao:#8x}  {ai}  |  {bi}: {len(theirs)} relocated operand(s) in the original, {len(mine)} in ours ({names})")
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
                    ours = re.sub(rf"0x{struct.unpack_from('<I', r['mine'], o)[0]:x}\b", sym, bi, count=1)  # our slot holds the original's bytes, misplaced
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
    wins = []
    for k, x in enumerate(a):
        if x == "--window":
            lo, hi = a[k + 1].split("-")
            wins.append((int(lo, 16), int(hi, 16)))
    tryi = a.index("--try") if "--try" in a else None
    files = [src]
    if tryi is not None:  # files up to the next flag, e.g. --try A B --classify --list
        files = []
        for f in a[tryi + 1:]:
            if f.startswith("--"):
                break
            files.append(os.path.abspath(f))
    tags = [f"{os.environ.get('SCORE_TAG', 'score')}{i}" for i in range(len(files))]
    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        res = list(ex.map(lambda ft: run(ft[0], target, prefix, ft[1]), zip(files, tags)))
    if wins:
        for r, _ in res:
            if r:
                r["exact"] = {o for o in r["exact"] if inwin(o, wins)}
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
    for f, (r, err) in zip(files, res):
        if r and ("--classify" in a or "--nonexact" in a):
            print(f"\n{os.path.relpath(f, M.ROOT)}:")
            if "--classify" in a:
                classify(r, wins, "--list" in a, guide=tryi is None and not wins and "--end" not in a)
            if "--nonexact" in a:
                show_nonexact(r, wins)
    if "--pairs" in a:
        pairs(files, res, int(a[a.index("--limit") + 1]) if "--limit" in a else 12, target, prefix)


if __name__ == "__main__":
    main()
