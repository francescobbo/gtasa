#!/usr/bin/env python3
"""Evidence for the class of a char*/int variable that holds a class pointer (fieldify's base-charptr-var / base-int-var).

    python3 -I tools/fieldify.py --suggest [FILE...]     -> build/fieldify/suggest.tsv + a summary

One row per variable that is the base of at least one raw-offset access `*(T*)((char*)v + K)` (or `(intptr_t)v + K`):
file:line of its declaration, name, enclosing function, kind (charptr | int), number of accesses, the evidence
and a verdict.

Evidence for "v is a CFoo*" (each counted, with its source):
  init    `char* v = (char*)expr`  where expr is a pointer to CFoo (a call returning CFoo*, a field, `this`)
  assign  `v = (char*)expr`        same, after the declaration
  cast    `(CFoo*)v` / `(CFoo*)(intptr_t)v` / `((CFoo*)v)->m` anywhere in the function
Every candidate class is then tested against the offsets: an access (K, size) fits when fieldify.resolve finds a
field of that size at K. The verdict:
  single          one candidate class and every access fits it         -> safe to type the variable
  single-partial  one class fits some accesses (missing fields, or reads of a subclass)
  ambiguous       several classes fit and nothing says which (a variable reused for different objects)
  nofit           evidence names classes but none has the fields at those offsets
  none            no evidence on the variable itself: column `from` says which field it was read from (the class is
                  then a property of that FIELD: retype the field, not the variable), a human or the Sonnet pass decides
A candidate no access fits (a cast to a too-small base view such as CPlaceable) is ignored; when base and subclass both
fit every access, the class named by init/assign evidence wins.
A placeholder class (sizeof <= 1) never counts as a candidate: it is what the retyping is meant to remove.

Not changed: this tool only reports. The typed local `CFoo* self = (CFoo*)v;` / `(char*)self + K` rewrite is a
separate step (signatures never change: a parameter gets a typed local at the top of the function).
"""
import collections, os, sys
from concurrent.futures import ProcessPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import fieldify as F  # noqa: E402

OUT = os.path.join(ROOT, "build", "fieldify")
CHARS = ("CHAR_S", "CHAR_U", "SCHAR", "UCHAR")
INTS = ("INT", "UINT", "LONG", "ULONG")


def var_ref(e):
    """The DECL_REF_EXPR of a variable under casts/parens, if e is just that variable (possibly cast): else None."""
    e = F.strip(e)
    while e is not None and F.is_cast(e):
        e = F.strip(F.operand(e))
    if e is not None and e.kind == F.K.DECL_REF_EXPR and e.referenced is not None \
            and e.referenced.kind in (F.K.VAR_DECL, F.K.PARM_DECL):
        return e
    return None


def var_kind(decl):
    t = F.canon(decl.type)
    if t.kind == F.ci.TypeKind.POINTER and F.canon(t.get_pointee()).kind.name in CHARS:
        return "charptr"
    if t.kind.name in INTS:
        return "int"
    return None


def raw_access(u):
    """UNARY_OPERATOR `*(T*)(B +/- K)` whose B is a plain char*/int variable (no class base): (var ref, K, size) or None."""
    kids = list(u.get_children())
    if len(kids) != 1:
        return None
    inner = F.strip(kids[0])
    it = F.canon(inner.type)
    if it.kind != F.ci.TypeKind.POINTER or F.canon(it.get_pointee()).spelling != F.canon(u.type).spelling:
        return None
    if not F.is_cast(inner):
        return None
    add = F.strip(F.operand(inner))
    if add is None or add.kind != F.K.BINARY_OPERATOR:
        return None
    try:
        op = add.binary_operator
    except Exception:
        return None
    if op not in (F.ci.BinaryOperator.Add, F.ci.BinaryOperator.Sub):
        return None
    a, b = list(add.get_children())
    kv, other = F.int_value(b), a
    if kv is None and op == F.ci.BinaryOperator.Add:
        kv, other = F.int_value(a), b
    if kv is None:
        return None
    if op == F.ci.BinaryOperator.Sub:
        kv = -kv
    ref = var_ref(other)
    if ref is None or var_kind(ref.referenced) is None:
        return None
    # `(char*)v` / `(intptr_t)v` / a bare char* or int variable only: pointer arithmetic on other pointers scales
    ot = F.canon(F.strip(other).type)
    if ot.kind == F.ci.TypeKind.POINTER and F.canon(ot.get_pointee()).kind.name not in CHARS:
        return None
    return ref, kv, F.canon(u.type).get_size()


def class_of(expr):
    """The record type of a pointer-to-class expression (looking through casts), a call result or `this` included."""
    x = F.strip(expr)
    while x is not None and F.is_cast(x):
        r = F.record_of_pointer(x.type)
        if r is not None:
            return r
        x = F.strip(F.operand(x))
    if x is not None:
        return F.record_of_pointer(x.type)
    return None


