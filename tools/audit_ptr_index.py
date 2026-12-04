#!/usr/bin/env python3
"""Audit: `p[K]` where p is a POINTER to a class (not a char/int pointer) and K a constant >= 2: the index scales by sizeof(class), a retyped
`char* p; p[0xb8] = 0` becomes a whole-object copy (CVehicle::operator= over the script's vehicle).  -> build/fieldify/audit-ptr-index.tsv"""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import fieldify as F  # noqa: E402

def main():
    F.init()
    ci, K = F.ci, F.K
    files = [os.path.realpath(a) for a in sys.argv[1:] if not a.startswith("-")]
    if not files:
        files = [os.path.join(dp, f) for dp, _, fs in os.walk(os.path.join(ROOT, "src")) for f in fs if f.endswith(".cpp")]
    args = [a for a in F.layout_flags(F.gate_flags()) if a != "-fsyntax-only"] + F.RESOURCE_ARGS
    rows = []
    for n, path in enumerate(sorted(files), 1):
        tu = ci.Index.create().parse(path, args=args)
        real = os.path.realpath(path)
        src = open(path, encoding="latin-1").read()
        def walk(c):
            if c.kind == K.ARRAY_SUBSCRIPT_EXPR and c.location.file is not None and os.path.realpath(c.location.file.name) == real:
                kids = list(c.get_children())
                if len(kids) == 2:
                    b, i = F.canon(kids[0].type), kids[1]
                    et = F.canon(c.type)
                    if b.kind == ci.TypeKind.POINTER and et.kind == ci.TypeKind.RECORD:
                        txt = src[c.extent.start.offset:c.extent.end.offset]
                        idx = src[i.extent.start.offset:i.extent.end.offset].strip()
                        if idx not in ("0", "1") and not any(ch.isalpha() and ch not in "xabcdefABCDEF" for ch in idx):
                            rows.append((f"{os.path.relpath(path, ROOT)}:{c.location.line}", txt[:80], et.spelling))
            for k in c.get_children():
                walk(k)
        walk(tu.cursor)
        if n % 100 == 0:
            print(f"{n}/{len(files)}", flush=True)
    out = os.path.join(ROOT, "build", "fieldify", "audit-ptr-index.tsv")
    open(out, "w").write("site\ttext\trecord\n" + "".join("\t".join(r) + "\n" for r in rows))
    print(len(rows), "sites ->", out)

if __name__ == "__main__":
    main()
