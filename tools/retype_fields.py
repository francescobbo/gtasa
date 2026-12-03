#!/usr/bin/env python3
"""Declare integer fields that hold pointers as pointers (fieldify.py --retyped lists them), and fix their users.

    python3 -I tools/retype_fields.py --plan  [CLASS::field ...]   decisions + every use classified; no edits
    python3 -I tools/retype_fields.py --apply [CLASS::field ...]   header declarations + source rewrites

Why: code reads these fields as `*(T**)&p->field`: right on 32-bit (both 4 bytes), but on 64-bit a pointer is 8 bytes
and the int field is 4. The field must be declared as a pointer. Changing the declaration is silent for arithmetic
(`p->f + 4` scales by sizeof(*f) once f is a pointer) so EVERY use of the field is classified, not only the deref form:

  deref    `*(T**)&p->f`           -> `((T*)p->f)`  (just `p->f` when T* is the field's type)
  assign   `p->f = RHS` or `*(T**)&p->f = RHS` -> `p->f = (FieldT)(intptr_t)(RHS)` (`(FieldT)(RHS)` for a pointer RHS)
  wrap     `p->f` as an operand of + - * / % << >> & | ^ < > <= >= or unary - ~: `((intptr_t)p->f)`: the same bits on
           x86, an integer on 64-bit, so the arithmetic keeps its meaning
  manual   `p->f++`, `p->f += K` (compound assignments): listed, not rewritten
  keep     everything else (==, !=, truthiness, passing it on, `&p->f` for RegisterReference...)

The field's type: from the readers' pointee types. char/void are generic. One specific class -> that class; several
classes where one derives from all the others (build/classes.tsv bases) -> the most derived; scalar pointee (int, float
...) -> `int*`...; only char -> `char*`; anything else -> `void*`. Arrays and pad_ slots (`field_7c[36]`, `pad_0[]`) are
listed, not changed: splitting a pad needs its layout. A declaration the tool cannot find as a plain `int name;` line is
listed too.

After --apply: compile every edited unit; the gate (rename.py --verify, relocs.py, declcheck.py) decides.
"""
import collections, os, re, subprocess, sys
from concurrent.futures import ProcessPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import fieldify as F  # noqa: E402

OUT = os.path.join(ROOT, "build", "fieldify")
GENERIC = {"char", "void", "unsigned char", "signed char"}
SCALARS = {"int", "unsigned int", "unsigned", "short", "unsigned short", "float", "double", "long", "unsigned long"}
ARITH = None


def bases():
    """class -> set of all ancestors, from build/classes.tsv."""
    direct = {}
    p = os.path.join(ROOT, "build", "classes.tsv")
    if os.path.exists(p):
        for l in list(open(p))[1:]:
            f = l.rstrip("\n").split("\t")
            direct[f[0]] = [b for b in f[3].split(",") if b]
    anc = {}

    def up(c, seen=()):
        if c in anc:
            return anc[c]
        out = set()
        for b in direct.get(c, []):
            if b not in seen:
                out |= {b} | up(b, seen + (c,))
        anc[c] = out
        return out
    for c in list(direct):
        up(c)
    return anc


def header_class(c):
    """Is class/struct c defined in a header under include/ (not only in one unit's .cpp)?"""
    out = subprocess.run(["grep", "-rlE", rf"^\s*(struct|class)\s+{re.escape(c)}\b[^;]*\{{", "include"], cwd=ROOT,
                         capture_output=True, text=True).stdout.split()
    return bool(out)


def decide(types, anc):
    """pointee types read (with repeats) -> (FieldT or None, note).
    Classes on one inheritance chain: the most frequent wins (ties: the most derived), because a reader that casts to a
    subclass only downcasts. A class defined only in a .cpp (a per-unit placeholder) counts as generic."""
    t = list(types)
    cnt = collections.Counter(t)
    specific = sorted({x for x in t if x not in GENERIC and x not in SCALARS and re.match(r"^[A-Za-z_]\w*$", x)})
    placeholders = [c for c in specific if not header_class(c)]
    specific = [c for c in specific if c not in placeholders]
    scalars = sorted({x for x in t if x in SCALARS})
    if specific:
        def related(a, b):
            return a == b or a in anc.get(b, set()) or b in anc.get(a, set())
        if not all(related(a, b) for a in specific for b in specific):
            return "void*", "unrelated classes " + "/".join(specific)
        depth = lambda c: len(anc.get(c, set()))
        best = max(specific, key=lambda c: (cnt[c], depth(c)))
        note = "most frequent of " + "/".join(f"{c} {cnt[c]}" for c in specific) if len(specific) > 1 else ""
        return best + "*", note
    if scalars:
        return (scalars[0] + "*", "") if len(scalars) == 1 and not (set(t) & GENERIC) and not placeholders else ("void*", "mixed scalars")
    if placeholders and not set(t) & GENERIC:
        return "void*", "only a per-unit placeholder class " + "/".join(placeholders)
    if set(t) <= {"char", "unsigned char", "signed char"}:
        return "char*", ""
    return "void*", "char/void readers" + (" + placeholder " + "/".join(placeholders) if placeholders else "")


