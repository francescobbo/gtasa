#!/usr/bin/env python3
"""Write source variants of a unit from a small spec, for score.py / shape.py / c2.py slotscore --try lists.

Usage: variants.py BASE OUTDIR SPEC.py      clears OUTDIR, writes OUTDIR/<name>.cpp per variant, prints the paths

SPEC.py defines OLD (a string, or a list of strings) and V = {name: new} (new: a string, or a list matching OLD).
Each OLD string must occur exactly once in BASE; every variant replaces each OLD with its new text. Example:

    OLD = "    if ((m_physicalFlags & 0xc) == 0xc) {\\n"
    V = {"two": "    if ((m_physicalFlags & 4) && (m_physicalFlags & 8)) {\\n",
         "bits": "    if (((m_physicalFlags >> 2) & 1) && ((m_physicalFlags >> 3) & 1)) {\\n"}

Keep OUTDIR in your scratch directory; the variants keep BASE's #include paths working only if they are absolute
or resolved by /I (match.py compiles with /I include).
"""
import os, sys


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    base, out, spec = sys.argv[1:]
    ns = {}
    exec(open(spec).read(), ns)
    src = open(base).read()
    olds = ns["OLD"] if isinstance(ns["OLD"], list) else [ns["OLD"]]
    for o in olds:
        if src.count(o) != 1:
            sys.exit(f"OLD occurs {src.count(o)} times in {base}: {o[:80]!r}")
    os.makedirs(out, exist_ok=True)
    for f in os.listdir(out):
        if f.endswith(".cpp"):
            os.remove(os.path.join(out, f))
    for name, new in ns["V"].items():
        news = new if isinstance(new, list) else [new]
        if len(news) != len(olds):
            sys.exit(f"{name}: {len(news)} replacements for {len(olds)} OLD strings")
        s = src
        for o, n in zip(olds, news):
            s = s.replace(o, n)
        p = os.path.join(out, name + ".cpp")
        open(p, "w").write(s)
        print(p)


if __name__ == "__main__":
    main()
