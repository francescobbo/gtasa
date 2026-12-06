#!/usr/bin/env python3
"""Give a local variable the class type of its initializer (libclang), so that offset math on it can become fields.

    char* l = (char*)data->m_pLines;     ->   CColLine* l = data->m_pLines;
    ... *(float*)(l + 0x24) ...          ->   ... *(float*)((char*)l + 0x24) ...

  tools/retypevar.py            report: variables that can be retyped
  tools/retypevar.py --apply    edit the files
  tools/retypevar.py --all      also variables without offset math on them

After --apply run `tools/fieldify.py --apply`: it turns `*(T*)((char*)l + K)` into `l->field` where the class
has a field at K. The code does not change (a pointer is a pointer); `./match` and an object compare decide.

A variable is retyped when: it is a local `char*` / `unsigned char*` / `void*` / `int` / `unsigned` with one
declarator, its initializer is (under casts) a pointer to a class, nothing writes it later (`=`, `+=`, `++`,
`&v`), and every use is spelled in the function (not in a macro body). Each use becomes `(char*)v`
(`(intptr_t)v` for an integer use of an integer variable): the uses keep their meaning, the declaration tells
the truth. A use that needs no cast (a condition, `!v`, `v == 0`, `(T*)v`) stays as it is.
"""
import glob
import json
import multiprocessing
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
for sp in sorted(glob.glob("/opt/homebrew/opt/llvm/lib/python3*/site-packages"), reverse=True):
    sys.path.insert(0, sp)
    break
import clang.cindex as ci  # noqa: E402

ci.Config.set_library_file("/opt/homebrew/opt/llvm/lib/libclang.dylib")
DB = os.path.join(ROOT, "build/clang/compile_commands.json")
K = ci.CursorKind
T = ci.TypeKind
FUNCS = (K.FUNCTION_DECL, K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR, K.FUNCTION_TEMPLATE)
CASTS = (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_STATIC_CAST_EXPR)
NOISE = (K.TYPE_REF, K.NAMESPACE_REF, K.TEMPLATE_REF)
TRANSPARENT = (K.UNEXPOSED_EXPR, K.PAREN_EXPR)
OLD_TYPE = re.compile(r"(const\s+)?((unsigned|signed)\s+)?(char|void|int|unsigned)\s*(const\s*)?(\*\s*)?(const\s*)?")
ALL = False


def kids(c):
    return [x for x in c.get_children() if x.kind not in NOISE]


def class_ptr(t):
    c = t.get_canonical()
    return c.kind == T.POINTER and c.get_pointee().get_canonical().kind == T.RECORD


def origin(c):
    """The outermost node under casts/parens whose type is a pointer to a class, else None."""
    for _ in range(8):
        if c.kind not in TRANSPARENT and class_ptr(c.type):
            return c
        if c.kind in TRANSPARENT or c.kind in CASTS:
            ch = kids(c)
            if len(ch) != 1:
                return None
            c = ch[0]
        else:
            return None
    return None


def off(loc):
    return loc.offset


