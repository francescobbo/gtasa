#!/usr/bin/env python3
"""Give a family of unit-local copies its shared class: include/<Name>.h with an empty class of the
largest copy's size, which tools/mergefast.py then fills from the copies.

A family is the local classes sharing one real name stem (CAnimBlock_4dd, CAnimBlock_6b3 -> CAnimBlock),
at least two of them, with no class of that name in include/ yet. Placeholder stems (CUnk, CClass,
CStruct, ...) are not families: their copies are unrelated by name.

  tools/promote.py [-n] [STEM...]     -n: list what would be created
"""
import collections, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layouts  # noqa: E402
from rename import ROOT  # noqa: E402


def families():
    defs = layouts.definitions()
    shared = {n for n, ps in defs.items() if any("/include/" in p for p in ps)}
    fam = collections.defaultdict(list)
    for n, ps in defs.items():
        if any("/src/" in p for p in ps) and n not in shared:
            st = layouts.stem(n)
            if st != n and st not in layouts.PLACEHOLDER_STEMS and re.match(r"^C[A-Z][A-Za-z0-9]{2,}$", st):
                fam[st].append(n)
    return {st: ns for st, ns in fam.items() if len(ns) >= 2 and st not in shared}


def sizes(names):
    out = {}
    for p in set().union(*(layouts.definitions()[n] for n in names)):
        text = open(p, encoding="latin-1").read()
        for n in names:
            m = re.search(r"sizeof\(%s\)\s*==\s*(0x[0-9a-f]+|\d+)" % re.escape(n), text)
            if m:
                out[n] = int(m.group(1), 0)
    return out


def main():
    args = [a for a in sys.argv[1:] if a != "-n"]
    fams = families()
    todo = {st: fams[st] for st in (args or fams) if st in fams}
    for st, ns in sorted(todo.items(), key=lambda kv: -len(kv[1])):
        checked = sizes(ns)
        size = max(checked.values()) if checked else None
        path = os.path.join(ROOT, "include", st[1:] + ".h")
        if os.path.exists(path):
            print(f"{st}: {os.path.relpath(path, ROOT)} exists, skipped")
            continue
        print(f"{st}: {len(ns)} copies ({', '.join(sorted(ns)[:5])}{' ...' if len(ns) > 5 else ''})"
              f"{f', size {size:#x} (size check of a copy)' if size else ''}")
        if "-n" in sys.argv:
            continue
        body = f"    char pad_0[{size:#x}];\n" if size else ""
        check = f"typedef char {st}_size_check[sizeof({st}) == {size:#x} ? 1 : -1];\n" if size else ""
        open(path, "w").write(
            "#pragma once\n"
            f"// {st}: shared class of the units' copies {', '.join(sorted(ns))} (tools/promote.py).\n"
            "// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name\n"
            "// is the stem the copies' authors chose (from behaviour); the size is "
            + ("a copy's size check.\n" if size else "open: fields are added as copies show them.\n")
            + f"class {st} {{\npublic:\n{body}}};\n{check}")


if __name__ == "__main__":
    main()
