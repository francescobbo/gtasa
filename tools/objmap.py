#!/usr/bin/env python3
"""Propose original .obj boundaries in game code from independent link-order evidence.

Usage: objmap.py [--eval [-v]] [--alpha]
  writes build/objmap.tsv and build/units_proposed.txt; --eval prints the check against known units,
  --alpha the alphabetical-order test over RTTI class rows of units.txt, -v lists init-order breaks.
Needs build/functions.tsv, build/classes.tsv, units.txt.

Model (see docs/binary-facts.md "Object boundaries"): the linker lays out every section group
(.text, .rdata, .data, .bss, .text$x, .CRT$XCU, ...) in the same object order, and each object's
contribution to a group is contiguous. So:
  * bridge: an item (global, string, constant, static helper, own vtable) referenced only from a short
    stretch of code belongs to one object -> no boundary inside that stretch;
  * inversion: two nearby private items of the same data lane whose address order is the reverse of
    their code order are in the same object -> no boundary between them;
  * EH init funclet: a dynamic initializer's .text$x funclets sit at its object's place in .text$x,
    i.e. between the funclets of two game functions -> weak boundary hint between those two.
Every gap between functions that no bridge or inversion covers is a possible boundary; a run of such
gaps between two covered chains is one proposed boundary (exact if the run is a single gap).
"""
import bisect, collections, os, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = os.path.join(ROOT, "build")
sys.path[:0] = [os.path.join(ROOT, "tools"), os.path.join(ROOT, "tools", "exe")]
import build  # noqa: E402  (Orig: sections, reloc sites)

G0, G1 = 0x401000, 0x77d704          # game code
SPAN = 0x6000                        # max code span of a "private" item (bytes)
YSPAN = 0x400                        # max data distance for an inversion to count
FH3 = 0x8536ff                       # __CxxFrameHandler3
TEXTX = (0x883308, 0x898fa0)         # .text$x (EH funclets); .text$yc/.text$yd (init/atexit) follow
INITS = (0x8a03b0, 0x8a0ad0)         # .CRT$XCU table (__xc_a+4 .. __xc_z)
LANES = [("R", 0x8a0b2c, 0x914000),  # .rdata after IAT/CRT tables/debug dir
         ("D", 0x914000, 0x95bad0),  # initialised .data (last non-zero byte 0x95bacb)
         ("B", 0x95bad0, 0xd2a000)]  # .bss
# objects known exactly (matched units): used by --eval only
KNOWN = [(0x403e00, 0x40418d, "CBuilding"), (0x4e6b10, 0x4e7140, "AEDataStream"),
         (0x4f2a20, 0x4f321f, "AEQTDecoder"), (0x4fe340, 0x4fe3e2, "AEStreamingDecoder"),
         (0x50e040, 0x50e3c5, "AEVorbisDecoder"), (0x50e7b0, 0x50e9b7, "AEWaveDecoder"),
         (0x512320, 0x512af7, "AEWMADecoder"), (0x77c230, 0x77d704, "WinMain file"),
         (0x4b3370, 0x4b9905, "CEvent block")]


def lane(t):
    for n, lo, hi in LANES:
        if lo <= t < hi:
            return n
    return None


def load():
    o = build.Orig()
    starts = {int(l.split("\t")[0], 16) for l in open(os.path.join(B, "functions.tsv"))}
    starts = {a for a in starts if G0 <= a < G1}
    # Ghidra misses functions: also start one at every 16-aligned non-int3 byte after int3 padding
    code = o.read(G0, G1 - G0)
    for p in range(0x10, len(code), 0x10):
        if code[p - 1] == 0xCC and code[p] != 0xCC:
            starts.add(G0 + p)
    F = sorted(starts)
    refs = collections.defaultdict(list)
    for s in o.sites:
        if G0 <= s < G1:
            refs[F[bisect.bisect_right(F, s) - 1]].append(o.u32(s))
    return o, F, refs


