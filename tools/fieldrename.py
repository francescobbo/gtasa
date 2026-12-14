#!/usr/bin/env python3
"""Rename class fields by type (libclang): every use in every unit, found from the parsed code, not from an index.

  tools/fieldrename.py -f renames.txt            report: uses found per rename, problems
  tools/fieldrename.py -f renames.txt --apply    edit src/ and include/

renames.txt: lines `Class::old_name new_name` (the class that DECLARES the field; `Outer::Inner::field` for a
nested struct); blank lines and `#` comments are ignored.

Each unit of the compile db (tools/clangdb.py) is parsed once; a use is a member access (`p->f`, `o.f`, `f` in a
method, a constructor initializer) that refers to that declaration. All renames of one run are found in the same
pass (about 20 s), so there is no stale state between renames (the fault of `rename.py Class::member`).

Not renamed, and reported: a use that comes from a macro body (the name is not at the use's location), a rename
whose new name is already a member of the class. Comments are not touched.
Check after --apply: the objects must not change (`./match`, then compare the disassembly of build/match).
"""
import collections
import glob
import json
import multiprocessing
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
for sp in sorted(glob.glob("/opt/homebrew/opt/llvm/lib/python3*/site-packages"), reverse=True):
    sys.path.insert(0, sp)
    break
import clang.cindex as ci  # noqa: E402

ci.Config.set_library_file("/opt/homebrew/opt/llvm/lib/libclang.dylib")
DB = os.path.join(ROOT, "build/clang/compile_commands.json")
K = ci.CursorKind
RECORDS = (K.STRUCT_DECL, K.CLASS_DECL, K.UNION_DECL, K.CLASS_TEMPLATE)
WANT = {}  # (qualified class, old) -> new; set in each worker


def qual(c):
    """Qualified name of a record cursor: Outer::Inner (anonymous levels are skipped)."""
    parts = []
    while c is not None and c.kind in RECORDS:
        if c.spelling and not c.is_anonymous():
            parts.append(c.spelling)
        c = c.semantic_parent
    return "::".join(reversed(parts))


def init(want):
    WANT.update(want)


def scan(entry):
    out = set()
    try:
        args = [a for a in entry["arguments"][1:] if a != "-c"]
        src = args.pop()
        tu = ci.Index.create().parse(src, args=args)
    except Exception as e:  # noqa: BLE001
        return [("ERROR", entry["arguments"][-1], 0, 0, str(e)[:80], "")]
    pre = ROOT + "/"
    names = {old for _, old in WANT}

    def walk(c):
        for x in c.get_children():
            f = x.location.file
            if f is not None and not f.name.startswith(pre):
                continue
            k = x.kind
            if k == K.FIELD_DECL and x.spelling in names:
                key = (qual(x.semantic_parent), x.spelling)
                if key in WANT:
                    out.add(("decl", f.name[len(pre):], x.location.line, x.location.column, key[0], key[1]))
            elif k in (K.MEMBER_REF_EXPR, K.MEMBER_REF) and x.spelling in names:
                r = x.referenced
                if r is not None and r.kind == K.FIELD_DECL:
                    key = (qual(r.semantic_parent), r.spelling)
                    if key in WANT:
                        loc = x.location
                        out.add(("use", loc.file.name[len(pre):], loc.line, loc.column, key[0], key[1]))
            walk(x)

    walk(tu.cursor)
    return sorted(out)


def main():
    a = sys.argv[1:]
    if "-f" not in a:
        sys.exit(__doc__)
    if "--apply" in a:  # held from the parse to the write: the edit positions come from the parse
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import rename
        _lock = rename.tree_lock()  # noqa: F841 (held until the process ends)
    want = {}
    for l in open(a[a.index("-f") + 1]):
        l = l.split("#")[0].split()
        if len(l) >= 2 and "::" in l[0]:
            cls, old = l[0].rsplit("::", 1)
            if not re.fullmatch(r"[A-Za-z_]\w*", l[1]):
                sys.exit(f"{l[0]}: `{l[1]}` is not an identifier")
            want[(cls, old)] = l[1]
    db = json.load(open(DB))
    with multiprocessing.Pool(max(2, os.cpu_count() - 2), init, (want,)) as p:
        res = p.map(scan, db, chunksize=2)
    found = set()
    for r in res:
        found.update(r)
    errs = [f for f in found if f[0] == "ERROR"]
    if errs:
        print(f"{len(errs)} unit(s) failed to parse: {[e[1] for e in errs][:5]}")
    per = collections.defaultdict(list)
    for kind, f, ln, col, cls, old in found:
        if kind != "ERROR":
            per[(cls, old)].append((kind, f, ln, col))
    files = {}

    def lines(f):
        if f not in files:
            files[f] = open(os.path.join(ROOT, f), encoding="latin-1", newline="").read().split("\n")
        return files[f]

    edits = collections.defaultdict(set)  # file -> {(line, col, old, new)}
    problems, done = [], 0
    for key, new in sorted(want.items()):
        cls, old = key
        sites = per.get(key, [])
        decls = [s for s in sites if s[0] == "decl"]
        if not decls:
            problems.append(f"{cls}::{old}: no such field declaration found")
            continue
        # the new name must not be a member already (same record body): a cheap textual check near the declaration
        clash = False
        for _, f, ln, col in decls:
            L = lines(f)
            lo = ln - 1
            while lo > 0 and not re.match(r"\s*(struct|class|union)\b.*\b" + re.escape(cls.split("::")[-1]) + r"\b", L[lo]):
                lo -= 1
            hi = ln - 1
            depth = 0
            for hi in range(lo, len(L)):
                depth += L[hi].count("{") - L[hi].count("}")
                if depth <= 0 and hi > lo and "}" in L[hi]:
                    break
            body = "\n".join(l.split("//")[0] for l in L[lo:hi + 1])
            if re.search(r"\b" + re.escape(new) + r"\b\s*(\[[^\]]*\]\s*)*(:\s*\d+\s*)?[;,=]", body):
                clash = True
        if clash:
            problems.append(f"{cls}::{old}: `{new}` is already a member of the class")
            continue
        bad = []
        mine = set()
        for kind, f, ln, col in sites:
            L = lines(f)
            text = L[ln - 1] if ln <= len(L) else ""
            if text[col - 1:col - 1 + len(old)] == old and not re.match(r"\w", text[col - 1 + len(old):col + len(old)] or " "):
                mine.add((f, ln, col))
            else:
                bad.append(f"{f}:{ln}:{col}")
        if bad:
            problems.append(f"{cls}::{old}: {len(bad)} use(s) not at their location (macro?): {', '.join(bad[:4])}: not renamed")
            continue
        for f, ln, col in mine:
            edits[f].add((ln, col, old, new))
        done += 1
    n_edits = sum(len(v) for v in edits.values())
    print(f"{done} of {len(want)} rename(s) ready, {n_edits} edit(s) in {len(edits)} file(s)")
    for p_ in problems:
        print("  PROBLEM", p_)
    if "--apply" in a:
        for f, es in edits.items():
            L = lines(f)
            for ln, col, old, new in sorted(es, reverse=True):
                t = L[ln - 1]
                L[ln - 1] = t[:col - 1] + new + t[col - 1 + len(old):]
            with open(os.path.join(ROOT, f), "w", encoding="latin-1", newline="") as o:
                o.write("\n".join(L))
        print("applied")


if __name__ == "__main__":
    main()
