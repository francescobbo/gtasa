#!/usr/bin/env python3
"""Evidence for what a placeholder class (sizeof 1, code reads real fields through `this`) really is.

    python3 -I tools/classguess.py CDraft_70ad60::Func_712740 | CDraft_70ad60 ...  one report per method
    python3 -I tools/classguess.py --top N                                  the N biggest (class, method) groups

For each placeholder it prints:
  sites     how many beyond-size sites (build/fieldify/sites.tsv) and how many distinct (offset, size) pairs
  methods   the addresses annotated in the placeholder's body and the units.txt row each falls in
  vtable    classes.tsv classes whose ctors/vfuncs contain one of those addresses
  fit       every class visible in the unit that uses the placeholder, scored by the share of accesses
            (offsets x sites) that land exactly on one of its fields with the same size, and the share that
            lands inside its size at all. 100% fit + the unit/vtable evidence = a clear candidate.
It decides nothing: a fit is evidence, the header edit is a separate, reviewed step. Needs sites.tsv from a full
`fieldify.py` run (a run on one file overwrites it).
"""
import collections, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import fieldify as F  # noqa: E402


def load_sites():
    by = collections.defaultdict(list)
    for l in open(os.path.join(ROOT, "build", "fieldify", "sites.tsv")):
        f = l.rstrip("\n").split("\t")
        if len(f) >= 8 and f[1] == "beyond-size":
            by[(f[2], f[8] if len(f) > 8 else "")].append((f[0], int(f[3], 16), f[6], int(f[7])))
    return by


def units():
    rows = []
    for l in open(os.path.join(ROOT, "units.txt")):
        m = re.match(r"([0-9a-f]{8}) ([0-9a-f]{8})\s+\d+\s+(\S+)\s+(\S+)\s*(.*)", l)
        if m:
            rows.append((int(m[1], 16), int(m[2], 16), m[3], m[4], m[5][:90]))
    return rows


def class_methods(name):
    """addresses annotated in the placeholder's body (any header or src file defining it)."""
    pat = rf"^\s*(struct|class)\s+{re.escape(name)}\b[^;]*\{{"
    files = subprocess.run(["grep", "-rlE", pat, "include", "src"], cwd=ROOT, capture_output=True, text=True).stdout.split()
    addrs = set()
    for fn in files:
        lines = open(os.path.join(ROOT, fn), encoding="latin-1").read().split("\n")
        for i, l in enumerate(lines):
            if re.match(pat, l):
                depth = 0
                for j in range(i, len(lines)):
                    depth += lines[j].count("{") - lines[j].count("}")
                    addrs.update(int(a, 16) for a in re.findall(r"//\s*0x([0-9a-f]{6})\b", lines[j]))
                    if depth == 0:
                        break
    return sorted(addrs)


def vtable_classes(addrs):
    hits = collections.defaultdict(list)
    for l in list(open(os.path.join(ROOT, "build", "classes.tsv")))[1:]:
        f = l.rstrip("\n").split("\t")
        own = set((f[4] + "," + f[5]).replace("*", "").split(","))
        for a in addrs:
            if f"{a:x}" in own:
                hits[f[0]].append(a)
    return hits


def kind(t):
    return "f" if t in ("float", "double") else "p" if t.endswith("*") else "i"


def fit(unit_file, sites, cands=None):
    """-> [(score, inside, class, size)] over every class defined in the unit's translation unit."""
    F.init()
    ci = F.ci
    gates = F.gate_flags()
    args = [a for a in F.layout_flags(gates) if a != "-fsyntax-only"] + F.RESOURCE_ARGS
    tu = ci.Index.create().parse(unit_file, args=args)
    out = []
    seen = set()
    for c in tu.cursor.walk_preorder():
        if c.kind not in (ci.CursorKind.CLASS_DECL, ci.CursorKind.STRUCT_DECL) or not c.is_definition():
            continue
        if c.spelling in seen or (cands and c.spelling not in cands):
            continue
        seen.add(c.spelling)
        rt = c.type
        size = rt.get_size()
        if size <= 1:
            continue
        exact = inside = typed = 0
        for _, k, t, s in sites:
            if k + s <= size:
                inside += 1
                steps, how = F.resolve(rt, k, s)
                if steps is not None:
                    exact += 1
                    ft = how.kind if hasattr(how, "kind") else None
                    fk = "f" if ft in (ci.TypeKind.FLOAT, ci.TypeKind.DOUBLE) else "p" if ft == ci.TypeKind.POINTER else "i"
                    if (fk == "f") == (kind(t) == "f"):
                        typed += 1
        out.append((typed / len(sites), exact / len(sites), inside / len(sites), c.spelling, size))
    return sorted(out, reverse=True)


def report(key, by, urows):
    name, func = key
    sites = by.get(key)
    if not sites:
        print(f"{key}: no beyond-size sites")
        return
    pairs = {(k, s) for _, k, _, s in sites}
    print(f"== {func or name}: {len(sites)} sites, {len(pairs)} distinct (offset,size); max offset {max(k for _, k, _, s in sites):#x}")
    m = re.search(r"_([0-9a-f]{6})$", func)
    addrs = [int(m[1], 16)] if m else class_methods(name)
    where = collections.Counter()
    for a in addrs:
        for lo, hi, kind, f, note in urows:
            if lo <= a < hi:
                where[(f, note)] += 1
    for (f, note), n in where.most_common(3):
        print(f"  methods in unit {f} ({n} of {len(addrs)}): {note}")
    vt = vtable_classes(addrs)
    for cls, a in sorted(vt.items(), key=lambda kv: -len(kv[1]))[:3]:
        print(f"  vtable: {cls} lists {len(a)} of the method addresses ({', '.join(hex(x) for x in a[:4])})")
    byfile = collections.Counter(s[0].rsplit(":", 1)[0] for s in sites)
    ufile = os.path.join(ROOT, byfile.most_common(1)[0][0])
    print(f"  fit in {os.path.relpath(ufile, ROOT)}:")
    for ty, sc, ins, cls, size in fit(ufile, sites)[:6]:
        print(f"    {ty * 100:5.1f}% type-fit  {sc * 100:5.1f}% exact  {ins * 100:5.1f}% inside   {cls} (size {size:#x})")


def main():
    argv = sys.argv[1:]
    by = load_sites()
    urows = units()
    if argv[:1] == ["--top"]:
        names = [c for c, _ in sorted(by.items(), key=lambda kv: -len(kv[1]))[:int(argv[1])]]
    else:  # CLASS::method pairs, or a class name for all its methods
        names = [k for k in by if any(k[1] == a or k[0] == a for a in argv)]
    for n in names:
        report(n, by, urows)


if __name__ == "__main__":
    main()
