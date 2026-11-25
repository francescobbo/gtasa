"""Lift small straight-line leaf functions (no calls, no branches) to C++ and keep what matches.
usage: python3 -I tools/lowhang/leaf.py [--dry] [--lo hex --hi hex] [--max N] [--jobs 4]
Reads build/lowhang/candidates.tsv (kind leaf). Skips virtual slots and vtable writers (their classes
are known from RTTI: use gen.py with a family header), rows whose file another agent claims, and
anything already annotated.
Model: a symbolic run over mov/movzx/movsx/lea/xor r,r/fld/fldz/fld1/fstp/fst with `this` in ecx and
args at [ebp+8+4i]; memory is [this+K] (field_K of the row's placeholder class CUnk_<row>),
[arg+K] (the arg is a CUnk_<row>*), ds:G (extern g_<G>, `// 0x` decl comment; float constants in
.rdata become literals). Each function gets a few variants (return the final eax/al/st0 or void,
member or free function); each variant round compiles every row's file once and keeps what MATCHes.
Placeholder names: Func_<addr>; a second placeholder class (CUnk_<row>_2, ...) takes functions
whose field types would conflict."""
import collections, concurrent.futures as cf, os, re, struct, sys
sys.path.insert(0, "tools"); sys.path.insert(0, "tools/lowhang")
import match
from lowhang import units, rowfile, claimed_by_other, verify_and_merge, done

import lift as L
from lift import Unsupported
from lowhang import row_of
_rows = units()
def rowcls(t):
    r = row_of(t, _rows)
    if r is None: raise Unsupported("callee row")
    return f"CUnk_{r[0]:x}"

