"""Write byte-identical copies of matched functions (build/dupes.tsv, from tools/dupes.py) whose source
is a template or a pattern we can instantiate per address. One generator per representative.

Usage: python3 -I tools/lowhang/copies.py <rep>|G [--dry]     e.g. 0x441960
  G: scalar deleting dtors (vtable slot 0) of classes whose ctor or dtor the unit file already defines
Skips files another owner claimed and files modified in the last --fresh minutes (default 60).
"""
import collections, csv, os, re, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
os.environ.setdefault("HARVEST_ME", "copies")
import lowhang
import match
DATA = open(match.EXE, "rb").read()
SIZE = {int(a, 16): int(n) for a, n, _ in (l.split("\t") for l in open("build/functions.tsv"))}


def pool_flush(a):
    t = f"PoolSlot_{a:x}"  # placeholder element type: the copies are unreferenced, nothing names the pool
    return {"addr": a, "includes": ["Pool.h"],
            "defn": f"// 0x{a:x} target: ?Flush@?$ObjectPool@U{t}@@@@QAEXXZ\n"
                    f"struct {t};\ntemplate void ObjectPool<{t}>::Flush();"}


def deleting_dtor(a, cls):
    # the scalar deleting dtor comes with the class's vtable, which this file already emits
    return {"addr": a, "defn": f"// 0x{a:x} target: ??_G{cls}@@UAEPAXI@Z"}


GEN = {0x441960: pool_flush, "G": deleting_dtor}


def main():
    rep = sys.argv[1] if sys.argv[1] == "G" else int(sys.argv[1], 16)
    dry = "--dry" in sys.argv
    fresh = 60
    if "--fresh" in sys.argv:
        fresh = int(sys.argv[sys.argv.index("--fresh") + 1])
    gen = GEN[rep]
    rows = lowhang.units()
    todo = collections.defaultdict(list)
    R = list(csv.DictReader(open("build/dupes.tsv"), delimiter="\t"))
    if rep != "G":  # the group's listed twin may be another matched member: select by group
        groups = {r["group"] for r in R if r["rep"] and int(r["rep"], 16) == rep}
        if not groups:  # rep itself matched and is no longer anyone's twin: find its group by bytes
            import match
            groups = {r["group"] for r in R if r["rep"] and match.exe_bytes(DATA, int(r["rep"], 16), 8) == match.exe_bytes(DATA, rep, 8)
                      and int(r["size"]) == SIZE[rep]}
    for r in R:
        a = int(r["addr"], 16)
        if r["status"] != "n":
            continue
        if rep == "G" and r["class"] and "::" not in r["class"]:
            path, row = lowhang.rowfile(a, rows=rows)
            if os.path.exists(path) and re.search(rf"\b{r['class']}::~?{r['class']}\s*\(", open(path).read()):
                todo[(path, row)].append(gen(a, r["class"]))
        elif rep != "G" and r["group"] in groups:
            path, row = lowhang.rowfile(a, rows=rows)
            todo[(path, row)].append(gen(a))
    total = collections.Counter()
    for (path, row), items in sorted(todo.items()):
        if lowhang.claimed_by_other(path):
            print(f"skip {path}: claimed"); total["claimed"] += len(items); continue
        if os.path.exists(path) and time.time() - os.path.getmtime(path) < fresh * 60:
            print(f"skip {path}: modified in the last {fresh} min"); total["fresh"] += len(items); continue
        res = lowhang.verify_and_merge(path, row, items, write=not dry, what="byte-identical copies")
        for a, v in sorted(res.items()):
            total["MATCH" if v == "MATCH" else "other"] += 1
            if v != "MATCH":
                print(f"  {a:#x} {v}")
        print(f"{path}: {sum(v == 'MATCH' for v in res.values())}/{len(items)}")
    print(dict(total))


if __name__ == "__main__":
    main()