def field_origin(expr):
    """`class::field (+0xK)` when expr reads a pointer out of a field: `x->f` or the raw `*(T*)((char*)p + K)`; else None."""
    x = F.strip(expr)
    while x is not None and F.is_cast(x):
        x = F.strip(F.operand(x))
    if x is None:
        return None
    if x.kind == F.K.MEMBER_REF_EXPR and x.referenced is not None:
        owner = x.referenced.semantic_parent
        return f"{owner.spelling if owner is not None else '?'}::{x.spelling}"
    if x.kind == F.K.CALL_EXPR and x.referenced is not None:   # a function declared to return char*/int
        kids = list(x.get_children())
        callee = F.strip(kids[0]) if kids else None
        if callee is not None and callee.kind == F.K.MEMBER_REF_EXPR:   # a method: name the object (which pool?)
            ck = list(callee.get_children())
            obj = F.strip(ck[0]) if ck else None
            recv = obj.spelling if obj is not None and obj.spelling else "?"
            return f"call {x.referenced.spelling}@{recv}"
        return "call " + x.referenced.spelling
    if x.kind == F.K.ARRAY_SUBSCRIPT_EXPR:
        kids = list(x.get_children())
        b = F.strip(kids[0]) if kids else None
        return "array " + (b.spelling if b is not None and b.spelling else "?")
    if x.kind == F.K.DECL_REF_EXPR and x.referenced is not None and x.referenced.kind in (F.K.VAR_DECL, F.K.PARM_DECL):
        return ("global " if x.referenced.semantic_parent is not None and x.referenced.semantic_parent.kind == F.K.TRANSLATION_UNIT
                else "var ") + x.spelling
    if x.kind == F.K.UNARY_OPERATOR:
        m = F.match_deref(x)
        if m is not None and m[0] is not None and len(m) == 4:   # (cast, base, record, K): a class-typed base
            return f"{m[2].spelling}+{hex(m[3])}"
    return None