def is_cstr(o, t):
    """String literals are merged COMDATs: two objects may share one, so they only half-bridge."""
    b = (o.read(t, 64) or b"").split(b"\0")[0]
    return len(b) >= 2 and all(32 <= c < 127 or c in (9, 10, 13) for c in b)


def is_vtable(o, t):
    """vtables are COMDATs referenced by every object with an inline ctor/dtor: not private."""
    col = o.u32(t - 4)
    if not col or lane(col) != "R":
        return False
    td = o.u32(col + 12)
    return bool(td) and o.read(td + 8, 4) in (b".?AV", b".?AU")


def items_of(o, F, refs):
    """key -> sorted function indices referencing it (code items include the callee itself)."""
    idx = {f: i for i, f in enumerate(F)}
    items = collections.defaultdict(set)
    for f in F:
        i = idx[f]
        for t in refs.get(f, ()):
            if G0 <= t < G1:
                g = F[bisect.bisect_right(F, t) - 1]
                if g != f:
                    items[("C", g)].update((i, idx[g]))
            elif lane(t):
                items[("S" if lane(t) == "R" and is_cstr(o, t) else lane(t), t)].add(i)
    # each vtable's slots + ctors/dtors (classes.tsv), main cluster only: far copies are inline
    # functions emitted into other objects
    for row in list(open(os.path.join(B, "classes.tsv")))[1:]:
        cls, vt, off, bases, ctors, slots = row.rstrip("\n").split("\t")
        xs = sorted({idx[a] for a in (int(s.lstrip("*"), 16) for s in slots.split(",") + ctors.split(",") if s)
                     if a in idx})
        clusters, cur = [], xs[:1]
        for x in xs[1:]:
            if F[x] - F[cur[-1]] > 0x2000:
                clusters.append(cur)
                cur = []
            cur.append(x)
        if cur:
            clusters.append(cur)
            items[("V", int(vt, 16))].update(max(clusters, key=len))
    return {k: sorted(v) for k, v in items.items()}


def coverage(F, items):
    """cov[i] = list of (kind, key) covering the gap before F[i] (i.e. F[i-1] and F[i] same object)."""
    n = len(F)
    diff = collections.defaultdict(list)  # i -> evidence starting at gap i ... ending
    spans = []
    priv = {}
    for k, xs in items.items():
        if F[xs[-1]] - F[xs[0]] <= SPAN:
            priv[k] = xs
            if len(xs) > 1:
                spans.append((xs[0] + 1, xs[-1], k))      # gaps xs[0]+1 .. xs[-1]
    # inversions per data lane: a left of b, address(a) > address(b), close in code and data
    for ln in "RDB":
        pts = sorted((xs[0], xs[-1], k[1]) for k, xs in priv.items() if k[0] == ln)
        mins = [p[0] for p in pts]
        for x0, x1, y in pts:
            lim = bisect.bisect_right(F, F[x1] + SPAN)
            j = bisect.bisect_right(mins, x1)
            far = None
            for b0, b1, yb in pts[j:]:
                if b0 >= lim:
                    break
                if y - YSPAN <= yb < y:
                    far = b0
            if far is not None:
                spans.append((x1 + 1, far, ("I" + ln, y)))
    cnt = [0] * (n + 1)
    for a, b, k in spans:  # weight 2 = one bridge; a string literal counts 1 (see is_cstr)
        w = 1 if k[0] == "S" else 2
        cnt[a] += w
        cnt[b + 1] -= w
    cov, acc = [0] * n, 0
    for i in range(n):
        acc += cnt[i]
        cov[i] = acc
    return cov, spans, priv


