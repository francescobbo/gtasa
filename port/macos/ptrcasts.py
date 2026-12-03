#!/usr/bin/env python3
"""List (and with --fix rewrite) pointer -> 32-bit integer casts that truncate on 64-bit.

clang (arm64 port flags + -Wpointer-to-int-cast -Wvoid-pointer-to-int-cast) reports each cast; the cast's type
is rewritten to the pointer-sized type of the same signedness, which is the same type for 32-bit MSVC:
  int / signed / long / LONG / INT  -> intptr_t        unsigned / unsigned int / unsigned long / DWORD / UINT /
                                                         ULONG / uint32_t -> uintptr_t
Casts to narrower types (char, short) and casts the tool can't read are listed, not changed.
Usage: python3 -I port/macos/ptrcasts.py [--fix] [FILE...]   (report: build/macos/ptrcasts.tsv)
"""
import os, re, subprocess, sys, collections
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import check

SIGNED = {"int", "signed", "signed int", "long", "signed long", "long int", "LONG", "INT", "int32_t"}
UNSIGNED = {"unsigned", "unsigned int", "unsigned long", "unsigned long int", "DWORD", "UINT", "ULONG", "uint32_t",
            "size_t"}
CAST = re.compile(r"\(\s*((?:const\s+)?(?:signed|unsigned)?\s*(?:long\s+int|long|int|short|char)?|[A-Za-z_][A-Za-z_0-9]*)\s*\)")
RCAST = re.compile(r"reinterpret_cast<\s*((?:signed|unsigned)?\s*(?:long|int)?|[A-Za-z_][A-Za-z_0-9]*)\s*>")
DIAG = re.compile(r"^(.*?):(\d+):(\d+): warning: cast to smaller integer type")


def diags(f):
    fl = [x for x in check.flags() if x != "-Wno-everything"]
    fl += ["-Wno-everything", "-Wpointer-to-int-cast", "-Wvoid-pointer-to-int-cast"]
    r = subprocess.run(fl + [f], capture_output=True, text=True)
    out = []
    for l in r.stderr.splitlines():
        m = DIAG.match(l)
        if m:
            out.append((os.path.realpath(m.group(1)), int(m.group(2)), int(m.group(3))))
    return out


def main():
    fix = "--fix" in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith("-")] or check.sources()
    sites = set()
    for ds in ThreadPoolExecutor(os.cpu_count()).map(diags, files):
        sites.update(ds)
    sites = {s for s in sites if s[0].startswith(ROOT + "/src/") or s[0].startswith(ROOT + "/include/")}
    byfile = collections.defaultdict(list)
    for f, l, c in sites:
        byfile[f].append((l, c))
    report, changed, kept = [], 0, collections.Counter()
    for f, locs in sorted(byfile.items()):
        lines = open(f).read().split("\n")
        # right to left within a line so earlier columns stay valid
        for l, c in sorted(locs, key=lambda x: (x[0], -x[1])):
            line = lines[l - 1]
            m = CAST.match(line, c - 1)
            rc = RCAST.match(line, c - 1) if not m else None
            if rc:
                m = rc
            ty = re.sub(r"\s+", " ", m.group(1)).strip() if m else None
            new = "intptr_t" if ty in SIGNED else "uintptr_t" if ty in UNSIGNED else None
            rel = os.path.relpath(f, ROOT)
            if new is None:
                kept[ty or "?"] += 1
                report.append(f"{rel}:{l}:{c}\tkept\t{ty}\t{line.strip()[:120]}")
                continue
            report.append(f"{rel}:{l}:{c}\t{new}\t{ty}\t{line.strip()[:120]}")
            if fix:
                repl = f"reinterpret_cast<{new}>" if rc else f"({new})"
                lines[l - 1] = line[:m.start()] + repl + line[m.end():]
                changed += 1
        if fix:
            open(f, "w").write("\n".join(lines))
    os.makedirs(os.path.join(ROOT, "build", "macos"), exist_ok=True)
    open(os.path.join(ROOT, "build", "macos", "ptrcasts.tsv"), "w").write("\n".join(report) + "\n")
    print(f"{len(sites)} sites in {len(byfile)} files; {'rewritten' if fix else 'rewritable'}: "
          f"{changed if fix else len(sites) - sum(kept.values())}; kept: {dict(kept)}")


if __name__ == "__main__":
    main()
