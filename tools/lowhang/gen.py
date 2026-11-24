"""Generate trivial virtual overrides (one-line bodies from the disassembly) for class families.
usage: python3 -I tools/lowhang/gen.py <lo-hex> <hi-hex> <sigfile>[@<base>] ... [--out file --include h ...]
  sigfile lines: slot<TAB>ret<TAB>args[<TAB>name]   (e.g. `6	bool	void* a, int b, void* c`)
                 CLASS<TAB>size-hex                   (base sizes, for field padding)
  @<base>: use this sigfile only for classes whose immediate base is <base>; without it, for
           classes whose root base (last in classes.tsv) has a size line (the CEvent run).
  Only functions in [lo, hi) and not yet annotated are generated.
  Without --out the unit is printed (class blocks, then definitions in address order).
  With --out: an existing file is merged into (lowhang.merge), a new one is created with a
  header comment and #include lines for each --include.
Bodies: mov eax,N / xor eax,eax / mov eax,[ecx+K] / fld [const] / fldz / mov al,1 / xor al,al /
plain ret, each checked against the slot's return type and arg bytes (ret imm = 4 per arg)."""
import collections, os, re, struct, sys
sys.path.insert(0, "tools"); sys.path.insert(0, "tools/lowhang")
from match import exe_bytes, EXE, annotations
from lowhang import merge, header_classes, ensure_file, drop_anchor
hdr = header_classes()

argv = sys.argv[1:]
opts = collections.defaultdict(list)
if "--rows" in argv: argv.remove("--rows")
while "--out" in argv or "--include" in argv or "--area" in argv:
    i = next(i for i, a in enumerate(argv) if a in ("--out", "--include", "--area"))
    opts[argv[i]].append(argv[i + 1]); del argv[i:i + 2]
lo, hi = int(argv[0], 16), int(argv[1], 16)
sigs, basesz = [], {}
for spec in argv[2:]:
    f, _, base = spec.partition("@")
    sig = {}
    for l in open(f):
        p = l.rstrip("\n").split("\t")
        if p[0].isdigit(): sig[int(p[0])] = (p[1], p[2], p[3] if len(p) > 3 and p[3] else f"Vfunc{p[0]}")
        elif p[0]: basesz[p[0]] = int(p[1], 16)
    sigs.append((base or None, sig))
exe = open(EXE, "rb").read()
asm = {}
for l in open("build/lowhang/candidates.tsv").readlines()[1:]:
    p = l.rstrip("\n").split("\t"); asm[int(p[0], 16)] = p[8].strip()
done = {a for a, *_ in annotations()}
rows = [l.rstrip("\n").split("\t") for l in open("build/classes.tsv").readlines()[1:]]
defs, fields = [], collections.defaultdict(dict)
decl = collections.defaultdict(list)
info = {}
for r in rows:
    c, bases = r[0], [b for b in r[3].split(",") if b]
    if not bases or not re.fullmatch(r"\w+", c) or c in hdr: continue  # odd RTTI names; header classes
    sig = next((s for b, s in sigs if b == bases[0]), None)
    if sig is None and "--rows" in sys.argv:  # an intermediate base: the nearest header ancestor's signatures
        sig = next((s for x in bases for b, s in sigs if b == x), None)
    if sig is None:
        sig = next((s for b, s in sigs if b is None and (bases[-1] in basesz or c in basesz)), None)
    if sig is None: continue
    info[c] = (bases[0], int(r[1], 16))
    for i, x in enumerate(filter(None, r[5].split(","))):
        if x.startswith("*"): continue
        a = int(x, 16)
        if not (lo <= a < hi) or a in done or i not in sig or a not in asm: continue
        b = asm[a]; rt, args, name = sig[i]
        nargs = len([x for x in args.split(",") if x.strip()])
        ret = f"ret 0x{4 * nargs:x}" if nargs else "ret"
        if not b.endswith(ret): continue
        b = b[:-len(ret)].rstrip(" ;")
        body = None
        m = re.fullmatch(r"mov eax,0x([0-9a-f]+)", b)
        if m and rt == "int": body = f"return {int(m.group(1), 16)};"
        if b == "xor eax,eax": body = "return 0;" if rt == "int" or rt.endswith("*") else None
        m = re.fullmatch(r"mov eax,DWORD PTR \[ecx\+0x([0-9a-f]+)\]", b)
        if m and rt.endswith("*"):
            off = int(m.group(1), 16); body = f"return field_{off:x};"
            if off >= basesz.get(bases[0], 0): fields[c][off] = (rt, "")  # else a base member
        m = re.fullmatch(r"fld DWORD PTR ds:0x([0-9a-f]+)", b)
        if m and rt == "float":
            v = struct.unpack("<f", exe_bytes(exe, int(m.group(1), 16), 4))[0]; body = f"return {v:g}f;".replace("f;", ".0f;") if v == int(v) else f"return {v!r}f;"
        if b == "fldz" and rt == "float": body = "return 0.0f;"
        if b == "mov al,0x1" and rt == "bool": body = "return true;"
        if b == "xor al,al" and rt == "bool": body = "return false;"
        if b == "" and rt == "void": body = ""
        if body is None: continue
        decl[c].append(f"    {rt} {name}({args});")
        defs.append((a, f"// 0x{a:x}\n{rt} {c}::{name}({args}) {{{(' ' + body + ' ') if body else ''}}}"))