def suggest_unit(path):
    """[row dict] for one unit: every variable used as a raw-offset base in a function of this file."""
    F.init()
    gates = F.gate_flags()
    args = [a for a in F.layout_flags(gates) if a not in ("-fsyntax-only",)] + F.RESOURCE_ARGS
    tu = F.ci.Index.create().parse(path, args=args, options=F.ci.TranslationUnit.PARSE_DETAILED_PROCESSING_RECORD)
    if any(d.severity >= F.ci.Diagnostic.Error for d in tu.diagnostics):
        return []
    rows = []
    fn_kinds = (F.K.FUNCTION_DECL, F.K.CXX_METHOD, F.K.CONSTRUCTOR, F.K.DESTRUCTOR)

    def in_file(c):
        return c.location.file is not None and os.path.realpath(c.location.file.name) == os.path.realpath(path)

    def do_function(fn):
        name = fn.spelling
        if fn.semantic_parent is not None and fn.semantic_parent.kind in (F.K.CLASS_DECL, F.K.STRUCT_DECL):
            name = fn.semantic_parent.spelling + "::" + name
        vars_ = {}   # dkey -> info

        def info(decl):
            k = F.dkey(decl)
            if k not in vars_:
                vars_[k] = {"decl": decl, "acc": [], "ev": collections.Counter(), "cls": {}, "origin": collections.Counter()}
            return vars_[k]

        def note(decl, rec, src):
            if rec is not None and F.canon(rec).get_size() > 1:
                i = info(decl)
                i["ev"][(rec.spelling, src)] += 1
                i["cls"][rec.spelling] = F.canon(rec)

        def walk(c):
            if c.kind == F.K.UNARY_OPERATOR:
                a = raw_access(c)
                if a is not None:
                    info(a[0].referenced)["acc"].append((a[1], a[2], c.location.line))
            elif F.is_cast(c):
                rec = F.record_of_pointer(c.type)
                if rec is not None:
                    ref = var_ref(F.operand(c)) if F.operand(c) is not None else None
                    if ref is not None and var_kind(ref.referenced) is not None:
                        note(ref.referenced, rec, "cast")
            elif c.kind == F.K.VAR_DECL and var_kind(c) is not None:
                inits = [k for k in c.get_children() if k.kind.is_expression()]
                if len(inits) == 1:
                    note(c, class_of(inits[0]), "init")
                    fo = field_origin(inits[0])
                    if fo:
                        info(c)["origin"][fo] += 1
            elif c.kind == F.K.BINARY_OPERATOR:
                try:
                    isassign = c.binary_operator == F.ci.BinaryOperator.Assign
                except Exception:
                    isassign = False
                if isassign:
                    kids = list(c.get_children())
                    if len(kids) == 2:
                        ref = var_ref(kids[0]) if F.strip(kids[0]).kind == F.K.DECL_REF_EXPR else None
                        if ref is not None and var_kind(ref.referenced) is not None:
                            note(ref.referenced, class_of(kids[1]), "assign")
                            fo = field_origin(kids[1])
                            if fo:
                                info(ref.referenced)["origin"][fo] += 1
            for k in c.get_children():
                walk(k)

        walk(fn)
        for i in vars_.values():
            if not i["acc"]:
                continue
            decl = i["decl"]
            cands = collections.OrderedDict()
            for (cls, src), n in sorted(i["ev"].items()):
                cands.setdefault(cls, []).append(f"{src} x{n}")
            fits = {}
            for cls in cands:
                rt = i["cls"][cls]
                ok = sum(1 for k, s, _ in i["acc"] if F.resolve(rt, k, s)[0] is not None)
                fits[cls] = ok
            n = len(i["acc"])
            viable = [c for c in cands if fits[c] > 0]   # a class no access fits is a cast to a too-small view, not the class
            full = [c for c in viable if fits[c] == n]
            from_init = {cls for (cls, src) in i["ev"] if src in ("init", "assign")}
            if not cands:
                verdict = "none"
            elif not viable:
                verdict = "nofit"           # evidence names classes, none has the fields (wrong class or a subclass)
            elif len(full) == 1:
                verdict = "single"
            elif len(full) > 1 and len(from_init & set(full)) == 1:
                verdict = "single"          # base and subclass both fit: the class it is created/assigned as wins
            elif len(full) > 1:
                verdict = "ambiguous"
            elif len(viable) == 1:
                verdict = "single-partial"  # one class fits some accesses (missing fields, or reads of a subclass)
            else:
                verdict = "ambiguous"
            ev = "; ".join(f"{c}({', '.join(s)}; fit {fits[c]}/{n})" for c, s in cands.items())
            rows.append({"loc": f"{os.path.relpath(path, ROOT)}:{decl.location.line}", "var": decl.spelling, "func": name,
                         "kind": var_kind(decl), "origin": "param" if decl.kind == F.K.PARM_DECL else "local", "n": n, "verdict": verdict, "evidence": ev,
                         "offsets": ",".join(sorted({hex(k) for k, _, _ in i["acc"]})[:12]),
                         "from": ",".join(sorted(i["origin"]))})

    def visit(c):
        if c.kind in fn_kinds and c.is_definition() and in_file(c):
            do_function(c)
            return
        for k in c.get_children():
            if k.kind in fn_kinds or k.kind in (F.K.NAMESPACE, F.K.LINKAGE_SPEC, F.K.CLASS_DECL, F.K.STRUCT_DECL,
                                                  F.K.UNEXPOSED_DECL):
                visit(k)

    for c in tu.cursor.get_children():
        visit(c)
    return rows


def progress(i, n, t0):
    if i % 10 == 0 or i == n:
        import time
        el = time.time() - t0
        print(f"[suggest] {i}/{n} {el:.0f}s, eta {el / i * (n - i):.0f}s", file=sys.stderr, flush=True)


def main(files):
    import time
    explicit = bool(files)
    files = files or F.sources()
    os.makedirs(OUT, exist_ok=True)
    rows = []
    t0 = time.time()
    with ProcessPoolExecutor(os.cpu_count()) as ex:
        for i, r in enumerate(ex.map(suggest_unit, files, chunksize=1), 1):
            progress(i, len(files), t0)
            rows.extend(r)
    name = "suggest-partial.tsv" if explicit else "suggest.tsv"
    with open(os.path.join(OUT, name), "w") as o:
        o.write("loc\tvar\tfunc\tkind\taccesses\tverdict\tevidence\toffsets\torigin\tfrom\n")
        for r in sorted(rows, key=lambda r: (r["loc"].split(":")[0], int(r["loc"].split(":")[1]))):
            o.write("\t".join(str(r[k]) for k in ("loc", "var", "func", "kind", "n", "verdict", "evidence", "offsets", "origin", "from")) + "\n")
    c = collections.Counter(r["verdict"] for r in rows)
    sites = collections.Counter()
    for r in rows:
        sites[r["verdict"]] += r["n"]
    print(f"{len(rows)} variables, {sum(sites.values())} accesses: " +
          ", ".join(f"{k} {c[k]} vars/{sites[k]} sites" for k in ("single", "single-partial", "ambiguous", "nofit", "none")))
    return 0


if __name__ == "__main__":
    sys.exit(main([os.path.realpath(a) for a in sys.argv[1:] if not a.startswith("-")]))
