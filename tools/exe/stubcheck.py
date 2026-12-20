#!/usr/bin/env python3
"""Which stubs of the last build are referenced, and by whom.

Usage: python3 -I tools/exe/stubcheck.py [--all]
Reviewed holes are in tools/exe/stubcheck-baseline.txt (`0xADDR  # proof`); exit 1 on any other.
Reads build/exe/stub-refs.tsv (written by tools/exe/build.py): one row per reference to a stub.
Game code is 0x403d60-0x77d704: every function there should be ours, so a stub that something
references is a hole (exit 1). Library and CRT ranges and the EH funclet range are counted only:
their references come from the original's bytes in data.obj (RenderWare, unwind tables).
A stub with kind `none` is emitted but nothing references it (a static or inline function we
define without an exported symbol, a dead function): harmless, listed with --all.
`data` rows name the data.obj site (original address), `our-code` rows the name our objects use.
"""
import collections, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GAME = (0x403d60, 0x77d704)
REGIONS = [(0x401000, 0x403d60, "hasp"), GAME + ("game code",), (0x77d704, 0x883308, "library + CRT"),
           (0x883308, 0x89df32, "EH funclets, initializers"), (0x89f000, 0x89f451, "_rwcseg")]


def main():
    show_all = "--all" in sys.argv
    path = os.path.join(ROOT, "build", "exe", "stub-refs.tsv")
    if not os.path.exists(path):
        sys.exit("no build/exe/stub-refs.tsv: run tools/exe/build.py first")
    rows = [l.rstrip("\n").split("\t") for l in open(path) if not l.startswith("#")]
    count = collections.Counter()
    holes, loose = [], []
    for a, size, kind, who in rows:
        a = int(a, 16)
        region = next((n for lo, hi, n in REGIONS if lo <= a < hi), "other")
        count[(region, kind)] += 1
        if region == "game code":
            (loose if kind == "none" else holes).append((a, int(size), kind, who))
    for (region, kind), n in sorted(count.items()):
        print(f"{region:28} {kind:13} {n}")
    base = {}
    bp = os.path.join(ROOT, "tools", "exe", "stubcheck-baseline.txt")
    for l in open(bp) if os.path.exists(bp) else []:
        if l.strip() and not l.startswith("#"):
            base[int(l.split()[0], 16)] = l
    open_rows = [h for h in holes if h[0] not in base]
    for a, size, kind, who in open_rows:
        print(f"HOLE {a:#x} ({size} bytes) {kind} {who}")
    for a in sorted(set(base) - {h[0] for h in holes}):
        print(f"stale baseline entry {a:#x}: no longer referenced")
    if show_all:
        for a, size, kind, who in loose:
            print(f"unreferenced {a:#x} ({size} bytes)")
    print(f"# stubcheck: {len(open_rows)} open, {len(holes) - len(open_rows)} accepted, {len(loose)} unreferenced game-code stubs")
    return 1 if open_rows else 0


if __name__ == "__main__":
    sys.exit(main())
