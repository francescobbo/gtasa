#!/usr/bin/env python3
"""How many functions still need phase-0 work (docs/large-functions.md): calls that differ from the original.

  tools/phase0.py              run ./match and calldiff, print the summary, write build/phase0.tsv
  tools/phase0.py --no-run     reuse build/phase0_match.txt and build/calldiff.tsv from the last run
  tools/phase0.py --list N     also list the N worst non-MATCH functions with call differences (lowest % first)
  tools/phase0.py --dir        also a table per source folder

Classes of every annotated function:
  MATCH            done
  calls differ     not MATCH and calldiff reports MISSING / EXTRA / COUNT / UNRESOLVED: phase 0 (behaviour) not done
  calls equal      not MATCH, same call targets and counts as the original: phase 1 onwards (shape, frame, ...)
  not compiled     `compile failed`
Counts are of functions; `calls equal` is only the call part of phase 0 (constants, relocations, interval sizes are not checked).
"""
import collections, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = os.path.join(ROOT, "build")
MT = os.path.join(B, "phase0_match.txt")
args = sys.argv[1:]
if "--no-run" not in args:
    with open(MT, "w") as o:
        subprocess.run([os.path.join(ROOT, "match")], stdout=o, stderr=subprocess.STDOUT, cwd=ROOT)
    subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "calldiff.py")], stdout=subprocess.DEVNULL, cwd=ROOT)
status = {}  # addr -> (pct or 100 for MATCH or None for compile failed, name)
for l in open(MT, encoding="latin-1"):
    m = re.match(r"(0x[0-9a-f]+)\s+(MATCH|PREFIX|LITERAL|compile failed|[\d.]+%)\s*(\S*)", l)
    if m:
        a, st, name = m.groups()
        pct = 100.0 if st == "MATCH" else (None if st.startswith("compile") else (100.0 if st in ("PREFIX", "LITERAL") and False else (float(st[:-1]) if st.endswith("%") else 0.0)))
        status[int(a, 16)] = (st, pct, name)
calls = collections.defaultdict(collections.Counter)
src = {}
for l in list(open(os.path.join(B, "calldiff.tsv")))[1:]:
    f = l.rstrip("\n").split("\t")
    a = int(f[0], 16); calls[a][f[4]] += 1; src[a] = f[2]
rows = []
cls = collections.Counter()
for a, (st, pct, name) in sorted(status.items()):
    if st == "MATCH": c = "MATCH"
    elif st.startswith("compile"): c = "not compiled"
    elif a in calls: c = "calls differ"
    else: c = "calls equal"
    cls[c] += 1
    rows.append((a, c, st, name, src.get(a, ""), dict(calls.get(a, {}))))
tot = sum(cls.values())
with open(os.path.join(B, "phase0.tsv"), "w") as o:
    o.write("addr\tclass\tstatus\tname\tsource\tcall_diffs\n")
    for a, c, st, name, s, d in rows:
        o.write("%#x\t%s\t%s\t%s\t%s\t%s\n" % (a, c, st, name, s, d))
print("annotated functions: %d" % tot)
for c in ("MATCH", "calls equal", "calls differ", "not compiled"):
    print("  %-13s %5d  %5.1f%%" % (c, cls[c], 100.0 * cls[c] / tot))
nm = tot - cls["MATCH"]
print("need work (not MATCH): %d; of those phase 0 (calls differ) %d = %.1f%%" % (nm, cls["calls differ"], 100.0 * cls["calls differ"] / max(nm, 1)))
buckets = collections.Counter()
for a, c, st, name, s, d in rows:
    if c == "calls differ":
        p = status[a][1] or 0
        buckets[min(int(p // 25) * 25, 75)] += 1
print("calls differ by byte-similarity: " + ", ".join("%d-%d%%: %d" % (k, k + 25, buckets[k]) for k in sorted(buckets)))
if "--dir" in args:
    byd = collections.defaultdict(collections.Counter)
    for a, c, st, name, s, d in rows:
        byd[os.path.dirname(s.replace("src/", "", 1)) or "(?)"][c] += 1
    print("\n%-28s %6s %6s %6s %6s" % ("folder (calls-differ source)", "MATCH", "equal", "differ", "nocomp"))
    for k, v in sorted(byd.items(), key=lambda kv: -kv[1]["calls differ"]):
        print("%-28s %6d %6d %6d %6d" % (k, v["MATCH"], v["calls equal"], v["calls differ"], v["not compiled"]))
if "--list" in args:
    n = int(args[args.index("--list") + 1])
    bad = sorted([r for r in rows if r[1] == "calls differ"], key=lambda r: -(status[r[0]][1] or 0))
    print("\nclosest to MATCH with call differences:")
    for a, c, st, name, s, d in bad[:n]:
        print("  %#x %6s %s %s" % (a, st, name, d))

# ---- triage for a call-matching campaign -------------------------------------------------------------------
if "--triage" in args:
    cov = {}
    p = os.path.join(B, "trace", "coverage.tsv")
    if os.path.exists(p):
        for l in list(open(p))[1:]:
            f = l.rstrip("\n").split("\t")
            try: cov[int(f[0], 16)] = f
            except ValueError: pass
    out = os.path.join(B, "phase0_triage.tsv")
    cnt = collections.Counter()
    with open(out, "w") as o:
        o.write("addr\tbucket\truns_in_original\tpct\tname\tsource\tdiffs\n")
        for a, c, st, name, s, d in rows:
            if c != "calls differ": continue
            ks = set(d)
            if "EXTRA" in ks and "MISSING" in ks: b = "wrong-callee"      # ours calls X where the original calls Y: behaviour risk
            elif "MISSING" in ks and "EXTRA" not in ks and "COUNT" not in ks: b = "lost-call"  # ours inlines it or never calls it
            elif ks == {"EXTRA"}: b = "extra-call"
            elif ks == {"COUNT"}: b = "count"
            elif ks == {"UNRESOLVED"}: b = "unresolved"
            else: b = "mixed"
            hit = "yes" if a in cov else "no"
            cnt[b, hit] += 1
            o.write("%#x\t%s\t%s\t%s\t%s\t%s\t%s\n" % (a, b, hit, status[a][1], name, s, d))
    print("\ntriage (call-differing functions; runs = executed in the original's trace up to FIRST_FRAME and beyond, per build/trace/coverage.tsv)")
    for (b, h), n in sorted(cnt.items()): print("  %-13s runs=%-3s %5d" % (b, h, n))
    print("written build/phase0_triage.tsv")
