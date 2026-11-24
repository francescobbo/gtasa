"""Trivial default ctors, trivial out-of-line dtors and the ??_G they bring, for a class family whose
base ctors/dtors are out of line (the CTask family). Each function goes to its units.txt row's file.
usage: python3 -I tools/lowhang/cdtors.py <root> <dir> <sigfile> <include.h> [--rows <prefix>] [--dry]
  --rows: only rows of kind `class` whose units.txt name starts with <prefix> (e.g. CTask)
  ctor  `push esi ; mov esi,ecx ; call <base ctor> ; mov [esi],<own vt> ; mov eax,esi ; pop esi ; ret`
        -> X::X() {}
  dtor  `mov [ecx],<own vt> ; jmp <base dtor>`  -> inline `~X() {}` + target annotation; only in a
        file that also has a ctor of X (the copy is emitted with the vtable), and not if X has two.
  Every ctor also gets the inline `~X() {}`: an implicit dtor would drop the vtable store in ??_G.
  ??_G  slot 0 of a class whose ctor (any, already annotated or new) is in the same file:
        `// 0x.. target: ??_GX@@UAEPAXI@Z` (implicit inline dtor; base dtor and delete called).
Base ctors/dtors are the immediate base's out-of-line ones, taken from build/classes.tsv writers
of classes whose ctor/dtor is annotated (??0/??1 in src/). Files: <dir>/unit_<rowstart>.cpp."""
import collections, os, re, sys
sys.path.insert(0, "tools/lowhang"); sys.path.insert(0, "tools")
from lowhang import classes, header_classes, merge, units, row_of, ensure_file, drop_anchor
from match import annotations

root, d, sigf, inc = sys.argv[1:5]
dry = "--dry" in sys.argv
rowpre = sys.argv[sys.argv.index("--rows") + 1] if "--rows" in sys.argv else None
basesz = {p[0]: int(p[1], 16) for p in (l.rstrip("\n").split("\t") for l in open(sigf)) if p[0] and not p[0].isdigit()}
C, hdr, rows = classes(), header_classes(), units()
ann = {a: (src, t, pre) for a, src, t, pre in annotations()}
asm = {}
for l in open("build/lowhang/candidates.tsv").readlines()[1:]:
    p = l.rstrip("\n").split("\t"); asm[int(p[0], 16)] = p[8].strip()
def known(kind, c):  # annotated out-of-line ctor/dtor of class c
    for a, (src, t, pre) in ann.items():
        if (t or pre or "").startswith(f"??{kind}{c}@@"): yield a
basector = {c: set(known(0, c)) for c in C}
basedtor = {c: set(known(1, c)) for c in C}
fam = {c: r for c, r in C.items() if re.fullmatch(r"\w+", c) and c not in hdr and r["bases"] and r["bases"][-1] == root}
work = collections.defaultdict(lambda: (collections.defaultdict(list), [], {}))  # file -> decls, defs, info
import lowhang
def rowfile(a):
    row = row_of(a, rows)
    if rowpre and not any(s == row[0] and k == "class" and n.startswith(rowpre) for s, e, k, n in rows): return None, row
    if "--any-row" in sys.argv:  # the row's existing file (lowhang.rowfile); skip files other agents own
        path, row = lowhang.rowfile(a, d.replace("src/", "").replace("src", ""), rows)
        return (None if lowhang.claimed_by_other(path) else path), row
    return f"{d}/unit_{row[0]:x}.cpp", row
for c, r in fam.items():
    b = r["bases"][0]
    ctors, dtors = [], []
    for a in r["writers"]:
        x = asm.get(a, "")
        m = re.fullmatch(rf"push esi ; mov esi,ecx ; call 0x([0-9a-f]+) ; mov DWORD PTR \[esi\],0x{r['vt']:x} ; mov eax,esi ; pop esi ; ret", x)
        if m and int(m.group(1), 16) in basector.get(b, ()): ctors.append(a)
        m = re.fullmatch(rf"mov DWORD PTR \[ecx\],0x{r['vt']:x} ; jmp 0x([0-9a-f]+)", x)
        if m and int(m.group(1), 16) in basedtor.get(b, ()): dtors.append(a)
    # files that hold (or will hold) a ctor of c: only there is the vtable, hence the dtor copy, emitted
    cfiles = {rowfile(a)[0] for a in ctors} | {src for a, (src, t, pre) in ann.items() if (t or pre or "").startswith(f"??0{c}@@")}
    for a in ctors:
        f, row = rowfile(a)
        if not f or a in ann: continue
        decls, defs, info = work[f]
        decls[c] += [f"    {c}();", f"    ~{c}() {{}}"]  # user-declared inline dtor: ??_G stores the vtable
        defs.append((a, f"// 0x{a:x}\n{c}::{c}() {{}}")); info[c] = (b, r["vt"]); info.setdefault("__row", row)
    if len(dtors) == 1 and dtors[0] not in ann:
        f, row = rowfile(dtors[0])
        if f and f in cfiles:
            decls, defs, info = work[f]
            decls[c].append(f"    ~{c}() {{}}")
            defs.append((dtors[0], f"// 0x{dtors[0]:x} target: ??1{c}@@UAE@XZ")); info[c] = (b, r["vt"]); info.setdefault("__row", row)
for f, (decls, defs, info) in work.items():
    row = info.pop("__row")
    if dry:
        print(f, *(t for _, t in sorted(defs)), sep="\n"); continue
    if "--any-row" in sys.argv:  # verified: only what matches is written
        items = []
        for a, t in defs:
            c = re.search(r"(?:\?\?1(\w+)@@|(\w+)::\2\()", t)
            c = c.group(1) or c.group(2)
            items.append(dict(addr=a, defn=t, cls=c, classinfo=info[c], more={c: list(dict.fromkeys(decls[c]))}))
        res = lowhang.verify_and_merge(f, row, items, basesz, [inc], "trivial ctors/dtors and overrides")
        print(f, sum(v == "MATCH" for v in res.values()), "/", len(res), *(f"{a:x} {v[:60]}" for a, v in res.items() if v != "MATCH"))
        continue
    ensure_file(f, row[0], row[1], [inc], "trivial ctors/dtors and overrides")
    merge(f, decls, {}, defs, basesz, info)
    drop_anchor(f)
# ??_G next to ctors (second pass: the file must exist and hold the ctor)
ann = {a: (src, t, pre) for a, src, t, pre in annotations()}
for c, r in fam.items():
    g = r["slots"][0][1] if r["slots"] and not r["slots"][0][0] else None
    if not g or g in ann: continue
    src = next((s for a, (s, t, pre) in ann.items() if (t or pre or "") .startswith(f"??0{c}@@")), None)
    if not src: continue
    if dry: print(src, f"// 0x{g:x} target: ??_G{c}@@UAEPAXI@Z"); continue
    if "--any-row" in sys.argv:
        rel = os.path.relpath(src)
        grow = row_of(g, rows)
        if lowhang.rowfile(g, "", rows)[0] != rel or lowhang.claimed_by_other(rel): continue  # ??_G must be in the ctor's file's row
        res = lowhang.verify_and_merge(rel, grow, [dict(addr=g, defn=f"// 0x{g:x} target: ??_G{c}@@UAEPAXI@Z")], basesz, [inc])
        print(rel, f"{g:x}", res[g][:60]); continue
    merge(src, {}, {}, [(g, f"// 0x{g:x} target: ??_G{c}@@UAEPAXI@Z")], basesz)