def eh_init_hints(o, F):
    """Gaps (function index) where a dynamic initializer's/atexit dtor's funclets sit in .text$x."""
    lo, hi = TEXTX
    b = o.read(lo, hi - lo)
    site_of = collections.defaultdict(list)
    for s in o.sites:
        site_of[o.u32(s)].append(s)
    seq, dbg = [], []
    for i in range(len(b) - 10):
        if b[i] == 0xB8 and b[i + 5] == 0xE9 and lo + i + 10 + struct.unpack_from("<i", b, i + 6)[0] == FH3:
            par = [s for s in site_of.get(lo + i, ()) if s < 0x89df32]
            if len(par) == 1:
                seq.append(par[0])
    hints = []
    for k, p in enumerate(seq):
        if not G0 <= p < G1:  # a funclet of an initializer (.text$yc) or atexit dtor (.text$yd)
            left = max((q for q in seq[:k] if G0 <= q < G1), default=None)
            right = next((q for q in seq[k + 1:] if G0 <= q < G1), None)
            if left and right:
                hints.append((bisect.bisect_right(F, left), bisect.bisect_right(F, right) - 1, p))
    return hints


def class_spans():
    """RTTI class rows of units.txt: (start, end, name)."""
    out = []
    for l in open(os.path.join(ROOT, "units.txt")):
        p = l.split()
        if len(p) > 4 and not l.startswith("#") and (p[3] == "class" or p[3] == "done" and len(p) > 5):
            out.append((int(p[0], 16), int(p[1], 16), p[4] if p[3] == "class" else p[5]))
    return out


def segments(F, cov, priv, hints, items, cstarts):
    """Runs of uncovered gaps -> boundaries; returns list of dicts (cut = index of the new object's first function)."""
    n = len(F)
    near = [0] * n                    # private item references per function
    for xs in priv.values():
        for x in set(xs):
            near[x] += 1
    pre = [0]
    for v in near:
        pre.append(pre[-1] + v)
    fitems = collections.defaultdict(list)  # function -> items it shares with others (not too common)
    for k, xs in items.items():
        if 1 < len(set(xs)) <= 50 and F[xs[-1]] - F[xs[0]] <= 0x20000:
            for x in set(xs):
                fitems[x].append(k)
    bounds, i = [], 1
    while i < n:
        if cov[i] >= 2:
            i += 1
            continue
        j = i
        while j + 1 < n and cov[j + 1] < 2:
            j += 1
        # gaps i..j uncovered: F[i..j-1] float between the left chain (..F[i-1]) and the right one (F[j]..)
        ctx_l = {k for x in range(max(0, i - 24), i) for k in fitems[x]}
        ctx_r = {k for x in range(j, min(n, j + 24)) for k in fitems[x]}
        acc, best, cut = 0, 0, None
        for x in range(i, j):
            acc += sum(k in ctx_l for k in fitems[x]) - sum(k in ctx_r for k in fitems[x])
            if acc > best:
                best, cut = acc, x + 1
        how = "affinity"
        if j > i and cut is None and any(k in ctx_r for x in range(i, j) for k in fitems[x]):
            cut = i          # every floating function leans right
        # RTTI class rows inside the run are separate objects too (alphabetical order: different files)
        cs = [x for x in range(i, j + 1) if F[x] in cstarts and x != cut]
        if cut is None and not cs:
            cut, how = j, "unresolved, placed at run end"
        cuts = sorted(set(cs + ([cut] if cut is not None else [])))
        left = pre[i] - pre[max(0, i - 8)]
        right = pre[min(n, j + 8)] - pre[j]
        ev = [f"floating funcs={j - i}" + (f" ({F[i]:x}..{F[j]:x})" if j > i else ""),
              f"private refs left={left} right={right}"]
        hs = [p for a, b, p in hints if a <= j and b >= i]
        if hs:
            ev.append("EH init funclet " + ",".join(f"{p:x}" for p in hs))
        if j == i and min(left, right) >= 3:
            conf = "high"
        elif (j - i <= 2 or how == "affinity" and j - i <= 8) and min(left, right) >= 1:
            conf = "medium"
        else:
            conf = "low"
        if hs and conf != "high":
            conf = {"low": "medium", "medium": "high"}[conf]
        for c in cuts:
            why = how if c == cut else "RTTI class row start"
            bounds.append(dict(lo=i, hi=j, cut=c, conf=conf if len(cuts) == 1 else "low",
                               ev=ev[:1] + ([f"cut by {why}"] if j > i else []) + ev[1:]))
        i = j + 1
    return bounds


