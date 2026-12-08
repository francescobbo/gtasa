#!/usr/bin/env python3
"""gta-reversed's file for every function address, and how each unit_<addr> file splits by it.

  tools/grmap.py                 write build/grmap/addr2file.tsv (addr, gta-reversed file, hook name) and
                                 build/grmap/units.tsv (one block per unit_* file: address, our function, their file)
  tools/grmap.py UNIT            print one unit (unit_4e20f2 or the path): its functions grouped by their file, in
                                 address order, runs of one file marked

gta-reversed (../gta-reversed, override: GTA_REVERSED) lists every hooked function with its address:
`RH_ScopedInstall(Name, 0x4B2380)`, `RH_ScopedVMTInstall`, `...GlobalInstall`, `...OverloadedInstall(Name, "tag", 0x..)`,
`...ConstructorInstall(0x..)`. Its source file is one class / subsystem, which is usually (not always) one original
object file. WARNING: its addresses are those of another game version (checked 2026-12-08: the hooked name equals
our function's name at the same address in 12 of 594 cases), so a file here is NOT evidence for our exe; at most a
naming hint when the functions' own class names agree. Use it as a hint for the split of a unit, then check the address ranges: runs of one file that are
contiguous in the exe are strong candidates, a file scattered across the unit is not one object.
"""
import collections, glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GR = os.environ.get("GTA_REVERSED", os.path.join(os.path.dirname(ROOT), "gta-reversed"))
HOOK = re.compile(r"RH_Scoped\w*Install\(([^;]*?)(0x[0-9A-Fa-f]{6})")

def addr2file():
    m = {}
    base = os.path.join(GR, "source")
    for f in sorted(glob.glob(base + "/**/*.cpp", recursive=True)):
        rel = os.path.relpath(f, base)
        for line in open(f, encoding="utf-8", errors="replace"):
            for h in HOOK.finditer(line):
                a = int(h.group(2), 16)
                name = re.split(r"[,(]", h.group(1).strip())[0].strip() or "?"
                m.setdefault(a, (rel, name))
    return m

ANNOT = re.compile(r"^\s*// (0x[0-9a-f]+)\b", re.M)

def unit_funcs(path):
    """-> [(address, first source line number)] annotated in the file, in file order."""
    out = []
    for i, l in enumerate(open(path, encoding="latin-1")):
        m = re.match(r"\s*// (0x[0-9a-f]{6})\b", l)
        if m:
            out.append((int(m.group(1), 16), i + 1))
    return out

def units():
    r = []
    for d in ("src", "include"):
        for root, _, fs in os.walk(os.path.join(ROOT, d)):
            for f in fs:
                if re.match(r"unit_[0-9a-f]+\.(cpp|h)$", f):
                    r.append(os.path.join(root, f))
    return sorted(r, key=lambda p: os.path.basename(p))

def report(path, a2f):
    fs = unit_funcs(path)
    lines = []
    for a, ln in sorted(fs):
        rel, name = a2f.get(a, ("-", ""))
        lines.append((a, ln, rel, name))
    return lines

def main():
    a2f = addr2file()
    os.makedirs(os.path.join(ROOT, "build", "grmap"), exist_ok=True)
    with open(os.path.join(ROOT, "build", "grmap", "addr2file.tsv"), "w") as o:
        for a, (rel, n) in sorted(a2f.items()):
            o.write("%06x\t%s\t%s\n" % (a, rel, n))
    args = sys.argv[1:]
    if args:
        p = args[0] if os.path.exists(args[0]) else next(u for u in units() if os.path.basename(u).startswith(os.path.basename(args[0]).replace(".cpp", "")))
        rows = report(p, a2f)
        prev = None
        for a, ln, rel, n in rows:
            if rel != prev:
                print("== %s" % rel); prev = rel
            print("  %06x  line %-5d %s" % (a, ln, n))
        return
    with open(os.path.join(ROOT, "build", "grmap", "units.tsv"), "w") as o:
        for p in units():
            if not p.endswith(".cpp"):
                continue
            rows = report(p, a2f)
            runs = []
            for a, ln, rel, n in rows:
                if not runs or runs[-1][0] != rel:
                    runs.append([rel, a, a, 1])
                else:
                    runs[-1][2] = a; runs[-1][3] += 1
            o.write("## %s  (%d functions, %d runs)\n" % (os.path.relpath(p, ROOT), len(rows), len(runs)))
            for rel, lo, hi, c in runs:
                o.write("%06x-%06x\t%d\t%s\n" % (lo, hi, c, rel))
    print("wrote build/grmap/addr2file.tsv (%d addresses) and units.tsv" % len(a2f))
main()