if "--rows" in sys.argv:
    # each function into its units.txt row's file (lowhang.rowfile), verified (only MATCHes are written)
    sys.path.insert(0, "tools/lowhang")
    from lowhang import rowfile, claimed_by_other, verify_and_merge, units
    area = opts["--area"][0] if opts["--area"] else ""
    rows_ = units(); work = collections.defaultdict(list)
    for a, d in defs:
        c = re.search(r" (\w+)::", d).group(1)
        path, row = rowfile(a, area, rows_)
        if claimed_by_other(path): print(f"{a:x}\tclaimed {path}", file=sys.stderr); continue
        name = re.search(r"::(\w+)\(", d).group(1)
        # an intermediate base that no header declares gets an empty block in this file (as other units do)
        extra, b = {}, info[c][0]
        allc = {r[0]: r for r in rows}
        while b not in hdr and b in allc:
            bb = [x for x in allc[b][3].split(",") if x]
            if not bb: break
            extra[b] = (bb[0], int(allc[b][1], 16)); b = bb[0]
        if b not in hdr: continue
        work[path].append(dict(addr=a, defn=d, cls=c, decl=next(x for x in decl[c] if f" {name}(" in x),
                               fields=fields.get(c, {}) if not extra else {}, classinfo=info[c], row=row, classes=extra))
    tot = 0
    for path, items in sorted(work.items()):
        res = verify_and_merge(path, min(i["row"] for i in items), items, basesz, opts["--include"], "trivial virtual overrides")
        m = sum(v == "MATCH" for v in res.values()); tot += m
        print(f"{path}: {m}/{len(items)}", *(f"{a:x} {v}" for a, v in res.items() if v != "MATCH"))
    print("matched", tot); sys.exit(0)

if opts["--out"]:
    path = opts["--out"][0]
    if not defs: sys.exit(0)
    ensure_file(path, lo, hi, opts["--include"], "trivial virtual overrides")
    merge(path, decl, fields, defs, basesz, info)
    drop_anchor(path)
    print(f"{path}: {len(defs)} functions")
    sys.exit(0)

for c in sorted(decl, key=lambda c: min(a for a, d in defs if f" {c}::" in d)):
    base, vt = info[c]
    print(f"class {c} : public {base} {{ // vtable 0x{vt:x}\npublic:")
    print("\n".join(decl[c]))
    if fields[c]:
        pos = basesz.get(base, None)
        for off, (t, _) in sorted(fields[c].items()):
            if pos is None: print(f"    // FIXME base size unknown"); pos = off
            if off > pos: print(f"    char pad_{pos:x}[0x{off - pos:x}];")
            print(f"    {t} field_{off:x}; // +0x{off:x}"); pos = off + 4
    print("};\n")
for a, d in sorted(defs):
    print(d + "\n")
