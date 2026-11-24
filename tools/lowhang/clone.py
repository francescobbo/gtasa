"""CTask-family Clone slots (Vfunc1): `CTask* X::Vfunc1() { return new X(field_k0, field_k1, ...); }`.
usage: python3 -I tools/lowhang/clone.py [--dry]
For each class X whose ctor is already annotated as a plain `X::X(T0 a0, ...) { field_K = aI; ... }` (only
stores of parameters or constants) in the same file as its unannotated slot 1: the clone passes, for
every parameter, the field the ctor stores it to. The ctor is inlined into the clone (operator new +
EH frame come from `new`). The class block also gets declarations of every slot that is pure in a
header ancestor (the class must not be abstract for `new`). Verified per file (MATCH + relocations)."""
import collections, os, re, sys
sys.path.insert(0, "tools"); sys.path.insert(0, "tools/lowhang")
from match import annotations
from lowhang import classes, rowfile, units, claimed_by_other, verify_and_merge
import slotsig

C, rows = classes(), units()
ann = {a: (os.path.relpath(src), t, pre) for a, src, t, pre in annotations()}
dry = "--dry" in sys.argv

def ctor_text(c, src):
    s = open(src).read()
    m = re.search(rf"^// 0x[0-9a-f]+\n{c}::{c}\(([^)]*)\) \{{(.*?)\}}$", s, re.M | re.S)
    return m and (m.group(1), m.group(2))

def pure_slots(c):
    """(index, name, rt, types) of slots that are `= 0` in a header ancestor of c."""
    out = []
    for b in C[c]["bases"]:
        if b not in slotsig.parse(): continue
        tab = slotsig.slots(b)
        for i, x in enumerate(tab):
            if not x or x[0] == "~": continue
            for anc in [b] + [y for y in C[b]["bases"] if y in slotsig.parse()] if b in C else [b]:
                d = slotsig.parse().get(anc)
                if d and any(nm == x[0] and isv for isv, nm, rt, ty in d["members"]) and re.search(rf"\b{x[0]}\([^)]*\)\s*=\s*0;", open("include/" + d["file"]).read()):
                    out.append((i, x[0], x[1], x[2])); break
        break
    return out

work = collections.defaultdict(list)
for c, r in C.items():
    if not r["bases"] or r["bases"][-1] != "CTask" or len(r["slots"]) < 2: continue
    inh, v = r["slots"][1]
    if inh or v in ann: continue
    srcs = {s for a, (s, t, pre) in ann.items() if (t or pre or "").startswith(f"??0{c}@@")}
    path, row = rowfile(v, "", rows)
    if not srcs or claimed_by_other(path): continue
    inline = path not in srcs  # the ctor's out-of-line copy is in another unit: here it is an inline ctor
    if inline: continue  # shortcut: an inline ctor here + the out-of-line definition there = LNK2005; needs a shared header
    src0 = path if not inline else sorted(srcs)[0]
    ct = ctor_text(c, src0)
    if not ct: continue
    params, body = ct
    stores = re.findall(r"field_([0-9a-f]+) = ([^;]+);", body)
    if len(stores) != body.count(";"): continue  # only plain stores
    np = len([p for p in params.split(",") if p.strip()])
    args = []
    for i in range(np):
        k = [o for o, val in stores if val.strip() in (f"a{i}", f"p{i}")]
        if len(k) != 1: break
        args.append(f"field_{k[0]}")
    if len(args) != np: continue
    own = {i for i, (inh2, x) in enumerate(r["slots"]) if not inh2}
    blk = re.search(rf"^class {c} [^\n]*\n(.*?)^}};", open(path).read(), re.M | re.S)
    blk = blk.group(1) if blk else ""
    decls = ["    CTask* Vfunc1();"]
    for i, nm, rt, types in pure_slots(c):
        if i in own and i != 1 and not re.search(rf"\b{nm}\(", blk): decls.append(f"    {rt} {nm}({', '.join(types)});")
    defn = f"// 0x{v:x}\nCTask* {c}::Vfunc1() {{ return new {c}({', '.join(args)}); }}"
    fields = {}
    if inline:
        if re.search(rf"\b{c}\(", blk): continue  # the block already declares a ctor
        b0 = re.search(rf"^class {c} [^\n]*\n(.*?)^}};", open(src0).read(), re.M | re.S).group(1)
        ft = {int(o, 16): t.strip() for t, o in re.findall(r"^    (.+?)\s*\bfield_([0-9a-f]+);", b0, re.M)}
        for o, _ in stores:
            o = int(o, 16)
            if o not in ft: break
            fields[o] = (ft[o], "")
        else:
            decls.append(f"    {c}({params}) {{{' ' + body.strip() + ' ' if body.strip() else ''}}} // inline: out-of-line copy in {src0}")
        if not any(c + "(" in d for d in decls): continue
    extra, b = {}, r["bases"][0]
    for k, x in enumerate(r["bases"]):
        if x in slotsig.parse(): break
        extra[x] = (r["bases"][k + 1], C[x]["vt"])
    work[path].append(dict(addr=v, defn=defn, cls=c, more={c: decls}, fields=fields, row=row,
                           classinfo=(r["bases"][0], r["vt"]), classes=extra))

tot = 0
for path, items in sorted(work.items()):
    if dry:
        print("==", path); [print(it["defn"], it["more"]) for it in items]; continue
    res = verify_and_merge(path, min(i["row"] for i in items), items, {k: slotsig.basesize(k) for k in slotsig.parse()}, ["Task.h"])
    m = sum(v == "MATCH" for v in res.values()); tot += m
    print(f"{path}: {m}/{len(items)}", *(f"{a:x} {v[:60]}" for a, v in res.items() if v != "MATCH"))
print("matched", tot)
