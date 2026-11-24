"""CTask-family Clone slots (Vfunc1) of classes whose ctor is not annotated anywhere: the ctor is rebuilt
from the copy inlined into the clone and declared inline in the class block.
usage: python3 -I tools/lowhang/clone2.py [--dry]
Clone shape: EH frame, `push size; mov edi,ecx; call CTask::operator new (0x639c00)`, null test, loads of
this's fields (edi), `mov ecx,esi; call <base ctor>`, stores into the new object (esi), vtable store.
Each loaded field becomes a ctor parameter (reverse load order = MSVC's right-to-left argument
evaluation), stored constants stay in the ctor body. Verified per file (MATCH + relocations)."""
import collections, glob, os, re, struct, sys
sys.path.insert(0, "tools"); sys.path.insert(0, "tools/lowhang")
import match
from match import annotations
from lowhang import classes, rowfile, units, claimed_by_other, verify_and_merge
import slotsig, leaf

C, rows = classes(), units()
ann = {a: (os.path.relpath(src), t, pre) for a, src, t, pre in annotations()}
EXE = open(match.EXE, "rb").read()
bctor = {re.match(r"\?\?0(\w+)@@", (t or pre or "")).group(1): a for a, (s, t, pre) in ann.items() if re.match(r"\?\?0(\w+)@@", (t or pre or ""))}
dry = "--dry" in sys.argv
SZ = {"BYTE": 1, "WORD": 2, "DWORD": 4}
TY = {(1, ""): "char", (1, "zx"): "unsigned char", (2, ""): "short", (2, "zx"): "unsigned short", (4, ""): "int", (4, "f"): "float"}

def parse(v, c):
    ins = [x for _, x in leaf.match_body(v)]
    t = " ; ".join(ins)
    m = re.search(r"mov esi,eax ; add esp,0x4 ; mov DWORD PTR \[ebp-0x[0-9a-f]+\],esi ; xor (\w+),\1 ; mov DWORD PTR \[ebp-0x4\],\1 ; cmp esi,\1 ; je 0x[0-9a-f]+ ; (.*?) ; mov eax,esi ; ", t)
    if not m or "call 0x639c00" not in t or "mov edi,ecx" not in t: return None
    b = C[c]["bases"][0]
    if b not in bctor: return None
    regs, st, loads, stores, ok = {m.group(1): ("i", 0)}, [], [], [], False
    for x in m.group(2).split(" ; "):
        if x in ("push ebx", "mov ecx,esi", "pop edi", "pop ebx"): continue
        if x == f"call 0x{bctor[b]:x}": ok = True; continue
        mm = re.fullmatch(r"(mov|movzx|movsx) (\w+),(BYTE|WORD|DWORD) PTR \[edi\+0x([0-9a-f]+)\]", x) or \
             re.fullmatch(r"(mov) (\w+),(DWORD) PTR \[edi\]", x)
        if mm:
            off = int(mm.group(4), 16) if mm.lastindex >= 4 else 0
            k = ("zx" if mm.group(1) == "movzx" else "")
            regs[mm.group(2)] = ("f", off, SZ[mm.group(3)], k); loads.append(off); continue
        mm = re.fullmatch(r"mov (\w+),(BYTE|WORD|DWORD) PTR \[edi\]", x)
        if mm: regs[mm.group(1)] = ("f", 0, SZ[mm.group(2)], ""); loads.append(0); continue
        mm = re.fullmatch(r"xor (\w+),\1", x)
        if mm: regs[mm.group(1)] = ("i", 0); continue
        mm = re.fullmatch(r"mov (\w+),0x([0-9a-f]+)", x)
        if mm: regs[mm.group(1)] = ("i", int(mm.group(2), 16)); continue
        mm = re.fullmatch(r"fld DWORD PTR \[edi\+0x([0-9a-f]+)\]", x)
        if mm: st.append(("f", int(mm.group(1), 16), 4, "f")); loads.append(int(mm.group(1), 16)); continue
        mm = re.fullmatch(r"fld DWORD PTR ds:0x([0-9a-f]+)", x)
        if mm: st.append(("c", struct.unpack("<f", match.exe_bytes(EXE, int(mm.group(1), 16), 4))[0])); continue
        if x in ("fldz", "fld1"): st.append(("c", 0.0 if x == "fldz" else 1.0)); continue
        mm = re.fullmatch(r"fstp DWORD PTR \[esi\+0x([0-9a-f]+)\]", x)
        if mm and st: stores.append((int(mm.group(1), 16), st.pop(), 4, "f")); continue
        mm = re.fullmatch(r"mov (BYTE|WORD|DWORD) PTR \[esi\+0x([0-9a-f]+)\],(\w+)", x)
        if mm:
            src = mm.group(3)
            val = ("i", int(src, 16)) if src.startswith("0x") else regs.get(src)
            if val is None: return None
            stores.append((int(mm.group(2), 16), val, SZ[mm.group(1)], "")); continue
        mm = re.fullmatch(r"mov DWORD PTR \[esi\],0x([0-9a-f]+)", x)
        if mm and int(mm.group(1), 16) == C[c]["vt"]: continue
        mm = re.fullmatch(r"(and|or) (BYTE|WORD|DWORD) PTR \[esi\+0x([0-9a-f]+)\],0x([0-9a-f]+)", x)
        if mm: stores.append((int(mm.group(3), 16), ("rmw", "&" if mm.group(1) == "and" else "|", int(mm.group(4), 16)), SZ[mm.group(2)], "")); continue
        return None
    if not ok or st: return None
    return loads, stores