def main():
    o, F, refs = load()
    items = items_of(o, F, refs)
    cov, spans, priv = coverage(F, items)
    hints = eh_init_hints(o, F)
    cstarts = {c[0] for c in class_spans()}
    bounds = segments(F, cov, priv, hints, items, cstarts)
    if "--eval" in sys.argv:
        evaluate(o, F, cov, bounds, refs)
    if "--alpha" in sys.argv:
        alpha()
    bounds = sorted({b["cut"]: b for b in bounds}.values(), key=lambda b: b["cut"])
    cuts = [0] + [b["cut"] for b in bounds]
    classes = class_spans()
    rows = []
    for k, c in enumerate(cuts):
        end = cuts[k + 1] if k + 1 < len(cuts) else len(F)
        s, e = F[c], F[end] if end < len(F) else G1
        b = bounds[k - 1] if k else None
        rows.append((s, e, end - c, b["conf"] if b else "anchor",
                     "; ".join(b["ev"]) if b else "game code start", name_for(s, e, classes)))
    with open(os.path.join(B, "objmap.tsv"), "w") as w:
        w.write("start\tend\tnfuncs\tstart_conf\tevidence\tsuggested_name\n")
        for r in rows:
            w.write(f"{r[0]:08x}\t{r[1]:08x}\t{r[2]}\t{r[3]}\t{r[4]}\t{r[5]}\n")
    proposed(rows, F, classes)
    c = collections.Counter(r[3] for r in rows)
    print(f"{len(rows)} objects, start confidence {dict(c)} -> build/objmap.tsv, build/units_proposed.txt")


def name_for(s, e, classes):
    """Evidence-only name: the RTTI class rows of units.txt (main vfunc clusters) lying inside [s, e)."""
    inside = [n for a, b, n in classes if s <= a and b <= e]
    return (inside[0] + (f" (RTTI class rows: {','.join(inside)})" if len(inside) > 1 else " (RTTI class row)")) \
        if inside else ""


def proposed(rows, F, classes):
    """Split anonymous ('?' / wip unit_) rows of units.txt at medium/high boundaries, units.txt format."""
    conf = {r[0]: r[3] for r in rows if r[3] in ("high", "medium")}
    out = ["# proposed splits of anonymous units.txt rows (tools/objmap.py; medium/high boundaries only;",
           "# confidence = of the piece's start boundary, see build/objmap.tsv for the evidence)"]
    for l in open(os.path.join(ROOT, "units.txt")):
        p = l.split()
        if l.startswith("#") or len(p) < 5 or p[3] not in ("?", "wip") or not G0 <= int(p[0], 16) < G1:
            continue
        if p[3] == "wip" and not p[4].split("/")[-1].startswith("unit_"):
            continue
        s, e = int(p[0], 16), int(p[1], 16)
        inner = [c for c in sorted(conf) if s < c < e]
        inner = [c for k, c in enumerate(inner)  # drop slivers without a function start
                 if bisect.bisect_left(F, c) > bisect.bisect_left(F, inner[k - 1] if k else s)]
        if not inner:
            continue
        out.append(f"# was: {l.rstrip()}")
        edges = [s] + inner + [e]
        for a, b in zip(edges, edges[1:]):
            nf = bisect.bisect_left(F, b) - bisect.bisect_left(F, a)
            src = " ".join(p[4:]) if a == s else f"unit_{a:x}"
            name = name_for(a, b, classes)
            out.append(f"{a:08x} {b:08x} {nf:6}  {p[3] if a == s else '?':5} {src}"
                       + (f"  (start: {conf[a]} objmap boundary)" if a in conf else "")
                       + (f"  name evidence: {name}" if name else ""))
    open(os.path.join(B, "units_proposed.txt"), "w").write("\n".join(out) + "\n")


