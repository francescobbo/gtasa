#!/usr/bin/env python3
"""Which class already owns this? Run before writing a class, so you extend it instead of copying it.

  tools/findclass.py 0x5fb9a0 ...     classes declaring a method there, RTTI classes whose vtable,
                                      ctor or slots it is, classes that are the type of a global there
  tools/findclass.py CPed ...         where a class is defined (should be one header)
"""
import os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layouts  # noqa: E402
from rename import ROOT, files  # noqa: E402


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    defs, bodies = layouts.definitions(), layouts.class_bodies()
    rtti = [l.split("\t") for l in open(os.path.join(ROOT, "build", "classes.tsv")).read().split("\n")[1:] if l]
    gdecl = re.compile(r"^\s*(?:extern\s+)?(?:class\s+|struct\s+)?(\w+)\s*(\*?)\s*\w+\s*(\[[^\]]*\])?\s*;\s*//\s*0x([0-9a-f]{6,8})\b")
    for q in sys.argv[1:]:
        if not q.startswith("0x"):
            ps = sorted(os.path.relpath(p, ROOT) for p in defs.get(q, ()))
            print(f"{q}: {'defined in ' + ', '.join(ps) if ps else 'not defined anywhere'}"
                  + ("  <- more than one place" if len(ps) > 1 else ""))
            continue
        a = int(q, 16)
        hits = []
        for (name, p), addrs in bodies.items():
            if a in addrs:
                hits.append(f"method of {name} ({os.path.relpath(p, ROOT)})")
        for f in rtti:
            if len(f) < 6:
                continue
            if int(f[1], 16) == a:
                hits.append(f"vtable of {f[0]} (RTTI)")
            if a in {int(x, 16) for x in f[4].split(",") if x}:
                hits.append(f"ctor of {f[0]} (RTTI)")
            slots = [x for x in f[5].split(",") if x]
            for i, x in enumerate(slots):
                if int(x.lstrip("*"), 16) == a and not x.startswith("*"):
                    hits.append(f"slot {i} of {f[0]} (RTTI vtable)")
        for p in files(["src", "include"], (".cpp", ".h")):
            for l in open(p, encoding="latin-1"):
                if (m := gdecl.match(l)) and int(m.group(4), 16) == a and m.group(1) in defs:
                    hits.append(f"global of type {m.group(1)}{m.group(2)} ({os.path.relpath(p, ROOT)})")
        print(f"{q}: " + ("\n  ".join([""] + sorted(set(hits))) if hits else "no class owns it yet"))


if __name__ == "__main__":
    main()
