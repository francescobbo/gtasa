#!/usr/bin/env python3
"""Compiled combination search over source toggles for one big function (phase 4: several edits each fix their own
window but flip unrelated operand orders elsewhere, so the best combination needs real compiles).

Usage: togglesearch.py <addr> BASE.cpp SPEC.py [--rounds N] [--jobs N] [--out DIR] [--seed S] [--allow-failing]
       togglesearch.py --selftest

SPEC.py defines any of (alternative 0 of every toggle, "leave as is", is added for you):
  TOGGLES = {name: [alt, ...]}      alt = (OLD, NEW) or a list of such pairs, applied to BASE together
  PADS    = {name: (SIG, LO, HI)}   dead `int hpN = 0;` locals after the helper header SIG (text up to and including
                                    the `{`): alternative k REPLACES the existing ` /* matching only: key pad */
                                    + int hpN pads with k of them, so nothing is declared twice
  OLD, V  = variants.py format      each V entry becomes an on/off toggle
Every OLD must occur exactly once in BASE. Example:
    TOGGLES = {"sum": [("a = m_x + n.x;", "a = (m_x + n.x);"), ("a = m_x + n.x;", "a = n.x + m_x;")]}
    PADS = {"mk": ("static __forceinline CVector MakeBikeVector(const float& x) {", 0, 8)}

Objective: exact aligned instructions of <addr> (score.py), ties: smaller size difference to the original.
Annealing over toggle states, 12 neighbours per round compiled in a process pool, cached by state. Writes the best
source to OUT/best.cpp (default build/togglesearch/<addr>). Compare the failed-compile share: over 5% = broken toggles.
"""
import concurrent.futures, hashlib, multiprocessing, os, random, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

PAD = re.compile(r"( /\* matching only: key pad \*/)?((?: int hp\d+ = 0;)*)")


def load(spec, base):
    """-> {name: [alt0 = [], alt1, ...]} with each alt a list of (OLD, NEW); raises ValueError naming the toggle."""
    ns = {}
    exec(spec, ns)
    tg = {}
    for n, alts in ns.get("TOGGLES", {}).items():
        tg[n] = [[]] + [[a] if isinstance(a, tuple) else list(a) for a in alts]
    if "OLD" in ns:
        olds = ns["OLD"] if isinstance(ns["OLD"], list) else [ns["OLD"]]
        for n, new in ns["V"].items():
            tg[n] = [[], list(zip(olds, new if isinstance(new, list) else [new]))]
    for n, (sig, lo, hi) in ns.get("PADS", {}).items():
        if base.count(sig) != 1:
            raise ValueError(f"{n}: PADS signature occurs {base.count(sig)} times")
        m = PAD.match(base, base.index(sig) + len(sig))
        old = sig + m.group(0)
        tg[n] = [[]] + [[(old, sig + (" /* matching only: key pad */" if k else "") + "".join(f" int hp{i} = 0;" for i in range(k)))]
                        for k in range(lo, hi + 1) if k != m.group(2).count("int hp")]
    for n, alts in tg.items():
        for i, alt in enumerate(alts):
            for old, _ in alt:
                if base.count(old) != 1:
                    raise ValueError(f"{n} alt {i}: OLD occurs {base.count(old)} times: {old[:70]!r}")
    return tg


def build(base, tg, state):
    """Source for a state (tuple of alternative indices in sorted-name order); None when edits overlap."""
    s = base
    for n, k in zip(sorted(tg), state):
        for old, new in tg[n][k]:
            if s.count(old) != 1:
                return None
            s = s.replace(old, new)
    return s


def selftest():
    base = "void f() {\n a = x + y;\n}\nstatic inline int H(int a) { /* matching only: key pad */ int hp0 = 0; int hp1 = 0; return a; }\n"
    sig = "static inline int H(int a) {"
    tg = load(f"TOGGLES = {{'p': [('x + y', '(x + y)'), ('a = x', 'a = z')]}}\nPADS = {{'h': ({sig!r}, 0, 3)}}", base)
    assert [len(a) for a in tg["p"]] == [0, 1, 1] and len(tg["h"]) == 4  # alt 0 + 3 (existing count 2 skipped)
    for alt in tg["h"][1:]:
        s = build(base, tg, (tg["h"].index(alt), 0))
        assert s.count("int hp0") <= 1 and s.count("key pad") == (s.count("int hp") > 0), s
    assert "int hp1 = 0; int hp2" in build(base, tg, (3, 0)) and "key pad" not in build(base, tg, (1, 0))
    assert build(base, tg, (0, 2)) and build(base, tg, (0, 1)).count("(x + y)") == 1
    for bad in ("nope", "a"):  # absent / more than once
        try:
            load(f"TOGGLES = {{'q': [({bad!r}, 'x')]}}", base)
            raise SystemExit("unique-OLD check failed")
        except ValueError as e:
            assert "q alt 1" in str(e)
    assert build(base, {"a": [[], [("x + y", "p")], ], "b": [[], [("x + y", "q")]]}, (1, 1)) is None  # overlap
    print("selftest ok")


def arg(a, k, d):
    return type(d)(a[a.index(k) + 1]) if k in a else d


def ev(args):  # in a forked worker: CTX was filled by main() before the pool started
    import score as SC
    base, tg, out, target, prefix = CTX
    state, slot = args
    s = build(base, tg, state)
    if s is None:
        return "overlap", None
    f = os.path.join(out, f"w{slot}.cpp")
    open(f, "w").write(s)
    r, err = SC.run(f, target, prefix, f"tgl{slot}")
    if err:
        return next((l for l in err.splitlines() if "error" in l), err.splitlines()[0] if err else "?"), None
    return None, (r["exact"], r["size"])


