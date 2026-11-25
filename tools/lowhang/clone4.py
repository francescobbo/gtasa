"""CTask-family Clone slots (Vfunc1) whose class ctor is inlined and calls a base ctor **with arguments** out of line:
`return new X(field_a);` with `X(int a0) : CBase(0, 143, 4.0f, a0, "Cower", 0) {}` declared inline in X's block.
usage: python3 -I tools/lowhang/clone4.py [--dry]
Shape (clone2's frame): EH frame, `push size; [mov edi,ecx]; call CTask::operator new (0x639c00)`, null test, argument
pushes (fields of this, immediates, strings, float constants; clone3.parse_args), `mov ecx,esi; call <base ctor>` (a
vtable writer of the direct base), own vtable store, stores of constants / saved registers into the new object. The
base class gets a block (when missing) that declares the ctor with a `// 0x` decl comment (parameter types from the
base ctor's own argument reads) and the pure slots of its header root (so X is not abstract); X is padded to the
pushed size. Parameter order variants are tried in turn. Verified per file (MATCH + relocations)."""
import collections, glob, itertools, os, re, sys
sys.path.insert(0, "tools"); sys.path.insert(0, "tools/lowhang")
import match
from lowhang import classes, rowfile, units, claimed_by_other, verify_and_merge, done
import slotsig, leaf, clone3
from lift import section

C, rows, ann = classes(), units(), done()
EXE = open(match.EXE, "rb").read()
H = slotsig.parse()
dry = "--dry" in sys.argv
SZ = {"BYTE": 1, "WORD": 2, "DWORD": 4}
PAT = re.compile(r"^push ebp ; mov ebp,esp ; push 0xffffffff ; push 0x\w+ ; mov eax,fs:0x0 ; push eax ; mov DWORD PTR fs:0x0,esp ; "
                 r"(?:sub esp,0x\w+|push ecx) ; (?:push (?:esi|edi|ebx) ; )*push 0x(\w+) ; (?:mov edi,ecx ; )?call 0x639c00 ; "
                 r"mov esi,eax ; add esp,0x4 ; mov DWORD PTR \[ebp-0x\w+\],esi ; xor (\w+),\2 ; mov DWORD PTR \[ebp-0x4\],\2 ; "
                 r"cmp esi,\2 ; je 0x\w+ ; (.*?) ; call 0x(\w+) ; (.*?)mov eax,esi ; (?:pop \w+ ; )*mov ecx,DWORD PTR \[ebp-0xc\] ; "
                 r"(?:pop \w+ ; )*mov DWORD PTR fs:0x0,ecx ; mov esp,ebp ; pop ebp ; ret ; ")

def cstr(a):
    """A string literal at a (.rdata, printable, NUL-terminated), else None."""
    if section(a) != ".rdata": return None
    b = match.exe_bytes(EXE, a, 64)
    if 0 not in b[:63]: return None
    s = b[:b.index(0)]
    if not s or any(c < 0x20 or c > 0x7e for c in s): return None
    return '"' + s.decode().replace("\\", "\\\\").replace('"', '\\"') + '"'

def ctor_types(ctor, n):
    """Parameter types of the base ctor from its own reads of [ebp+8+4i] (None: unread)."""
    out = [None] * n
    for _, x in leaf.match_body(ctor):
        for m in re.finditer(r"(fld )?(BYTE|WORD|DWORD) PTR \[ebp\+0x([0-9a-f]+)\]", x):
            i = (int(m.group(3), 16) - 8) // 4
            if 0 <= i < n and out[i] is None:
                out[i] = "float" if m.group(1) else {1: "char", 2: "short", 4: "int"}[SZ[m.group(2)]]
    return out

def fmt(v):
    r = repr(float(v)); return (r if "." in r or "e" in r else r + ".0") + "f"