def evaluate(o, F, cov, bounds, refs):
    print("known units: is their start/end a proposed boundary (gap uncovered) and where is the cut?")
    run_of = collections.defaultdict(list)
    for b in bounds:
        for i in range(b["lo"], b["hi"] + 1):
            run_of[i].append(b)

    def es(k):
        if k >= len(F):
            return "end of game code"
        if k not in run_of:
            return f"COVERED by {cov[k] / 2:g} bridges"
        bs = run_of[k]
        hit = [b for b in bs if b["cut"] == k]
        return f"ok ({hit[0]['conf']}, exact cut)" if hit else \
            "ok (in run, cut at " + ",".join(f"{F[b['cut']]:x}" for b in bs) + ")"
    for s, e, name in KNOWN:
        i, j = bisect.bisect_left(F, s), bisect.bisect_left(F, e)
        unc = [F[k] for k in range(i + 1, j) if cov[k] < 2]
        print(f"  {name:19} {s:x}-{e:x}: start {es(i)}; end {es(j)}; {j - i - 1} inner gaps, {len(unc)} uncovered")
    # link order check: .CRT$XCU initializers run in object order; the bss/data global each one
    # writes is owned by its object, so the objects whose functions use those globals must not go back
    cuts = sorted(b["cut"] for b in bounds)
    users = collections.defaultdict(list)
    for f, ts in refs.items():
        for t in ts:
            users[t].append(f)
    seq, dbg = [], []
    for a in range(*INITS, 4):
        f = o.u32(a)
        if not f or not 0x898fa0 <= f < 0x89df32:
            continue
        nxt = min((s for s in o.sites if f < s), default=f)
        body = o.read(f, 0x40)
        ws = [o.u32(s) for s in o.sites if f <= s < f + 0x40 and lane(o.u32(s) or 0) == "B"]
        objs = collections.Counter(bisect.bisect_right(cuts, bisect.bisect_right(F, u) - 1)
                                   for w in ws[-1:] for u in users.get(w, ()))
        if objs and sum(objs.values()) >= 2:
            seq.append(objs.most_common(1)[0][0])
            dbg.append((f, ws[-1], objs.most_common(1)[0][0]))
    back = sum(1 for x, y in zip(seq, seq[1:]) if y < x)
    if "-v" in sys.argv:
        for (f, w, k), (f2, w2, k2) in zip(dbg, dbg[1:]):
            if k2 < k:
                print(f"    init {f2:x} writes {w2:x}: object {F[cuts[k2 - 1]] if k2 else G0:x}, previous init {f:x} ({w:x}) object {F[cuts[k - 1]] if k else G0:x}")
    print(f"  init order: {len(seq)} initializers mapped to objects via users of the global they write; "
          f"{back} go backwards ({len(set(seq))} distinct objects)")


def alpha():
    import re
    rows = class_spans()
    keys = [re.sub(r"^C(?=[A-Z])", "", n).lower() for s, e, n in rows if e - s > 0x100]
    ok = sum(1 for a, b in zip(keys, keys[1:]) if a <= b)
    print(f"alphabetical: {ok}/{len(keys) - 1} adjacent RTTI class rows (>0x100 bytes) in order")
    runs, cur = [], [keys[0]]
    for a, b in zip(keys, keys[1:]):
        if b >= a:
            cur.append(b)
        else:
            runs.append(cur)
            cur = [b]
    runs.append(cur)
    print("  runs:", len(runs), "longest:", sorted(map(len, runs))[-5:])


if __name__ == "__main__":
    main()