CTX = ()


def main():
    global CTX
    a = sys.argv[1:]
    if "--selftest" in a:
        return selftest()
    if len(a) < 3:
        sys.exit(__doc__)
    import score as SC, stackmap as SM
    SM.ADDR = int(a[0], 16)
    _, target, prefix = SM.find(SM.ADDR)
    SM.ORIG = SM.orig_bytes(SM.ADDR, [])
    bpath = os.path.abspath(a[1])
    base = open(bpath).read()
    h0 = hashlib.md5(base.encode()).hexdigest()
    try:
        tg = load(open(a[2]).read(), base)
    except ValueError as e:
        sys.exit(f"spec error: {e}")
    names = sorted(tg)
    out = os.path.abspath(arg(a, "--out", f"build/togglesearch/{a[0]}"))
    os.makedirs(out, exist_ok=True)
    jobs, rounds, rng = arg(a, "--jobs", 12), arg(a, "--rounds", 8), random.Random(arg(a, "--seed", 1))
    cache, ncomp, nfail, errs = {}, 0, 0, {}

    def key(v):  # higher is better
        return (len(v[0]), -abs(v[1] - len(SM.ORIG)))

    CTX = (base, tg, out, target, prefix)
    pool = concurrent.futures.ProcessPoolExecutor(jobs, mp_context=multiprocessing.get_context("fork"))

    def run_states(states):
        nonlocal ncomp, nfail
        new = [s for s in dict.fromkeys(states) if s not in cache]
        for s, (err, v) in zip(new, pool.map(ev, [(s, i) for i, s in enumerate(new)])):
            cache[s] = v
            if err != "overlap":
                ncomp += 1
            if v is None:
                nfail += err != "overlap"
                errs[s] = err
        return [cache[s] for s in states]

    zero = (0,) * len(names)
    bv, = run_states([zero])
    if bv is None:
        sys.exit(f"BASE does not compile: {errs[zero]}")
    # single alternatives alone first
    singles = [tuple(k if j == i else 0 for j in range(len(names))) for i, n in enumerate(names) for k in range(1, len(tg[n]))]
    run_states(singles)
    bad = [(names[next(i for i, k in enumerate(s) if k)], next(k for k in s if k), errs[s]) for s in singles if cache[s] is None]
    for n, k, e in bad:
        print(f"FAILS alone: {n} alt {k}: {e}")
    if bad and "--allow-failing" not in a:
        sys.exit("refusing to search with failing alternatives (--allow-failing to exclude them and go on)")
    ok = {n: [k for k in range(1, len(tg[n])) if not any(b[0] == n and b[1] == k for b in bad)] for n in names}
    free = [i for i, n in enumerate(names) if ok[n]]
    print(f"base exact {len(bv[0])} size {bv[1]} (orig {len(SM.ORIG)}); {len(free)} toggles, {len(singles)} single alternatives, "
          f"{len(singles) - len(bad)} compile")
    cur = best = max((s for s in cache if cache[s]), key=lambda s: key(cache[s]))  # a single alternative may already win
    for rd in range(rounds if free else 0):
        cands = []
        for _ in range(60):
            c = list(cur)
            for i in rng.sample(free, min(len(free), rng.choice((1, 1, 2, 3)))):
                c[i] = rng.choice([0] + ok[names[i]])
            c = tuple(c)
            if c != cur and c not in cache and c not in cands:
                cands.append(c)
            if len(cands) == jobs:
                break
        if not cands:
            break
        res = run_states(cands)
        live = [(key(v), c) for v, c in zip(res, cands) if v]
        T = max(0.0, 4.0 * (1 - rd / rounds))
        if live:
            (k1, c1) = max(live)
            if k1[0] >= key(cache[cur])[0] - rng.random() * T:
                cur = c1
            if k1 > key(cache[best]):
                best = c1
        print(f"round {rd}: compiles {ncomp} failed {nfail} cur {key(cache[cur])[0]} best {key(cache[best])[0]}", flush=True)
        if hashlib.md5(open(bpath).read().encode()).hexdigest() != h0:
            print(f"WARNING: {bpath} changed on disk during the run (someone else editing?); results are against the old text")
            h0 = hashlib.md5(open(bpath).read().encode()).hexdigest()
    bv_, bs = cache[best], build(base, tg, best)
    open(os.path.join(out, "best.cpp"), "w").write(bs)
    h = lambda xs: " ".join(f"{SM.ADDR + x:#x}" for x in sorted(xs)[:12]) + (" ..." if len(xs) > 12 else "")
    print(f"BEST exact {len(bv_[0])} (base {len(bv[0])}) size {bv_[1]} (orig {len(SM.ORIG)}) -> {out}/best.cpp")
    print("  state: " + (", ".join(f"{n}={k}" for n, k in zip(names, best) if k) or "(base)"))
    print(f"  gained: {h(bv_[0] - bv[0])}\n  lost:   {h(bv[0] - bv_[0])}")
    pct = 100 * nfail / max(ncomp, 1)
    print(f"compiles {ncomp}, failed {nfail} ({pct:.0f}%)")
    if pct > 5:
        print("WARNING: over 5% of compiles failed; broken toggles are wasting the search (first errors: "
              + "; ".join(sorted(set(errs.values()))[:3]) + ")")
    if hashlib.md5(open(bpath).read().encode()).hexdigest() != h0:
        print(f"WARNING: {bpath} changed on disk during the run")


if __name__ == "__main__":
    main()
