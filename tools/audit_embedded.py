#!/usr/bin/env python3
"""Audit: a scalar read/written through the ADDRESS of a whole record member, `*(T*)&base->path` where `base->path` is a struct/class/union.

    python3 -I tools/audit_embedded.py [FILE...]     -> build/fieldify/audit-embedded.tsv (file:line, text, record type, T)

fieldify's rewrite of `*(T*)((char*)p + K)` ends in that form when no member sits exactly at K (the `retype` form). It is right when K is the start
of the record (the first member is read through the record's address); it is WRONG when K is inside the record: the offset inside it is lost
(the old resolve() returned an empty path for an anonymous union as large as the access, so the parent's name stood alone). Every row needs a
check against the original offset (git blame the line, read the raw text before the rewrite).
"""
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
    gates = F.gate_flags()
    args = [a for a in F.layout_flags(gates) if a != "-fsyntax-only"] + F.RESOURCE_ARGS
    rows = []
    for n, path in enumerate(sorted(files), 1):
        tu = ci.Index.create().parse(path, args=args, options=ci.TranslationUnit.PARSE_DETAILED_PROCESSING_RECORD)
        real = os.path.realpath(path)
        src = open(path, encoding="latin-1").read()
        def walk(c):
            if c.kind == K.UNARY_OPERATOR and c.location.file is not None and os.path.realpath(c.location.file.name) == real:
                kids = list(c.get_children())
                toks = [t.spelling for t in c.get_tokens()][:1]
                if toks == ["*"] and kids:
                    x = F.strip(kids[0])
                    if x is not None and F.is_cast(x):
                        op = F.strip(F.operand(x))
                        if op is not None and op.kind == K.UNARY_OPERATOR and [t.spelling for t in op.get_tokens()][:1] == ["&"]:
                            mem = F.strip(list(op.get_children())[0]) if list(op.get_children()) else None
                            if mem is not None and mem.kind == K.MEMBER_REF_EXPR:
                                mt = F.canon(mem.type)
                                tt = F.canon(c.type)
                                if mt.kind == ci.TypeKind.RECORD and tt.kind != ci.TypeKind.RECORD:
                                    rows.append((f"{os.path.relpath(path, ROOT)}:{c.location.line}", src[c.extent.start.offset:c.extent.end.offset][:90],
                                                 mt.spelling, tt.spelling))
            for k in c.get_children():
                walk(k)
        walk(tu.cursor)
        if n % 100 == 0:
            print(f"{n}/{len(files)}", flush=True)
    out = os.path.join(ROOT, "build", "fieldify", "audit-embedded.tsv")
    with open(out, "w") as o:
        o.write("site\ttext\trecord\tscalar\n")
        for r in rows:
            o.write("\t".join(r) + "\n")
    print(len(rows), "sites ->", out)

if __name__ == "__main__":
    main()