def emit(a, r, var, cls, ri=None):
    mode, member, nargs = var
    fixed = dict(rt=ri["rt"], types=ri["types"], known=ri["known"], minoff=ri["minoff"], base=ri["base"] or ri["cls"], ctor=ri.get("ctor"),
                 have={o: t for o, (t, _) in ri.get("have", {}).items()}) if ri else None
    E = L.Emit(a, r, cls, member, mode, nargs, rowcls, fixed)
    rt, params, body = E.build()
    name = ri["name"] if ri else f"Func_{a:x}"
    if ri and not ri.get("ctor"): params = ", ".join(f"{t} {'p' if t.endswith('*') else 'a'}{i}" for i, t in enumerate(ri["types"]))
    if ri and ri.get("dtor"):  # X::~X() with the EH frame for the out-of-line base dtor (vtable store + base call implicit)
        if not body: raise Unsupported("empty dtor")
        defn = f"// 0x{a:x}\n{cls}::~{cls}() {{\n" + "".join(f"{x}\n" for x in body) + "}"
        if len(" ".join(x.strip() for x in body)) < 80 and not any(x.strip().startswith(("if", "}")) for x in body):
            defn = f"// 0x{a:x}\n{cls}::~{cls}() {{ {' '.join(x.strip() for x in body)} }}"
        ext = [f"extern {t} g_{g:x}; // 0x{g:x}" for g, t in sorted(E.globs.items())] + E.ext
        fwd = sorted({c for c in re.findall(r"\b((?:CUnk|SUnk)_\w+)", defn + " ".join(ext) + " ".join(E.more)) if c != cls} | set(E.more))
        return dict(addr=a, defn=defn, externs=[f"class {c};" for c in fwd] + ext, cls=cls, decl=f"    ~{cls}();", includes=[ri["header"]],
                    classinfo=(ri["base"], ri["vt"]), fields={off: (t, "") for off, t in E.fields.items() if off not in ri["known"]},
                    more={**{c: d for c, d in E.more.items()}, **({cls: E.ownmore} if E.ownmore else {})})
    if ri and ri.get("ctor"):
        types = [x.rsplit(" ", 1)[0] for x in params.split(", ")] if params else []
        defn = f"// 0x{a:x}\n{cls}::{cls}({params}) {{" + ("}" if not body else "\n" + "".join(f"{x}\n" for x in body) + "}")
        if len(" ".join(x.strip() for x in body)) < 80 and not any(x.strip().startswith(("if", "}")) for x in body):
            defn = f"// 0x{a:x}\n{cls}::{cls}({params}) {{{(' ' + ' '.join(x.strip() for x in body) + ' ') if body else ''}}}"
        ext = [f"extern {t} g_{g:x}; // 0x{g:x}" for g, t in sorted(E.globs.items())] + E.ext
        return dict(addr=a, defn=defn, externs=ext, cls=cls, decl=f"    {cls}({', '.join(types)});", includes=[ri["header"]],
                    classinfo=(ri["base"], ri["vt"]), fields={off: (t, "") for off, t in E.fields.items() if off not in ri["known"]},
                    more={cls: [f"    ~{cls}() {{}}"] + E.ownmore})
    one = " ".join(x.strip() for x in body)
    if any(x.strip().startswith(("if", "}")) for x in body): one = "x" * 100  # multi-line when there is control flow
    sig = f"{rt} {cls + '::' if member else ''}{name}({params})"
    defn = f"// 0x{a:x}\n{sig} {{{(' ' + one + ' ') if one else ''}}}" if len(one) < 90 else \
           f"// 0x{a:x}\n{sig} {{\n" + "".join(f"{x}\n" for x in body) + "}"
    ext = []
    for g, t in sorted(E.globs.items()):
        m = re.match(r"(.*?)(\[\])$", t)
        ext.append(f"extern {m.group(1)} g_{g:x}[]; // 0x{g:x}" if m else f"extern {t} g_{g:x}; // 0x{g:x}")
    ext += E.ext
    text = defn + " ".join(ext) + " ".join(t for t in E.fields.values()) + " ".join(E.more)
    fwd = sorted({c for c in re.findall(r"\b((?:CUnk|SUnk)_\w+)", text) if c != cls} | set(E.more))
    if member and any(c in text for c in [cls + "*", cls + " "]) and not member: pass
    it = dict(addr=a, defn=defn, externs=[f"class {c};" for c in fwd] + ([f"class {cls};"] if re.search(rf"\b{cls}\b", " ".join(ext)) else []) + ext,
              more={c: d for c, d in E.more.items()})
    if E.xfields:
        it["xfields"] = {c: {o: (t, "") for o, t in f.items()} for c, f in E.xfields.items()}
        it["xinfo"] = dict(E.xinfo)
    if ri:
        it["includes"] = [ri["header"]]
        if ri.get("extra"): it["classes"] = ri["extra"]
        if not ri["inhdr"]:
            it.update(cls=cls, decl=f"    {rt} {name}({', '.join(ri['types'])});", classinfo=(ri["base"], ri["vt"]),
                      fields={off: (t, "") for off, t in E.fields.items() if off not in ri["known"]})
        elif E.ownmore or any(off not in ri["known"] for off in E.fields): raise Unsupported("header class needs members")
        if E.ownmore: it.setdefault("more", {}).setdefault(cls, []).extend(E.ownmore)
        return it
    if member or E.fields or E.ownmore:
        it.update(cls=cls, decl=f"    {rt} {name}({params});" if member else None,
                  fields={off: (t, "") for off, t in E.fields.items()})
        it.setdefault("more", {})
        if E.ownmore: it["more"].setdefault(cls, []).extend(E.ownmore)
    return it

def ctor_info(a):
    """A vtable writer that is a ctor of one RTTI class whose base has an annotated out-of-line ctor (CTask family)."""
    global _C
    import slotsig
    from lowhang import classes, header_classes
    if _C is None: _C = (classes(), header_classes())
    C, H = _C
    owners = [c for c, r in C.items() if a in r["writers"]]
    if len(owners) != 1: return None
    c = owners[0]
    if c in H or not C[c]["bases"] or C[c]["bases"][0] not in H: return None
    b = C[c]["bases"][0]
    bctor = next((x for x, src, t, pre in match.annotations() if (pre or "").startswith(f"??0{b}@@")), None)
    if bctor is None: return None
    return dict(ctor=True, cls=c, base=b, vt=C[c]["vt"], inhdr=False, name=c, rt="", types=[], known=slotsig.fields(b),
                minoff=slotsig.basesize(b), header=slotsig.header_of(b), base_ctor=bctor)

