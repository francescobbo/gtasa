#!/usr/bin/env python3
"""Apply tools/functions_fixes.txt to build/functions.tsv (Ghidra's function list): false function starts.

Usage: python3 -I tools/fixfunctions.py     (after ExportFunctions.java; safe to run again)
"""
import os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TSV = os.path.join(ROOT, "build", "functions.tsv")
rows = [l.rstrip("\n").split("\t") for l in open(TSV)]
by = {int(r[0], 16): r for r in rows}
done = 0
for l in open(os.path.join(ROOT, "tools", "functions_fixes.txt")):
    p = l.split("#")[0].split()
    if not p:
        continue
    assert p[0] == "merge" and len(p) == 3, l
    fn, tail = int(p[1], 16), int(p[2], 16)
    if tail not in by:
        continue  # already applied
    assert fn in by, f"{fn:#x} is not in the list"
    assert fn + int(by[fn][1]) == tail, f"{fn:#x} + its size is not {tail:#x}: check the fix"
    by[fn][1] = str(int(by[fn][1]) + int(by[tail][1]))
    rows.remove(by.pop(tail))
    done += 1
with open(TSV, "w") as f:
    f.writelines("\t".join(r) + "\n" for r in rows)
print(f"{done} fix(es) applied, {len(rows)} functions")
