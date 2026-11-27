#!/usr/bin/env python3
"""Which shared class is each unit-local class a copy of? By evidence, not by name.

For every class written in src/, the shared classes (include/) that declare the same method addresses
(declared or defined in its body, or defined out of line as `Local::f` under a `// 0x..` annotation).
A local class whose addresses point at one shared class (and not at another) gets it as its target,
whatever it is called: CUnk_5faa00, which defines CPed's methods, is a CPed. RTTI vtable slots are
skipped (a hierarchy shares them). Ties or several candidates are reported, not chosen.

  tools/targets.py       -> build/layouts/targets.tsv: local <tab> target <tab> shared addresses <tab> files
"""
import collections, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layouts  # noqa: E402
from rename import ROOT, files  # noqa: E402

OUT = os.path.join(ROOT, "build", "layouts", "targets.tsv")


def local_addresses(defs):
    """local class -> {addr}: methods in its bodies plus its out-of-line definitions."""
    out = collections.defaultdict(set)
    for (name, p), addrs in layouts.class_bodies().items():
        if "/src/" in p:
            out[name] |= addrs
    ann = re.compile(r"^\s*//\s*0x([0-9a-f]{6,8})\s*$")
    for p in files(["src"], (".cpp",)):
        lines = open(p, encoding="latin-1").read().split("\n")
        for i, l in enumerate(lines[:-1]):
            if (m := ann.match(l)) and (d := re.search(r"\b(\w+)::[~\w]+\s*\(", lines[i + 1])) and d.group(1) in defs:
                out[d.group(1)].add(int(m.group(1), 16))
    return out


def main():
    defs = layouts.definitions()
    shared = {n for n, ps in defs.items() if any("/include/" in p for p in ps)}
    virtual = set()
    for l in open(os.path.join(ROOT, "build", "classes.tsv")).read().split("\n")[1:]:
        f = l.split("\t")
        if len(f) >= 6:
            virtual |= {int(a.lstrip("*"), 16) for a in f[5].split(",") if a.strip("*")}
    owner = collections.defaultdict(set)  # addr -> shared classes declaring it
    for (name, p), addrs in layouts.class_bodies().items():
        if "/include/" in p:
            for a in addrs - virtual:
                owner[a].add(name)
    rows, ties = [], 0
    for local, addrs in sorted(local_addresses(defs).items()):
        if local in shared:
            continue
        votes = collections.Counter()
        for a in addrs - virtual:
            if len(owner.get(a, ())) == 1:
                votes[next(iter(owner[a]))] += 1
        if not votes:
            continue
        (best, n), *rest = votes.most_common()
        if rest and rest[0][1] == n:
            ties += 1
            continue
        where = sorted(os.path.relpath(p, ROOT) for p in defs[local] if "/src/" in p)
        rows.append((local, best, n, ",".join(where)))
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w") as f:
        for r in rows:
            f.write("\t".join(map(str, r)) + "\n")
    multi = sum(1 for r in rows if "," in r[3])
    print(f"{len(rows)} local classes with a target by method addresses ({multi} defined in several files), "
          f"{ties} ties left out -> {os.path.relpath(OUT, ROOT)}")


if __name__ == "__main__":
    main()