def scan(entry):
    out = []
    try:
        args = [a for a in entry["arguments"][1:] if a != "-c"]
        src = args.pop()
        tu = ci.Index.create().parse(src, args=args)
    except Exception:  # noqa: BLE001
        return out
    pre = ROOT + "/"

    def do_func(fn):
        f = fn.location.file.name
        lo, hi = fn.extent.start.offset, fn.extent.end.offset
        cands = {}  # decl hash -> info
        uses = {}

        def walk(c, anc):
            for x in c.get_children():
                if x.kind == K.VAR_DECL and anc and anc[-1].kind == K.DECL_STMT or \
                        x.kind == K.VAR_DECL and c.kind == K.DECL_STMT:
                    ct = x.type.get_canonical()
                    okt = (ct.kind == T.POINTER and ct.get_pointee().get_canonical().kind in
                           (T.CHAR_S, T.CHAR_U, T.UCHAR, T.SCHAR, T.VOID)) or ct.kind in (T.INT, T.UINT)
                    ini = kids(x)
                    if okt and len(ini) == 1 and len([y for y in c.get_children() if y.kind == K.VAR_DECL]) == 1 \
                            and x.storage_class not in (ci.StorageClass.STATIC, ci.StorageClass.EXTERN):
                        o = origin(ini[0])
                        nested = False
                        if o is not None:
                            pd = o.type.get_canonical().get_pointee().get_declaration()
                            nested = pd.semantic_parent is not None and pd.semantic_parent.kind not in (
                                K.TRANSLATION_UNIT, K.NAMESPACE, K.LINKAGE_SPEC)
                        if o is not None and not nested and o.location.file is not None \
                                and o.extent.start.file.name == f:
                            cands[x.hash] = dict(decl=x, init=ini[0], org=o, is_int=ct.kind in (T.INT, T.UINT), bad=None)
                            uses[x.hash] = []
                elif x.kind == K.DECL_REF_EXPR and x.referenced is not None and x.referenced.hash in cands:
                    info = cands[x.referenced.hash]
                    chain = anc + [c]
                    # the first ancestor that is not a paren / implicit node
                    i = len(chain) - 1
                    child = x
                    while i >= 0 and chain[i].kind in TRANSPARENT:
                        child = chain[i]
                        i -= 1
                    par = chain[i] if i >= 0 else None
                    kind = "read"
                    if par is not None:
                        if par.kind == K.COMPOUND_ASSIGNMENT_OPERATOR and kids(par)[0] == child:
                            info["bad"] = "written (op=)"
                        elif par.kind == K.BINARY_OPERATOR and kids(par)[0] == child and \
                                par.binary_operator == ci.BinaryOperator.Assign:
                            info["bad"] = "written (=)"
                        elif par.kind == K.UNARY_OPERATOR:
                            toks = [t.spelling for t in par.get_tokens()]
                            if "++" in toks or "--" in toks or (toks and toks[0] == "&"):
                                info["bad"] = "written (++/--/&)"
                            elif toks and toks[0] == "!":
                                kind = "bare"
                        elif par.kind in (K.ARRAY_SUBSCRIPT_EXPR, K.MEMBER_REF_EXPR, K.CALL_EXPR):
                            kind = "postfix"
                        elif par.kind in CASTS:
                            if par.type.get_canonical().kind == T.POINTER:
                                kind = "bare"  # (T*)v: a pointer cast needs no char* in between
                        elif par.kind in (K.IF_STMT, K.WHILE_STMT, K.DO_STMT, K.FOR_STMT):
                            kind = "bare"  # a condition
                        elif par.kind == K.CONDITIONAL_OPERATOR and kids(par)[0] == child:
                            kind = "bare"
                        elif par.kind == K.BINARY_OPERATOR:
                            BO = ci.BinaryOperator
                            if par.binary_operator in (BO.LAnd, BO.LOr):
                                kind = "bare"
                            elif par.binary_operator in (BO.EQ, BO.NE):
                                other = [y for y in kids(par) if y != child]
                                o2 = other[0] if other else None
                                while o2 is not None and o2.kind in TRANSPARENT + CASTS and len(kids(o2)) == 1:
                                    o2 = kids(o2)[0]
                                if o2 is not None and o2.kind in (K.INTEGER_LITERAL, K.CXX_NULL_PTR_LITERAL_EXPR,
                                                                  K.GNU_NULL_EXPR):
                                    kind = "bare"
                    # integer variable: is this use the base of a pointer cast (through + - and parens)?
                    ptr_ctx = False
                    for a in reversed(chain):
                        if a.kind in TRANSPARENT:
                            continue
                        if a.kind == K.BINARY_OPERATOR and a.binary_operator in (ci.BinaryOperator.Add, ci.BinaryOperator.Sub):
                            continue
                        if a.kind in CASTS and a.type.get_canonical().kind == T.POINTER:
                            ptr_ctx = True
                        break
                    loc = x.location
                    if loc.file is None or loc.file.name != f or not (lo <= loc.offset < hi):
                        info["bad"] = "use in a macro body"
                    uses[x.referenced.hash].append((loc.offset, kind, ptr_ctx, c.kind in CASTS))
                elif x.kind == K.LAMBDA_EXPR:
                    continue
                walk(x, anc + [c])

        walk(fn, [])
        for h, info in cands.items():
            d = info["decl"]
            name_off = d.location.offset
            ie, oe = info["init"].extent, info["org"].extent
            math = any(p for _, _, p, _ in uses[h]) or not info["is_int"]
            out.append(dict(file=f[len(pre):], line=d.location.line, name=d.spelling, bad=info["bad"],
                            type_start=d.extent.start.offset, name_off=name_off,
                            init=(ie.start.offset, ie.end.offset), org=(oe.start.offset, oe.end.offset),
                            new=info["org"].type.spelling, same=info["org"] == info["init"] or info["init"].kind == K.UNEXPOSED_EXPR, old=d.type.spelling, is_int=info["is_int"],
                            uses=uses[h], math=math))

    def top(c):
        for x in c.get_children():
            f = x.location.file
            if f is None or not f.name.startswith(pre) or "/third_party/" in f.name or "/build/" in f.name:
                if x.kind != K.NAMESPACE or f is None:
                    continue
            if x.kind in FUNCS and x.is_definition():
                do_func(x)
            elif x.kind in (K.NAMESPACE, K.CLASS_DECL, K.STRUCT_DECL, K.CLASS_TEMPLATE, K.LINKAGE_SPEC):
                top(x)

    top(tu.cursor)
    return out