def fmt(v):
    r = repr(float(v)); return (r if "." in r or "e" in r else r + ".0") + "f"

work = collections.defaultdict(list)
for c, r in C.items():
    if not re.fullmatch(r"\w+", c) or not r["bases"] or r["bases"][-1] != "CTask" or len(r["slots"]) < 2: continue
    if c in slotsig.parse() or any((t or pre or "").startswith(f"??0{c}@@") for a, (s, t, pre) in ann.items()): continue
    inh, v = r["slots"][1]
    if inh or v in ann: continue
    path, row = rowfile(v, "tasks", rows)
    if claimed_by_other(path): continue
    if any(re.search(rf"^{c}::{c}\(", open(f).read(), re.M) for f in glob.glob("src/**/*.cpp", recursive=True)): continue  # LNK2005 with an out-of-line ctor
    p = parse(v, c)
    if not p: continue
    loads, stores = p
    b = r["bases"][0]
    known = slotsig.fields(b)
    minoff = slotsig.basesize(b) if b in slotsig.parse() else None
    if minoff is None: continue
    order = list(dict.fromkeys(reversed(loads)))  # parameters: right-to-left evaluation
    ptype, fields, body, bad = {}, {}, [], False
    for off, val, size, kind in stores:
        if off < minoff and off not in known: bad = True; break
        if val[0] == "f":
            t = TY.get((val[2], val[3] or kind))
            if t is None: bad = True; break
            i = order.index(val[1]); ptype[i] = t
            body.append(f"field_{off:x} = a{i};")
            if off >= minoff: fields[off] = (t, "")
            if val[1] >= minoff and val[1] not in fields: fields[val[1]] = (t, "")
        elif val[0] == "i":
            t = TY[(size, kind if kind == "f" else "")]
            body.append(f"field_{off:x} = {val[1] if val[1] < 0x80000000 else val[1] - (1 << 32)};")
            if off >= minoff: fields.setdefault(off, (t, ""))
        elif val[0] == "c":
            body.append(f"field_{off:x} = {fmt(val[1])};")
            if off >= minoff: fields.setdefault(off, ("float", ""))
        elif val[0] == "rmw":
            t = {1: "unsigned char", 2: "unsigned short", 4: "unsigned int"}[size]
            body.append(f"field_{off:x} {val[1]}= {val[2]:#x};")
            if off >= minoff: fields.setdefault(off, (t, ""))
    if bad or len(ptype) != len(order): continue
    if any(o < minoff and o not in known for o in order): continue
    params = ", ".join(f"{ptype[i]} a{i}" for i in range(len(order)))
    args = ", ".join(f"field_{o:x}" for o in order)
    blk = re.search(rf"^class {c} [^\n]*\n(.*?)^}};", open(path).read() if os.path.exists(path) else "", re.M | re.S)
    blk = blk.group(1) if blk else ""
    if re.search(rf"\b{c}\(", blk): continue
    decls = [f"    {c}({params}) {{{' ' + ' '.join(body) + ' ' if body else ''}}} // inline: rebuilt from the copy in Vfunc1",
             "    CTask* Vfunc1();"]
    own = {i for i, (inh2, x) in enumerate(r["slots"]) if not inh2}
    tab = slotsig.slots(b)
    for i, x in enumerate(tab):  # declare own overrides of pure slots (no abstract class for `new`)
        if x and x[0] != "~" and i in own and i != 1 and not re.search(rf"\b{x[0]}\(", blk):
            hdr = open("include/" + slotsig.header_of(b)).read()
            if re.search(rf"\b{x[0]}\([^)]*\)\s*=\s*0;", hdr): decls.append(f"    {x[1]} {x[0]}({', '.join(x[2])});")
    defn = f"// 0x{v:x}\nCTask* {c}::Vfunc1() {{ return new {c}({args}); }}"
    work[path].append(dict(addr=v, defn=defn, cls=c, more={c: decls}, fields=fields, row=row, classinfo=(b, r["vt"])))

tot = 0
for path, items in sorted(work.items()):
    if dry:
        print("==", path); [print(it["defn"], it["more"][it["cls"]][0]) for it in items]; continue
    res = verify_and_merge(path, min(i["row"] for i in items), items, {k: slotsig.basesize(k) for k in slotsig.parse()}, ["Task.h"])
    m = sum(v == "MATCH" for v in res.values()); tot += m
    print(f"{path}: {m}/{len(items)}", *(f"{a:x} {v[:50]}" for a, v in res.items() if v != "MATCH"))
print("matched", tot)