skip = collections.Counter()
work = collections.defaultdict(list)
for c, r in C.items():
    if not re.fullmatch(r"\w+", c) or not r["bases"] or r["bases"][-1] != "CTask" or len(r["slots"]) < 2 or c in H: continue
    inh, v = r["slots"][1]
    if inh or v in ann: continue
    t = " ; ".join(x for _, x in leaf.match_body(v)) + " ; "
    m = PAT.match(t)
    if not m: skip["shape"] += 1; continue
    size, zero, args, ctor, post = int(m.group(1), 16), m.group(2), m.group(3), int(m.group(4), 16), m.group(5)
    B = r["bases"][0]
    root = next((x for x in r["bases"] if x in H), None)
    if B in H or ctor not in C.get(B, {}).get("writers", []) or ctor in r["writers"] or not root: skip["not a base ctor"] += 1; continue
    xs = [x for x in args.split(" ; ") if x != "mov ecx,esi"]
    saved = {mm.group(1) for x in xs if (mm := re.fullmatch(r"(?:mov|movzx|movsx|xor) (e[bs]x|edi),.*", x))}
    keep = {}  # callee-saved registers loaded before the call: still valid after it
    for x in xs:
        if mm := re.fullmatch(r"mov (ebx),DWORD PTR \[edi\+0x([0-9a-f]+)\]", x): keep[mm.group(1)] = ("f", int(mm.group(2), 16), 4, "")
    xs = [x for x in xs if not (re.fullmatch(r"push (ebx|esi|edi)", x) and x[5:] not in saved and x[5:] != zero)]
    pushes = clone3.parse_args(xs, "edi", {zero: ("i", 0)})
    if not pushes: skip["args"] += 1; continue
    stores, bad = [], False
    for x in [y for y in post.split(" ; ") if y]:
        if re.fullmatch(r"pop (edi|ebx)", x) or x == f"mov DWORD PTR [esi],0x{r['vt']:x}": continue
        mm = re.fullmatch(r"mov (BYTE|WORD|DWORD) PTR \[esi\+0x([0-9a-f]+)\],(\w+)", x)
        if not mm: bad = True; break
        src = mm.group(3)
        val = ("i", int(src, 16)) if src.startswith("0x") else ("i", 0) if src in (zero, zero[1:], zero[1] + "l") else keep.get(src)
        if val is None: bad = True; break
        stores.append((int(mm.group(2), 16), val, SZ[mm.group(1)]))
    if bad: skip["post stores"] += 1; continue
    path, row = rowfile(v, "tasks", rows)
    if claimed_by_other(path): skip["claimed"] += 1; continue
    src = open(path).read() if os.path.exists(path) else ""
    bblk = re.search(rf"^class {B} [^\n]*\n(.*?)^}};", src, re.M | re.S)
    if bblk and (re.search(r"^\s+\S.*\bfield_\w+;", bblk.group(1), re.M) or (re.search(rf"\b{B}\(", bblk.group(1)) and f"// 0x{ctor:x}" not in bblk.group(1))):
        skip["base block with fields/ctor"] += 1; continue
    xblk = re.search(rf"^class {c} [^\n]*\n(.*?)^}};", src, re.M | re.S)
    xblk = xblk.group(1) if xblk else ""
    if re.search(rf"\b{c}\(", xblk): skip["ctor declared"] += 1; continue
    if any(re.search(rf"^{c}::{c}\(", open(f).read(), re.M) for f in glob.glob("src/**/*.cpp", recursive=True)):  # LNK2005
        skip["ctor defined"] += 1; continue
    known, minoff = slotsig.fields(root), slotsig.basesize(root)
    btypes = ctor_types(ctor, len(pushes))
    params, fields, bargs = [], {}, []  # params: [(field off, type)]
    def param(off, ty):
        if off < minoff and off not in known: return None
        if off in fields and fields[off] != ty: return None
        if off >= minoff: fields[off] = ty
        if (off, ty) not in params: params.append((off, ty))
        return params.index((off, ty))
    for i, a in enumerate(pushes):
        if a[0] in ("f", "ff"):
            ty = "float" if a[0] == "ff" else clone3.TY[(a[2], a[3])]
            j = param(a[1], ty)
            if j is None: bad = True; break
            bargs.append(("p", j)); btypes[i] = btypes[i] or ty
        elif a[0] == "i":
            s_ = cstr(a[1]) if a[1] > 0x400000 else None
            if s_: bargs.append(("t", s_)); btypes[i] = btypes[i] if btypes[i] not in (None, "int") else "const char*"
            else: bargs.append(("t", str(a[1] - (1 << 32) if a[1] >= 0x80000000 else a[1]))); btypes[i] = btypes[i] or "int"
        elif a[0] == "c": bargs.append(("t", fmt(a[1]))); btypes[i] = btypes[i] or "float"
        else: bad = True; break
    body = []
    for off, val, sz in stores:
        if off < minoff: bad = True; break
        if val[0] == "i": body.append((f"field_{off:x} = {val[1]};", None)); fields.setdefault(off, {1: "char", 2: "short", 4: "int"}[sz])
        else:
            j = param(val[1], clone3.TY[(val[2], val[3])])
            if j is None: bad = True; break
            body.append((f"field_{off:x} = a{{{j}}};", j)); fields.setdefault(off, clone3.TY[(val[2], val[3])])
    if bad: skip["types"] += 1; continue
    end = max([minoff] + [o + clone3.TSZ(ty) for o, ty in fields.items()])
    if end > size: skip["layout"] += 1; continue
    if (end + 3) // 4 * 4 < size: fields[size - 1] = "char"
    hdr = open("include/" + slotsig.header_of(root)).read()
    def ispure(nm, c_=root):  # the most-derived header declaration of the slot is `= 0`
        blk = re.search(rf"^class {c_}\b.*?^}};", hdr, re.M | re.S).group(0)
        d = re.search(rf"\b{nm}\([^)]*\)[^;{{]*", blk)
        return bool(re.search(r"=\s*0\s*$", d.group(0))) if d else bool(H[c_]["base"]) and ispure(nm, H[c_]["base"])
    pure = [x for x in slotsig.slots(root) if x and x[0] != "~" and ispure(x[0])]
    bdecls = [f"    {B}({', '.join(btypes)}); // 0x{ctor:x}"] + [f"    {x[1]} {x[0]}({', '.join(x[2])});" for x in pure]
    n = len(params)
    orders = list(itertools.permutations(range(n))) if n <= 3 else [tuple(range(n)), tuple(reversed(range(n)))]
    for k, order in enumerate(orders):  # order[i] = which param is the ctor's i-th parameter
        pos = {j: i for i, j in enumerate(order)}
        ps = ", ".join(f"{params[j][1]} a{pos[j]}" for j in order)
        ba = ", ".join(f"a{pos[x[1]]}" if x[0] == "p" else x[1] for x in bargs)
        bd = " ".join(txt.format(*[pos[q] for q in range(n)]) if j is not None else txt for txt, j in body)
        decls = [f"    {c}({ps}) : {B}({ba}) {{{' ' + bd + ' ' if bd else ''}}} // inline: rebuilt from the copy in Vfunc1"]
        if not re.search(r"\bVfunc1\(", xblk): decls.append("    CTask* Vfunc1();")
        defn = f"// 0x{v:x}\nCTask* {c}::Vfunc1() {{ return new {c}({', '.join(f'field_{params[j][0]:x}' for j in order)}); }}"
        work[(path, k)].append(dict(addr=v, defn=defn, cls=c, row=row, classinfo=(B, r["vt"]), classes={B: (root, C[B]["vt"])},
                                    more={c: decls, B: [d for d in bdecls if not bblk or d.strip() not in bblk.group(1)]},
                                    fields={o: (ty, "") for o, ty in fields.items()}))
print("skipped:", dict(skip), file=sys.stderr)
tot, done_ = 0, set()
bsz = {k: slotsig.basesize(k) for k in H}
for (path, k), items in sorted(work.items(), key=lambda x: (x[0][1], x[0][0])):
    items = [it for it in items if it["addr"] not in done_]
    if not items: continue
    if dry:
        if k == 0: print("==", path); [print(it["defn"], "|", " ".join(it["more"][it["cls"]]), "|", " ".join(sum(it["more"].values(), [])[1:2])) for it in items]
        continue
    sizes = {**bsz, **{b: bsz[root] for it in items for b, (root, _) in it["classes"].items()}}
    res = verify_and_merge(path, min(i["row"] for i in items), items, sizes, ["Task.h"])
    for a, x in res.items():
        if x == "MATCH": done_.add(a); tot += 1
    print(f"{path} [{k}]: {sum(x == 'MATCH' for x in res.values())}/{len(items)}", *(f"{a:x} {x[:60]}" for a, x in res.items() if x != "MATCH"))
print("matched", tot)