def targets_from_sites():
    """{(owner, field): [pointee types]} and the arrays/pads, from build/fieldify/sites.tsv retyped rows."""
    pat = re.compile(r"\*\(\s*(.+?)\s*\*\s*\*\s*\)\s*&\s*(.+)")
    t = collections.defaultdict(list)
    arrays = collections.Counter()
    for l in open(os.path.join(OUT, "sites.tsv")):
        f = l.rstrip("\n").split("\t")
        if len(f) > 4 and f[1] == "retyped-ptr-in-int":
            m = pat.match(f[4])
            if not m:
                continue
            expr = m.group(2)
            name = re.sub(r"^.*(->|\.)", "", expr.split("[")[0])
            if "[" in expr:
                arrays[(f[2], name)] += 1
            else:
                t[(f[2], name)].append(re.sub(r"\s+", " ", m.group(1)).strip())
    return t, arrays


# ----------------------------------------------------------------------------- AST pass

ARITH_OPS = None


INTKINDS = None


def is_int(t):
    """Is the (canonical) type an integer type? (not a pointer: those need no wrap)"""
    k = F.canon(t).kind.name
    return k in ("INT", "UINT", "LONG", "ULONG", "SHORT", "USHORT", "CHAR_S", "CHAR_U", "SCHAR", "UCHAR", "LONGLONG",
                 "ULONGLONG", "BOOL", "ENUM")


def contains(outer, inner):
    return outer.extent.start.offset <= inner.extent.start.offset and inner.extent.end.offset <= outer.extent.end.offset