DPRO = re.compile(r"push ebp ; mov ebp,esp ; push 0xffffffff ; push 0x[0-9a-f]+ ; mov eax,fs:0x0 ; push eax ; mov DWORD PTR fs:0x0,esp ; "
                  r"push ecx ; push esi ; mov esi,ecx ; mov DWORD PTR \[ebp-0x10\],esi ; mov DWORD PTR \[esi\],0x([0-9a-f]+)$")
DEPI = ["mov ecx,esi", "mov DWORD PTR [ebp-0x4],0xffffffff", None, "mov ecx,DWORD PTR [ebp-0xc]", "pop esi",
        "mov DWORD PTR fs:0x0,ecx", "mov esp,ebp", "pop ebp", "ret"]
def dtor_info(a):
    """The dtor of one RTTI class whose header base has an annotated out-of-line dtor (CTask family): EH frame, vtable
    store, body in state 0, base dtor call. The lifter gets the body between a plain `push esi; mov esi,ecx` frame."""
    global _C
    import slotsig
    from lowhang import classes, header_classes
    if _C is None: _C = (classes(), header_classes())
    C, H = _C
    owners = [c for c, r in C.items() if a in r["writers"]]
    if len(owners) != 1: return None
    c = owners[0]
    if c in H or not C[c]["bases"] or C[c]["bases"][0] not in H: return None
    b = C[c]["bases"][0]
    bd = next((x for x, src, t, pre in match.annotations() if (t or pre or "").startswith(f"??1{b}@@")), None)
    ins = match_body(a)
    if bd is None or len(ins) < 22: return None
    m = DPRO.fullmatch(" ; ".join(x for _, x in ins[:12]))
    tail = [x for _, x in ins[-9:]]
    if not m or int(m.group(1), 16) != C[c]["vt"] or tail[:2] + tail[3:] != DEPI[:2] + DEPI[3:] or tail[2] != f"call 0x{bd:x}": return None
    body = [(x, t) for x, t in ins[12:-9] if t != "mov DWORD PTR [ebp-0x4],0x0"]
    if any("ebp-0x" in t or "fs:" in t for _, t in body): return None
    e = ins[-9][0]
    new = [(a, "push ebp"), (a + 1, "mov ebp,esp"), (a + 3, "push esi"), (a + 4, "mov esi,ecx")] + body + [(e, "pop esi"), (e + 1, "pop ebp"), (e + 2, "ret")]
    return dict(dtor=True, cls=c, base=b, vt=C[c]["vt"], inhdr=False, name=c, rt="void", types=[], known=slotsig.fields(b),
                minoff=slotsig.basesize(b), header=slotsig.header_of(b), ins=new)

import slotsig
BASESZ = {c: slotsig.basesize(c) for c in slotsig.parse()}

_C = None
def rtti_info(a):
    """Slot signature for an own virtual slot of exactly one RTTI class whose base (or itself) is in a header."""
    global _C
    import slotsig
    from lowhang import classes, header_classes
    if _C is None: _C = (classes(), header_classes())
    C, H = _C
    owners = [(c, i) for c, r in C.items() for i, (inh, x) in enumerate(r["slots"]) if x == a and not inh]
    if len(owners) != 1: return None
    c, i = owners[0]
    inhdr = c in H
    b = c if inhdr else (C[c]["bases"][0] if C[c]["bases"] else None)
    extra = {}
    if not inhdr and b and b not in H:  # intermediate bases without a header: empty blocks, no fields
        for k, x in enumerate(C[c]["bases"]):
            if x in H: break
            if x not in C: return None
            extra[x] = (C[c]["bases"][k + 1] if k + 1 < len(C[c]["bases"]) else None, C[x]["vt"])
        hb = next((x for x in C[c]["bases"] if x in H), None)
        if hb is None: return None
        imm = b; b = hb
    else: imm = b
    if not b or b not in H: return None
    tab = slotsig.slots(b)
    if not tab or i >= len(tab) or not tab[i] or tab[i][0] == "~": return None
    nm, rt, types = tab[i]
    known = slotsig.fields(b)
    return dict(cls=c, base=None if inhdr else imm, vt=C[c]["vt"], inhdr=inhdr, name=nm, rt=rt, types=types,
                known=known, minoff=slotsig.basesize(b) if not extra else 1 << 30, header=slotsig.header_of(b), extra=extra)

def lift(a, ins, _):
    return L.lift(a, ins, ANN)
