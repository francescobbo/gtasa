#!/usr/bin/env python3
"""Does the original really not inline a callee that ours inlines? (docs/large-functions.md phase 0)

For every MISSING call that calldiff marks `[unit]` (the original calls the function, our compiler inlines it from the same file):
mark the callee `__declspec(noinline)` in the source, recompile, and compare each caller's call differences and byte
similarity with the unmarked build. The source is always restored. Writes build/inlinetrial.tsv.

  inlinetrial.py [--only ADDR] [--limit N]
Verdict per (callee, caller): CALLS-FIXED (its MISSING line gone, nothing new) / FIXED+NEW / SAME / NOCOMPILE.
A callee whose callers are CALLS-FIXED is one the original did not inline here: a candidate for its own unit file
(a unit boundary), or, if it is a tiny static helper, evidence that it was never `inline` in the original source.
This is an experiment, never the fix: `__declspec(noinline)` stays out of src/.
"""
import csv, os, re, subprocess, sys, collections, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
args = sys.argv[1:]
only = args[args.index("--only") + 1].lower() if "--only" in args else None
limit = int(args[args.index("--limit") + 1]) if "--limit" in args else 10**9
def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT).stdout
def callstate(addr):
    o = run([sys.executable, "-I", "tools/calldiff.py", addr])
    ls = [re.match(r"\s+(MISSING|EXTRA|COUNT|UNRESOLVED)\s+(\S+)", l) for l in o.splitlines()]
    n = frozenset((m.group(1), m.group(2)) for m in ls if m)
    m = run(["./match", addr])
    pm = re.search(r"%s\s+(MATCH|[\d.]+%%|compile failed)" % re.escape(addr), m)
    pct = 100.0 if pm and pm.group(1) == "MATCH" else (float(pm.group(1)[:-1]) if pm and pm.group(1).endswith("%") else None)
    return n, pct
rows = [r for r in csv.DictReader(open("build/calldiff.tsv"), delimiter="\t") if r["kind"] == "MISSING" and "[unit]" in r["note"]]
by = collections.OrderedDict()
for r in rows:
    by.setdefault((r["src"], r["target"]), []).append(r["addr"])
out = open("build/inlinetrial.tsv", "w"); out.write("src\tcallee\tcaller\tverdict\tdiffs_before\tdiffs_after\tpct_before\tpct_after\tnote\n")
done = 0
for (src, tgt), callers in by.items():
    if only and tgt != only: continue
    if not set(callers) - {tgt}: continue  # a function calling itself
    if done >= limit: break
    callers = sorted(set(callers) - {tgt}); text = open(src).read(); L = text.split("\n")
    idx = [i for i, l in enumerate(L) if re.match(r"//\s*%s\b" % re.escape(tgt), l)]
    if len(idx) != 1:
        out.write(f"{src}\t{tgt}\t-\tNODEF\t\t\t\t\tannotation lines: {len(idx)}\n"); continue
    j = idx[0] + 1
    while j < len(L) and (not L[j].strip() or L[j].lstrip().startswith("//")): j += 1
    sig = L[j]
    if "noinline" in sig:
        out.write(f"{src}\t{tgt}\t-\tSKIP\t\t\t\t\talready noinline\n"); continue
    before = {c: callstate(c) for c in callers}
    pre = re.match(r"(\s*)((?:static\s+|inline\s+|__forceinline\s+)*)(.*)$", sig)
    L2 = list(L); L2[j] = pre.group(1) + pre.group(2).replace("__forceinline ", "").replace("inline ", "") + "__declspec(noinline) " + pre.group(3)
    open(src, "w").write("\n".join(L2))
    try:
        for c in callers:
            n0, p0 = before[c]; n1, p1 = callstate(c)
            gone = [k for k in n0 if k not in n1 and k[1] == tgt]
            nm = re.search(r"([~\w]+)\s*\(", sig); nm = nm.group(1) if nm else "\0"
            # our call to the marked callee itself shows as UNRESOLVED when calldiff cannot name it: that is the wanted call
            called = [k for k in n1 if k not in n0 and k[0] == "UNRESOLVED" and nm in k[1]]
            if called and not gone: gone = called
            new = [k for k in n1 if k not in n0 and k not in called]
            if p1 is None: v = "NOCOMPILE"
            elif gone and not new: v = "CALLS-FIXED"
            elif gone: v = "FIXED+NEW"   # the callee's MISSING is gone, other differences appeared
            else: v = "SAME"
            out.write(f"{src}\t{tgt}\t{c}\t{v}\t{len(n0)}\t{len(n1)}\t{p0}\t{p1}\t{sig.strip()[:70]} new={sorted(new)[:3]}\n"); out.flush()
    finally:
        open(src, "w").write(text)
    done += 1
print("done", done, "callees; build/inlinetrial.tsv")
