#!/usr/bin/env python3
"""Every C-style cast between two class pointer types, as evidence of what a unit's view really is:
`((CPedView_6b3*)ped)` with `ped` a CPed* says CPedView_6b3 is a CPed (or a part of one at +0).

  tools/casts.py      -> build/layouts/casts.tsv: from <tab> to <tab> count
Used by tools/mergetype.py as evidence besides shared method addresses.
"""
import collections, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangdb, layouts  # noqa: E402
from rename import ROOT  # noqa: E402

OUT = os.path.join(ROOT, "build", "layouts", "casts.tsv")
QUERY = ('match cStyleCastExpr(hasDestinationType(pointsTo(cxxRecordDecl().bind("to"))), '
         'hasSourceExpression(ignoringParenImpCasts(expr(hasType(pointsTo(cxxRecordDecl().bind("from")))))))')


def query(e):
    r = subprocess.run(["clang-query", e["file"], "-c", "set output diag", "-c", QUERY, "--", *e["arguments"][1:-2]],
                       capture_output=True, text=True, cwd=ROOT)
    return re.findall(r'^(/[^:]+):(\d+):\d+: note: "(from|to)" binds here', r.stdout, re.M)


_lines = {}


def name_at(path, line):
    if path not in _lines:
        _lines[path] = open(path, encoding="latin-1").read().split("\n")
    m = layouts.HEAD.match(_lines[path][line - 1].split("//")[0])
    return m.group(1) if m else None


def main():
    pairs = collections.Counter()
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        for binds in ex.map(query, clangdb.write_db()):
            cur = {}
            for path, line, role in binds:
                cur[role] = name_at(path, int(line))
                if len(cur) == 2:
                    if cur["from"] and cur["to"] and cur["from"] != cur["to"]:
                        pairs[(cur["from"], cur["to"])] += 1
                    cur = {}
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w") as f:
        for (a, b), n in sorted(pairs.items()):
            f.write(f"{a}\t{b}\t{n}\n")
    print(f"{len(pairs)} distinct casts between class pointers -> {os.path.relpath(OUT, ROOT)}")


if __name__ == "__main__":
    main()