def classify(parents, c):
    """Context of the member expression c: ('deref', outer cursor, pointer type of the deref) | ('assign', assign cursor,
    side) | ('wrap',) | ('manual', why) | ('keep',)."""
    ci = F.ci
    K = F.K

    def meaningful(i):
        while i >= 0 and parents[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            i -= 1
        return i
    i = meaningful(len(parents) - 1)
    if i < 0:
        return ("keep",)
    p = parents[i]
    try:
        toks = [t.spelling for t in p.get_tokens()] if p.kind == K.UNARY_OPERATOR else []
    except Exception:
        toks = []
    # `*(T**)&c`
    if p.kind == K.UNARY_OPERATOR and toks[:1] == ["&"]:
        j = meaningful(i - 1)
        if j >= 0 and F.is_cast(parents[j]):
            k = meaningful(j - 1)
            if k >= 0 and parents[k].kind == K.UNARY_OPERATOR:
                kt = [t.spelling for t in parents[k].get_tokens()]
                if kt[:1] == ["*"] and F.canon(parents[j].type).kind == ci.TypeKind.POINTER:
                    outer = parents[k]
                    # is the deref the left side of an assignment?
                    m = meaningful(k - 1)
                    if m >= 0 and parents[m].kind == K.BINARY_OPERATOR:
                        try:
                            op = parents[m].binary_operator
                        except Exception:
                            op = None
                        kids = list(parents[m].get_children())
                        if op == ci.BinaryOperator.Assign and kids and kids[0].extent.start.offset == outer.extent.start.offset:
                            return ("assign", parents[m], "deref")
                        if op is not None and op.name in COMPOUND and kids and kids[0].extent.start.offset == outer.extent.start.offset:
                            return ("manual", "compound assignment through the deref")
                    if m >= 0 and parents[m].kind == K.UNARY_OPERATOR:
                        mt = [t.spelling for t in parents[m].get_tokens()]
                        if mt[:1] in (["+"],) or "++" in mt[:1] or "--" in mt[:1] or mt[-1:] in (["++"], ["--"]):
                            return ("manual", "increment through the deref")
                    return ("deref", outer, F.canon(outer.type))
        return ("keep",)
    if p.kind == K.CALL_EXPR:
        args = list(p.get_arguments())
        idx = next((n for n, a in enumerate(args) if contains(a, c)), None)
        ref = p.referenced
        if idx is not None and ref is not None:
            params = list(ref.get_arguments())
            if idx < len(params) and is_int(params[idx].type):
                return ("wrap",)   # an int parameter takes the pointer's bits (the callee is the next thing to retype)
        return ("keep",)
    if p.kind == K.VAR_DECL and is_int(p.type):
        return ("wrap",)
    if p.kind == K.RETURN_STMT:
        for q in reversed(parents[:i]):
            if q.kind in (K.FUNCTION_DECL, K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR):
                if is_int(q.result_type):
                    return ("wrap",)
                break
        return ("keep",)
    if F.is_cast(p):
        # `(unsigned)p->f = x`, `(char*)p->f = x`: a cast used as the left side of an assignment (a draft artefact)
        j = meaningful(i - 1)
        if j >= 0 and parents[j].kind == K.BINARY_OPERATOR:
            try:
                aop = parents[j].binary_operator
            except Exception:
                aop = None
            kk = list(parents[j].get_children())
            if aop == ci.BinaryOperator.Assign and kk and contains(kk[0], c) and not contains(kk[1], c):
                return ("assign", parents[j], "member")
        return ("keep",)
    if p.kind == K.BINARY_OPERATOR:
        try:
            op = p.binary_operator
        except Exception:
            return ("keep",)
        kids = list(p.get_children())
        is_lhs = bool(kids) and kids[0].extent.start.offset == c.extent.start.offset and kids[0].extent.end.offset == c.extent.end.offset
        if op == ci.BinaryOperator.Assign and is_lhs:
            return ("assign", p, "member")
        if op.name in COMPOUND and is_lhs:
            return ("manual", "compound assignment")
        if op.name in ARITH_NAMES:
            return ("wrap",)
        if op.name in ("EQ", "NE") and len(kids) == 2:
            other = kids[1] if contains(kids[0], c) else kids[0]
            if is_int(F.strip(other).type):
                return ("wrap",)
        if op == ci.BinaryOperator.Assign and len(kids) == 2 and contains(kids[1], c) and not contains(kids[0], c):
            if is_int(F.strip(kids[0]).type):
                return ("wrap",)   # an integer variable takes the pointer's bits
        return ("keep",)
    if p.kind == K.UNARY_OPERATOR:
        if toks[:1] in (["-"], ["~"]):
            return ("wrap",)
        if toks[:1] in (["++"], ["--"]) or toks[-1:] in (["++"], ["--"]):
            return ("manual", "increment")
    if p.kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
        return ("manual", "compound assignment")
    return ("keep",)


COMPOUND = {"AddAssign", "SubAssign", "MulAssign", "DivAssign", "RemAssign", "ShlAssign", "ShrAssign", "AndAssign",
            "OrAssign", "XorAssign"}
ARITH_NAMES = {"Add", "Sub", "Mul", "Div", "Rem", "Shl", "Shr", "And", "Or", "Xor", "LT", "GT", "LE", "GE"}


def scan_unit(args):
    """-> list of use dicts for the targets in one unit (headers included once, by absolute path)."""
    path, targets = args
    F.init()
    gates = F.gate_flags()
    cargs = [a for a in F.layout_flags(gates) if a not in ("-fsyntax-only",)] + F.RESOURCE_ARGS
    tu = F.ci.Index.create().parse(path, args=cargs, options=F.ci.TranslationUnit.PARSE_DETAILED_PROCESSING_RECORD)
    if any(d.severity >= F.ci.Diagnostic.Error for d in tu.diagnostics):
        return []
    K = F.K
    uses = []
    texts = {}

    def text(f):
        if f not in texts:
            texts[f] = open(f, encoding="latin-1").read()
        return texts[f]

    def visit(c, parents):
        loc = c.location
        if loc.file is not None and not os.path.realpath(loc.file.name).startswith(ROOT):
            return
        if c.kind == K.MEMBER_REF_EXPR and c.referenced is not None and c.referenced.kind == K.FIELD_DECL:
            owner = c.referenced.semantic_parent.spelling if c.referenced.semantic_parent is not None else ""
            key = (owner, c.referenced.spelling)
            if key in targets and c.extent.start.file is not None:
                f = os.path.realpath(c.extent.start.file.name)
                ctx = classify(parents, c)
                d = {"key": key, "file": f, "line": c.extent.start.line, "ctx": ctx[0]}
                d["mem"] = (c.extent.start.offset, c.extent.end.offset)
                if ctx[0] in ("deref", "assign"):
                    cur = ctx[1]
                    d["outer"] = (cur.extent.start.offset, cur.extent.end.offset)
                    if ctx[0] == "deref":
                        d["ptype"] = ctx[2].spelling
                    else:
                        kids = list(cur.get_children())
                        rhs = F.strip(kids[1])
                        d["rhs"] = (rhs.extent.start.offset, rhs.extent.end.offset)
                        d["rhs_ptr"] = F.canon(rhs.type).kind == F.ci.TypeKind.POINTER
                        d["side"] = ctx[2]
                if ctx[0] == "manual":
                    d["why"] = ctx[1]
                uses.append(d)
        for k in c.get_children():
            visit(k, parents + [c])

    for c in tu.cursor.get_children():
        visit(c, [])
    return uses


# ----------------------------------------------------------------------------- driver

def find_decl(owner, name):
    """(path, line index) of a plain `<intlike> name;` declaration inside class owner, else None."""
    pat = rf"^\s*(struct|class)\s+{re.escape(owner)}\b[^;]*\{{"
    files = subprocess.run(["grep", "-rlE", pat, "include", "src"], cwd=ROOT, capture_output=True, text=True).stdout.split()
    if len(files) != 1:
        return None
    path = os.path.join(ROOT, files[0])
    lines = open(path, encoding="latin-1").read().split("\n")
    start = next((i for i, l in enumerate(lines) if re.match(pat, l)), None)
    if start is None:
        return None
    depth = 0
    decl = re.compile(rf"^(\s*)(unsigned int|unsigned|int|long|unsigned long|intptr_t|uintptr_t|int32_t|uint32_t|DWORD)\s+({re.escape(name)})\s*;(.*)$")
    for j in range(start, len(lines)):
        depth += lines[j].count("{") - lines[j].count("}")
        m = decl.match(lines[j])
        if m:
            return path, j, m
        if depth <= 0 and j > start:
            break
    return None


def main():
    argv = sys.argv[1:]
    apply = "--apply" in argv
    wanted = {a for a in argv if "::" in a}
    anc = bases()
    t, arrays = targets_from_sites()
    plan = {}
    for (owner, name), types in sorted(t.items(), key=lambda kv: -len(kv[1])):
        if wanted and f"{owner}::{name}" not in wanted:
            continue
        ft, note = decide(types, anc)
        d = find_decl(owner, name)
        plan[(owner, name)] = {"type": ft, "note": note, "decl": d, "n": len(types), "types": collections.Counter(types)}
    print(f"{len(plan)} scalar fields, {sum(arrays.values())} sites in {len(arrays)} array/pad fields (listed, not changed)")
    ok = {k: v for k, v in plan.items() if v["decl"]}
    for k, v in plan.items():
        if not v["decl"]:
            print(f"  no plain declaration: {k[0]}::{k[1]} ({v['n']} sites)")
    # the source scan: every unit (cached: --cached reuses build/fieldify/retype-uses.pkl while the files are unchanged)
    import hashlib, pickle
    cache = os.path.join(OUT, "retype-uses.pkl")
    uses = None
    if "--cached" in argv and os.path.exists(cache):
        c = pickle.load(open(cache, "rb"))
        stale = [f for f, h in c["hash"].items() if not os.path.exists(f) or hashlib.sha1(open(f, "rb").read()).hexdigest() != h]
        if stale:
            sys.exit(f"retype_fields: {len(stale)} scanned files changed since the cached scan (e.g. {stale[0]}): rescan without --cached")
        uses = c["uses"]
    if uses is None:
        files = F.sources()
        uses = []
        with ProcessPoolExecutor(os.cpu_count()) as ex:
            for i, r in enumerate(ex.map(scan_unit, [(f, set(ok)) for f in files], chunksize=1), 1):
                uses.extend(r)
                if i % 20 == 0 or i == len(files):
                    print(f"[scan] {i}/{len(files)}", file=sys.stderr, flush=True)
        touched = {u["file"] for u in uses}
        pickle.dump({"uses": uses, "hash": {f: hashlib.sha1(open(f, "rb").read()).hexdigest() for f in touched}}, open(cache, "wb"))
    seen = set()
    uniq = []
    for u in uses:
        k = (u["file"], u["mem"], u["ctx"])
        if k not in seen:
            seen.add(k)
            uniq.append(u)
    proven_int = {u["key"] for u in uniq if u["ctx"] == "manual"}
    for k in sorted(proven_int):
        if k in ok:
            print(f"  skipped (incremented/compound-assigned: an integer, not a pointer): {k[0]}::{k[1]}")
            del ok[k]
    uniq = [u for u in uniq if u["key"] in ok]
    byctx = collections.Counter(u["ctx"] for u in uniq)
    print("uses:", dict(byctx))
    with open(os.path.join(OUT, "retype-plan.tsv"), "w") as o:
        o.write("field\ttype\tnote\tdeclared_in\tsites\treaders\n")
        for (ow, nm), v in plan.items():
            o.write(f"{ow}::{nm}\t{v['type']}\t{v['note']}\t{os.path.relpath(v['decl'][0], ROOT) if v['decl'] else ''}\t{v['n']}\t{dict(v['types'])}\n")
    for u in uniq:
        if u["ctx"] == "manual":
            print(f"  manual: {os.path.relpath(u['file'], ROOT)}:{u['line']} {u['key'][0]}::{u['key'][1]} ({u['why']})")
    if not apply:
        return 0
    # ---- edits
    edits = collections.defaultdict(list)
    texts = {}

    def txt(f):
        if f not in texts:
            texts[f] = open(f, encoding="latin-1").read()
        return texts[f]
    for u in uniq:
        v = ok[u["key"]]
        ft = v["type"]
        s = txt(u["file"])
        mem = s[u["mem"][0]:u["mem"][1]]
        if u["ctx"] == "wrap":
            edits[u["file"]].append((u["mem"][0], u["mem"][1], f"((intptr_t){mem})"))
        elif u["ctx"] == "deref":
            pt = u["ptype"].replace("const ", "")
            same = re.sub(r"\s+", "", pt) == re.sub(r"\s+", "", ft)
            edits[u["file"]].append((u["outer"][0], u["outer"][1], mem if same else f"(({pt}){mem})"))
        elif u["ctx"] == "assign":
            rhs = s[u["rhs"][0]:u["rhs"][1]]
            cast = f"({ft})" if u["rhs_ptr"] else f"({ft})(intptr_t)"
            edits[u["file"]].append((u["outer"][0], u["outer"][1], f"{mem} = {cast}({rhs})"))
    changed = []
    for f, es in edits.items():
        es = sorted(set(es), reverse=True)
        # drop an edit nested inside a bigger one
        keep = []
        for e in es:
            if not any(o is not e and o[0] <= e[0] and e[1] <= o[1] and (o[0], o[1]) != (e[0], e[1]) for o in es):
                keep.append(e)
        s = txt(f)
        last = len(s) + 1
        for a, b, new in sorted(keep, reverse=True):
            if b > last:
                continue  # overlaps an edit already applied
            s = s[:a] + new + s[b:]
            last = a
        open(f, "w", encoding="latin-1").write(s)
        changed.append(f)
    # ---- headers: re-find each declaration in the current text (earlier edits shift line numbers), then add the
    # forward declarations the new pointer types need
    fwd = collections.defaultdict(set)   # header path -> {(class kw, name, owner)}
    for (ow, nm), v in ok.items():
        path = v["decl"][0]
        s = open(path, encoding="latin-1").read()
        pat = re.compile(rf"^(\s*)(?:unsigned int|unsigned|int|long|unsigned long|intptr_t|uintptr_t|int32_t|uint32_t|DWORD)\s+({re.escape(nm)})\s*;(.*)$", re.M)
        ms = list(pat.finditer(s))
        # the declaration inside the owner class: the match closest after the class header
        m0 = re.search(rf"^\s*(?:struct|class)\s+{re.escape(ow)}\b[^;]*\{{", s, re.M)
        cand = [m for m in ms if m0 and m.start() > m0.start()]
        if not cand:
            print(f"  header edit skipped (declaration moved): {ow}::{nm}")
            continue
        m = cand[0]
        s = s[:m.start()] + f"{m.group(1)}{v['type']} {m.group(2)};{m.group(3)}" + s[m.end():]
        open(path, "w", encoding="latin-1").write(s)
        changed.append(path)
        cls = v["type"].rstrip("*")
        if re.match(r"^[A-Za-z_]\w*$", cls) and cls not in GENERIC | SCALARS:
            fwd[path].add((cls, ow))
    for path, items in fwd.items():
        s = open(path, encoding="latin-1").read()
        for cls, ow in sorted(items):
            if re.search(rf"\b(class|struct)\s+{cls}\b", s):
                continue
            m2 = re.search(rf"^\s*(?:struct|class)\s+{re.escape(ow)}\b[^;]*\{{", s, re.M)
            if m2:
                s = s[:m2.start()] + f"struct {cls};\n" + s[m2.start():]
        open(path, "w", encoding="latin-1").write(s)
    print(f"edited {len(set(changed))} files")
    return 0


if __name__ == "__main__":
    sys.exit(main())
