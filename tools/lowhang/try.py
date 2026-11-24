"""Debug one leaf.py lift: print every variant's source and the ./match diff of the first that compiles.
usage: python3 -I tools/lowhang/try.py <addr> [variant-index]"""
import os, sys
sys.path.insert(0, "tools"); sys.path.insert(0, "tools/lowhang")
import leaf, match
from lowhang import done, rowfile, units
a = int(sys.argv[1], 16)
leaf.ANN = frozenset(done())
ins = leaf.match_body(a)
print("\n".join(f"  {x:x}: {t}" for x, t in ins))
r, vs = leaf.lift(a, ins, None)
path, row = rowfile(a, "", units())
pick = int(sys.argv[2]) if len(sys.argv) > 2 else None
for n, v in enumerate(vs):
    try: it = leaf.emit(a, r, v, f"CUnk_{row[0]:x}")
    except leaf.Unsupported as e: print(n, v, "unsupported", e); continue
    print(n, v, "\n" + it["defn"])
    if pick is None or pick == n:
        tmp = os.path.join(os.environ.get("HARVEST_SCRATCH", "/tmp"), "try.cpp")
        cls = it.get("cls")
        lines = list(dict.fromkeys(it.get("externs", [])))
        for c, ds in it.get("more", {}).items():
            if c != cls: lines += [f"class {c} {{ public:"] + ds + ["};"]
        if cls:
            fl = []
            pos = 0
            for off, (t, _) in sorted(it.get("fields", {}).items()):
                if off > pos: fl.append(f"    char pad_{pos:x}[0x{off - pos:x}];")
                if t.startswith("bits"):
                    from lowhang import bits_lines
                    fl += bits_lines(off, t); pos = off + int(t[4]); continue
                fl.append(f"    {t} field_{off:x};"); pos = off + (1 if "char" in t else 2 if "short" in t else 4)
            lines += [f"class {cls} {{ public:"] + ([it["decl"]] if it.get("decl") else []) + it.get("more", {}).get(cls, []) + fl + ["};"]
        open(tmp, "w").write("\n".join(lines) + "\n" + it["defn"] + "\n")
        m = match.ANNOT.match(it["defn"].split("\n")[0])
        ok, line = match.compare(a, tmp, None, match.mangled_prefix(it["defn"].split("\n")[1]), match.DEFAULT_FLAGS, open(match.EXE, "rb").read(), True)
        print(line)
        if pick is None: break
