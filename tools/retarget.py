#!/usr/bin/env python3
"""Fix `// 0x<addr> target: <mangled>` annotations after a prototype change.

When a parameter gets its class type, the function's mangled name changes and the annotation above it names a
symbol the unit no longer has. This tool compiles each unit that has such an annotation and, where the named
symbol is missing, takes the unit's one symbol with the same `?Name@Class@@` head that no other annotation
names. `./match` then decides as usual.

    tools/retarget.py [files...]            report
    tools/retarget.py --apply [files...]    rewrite the annotations
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import match as M  # noqa: E402

ANN = re.compile(r"//\s*0x([0-9a-f]{6,8})\s+target:\s*(\S+)")


def head(name):
    """`?Func@Class@@QAE...` -> `?Func@Class@@` (the qualified name, without the signature)."""
    i = name.find("@@")
    return name[:i + 2] if i > 0 else name


def main():
    a = sys.argv[1:]
    files = [os.path.abspath(x) for x in a if x.endswith(".cpp")]
    if not files:
        for d, _, fs in os.walk(os.path.join(ROOT, "src")):
            files += [os.path.join(d, f) for f in fs if f.endswith(".cpp")]
    fixed = left = 0
    for path in sorted(files):
        text = open(path, encoding="latin-1").read()
        anns = ANN.findall(text)
        if not anns:
            continue
        parsed, _ = M.compile_unit(path, M.DEFAULT_FLAGS)
        if parsed is None:
            print(f"{os.path.relpath(path, ROOT)}: does not compile")
            continue
        names = {s["name"] for s in parsed[1] if s["func"] and s["sec"] > 0}
        named = {t for _, t in anns}
        new_text = text
        for addr, target in anns:
            if target in names:
                continue
            cands = sorted(n for n in names if head(n) == head(target) and n not in named)
            if len(cands) == 1:
                fixed += 1
                new_text = new_text.replace(f"target: {target}", f"target: {cands[0]}")
                named.add(cands[0])
                if "-v" in a:
                    print(f"0x{addr}: {target} -> {cands[0]}")
            else:
                left += 1
                print(f"{os.path.relpath(path, ROOT)}: 0x{addr} {target}: {len(cands)} candidates")
        if new_text != text and "--apply" in a:
            open(path, "w", encoding="latin-1").write(new_text)
    print(f"{fixed} annotation(s) {'fixed' if '--apply' in a else 'can be fixed'}, {left} left")


if __name__ == "__main__":
    main()
