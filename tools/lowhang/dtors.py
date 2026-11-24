"""Generate ctor-free destructors (??1) and annotate scalar deleting dtors (??_G) for a class family.
usage: python3 -I tools/lowhang/dtors.py <root> <lo-hex> <hi-hex> <file> <sigfile> [--dry]
Recognised dtor bodies (everything else is printed as unhandled):
  mov [ecx],<root vt> ; ret                  -> trivial dtor of the class whose ctor precedes it
  fs:0 frame, own vt store, then per field:  if (field_K) field_K->RemoveReference(&field_K);
                                             delete field_K;   (virtual ??_G call with 1)
??_G (slot 0) annotations go to the end of <file> when the class gets a dtor or has a ctor there.
Base sizes come from the sigfile's `CLASS<TAB>size` lines (see gen.py)."""
import glob, re, sys
sys.path.insert(0, "tools/lowhang")
from lowhang import classes, body, done, merge, size, header_classes

root, lo, hi, path, sigf = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16), sys.argv[4], sys.argv[5]
dry = "--dry" in sys.argv
basesz = {p[0]: int(p[1], 16) for p in (l.rstrip("\n").split("\t") for l in open(sigf)) if p[0] and not p[0].isdigit()}
C = classes()
fam = {c: r for c, r in C.items() if c == root or root in r["bases"]}
rootvt = C[root]["vt"]
vt2c = {r["vt"]: c for c, r in fam.items()}
have = done()
src = open(path).read()
hdr = header_classes()

# every vtable store of a family class inside the row, in address order
writes = sorted({(a, c) for c, r in fam.items() for a in r["writers"] if lo <= a < hi})
decls, fields, defs, unhandled, gtargets = {}, {}, [], [], []
prev_ctor = None
for a in sorted({a for a, _ in writes}):
    ins = body(a)
    vts = [int(m.group(1), 16) for x in ins if (m := re.match(r"mov DWORD PTR \[e[a-z]{2}\],0x([0-9a-f]+)$", x))]
    if not vts: continue
    if vts[-1] != rootvt or (vts == [rootvt] and len(ins) > 2):  # a ctor: last store is its own vtable
        prev_ctor = vt2c.get(vts[-1]); continue
    cls = prev_ctor if vts == [rootvt] else vt2c.get(vts[0])
    if a in have or cls is None or (cls in hdr and vts != [rootvt]): continue
    stmts = []
    if vts != [rootvt]:
        k = 0
        while k < len(ins):
            x = ins[k]
            m = re.match(r"mov ecx,DWORD PTR \[esi\+0x([0-9a-f]+)\]$", x)
            if m and k + 1 < len(ins):
                off, rest = int(m.group(1), 16), " ; ".join(ins[k + 1:k + 9])
                mr = re.match(rf"lea eax,\[esi\+0x{off:x}\] ; (mov DWORD PTR \[ebp-0x4\],0x0 ; )?test ecx,ecx ; je \w+ ; push eax ; call 0x568(cf0|e60)", rest)
                if mr:
                    fn = "RemoveReference" if mr.group(2) == "cf0" else "AddReference"
                    stmts.append(f"if (field_{off:x}) field_{off:x}->{fn}(&field_{off:x});")
                    fields.setdefault(cls, {})[off] = ("CReferenced*", "")
                elif re.match(r"(mov DWORD PTR \[ebp-0x4\],0x0 ; )?test ecx,ecx ; je \w+ ; mov eax,DWORD PTR \[ecx\] ; mov edx,DWORD PTR \[eax\] ; push 0x1 ; call edx", rest):
                    stmts.append(f"delete field_{off:x};")
                    fields.setdefault(cls, {})[off] = ("COwned*", "deleted in the dtor")
                elif not x.startswith("mov ecx,DWORD PTR [ebp-0xc]"):
                    stmts.append(None)
            elif "call" in x and not stmts:
                stmts.append(None)
            k += 1
        if None in stmts or not stmts:
            unhandled.append((a, cls, " ; ".join(ins))); continue
    if cls in hdr:  # class from a header: the out-of-line copy of its inline dtor
        defs.append((a, f"// 0x{a:x} target: ??1{cls}@@UAE@XZ")); continue
    decls.setdefault(cls, []).append(f"    ~{cls}();")
    defs.append((a, f"// 0x{a:x}\n{cls}::~{cls}() {{" + (" " + " ".join(stmts) + " " if stmts else "") + "}"
                 + (" // sic: adds a reference instead of removing it" if any("AddReference" in t for t in stmts) else "")))
for c, r in fam.items():
    g = r["slots"][0][1] if r["slots"] and not r["slots"][0][0] else None
    if g and g not in have and (c in decls or re.search(rf"\n{c}::{c}\(", src)):
        gtargets.append((g, f"// 0x{g:x} target: ??_G{c}@@UAEPAXI@Z"))
if dry:
    for a, d in sorted(defs + gtargets): print(d)
else:
    merge(path, decls, fields, defs + gtargets, basesz, {c: (fam[c]["bases"][0], fam[c]["vt"]) for c in fam if fam[c]["bases"]})
for a, c, b in unhandled: print(f"unhandled {a:x} {c}: {b[:200]}", file=sys.stderr)
