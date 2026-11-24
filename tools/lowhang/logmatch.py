"""Append every annotated function of the given files that is not yet in build/lowhang/log.tsv.
usage: python3 -I tools/lowhang/logmatch.py src/a.cpp [src/b.cpp ...]
Non-matches are printed (remove them and log them in skipped.tsv by hand, with the best %)."""
import os, sys
sys.path.insert(0, "tools")
from match import annotations, compare, DEFAULT_FLAGS, EXE

LOG = "build/lowhang/log.tsv"
files = {os.path.abspath(f) for f in sys.argv[1:]}
logged = {l.split("\t")[0] for l in open(LOG).readlines()[1:]}
exe = open(EXE, "rb").read()
out = []
for a, src, target, prefix in sorted(annotations()):
    if os.path.abspath(src) not in files or f"{a:x}" in logged: continue
    ok, line = compare(a, src, target, prefix, DEFAULT_FLAGS, exe, False)
    parts = line.split()
    name, size = (parts[2], parts[3].rstrip("b")) if ok else (parts[2] if len(parts) > 3 else "?", parts[3].rstrip("b") if len(parts) > 3 else "?")
    if not ok: print(line)
    out.append(f"{a:x}\t{size}\t{os.path.relpath(src)}\t{name}\t{'MATCH' if ok else parts[1]}\n")
open(LOG, "a").writelines(out)
print(f"logged {len(out)}, {sum('MATCH' in l for l in out)} match")