ANN = frozenset()

def main():
    argv = sys.argv[1:]
    dry = "--dry" in argv
    get = lambda k, d: argv[argv.index(k) + 1] if k in argv else d
    lo, hi = int(get("--lo", "401000"), 16), int(get("--hi", "77d704"), 16)
    maxn, jobs = int(get("--max", "100000")), int(get("--jobs", "4"))
    kinds = get("--kinds", "leaf,calls,calls-matched,thunk").split(",")
    os.environ.setdefault("HARVEST_SCRATCH", get("--scratch", "/tmp"))
    rows = units()
    ann = done()
    global ANN
    ANN = frozenset(ann)
    cands = []
    for l in open("build/lowhang/candidates.tsv").readlines()[1:]:
        p = l.rstrip("\n").split("\t")
        a = int(p[0], 16)
        if p[2] not in kinds or not (lo <= a < hi) or a in ann: continue
        if "vtw:" in p[6]:
            ci = dtor_info(a) or ctor_info(a)
            if ci: cands.append((a, p, ci))
            continue
        if "vslot:" in p[6] or "vinh:" in p[6]:
            ri = rtti_info(a)
            if not ri: continue
            cands.append((a, p, ri)); continue
        cands.append((a, p, None))
    cands = cands[:maxn]
    perfile = collections.defaultdict(list)
    unsup = collections.Counter()
    for a, p, ri in cands:
        ins = match_body(a)
        try:
            if ri and ri.get("dtor"): r, vs = L.lift(a, ri["ins"], ANN)
            else: r, vs = L.lift(a, ins, ANN, ctor=ri) if ri and ri.get("ctor") else lift(a, ins, None)
            if ri and ri.get("dtor"):
                if r.retn != 0 or not r.this: raise Unsupported("dtor ret")
                vs = [(m, True, 0) for m in ("void", "voidt", "voidb", "voidtb")]
            elif ri and ri.get("ctor"):
                if r.retn is None: raise Unsupported("ctor ret")
                vs = [("eax", True, r.retn // 4)]
            elif ri:
                if r.this is False and False: pass
                mode = {"void": "void", "bool": "bool", "float": "st", "double": "st"}.get(ri["rt"], "eax")
                vs = [(m, True, len(ri["types"])) for m in dict.fromkeys(v[0] for v in vs) if L.basemode(m) == mode]
                if (r.retn or 0) != 4 * len(ri["types"]) and r.retn is not None: raise Unsupported("slot arg count")
                if not vs: raise Unsupported("slot return kind")
        except Unsupported as e:
            unsup[str(e)[:40]] += 1; continue
        path, row = rowfile(a, "", rows)
        if claimed_by_other(path):
            if not dry: log_skip(a, int(p[1]), "-", "claimed (" + path + ")")
            continue
        perfile[path].append((a, r, vs, row, ri))
    print("unsupported:", unsup.most_common(60), file=sys.stderr)
    print(f"{sum(len(v) for v in perfile.values())} liftable in {len(perfile)} files", file=sys.stderr)
    if dry:
        for path, fs in sorted(perfile.items()):
            print("==", path)
            for a, r, vs, row, ri in fs:
                try: print(emit(a, r, vs[0], ri["cls"] if ri else f"CUnk_{row[0]:x}", ri)["defn"])
                except Unsupported as e: print(f"// 0x{a:x} unsupported {e}")
        return
    def do_file(path):
        key = path
        row = min(x[3] for x in perfile[path])
        todo = {a: (r, vs, rw, ri) for a, r, vs, rw, ri in perfile[path]}
        results, matched = {}, 0
        level = 0
        while todo:
            items, clsfields, gl = [], collections.defaultdict(dict), {}
            for a, (r, vs, rw, ri) in list(todo.items()):
                if level >= len(vs): results.setdefault(a, "no variant"); del todo[a]; continue
                if ri:
                    ri["have"] = existing_fields(path, ri["cls"])
                    try: it = emit(a, r, vs[level], ri["cls"], ri)
                    except Unsupported as e: results[a] = str(e); continue
                    if ri.get("dtor") and os.path.exists(path) and f"    ~{ri['cls']}() {{}}" in open(path).read().split("\n"):
                        # the class has an inline `~X() {}` (from a ctor generator): move it out of line, re-check ??_GX
                        it["replace"] = [(f"    ~{ri['cls']}() {{}}", f"    ~{ri['cls']}();")]
                        it["recheck"] = [x for x, src, t, pre in match.annotations() if os.path.relpath(src) == path and (t or "").startswith(f"??_G{ri['cls']}@@")]
                    have = existing_fields(path, ri["cls"])
                    f = it.get("fields", {})
                    if ri["inhdr"] and f: results[a] = "header class field"; del todo[a]; continue
                    if not (fields_fit({**have, **clsfields[ri["cls"]]}, f) and externs_fit(path, gl, it)):
                        results[a] = "class clash"; del todo[a]; continue
                    merge_fields(clsfields[ri["cls"]], f)
                    items.append(it); continue
                for k in range(1, 6):  # first placeholder class whose field types agree
                    cls = f"CUnk_{rw[0]:x}" + (f"_{k}" if k > 1 else "")
                    try: it = emit(a, r, vs[level], cls)
                    except Unsupported as e: it = ("next", str(e)); break  # this variant only: later ones (t, i, ..) may emit
                    have = existing_fields(path, cls)
                    f = it.get("fields", {})
                    xok = all(fields_fit({**existing_fields(path, xc), **clsfields[xc]}, xf) for xc, xf in it.get("xfields", {}).items())
                    if xok and fields_fit({**have, **clsfields[cls]}, f) and not (it.get("more", {}).get(cls) and k > 1) and externs_fit(path, gl, it):
                        merge_fields(clsfields[cls], f)
                        for xc, xf in it.get("xfields", {}).items(): merge_fields(clsfields[xc], xf)
                        if "cls" in it and not has_class(path, cls): it["classinfo"] = (None, f"placeholder: class unknown (row 0x{rw[0]:x})")
                        break
                else:
                    it = "class clash"
                if isinstance(it, tuple): results[a] = it[1]; continue
                if isinstance(it, str): results[a] = it; del todo[a]; continue
                items.append(it)
            if not items: level += 1; continue
            res = verify_and_merge(path, row, items, BASESZ)
            if os.environ.get("LEAFDBG"):
                for it in items: print(f"{it['addr']:x} level {level}: {res.get(it['addr'])}\n{it['defn']}", file=sys.stderr)
            for it in items:
                v = res.get(it["addr"])
                if v == "MATCH": matched += 1; del todo[it["addr"]]; results[it["addr"]] = v
                elif v == "claimed": del todo[it["addr"]]; results[it["addr"]] = v
                else: results[it["addr"]] = v
            level += 1
        return key, results, matched
    total = 0
    with cf.ThreadPoolExecutor(jobs) as ex:
        for path, results, m in ex.map(do_file, list(perfile)):
            total += m
            print(f"{path}: {m}/{len(results)}", file=sys.stderr)
            for a, v in results.items():
                if v != "MATCH": log_skip(a, None, v, "leaf.py: no variant matched")
    print(f"matched {total}", file=sys.stderr)

_ins = None
def match_body(a):
    """[(addr, text)] of function a (build/functions.tsv size, trailing int3 dropped)."""
    global _ins
    if _ins is None:
        import bisect, subprocess
        out = subprocess.run(["objdump", "-d", "-M", "intel", "--no-show-raw-insn", "--start-address=0x401000",
                              "--stop-address=0x77d704", match.EXE], capture_output=True, text=True).stdout
        _ins = {}
        for x in out.splitlines():
            m = re.match(r"\s+([0-9a-f]+):\t(.*)", x)
            if m: _ins[int(m.group(1), 16)] = re.sub(r"\s+", " ", m.group(2).strip())
        match_body.keys = sorted(_ins)
        match_body.size = {int(l.split("\t")[0], 16): int(l.split("\t")[1]) for l in open("build/functions.tsv")}
    import bisect
    ks = match_body.keys
    n = match_body.size.get(a, 0x40)
    i = bisect.bisect_left(ks, a)
    res = []
    while i < len(ks) and ks[i] < a + n:
        res.append((ks[i], _ins[ks[i]])); i += 1
    while res and res[-1][1] == "int3": res.pop()
    return res

def merge_fields(dst, f):
    from lowhang import bits_union
    for o, t in f.items():
        dst[o] = (bits_union(dst[o][0], t[0]) or t[0], "") if o in dst and dst[o][0].startswith("bits") else t

def fields_fit(have, new):
    """new fields agree with have: same type at the same offset, no partial overlap."""
    from lowhang import SIZES
    sz = lambda t: 4 if t.endswith("*") else SIZES.get(t, 4)
    from lowhang import bits_union
    def sz(t):
        m = re.search(r"_e[0-9a-f]+x([0-9a-f]+)\[1\]$", t)  # struct array element class (lift.py names it with its stride)
        if m: return int(m.group(1), 16)
        return int(t[4]) if t.startswith("bits") else (4 if t.endswith("*") else SIZES.get(t.split("[")[0], 4))
    for o, (t, _) in new.items():
        if o in have:
            if have[o][0] != t and not bits_union(have[o][0], t) and not (have[o][0] == "void*" and t.endswith("*")): return False  # merge: a known type beats void*
            continue
        for o2, (t2, _) in have.items():
            if o2 < o + sz(t) and o < o2 + sz(t2): return False
        for o2, (t2, _) in new.items():
            if o2 != o and o2 < o + sz(t) and o < o2 + sz(t2): return False
    return True

def externs_fit(path, gl, it):
    """the item's extern declarations agree with the file's and this round's (same name, same line)."""
    if not gl and os.path.exists(path):
        for l in open(path).read().split("\n"):
            m = re.search(r"\b((?:g|Func)_[0-9a-f]+)\b", l)
            if m and l.rstrip().endswith(m.group(1)[m.group(1).index("_") + 1:]) and ("extern" in l or "Func_" in l) and "//" in l: gl[m.group(1)] = l
        gl["__loaded"] = 1
    exts = it.get("externs", [])
    for n, l in enumerate(exts):  # a global the file declares as a scalar used as an array here, or the reverse
        m = re.fullmatch(r"extern (.+?) (g_[0-9a-f]+)(\[\])?; // (0x[0-9a-f]+)", l)
        if not m or m.group(2) not in gl: continue
        t, g, arr = m.group(1), m.group(2), m.group(3)
        if arr and gl[g].strip() == f"extern {t} {g}; // {m.group(4)}":
            it["defn"] = re.sub(rf"\b{g}\b", f"(&{g})", it["defn"]); exts[n] = gl[g].strip()
        elif not arr and gl[g].strip() == f"extern {t} {g}[]; // {m.group(4)}":
            it["defn"] = re.sub(rf"\b{g}\b(?!\[)", f"{g}[0]", it["defn"]); exts[n] = gl[g].strip()
    new = {}
    for l in it.get("externs", []) + [d.strip() for ds in it.get("more", {}).values() for d in ds]:
        m = re.search(r"\b((?:g|Func)_[0-9a-f]+)\b", l)
        if not m or l.startswith("class "): continue
        if gl.get(m.group(1), l).strip() != l.strip(): return False
        new[m.group(1)] = l
    gl.update(new)
    return True

def has_class(path, cls):
    return os.path.exists(path) and re.search(rf"^class {cls} ", open(path).read(), re.M) is not None

def existing_fields(path, cls):
    if not os.path.exists(path): return {}
    s = open(path).read()
    m = re.search(rf"^class {cls} [^\n]*\n(.*?)^}};", s, re.M | re.S)
    if not m: return {}
    out = {int(o, 16): (t.strip() + d, "") for t, o, d in re.findall(r"^    (.+?)\s*\bfield_([0-9a-f]+)(\[\w*\])?;", m.group(1), re.M)}
    from lowhang import BITF, UNIT, bits_union
    for l in m.group(1).split("\n"):
        b = BITF.match(l)
        if b:
            o = int(b.group(2), 16); t = f"bits{UNIT[b.group(1)]}:{b.group(3)}+{b.group(4)}"
            out[o] = (bits_union(out[o][0], t) if o in out else t, "")
    return out

SKIP = "build/lowhang/skipped.tsv"
def log_skip(a, size, best, reason):
    import threading
    with open(SKIP, "a") as f:
        f.write(f"{a:x}\t{size if size is not None else '-'}\t{best}\t{reason}\n")

if __name__ == "__main__":
    main()