def main():
    a = sys.argv[1:]
    only = [os.path.abspath(x) for x in a if x.endswith((".cpp", ".c"))]
    db = json.load(open(DB))
    if only:
        db = [e for e in db if e["arguments"][-1] in only]
    with multiprocessing.Pool(max(2, os.cpu_count() - 2)) as p:
        res = p.map(scan, db, chunksize=2)
    seen = {}
    for r in res:
        for v in r:
            seen[(v["file"], v["type_start"])] = v
    texts = {}

    def text(f):
        if f not in texts:
            texts[f] = open(os.path.join(ROOT, f), "rb").read()
        return texts[f]

    edits = {}
    n = 0
    why = {}
    for (f, _), v in sorted(seen.items()):
        t = text(f)
        reason = v["bad"]
        old_txt = t[v["type_start"]:v["name_off"]].decode("latin-1")
        new = v["new"].replace("class ", "").replace("struct ", "")
        if not reason and not OLD_TYPE.fullmatch(old_txt.strip()):
            reason = "declaration shape"
        if not reason and ("(" in new or "<" in new or "::" in new or not new.endswith("*")):
            reason = "type spelling"
        if not reason and not v["uses"]:
            reason = "no use"
        if not reason and "--all" not in a:
            # only variables with offset math: a use that is the base of a pointer cast, or `v + K` in general
            has = False
            for o, kind, ptr_ctx, in_cast in v["uses"]:
                tail = t[o + len(v["name"]):o + len(v["name"]) + 8].decode("latin-1")
                if ptr_ctx or re.match(r"\s*\)*\s*[+\[-]", tail):
                    has = True
            if not has:
                reason = "no offset math"
        nm = v["name"].encode()
        if not reason:
            for o, *_ in v["uses"]:
                if t[o:o + len(nm)] != nm:
                    reason = "use not at its location"
        (i0, i1), (o0, o1) = v["init"], v["org"]
        if not reason and not (i0 <= o0 <= o1 <= i1 and (v["same"] or (o1 - o0) < (i1 - i0))):
            reason = "initializer in a macro"
        if reason:
            why[reason] = why.get(reason, 0) + 1
            continue
        n += 1
        es = edits.setdefault(f, [])
        es.append((v["type_start"], v["name_off"], (new[:-1].strip() + "* ").encode()))
        if o0 > i0:
            es.append((i0, o0, b""))
        if i1 > o1:
            es.append((o1, i1, b""))
        for o, kind, ptr_ctx, in_cast in v["uses"]:
            cast = b"(char*)" if (not v["is_int"] or ptr_ctx) else b"(intptr_t)"
            if not v["is_int"] and v["old"].replace(" ", "") not in ("char*",):
                cast = ("(" + v["old"].replace(" *", "*") + ")").encode()
            rep = cast + nm
            if kind == "bare":
                continue
            if kind == "postfix":
                rep = b"(" + rep + b")"
            es.append((o, o + len(nm), rep))
        if "-v" in a:
            print(f"{f}:{v['line']}: {v['old']} {v['name']} -> {new}")
    print(f"{n} variable(s) can be retyped in {len(edits)} file(s); left: {why}")
    if "--apply" in a:
        for f, es in edits.items():
            t = text(f)
            es.sort(reverse=True)
            last = len(t) + 1
            for s, e, rep in es:
                if e > last:  # overlap (a use inside the initializer cannot happen; be safe)
                    continue
                t = t[:s] + rep + t[e:]
                last = s
            open(os.path.join(ROOT, f), "wb").write(t)
        print("applied")


if __name__ == "__main__":
    main()
