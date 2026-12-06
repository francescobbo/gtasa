#!/usr/bin/env python3
"""Give a local variable the class type of its initializer (libclang), so that offset math on it can become fields.

    char* l = (char*)data->m_pLines;     ->   CColLine* l = data->m_pLines;
    ... *(float*)(l + 0x24) ...          ->   ... *(float*)((char*)l + 0x24) ...

  tools/retypevar.py            report: variables that can be retyped
  tools/retypevar.py --apply    edit the files
  tools/retypevar.py --all      also variables without offset math on them
  tools/retypevar.py --params [--apply]
                                parameters: a `char*` / `void*` / `int` parameter gets a class when every call passes
                                that class (or the body's casts name it: fieldify --suggest). The definition, every
                                declaration and every call change together; a function is skipped whole when one
                                part cannot change (virtual, address taken, a declaration without the class in view)
  tools/retypevar.py --suggest [--apply]
                                the locals that `tools/fieldify.py --suggest` gives one class for (verdict
                                `single`: a cast or an assignment names the class and every offset fits it), also
                                when they are assigned later: `v = (char*)x` becomes `v = x` or `v = (CFoo*)x`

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
RET_TYPE = re.compile(r"(?:template\s*<[^<>]*>\s*)?(?:(?:virtual|static|inline|extern|__declspec\(\w+\))\s+)*"
                      r"(?P<t>(?:const\s+)?(?:(?:unsigned|signed)\s+)?(?:char|void|int|unsigned)\s*(?:const\s*)?(?:\*\s*)?)"
                      r"(?:__\w+\s+)?(?P<q>(?:\w+(?:<[^<>]*>)?\s*::\s*)*)")
OLD_TYPE = re.compile(r"(const\s+)?((unsigned|signed)\s+)?(char|void|int|unsigned)\s*(const\s*)?(\*\s*)?(const\s*)?")
ALL = False
FORCED = {}  # (file, line, name) -> class: variables named by --suggest
PRIMARY = None


FORCEDP = {}  # function USR -> {parameter index: class}: --params
FORCEDR = {}  # function USR -> class: the return value (--decisions)
KINDS = {}  # class name -> "class" / "struct": --decisions may add a forward declaration


def init_worker(forced, forcedp=None, kinds=None, forcedr=None):
    FORCEDR.update(forcedr or {})
    FORCED.update(forced)
    FORCEDP.update(forcedp or {})
    KINDS.update(kinds or {})


def okt_type(t):
    ct = t.get_canonical()
    return (ct.kind == T.POINTER and ct.get_pointee().get_canonical().kind in
            (T.CHAR_S, T.CHAR_U, T.UCHAR, T.SCHAR, T.VOID)) or ct.kind in (T.INT, T.UINT)


def explicit_cast(c):
    while c.kind in TRANSPARENT and len(kids(c)) == 1:
        c = kids(c)[0]
    return c.kind in CASTS


def is_null(c):
    for _ in range(6):
        if c.kind in TRANSPARENT or c.kind in CASTS:
            ch = kids(c)
            if len(ch) != 1:
                return False
            c = ch[0]
        else:
            break
    if c.kind in (K.CXX_NULL_PTR_LITERAL_EXPR, K.GNU_NULL_EXPR):
        return True
    return c.kind == K.INTEGER_LITERAL and "".join(t.spelling for t in c.get_tokens()) in ("0", "NULL", "0x0")


def collect(entry):
    """--params, pass 1: function definitions with a char*/void*/int parameter, what every call passes there,
    functions whose address is taken."""
    defs, calls, taken = [], [], set()
    names = set()  # (qualified name, usr) of every declaration: two USRs for one name = overloads / other prototypes
    try:
        args = [a for a in entry["arguments"][1:] if a != "-c"]
        src = args.pop()
        tu = ci.Index.create().parse(src, args=args)
    except Exception:  # noqa: BLE001
        return defs, calls, taken, names
    pre = ROOT + "/"

    def walk(c, callee_of):
        for x in c.get_children():
            if x.kind == K.CALL_EXPR and x.referenced is not None and x.referenced.kind in FUNCS:
                u = x.referenced.get_usr()
                try:
                    al = list(x.get_arguments())
                except Exception:  # noqa: BLE001
                    al = []
                for i, a in enumerate(al):
                    if is_null(a):
                        calls.append((u, i, "N"))
                        continue
                    o = origin(a)
                    tag = "O"
                    if o is not None:
                        pd = o.type.get_canonical().get_pointee().get_declaration()
                        if pd.spelling and pd.semantic_parent is not None and pd.semantic_parent.kind in (
                                K.TRANSLATION_UNIT, K.NAMESPACE, K.LINKAGE_SPEC):
                            tag = "C:" + pd.spelling
                    calls.append((u, i, tag))
                # the callee is the first child (under implicit nodes); any other reference takes the address
                ce = None
                ch = list(x.get_children())
                if ch:
                    c0 = ch[0]
                    while c0.kind in TRANSPARENT and len(kids(c0)) == 1:
                        c0 = kids(c0)[0]
                    if c0.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
                        ce = (c0.extent.start.offset, c0.extent.end.offset)
                walk(x, ce)
                continue
            if x.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) and x.referenced is not None and x.referenced.kind in FUNCS:
                if (x.extent.start.offset, x.extent.end.offset) != callee_of:
                    taken.add(x.referenced.get_usr())
            walk(x, callee_of)

    def top(c):
        for x in c.get_children():
            f = x.location.file
            if f is None or not f.name.startswith(pre) or "/third_party/" in f.name or "/build/" in f.name:
                if x.kind != K.NAMESPACE or f is None:
                    continue
            if x.kind in FUNCS:
                sp = x.semantic_parent
                try:
                    argc = len(list(x.get_arguments()))
                except Exception:  # noqa: BLE001
                    argc = 0
                names.add(((sp.spelling if sp is not None and sp.kind != K.TRANSLATION_UNIT else "") + "::" + x.spelling,
                           x.get_usr(), argc))
            if x.kind in FUNCS and x.kind != K.FUNCTION_TEMPLATE and x.is_definition():
                try:
                    ps = list(x.get_arguments())
                except Exception:  # noqa: BLE001
                    ps = []
                if any(okt_type(p_.type) for p_ in ps) and not x.spelling.startswith("operator"):
                    defs.append(dict(usr=x.get_usr(), file=f.name[len(pre):], line=x.location.line, name=x.spelling,
                                     virtual=x.kind == K.CXX_METHOD and x.is_virtual_method(),
                                     variadic=x.type.is_function_variadic(),
                                     params=[(p_.spelling, okt_type(p_.type), p_.location.line) for p_ in ps]))
                walk(x, None)
            elif x.kind in (K.NAMESPACE, K.CLASS_DECL, K.STRUCT_DECL, K.CLASS_TEMPLATE, K.LINKAGE_SPEC):
                top(x)
            elif x.kind == K.VAR_DECL:
                walk(x, None)

    top(tu.cursor)
    return defs, calls, taken, names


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


def derives(decl, cls, depth=0):
    """Is the class `decl` derived from the class named cls (first bases, the usual single inheritance)?"""
    if decl is None or depth > 12:
        return False
    decl = decl.get_definition() or decl
    for b in decl.get_children():
        if b.kind == K.CXX_BASE_SPECIFIER:
            bd = b.type.get_canonical().get_declaration()
            bd = bd.get_definition() or bd
            if bd.spelling == cls or derives(bd, cls, depth + 1):
                return True
    return False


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

        def conv(e, cls):
            """Edits that make expression e a `cls*`: drop the casts above a cls* value, else change / add a cast.
            None = cannot (a macro)."""
            ee = e.extent
            if ee.start.file is None or ee.start.file.name != f or not (lo <= ee.start.offset <= ee.end.offset <= hi):
                return None
            o = origin(e)
            if o is not None:
                pt = o.type.get_canonical().get_pointee().get_declaration().spelling
                oe = o.extent
                if pt == cls and oe.start.file is not None and oe.start.file.name == f and \
                        ee.start.offset <= oe.start.offset <= oe.end.offset <= ee.end.offset:
                    if (oe.start.offset, oe.end.offset) != (ee.start.offset, ee.end.offset):
                        return [(ee.start.offset, oe.start.offset, ""), (oe.end.offset, ee.end.offset, "")]
                    if o == e or e.kind == K.UNEXPOSED_EXPR:
                        return []
                    return None
            e2 = e
            while e2.kind == K.UNEXPOSED_EXPR and len(kids(e2)) == 1:
                e2 = kids(e2)[0]
            if e2.kind == K.CSTYLE_CAST_EXPR and len(kids(e2)) == 1:
                k0 = kids(e2)[0].extent.start.offset
                if e2.extent.start.offset < k0:
                    return [(e2.extent.start.offset, k0, "(" + cls + "*)", "castprefix")]
            if o is not None and o == e2 and derives(o.type.get_canonical().get_pointee().get_declaration(), cls):
                return []  # a derived class: the conversion is implicit
            if e2.kind in (K.DECL_REF_EXPR, K.CALL_EXPR, K.MEMBER_REF_EXPR, K.INTEGER_LITERAL, K.PAREN_EXPR,
                           K.ARRAY_SUBSCRIPT_EXPR, K.CXX_THIS_EXPR, K.UNARY_OPERATOR, K.CXX_NULL_PTR_LITERAL_EXPR):
                return [(ee.start.offset, ee.start.offset, "(" + cls + "*)")]
            return [(ee.start.offset, ee.start.offset, "(" + cls + "*)("), (ee.end.offset, ee.end.offset, ")")]

        fusr = fn.get_usr()
        if fusr in FORCEDP:
            try:
                fps = list(fn.get_arguments())
            except Exception:  # noqa: BLE001
                fps = []
            for i, p_ in enumerate(fps):
                cls = FORCEDP[fusr].get(i)
                if cls is None:
                    continue
                pt_ = p_.type.get_canonical()
                if pt_.kind == T.POINTER and pt_.get_pointee().get_declaration().spelling == cls:
                    continue  # this override already has the class
                pe_ = p_.extent
                if not p_.spelling and okt_type(p_.type) and cls in toplevel and pe_.start.file is not None \
                        and pe_.start.file.name == f:
                    # an unnamed parameter: only its type
                    out.append(dict(kind="edit", usr=fusr, file=f[len(pre):],
                                    edits=[(pe_.start.offset, pe_.end.offset, cls + "*", "type")]))
                    continue
                info = dict(decl=p_, init=None, org=None, is_int=p_.type.get_canonical().kind in (T.INT, T.UINT),
                            bad=None, forced=cls, conv=[], usr=fusr)
                if cls not in toplevel or not p_.spelling or not okt_type(p_.type):
                    info["bad"] = "parameter shape"
                cands[p_.hash] = info
                uses[p_.hash] = []

        fret = FORCEDR.get(fusr)

        def walk(c, anc):
            for x in c.get_children():
                if fret and x.kind == K.RETURN_STMT:
                    for e_ in kids(x):
                        if e_.kind.is_expression() and not (is_null(e_) and not explicit_cast(e_)):
                            cv = conv(e_, fret) if fret in toplevel else None
                            if cv is None:
                                out.append(dict(kind="bad", usr=fusr, why=f"return at {f[len(pre):]}:{x.location.line}"))
                            else:
                                out.append(dict(kind="edit", usr=fusr, file=f[len(pre):], edits=cv))
                if x.kind == K.CALL_EXPR and x.referenced is not None and x.referenced.get_usr() in FORCEDR:
                    ru = x.referenced.get_usr()
                    chain = anc + [c]
                    i = len(chain) - 1
                    while i >= 0 and chain[i].kind in TRANSPARENT:
                        i -= 1
                    par = chain[i] if i >= 0 else None
                    plain = par is None or par.kind in CASTS or par.kind.is_statement()
                    if par is not None and par.kind == K.UNARY_OPERATOR:
                        tk = [t.spelling for t in par.get_tokens()]
                        plain = bool(tk) and tk[0] == "!"
                    if par is not None and par.kind == K.BINARY_OPERATOR and len(kids(par)) == 2 and \
                            par.binary_operator in (ci.BinaryOperator.EQ, ci.BinaryOperator.NE,
                                                    ci.BinaryOperator.LAnd, ci.BinaryOperator.LOr):
                        plain = par.binary_operator in (ci.BinaryOperator.LAnd, ci.BinaryOperator.LOr) or \
                            any(is_null(k_) for k_ in kids(par))
                    if not plain:
                        ee = x.extent
                        old = x.referenced.result_type.spelling.replace(" *", "*")
                        if ee.start.file is None or ee.start.file.name != f or not (lo <= ee.start.offset <= hi) \
                                or not OLD_TYPE.fullmatch(old):
                            out.append(dict(kind="bad", usr=ru, why=f"call at {f[len(pre):]}:{x.location.line}"))
                        else:
                            out.append(dict(kind="edit", usr=ru, file=f[len(pre):],
                                            edits=[(ee.start.offset, ee.start.offset, "(" + old + ")", "callcast",
                                                    x.referenced.spelling)]))
                if x.kind == K.CALL_EXPR and x.referenced is not None and x.referenced.get_usr() in FORCEDP:
                    cu = x.referenced.get_usr()
                    try:
                        al = list(x.get_arguments())
                    except Exception:  # noqa: BLE001
                        al = []
                    for i, a_ in enumerate(al):
                        cls = FORCEDP[cu].get(i)
                        if cls is None or (is_null(a_) and not explicit_cast(a_)):
                            continue
                        cv = conv(a_, cls) if cls in toplevel else None
                        if cv is None:
                            out.append(dict(kind="bad", usr=cu, why=f"call at {f[len(pre):]}:{x.location.line}"))
                        else:
                            out.append(dict(kind="edit", usr=cu, file=f[len(pre):], edits=cv))
                elif x.kind == K.FUNCTION_DECL and x.get_usr() in FORCEDP:
                    decl_edit(x)
                if x.kind == K.VAR_DECL and anc and anc[-1].kind == K.DECL_STMT or \
                        x.kind == K.VAR_DECL and c.kind == K.DECL_STMT:
                    ct = x.type.get_canonical()
                    okt = (ct.kind == T.POINTER and ct.get_pointee().get_canonical().kind in
                           (T.CHAR_S, T.CHAR_U, T.UCHAR, T.SCHAR, T.VOID)) or ct.kind in (T.INT, T.UINT)
                    ini = kids(x)
                    fkey = (f[len(pre):], x.location.line, x.spelling)
                    if fkey in FORCED and okt and x.storage_class not in (ci.StorageClass.STATIC, ci.StorageClass.EXTERN):
                        cls = FORCED[fkey]
                        if cls not in toplevel:
                            continue  # a nested or local class: no name for it here
                        info = dict(decl=x, init=None, org=None, is_int=ct.kind in (T.INT, T.UINT), bad=None,
                                    forced=cls, conv=[])
                        if len([y for y in c.get_children() if y.kind == K.VAR_DECL]) != 1 or len(ini) > 1:
                            info["bad"] = "declaration shape"
                        elif ini:
                            cv = conv(ini[0], cls)
                            if cv is None:
                                info["bad"] = "initializer in a macro"
                            else:
                                info["conv"] += cv
                        cands[x.hash] = info
                        uses[x.hash] = []
                    elif okt and len(ini) == 1 and len([y for y in c.get_children() if y.kind == K.VAR_DECL]) == 1 \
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
                            if info.get("forced") and len(kids(par)) == 2:
                                cv = conv(kids(par)[1], info["forced"])
                                if cv is None:
                                    info["bad"] = "assignment in a macro"
                                else:
                                    info["conv"] += cv
                                    kind = "bare"
                            else:
                                info["bad"] = "written (=)"
                        elif par.kind == K.UNARY_OPERATOR:
                            toks = [t.spelling for t in par.get_tokens()]
                            j = i - 1
                            while j >= 0 and chain[j].kind in TRANSPARENT:
                                j -= 1
                            if toks and toks[0] == "&" and info.get("forced") and j >= 0 and chain[j].kind in CASTS:
                                kind = "bare"  # `(int*)&p`: the cast gives the address its type either way
                            elif "++" in toks or "--" in toks or (toks and toks[0] == "&"):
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
                                if o2 is not None and o2.kind in (K.CXX_NULL_PTR_LITERAL_EXPR, K.GNU_NULL_EXPR):
                                    kind = "bare"
                                elif o2 is not None and o2.kind == K.INTEGER_LITERAL:
                                    lit = "".join(t.spelling for t in o2.get_tokens())
                                    if lit in ("0", "0x0", "NULL", "0u", "0L"):
                                        kind = "bare"
                                    elif info.get("forced"):
                                        info["bad"] = "compared with a number (a reused variable)"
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
            if info.get("forced"):
                out.append(dict(file=f[len(pre):], line=d.location.line, name=d.spelling, bad=info["bad"],
                                type_start=d.extent.start.offset, name_off=name_off, init=(0, 0), org=(0, 0),
                                new=info["forced"] + " *", same=True, old=d.type.spelling, is_int=info["is_int"],
                                uses=uses[h], math=True, forced=True, conv=info["conv"], usr=info.get("usr")))
                continue
            ie, oe = info["init"].extent, info["org"].extent
            math = any(p for _, _, p, _ in uses[h]) or not info["is_int"]
            out.append(dict(file=f[len(pre):], line=d.location.line, name=d.spelling, bad=info["bad"],
                            type_start=d.extent.start.offset, name_off=name_off,
                            init=(ie.start.offset, ie.end.offset), org=(oe.start.offset, oe.end.offset),
                            new=info["org"].type.spelling, same=info["org"] == info["init"] or info["init"].kind == K.UNEXPOSED_EXPR, old=d.type.spelling, is_int=info["is_int"],
                            uses=uses[h], math=math))

    # a class name can be used where it is already declared: its first top-level declaration comes earlier
    order = {}
    for i_, x_ in enumerate(tu.cursor.get_children()):
        if x_.kind in (K.STRUCT_DECL, K.CLASS_DECL, K.UNION_DECL) and x_.spelling:
            order.setdefault(x_.spelling, i_)
    cur = [0]

    tops = list(tu.cursor.get_children())

    class Visible:
        def __contains__(self, name):
            if name in order and order[name] < cur[0]:
                return True
            if name in KINDS and cur[0] < len(tops):
                # not declared yet at this top-level declaration: a forward declaration before it is enough for
                # a pointer (--decisions)
                d = tops[cur[0]]
                st = d.extent.start
                if st.file is not None and st.file.name.startswith(pre) and "/third_party/" not in st.file.name:
                    out.append(dict(kind="fwd", file=st.file.name[len(pre):], line=st.line,
                                    text=f"{KINDS[name]} {name};"))
                    order[name] = cur[0] - 0.5
                    return True
            return False

    toplevel = Visible()

    def decl_edit(x):
        """A declaration (not the definition) of a --params function: its parameter types."""
        u = x.get_usr()
        fl = x.location.file
        if fl is None or not fl.name.startswith(pre):
            out.append(dict(kind="bad", usr=u, why="declared outside the project"))
            return
        try:
            ps = list(x.get_arguments())
        except Exception:  # noqa: BLE001
            ps = []
        for i, p_ in enumerate(ps):
            cls = FORCEDP[u].get(i)
            if cls is None:
                continue
            e = p_.extent
            pt_ = p_.type.get_canonical()
            if pt_.kind == T.POINTER and pt_.get_pointee().get_declaration().spelling == cls:
                continue  # already declared with the class
            if cls not in toplevel or e.start.file is None or e.start.file.name != fl.name:
                out.append(dict(kind="bad", usr=u, why=f"declaration at {fl.name[len(pre):]}:{x.location.line}"))
                return
            if p_.spelling:
                ed = (e.start.offset, p_.location.offset, cls + "* ", "type")
            else:
                ed = (e.start.offset, e.end.offset, cls + "*", "type")
            out.append(dict(kind="edit", usr=u, file=fl.name[len(pre):], edits=[ed]))

    def ret_edit(x):
        """Every declaration and the definition of a function whose return value gets a class: its return type,
        the text between the start of the declaration and the name."""
        u = x.get_usr()
        cls = FORCEDR[u]
        fl = x.location.file
        st = x.extent.start
        if fl is None or not fl.name.startswith(pre) or st.file is None or st.file.name != fl.name or \
                cls not in toplevel:
            out.append(dict(kind="bad", usr=u, why=f"return type at {x.location.line}"))
            return
        rt = x.result_type.get_canonical()
        if rt.kind == T.POINTER and rt.get_pointee().get_declaration().spelling == cls:
            return
        out.append(dict(kind="edit", usr=u, file=fl.name[len(pre):],
                        edits=[(st.offset, x.location.offset, cls + "*", "rettype")]))

    def top(c, depth=0):
        for i_, x in enumerate(c.get_children()):
            if depth == 0:
                cur[0] = i_
            f = x.location.file
            if f is None or not f.name.startswith(pre) or "/third_party/" in f.name or "/build/" in f.name:
                if x.kind != K.NAMESPACE or f is None:
                    continue
            if x.kind in FUNCS and not x.is_definition() and x.get_usr() in FORCEDP:
                decl_edit(x)
            if x.kind in FUNCS and x.get_usr() in FORCEDR:
                ret_edit(x)
            if x.kind in FUNCS and x.is_definition():
                do_func(x)
            elif x.kind in (K.NAMESPACE, K.CLASS_DECL, K.STRUCT_DECL, K.CLASS_TEMPLATE, K.LINKAGE_SPEC):
                top(x, depth + 1)

    top(tu.cursor)
    return out


def main():
    a = sys.argv[1:]
    only = [os.path.abspath(x) for x in a if x.endswith((".cpp", ".c"))]
    db = json.load(open(DB))
    if only:
        db = [e for e in db if e["arguments"][-1] in only]
    forced = {}
    if "--suggest" in a:
        # build/fieldify/suggest.tsv (tools/fieldify.py --suggest): locals with one class that fits every access
        import csv
        for r in csv.DictReader(open(os.path.join(ROOT, "build/fieldify/suggest.tsv")), delimiter="\t"):
            if r["verdict"] != "single" or r["origin"] != "local":
                continue
            full = []
            for m in re.finditer(r"(\w+)\(([^)]*); fit (\d+)/(\d+)\)", r["evidence"]):
                if m.group(3) == m.group(4):
                    full.append((m.group(1), "init" in m.group(2) or "assign" in m.group(2)))
            if len(full) > 1 and any(x[1] for x in full):
                full = [x for x in full if x[1]]
            if len(full) == 1:
                fl, ln = r["loc"].rsplit(":", 1)
                forced[(fl, int(ln), r["var"])] = full[0][0]
        print(f"{len(forced)} variable(s) named by fieldify --suggest")
    texts = {}

    def text(f):
        if f not in texts:
            texts[f] = open(os.path.join(ROOT, f), "rb").read()
        return texts[f]

    forcedp = {}
    forcedr = {}
    group_of = {}
    decisions = "--decisions" in a
    if decisions:
        # build/typeflow/decisions.json (tools/typeflow.py): a class per local and per parameter, from the flows
        # of the whole program. A function is one group of declarations (one address): all change or none.
        dec = json.load(open(os.path.join(ROOT, "build/typeflow/decisions.json")))
        for fl, ln, nm, cls in dec["locals"]:
            forced[(fl, ln, nm)] = cls
        with multiprocessing.Pool(max(2, os.cpu_count() - 2)) as p:
            res1 = p.map(collect, db, chunksize=2)
        defs, taken = {}, set()
        usrs_of_name, names_of_usr = {}, {}
        for d_, c_, t_, n_ in res1:
            for d in d_:
                defs[d["usr"]] = d
            taken |= t_
            for qn, u, argc in n_:
                qn = "%s/%d" % (qn, argc)  # an overload with another parameter count cannot collide
                usrs_of_name.setdefault(qn, set()).add(u)
                names_of_usr.setdefault(u, set()).add(qn)
        skipped = {}
        for gi, g in enumerate(dec["params"]):
            why_not = None
            for u in g["usrs"]:
                d = defs.get(u)
                if u in taken:
                    why_not = "address taken"
                elif d is not None and (d["variadic"] or (d["virtual"] and not g.get("family"))):
                    why_not = "virtual / variadic"
            # a `target:` annotation above a definition names the old mangled name: tools/retarget.py fixes it
            # from the compiled object after the change
            if not g.get("family") and not any(u in defs for u in g["usrs"]):
                why_not = "no definition"
            gu = set(g["usrs"])
            # (a template's instances have their own USRs; the template's one declaration is in the group)
            outside = sorted({o for u in g["usrs"] for qn in names_of_usr.get(u, ()) for o in usrs_of_name[qn] - gu
                              if ">#" not in o})
            if outside:
                why_not = "an overload with the same name at another address"
                if g.get("family") and "-v" in a:
                    print(f"    outside {g['family']}: {outside[:4]}")
            if why_not:
                skipped[why_not] = skipped.get(why_not, 0) + 1
                if g.get("family") and "-v" in a:
                    print(f"  NOT {g['family']} ({len(g['usrs'])} methods): {why_not}")
                continue
            for u in g["usrs"]:
                forcedp[u] = {int(i): c for i, c in g["classes"].items()}
                if g.get("ret"):
                    forcedr[u] = g["ret"]
                group_of[u] = gi
        print(f"{len(forced)} local(s), {len(set(group_of.values()))} function(s) with typed parameters from "
              f"typeflow; not taken: {skipped}")
    if "--params" in a:
        import collections
        import csv
        with multiprocessing.Pool(max(2, os.cpu_count() - 2)) as p:
            res1 = p.map(collect, db, chunksize=2)
        defs, passed, taken = {}, collections.defaultdict(collections.Counter), set()
        usrs_of = collections.defaultdict(set)
        skip_names = set()
        if "--skip" in a:
            skip_names = set(a[a.index("--skip") + 1].split(","))
        for d_, c_, t_, n_ in res1:
            for qn, u, _argc in n_:
                usrs_of[qn].add(u)
            for d in d_:
                defs[d["usr"]] = d
            for u, i, tag in c_:
                passed[(u, i)][tag] += 1
            taken |= t_
        body = {}  # (file, line, name) -> class: the body's own evidence (fieldify --suggest, verdict single)
        sp = os.path.join(ROOT, "build/fieldify/suggest.tsv")
        if os.path.exists(sp):
            for r in csv.DictReader(open(sp), delimiter="\t"):
                if r["verdict"] != "single" or r["origin"] != "param":
                    continue
                full = [m.group(1) for m in re.finditer(r"(\w+)\(([^)]*); fit (\d+)/(\d+)\)", r["evidence"])
                        if m.group(3) == m.group(4)]
                if len(full) == 1:
                    fl, ln = r["loc"].rsplit(":", 1)
                    body[(fl, int(ln), r["var"])] = full[0]
        skipped = collections.Counter()
        usr_names = collections.defaultdict(set)
        for qn, us in usrs_of.items():
            for u in us:
                usr_names[u].add(qn)
        for u, d in defs.items():
            if d["name"] in skip_names:
                continue
            src_lines = text(d["file"]).split(b"\n")
            if any(b"target:" in l for l in src_lines[max(0, d["line"] - 8):d["line"]]):
                skipped["annotated with a mangled name (`target:`)"] += 1
                continue
            if any(len(usrs_of[qn]) > 1 for qn in usr_names.get(u, ())):
                skipped["overloaded, or declared with another prototype somewhere"] += 1
                continue
            if d["virtual"] or d["variadic"] or u in taken:
                skipped["virtual / variadic / address taken"] += 1
                continue
            for i, (nm, ok, ln) in enumerate(d["params"]):
                if not ok or not nm:
                    continue
                tags = passed.get((u, i), {})
                classes = {t[2:] for t in tags if t.startswith("C:")}
                other = tags.get("O", 0)
                b = body.get((d["file"], ln, nm))
                cls = None
                if len(classes) == 1 and not other and (b is None or b in classes):
                    cls = next(iter(classes))
                elif b is not None and classes <= {b}:
                    cls = b
                elif classes or b:
                    skipped["callers pass several classes / untyped values"] += 1
                if cls:
                    forcedp.setdefault(u, {})[i] = cls
        print(f"{sum(len(v) for v in forcedp.values())} parameter(s) of {len(forcedp)} function(s) have one class; "
              f"not decided: {dict(skipped)}")
    kinds = dec.get("kinds", {}) if decisions else {}
    with multiprocessing.Pool(max(2, os.cpu_count() - 2), init_worker, (forced, forcedp, kinds, forcedr)) as p:
        res = p.map(scan, db, chunksize=2)
    seen = {}
    extra = []  # --params: edits outside the definition (declarations, call sites), and vetoes
    for r in res:
        for v in r:
            if v.get("kind"):
                extra.append(v)
            else:
                k_ = (v["file"], v["type_start"])
                if k_ not in seen or not seen[k_]["bad"]:
                    seen[k_] = v
    edits = {}
    n = 0
    why = {}
    bad_usr = {}
    fwd = {(v["file"], v["line"], v["text"]) for v in extra if v["kind"] == "fwd"}
    extra = [v for v in extra if v["kind"] != "fwd"]
    for v in extra:
        if v["kind"] == "bad":
            bad_usr.setdefault(v["usr"], v["why"])
        else:
            t = text(v["file"])
            for cv in v["edits"]:
                if len(cv) > 3 and cv[3] == "castprefix" and \
                        not re.fullmatch(rb"\(\s*[\w\s]+\*+\s*\)\s*", t[cv[0]:cv[1]]):
                    bad_usr.setdefault(v["usr"], "cast in a macro")
                if len(cv) > 3 and cv[3] == "callcast" and not t[cv[0]:cv[0] + 200].lstrip(b"(").split(b"(")[0] \
                        .replace(b" ", b"").endswith(cv[4].encode()):
                    bad_usr.setdefault(v["usr"], f"call in a macro ({v['file']})")
                if len(cv) > 3 and cv[3] == "rettype":
                    m_ = RET_TYPE.fullmatch(t[cv[0]:cv[1]].decode("latin-1"))
                    if not m_:
                        bad_usr.setdefault(v["usr"], f"return type shape in {v['file']}")
                    else:
                        v["edits"] = [e_ if e_ is not cv else
                                      (cv[0] + m_.start("t"), cv[0] + m_.end("t"), cv[2] + " ") for e_ in v["edits"]]
                if cv[0] == cv[1] and cv[2].startswith("(") and re.match(rb"[A-Z][A-Z0-9_]+\s*\(", t[cv[0]:cv[0] + 40]):
                    bad_usr.setdefault(v["usr"], "argument is a macro call")
                if len(cv) > 3 and cv[3] == "type" and not OLD_TYPE.fullmatch(t[cv[0]:cv[1]].decode("latin-1").strip()):
                    bad_usr.setdefault(v["usr"], f"declaration shape in {v['file']}")
    held = {}  # usr -> [(file, edit)]: applied only if no part of that function's change failed
    for (f, _), v in sorted(seen.items()):
        t = text(f)
        reason = v["bad"]
        old_txt = t[v["type_start"]:v["name_off"]].decode("latin-1")
        new = v["new"].replace("class ", "").replace("struct ", "")
        if not reason and not OLD_TYPE.fullmatch(old_txt.strip()):
            reason = "declaration shape"
        if not reason and ("(" in new or "<" in new or "::" in new or not new.endswith("*")):
            reason = "type spelling"
        if not reason and not v["uses"] and not v.get("usr"):
            reason = "no use"
        if ("--suggest" in a or "--params" in a or decisions) and not v.get("forced"):
            continue
        if not reason and "--all" not in a and not v.get("forced"):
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
        if not reason:
            for cv in v.get("conv", []):
                if len(cv) > 3 and not re.fullmatch(rb"\(\s*[\w\s]+\*+\s*\)\s*", t[cv[0]:cv[1]]):
                    reason = "cast in a macro"
        if reason:
            why[reason] = why.get(reason, 0) + 1
            if v.get("usr"):
                bad_usr.setdefault(v["usr"], f"{reason} ({f}:{v['line']} {v['name']})")
            continue
        n += 1
        es = edits.setdefault(f, []) if not v.get("usr") else held.setdefault(v["usr"], {}).setdefault(f, [])
        es.append((v["type_start"], v["name_off"], (new[:-1].strip() + "* ").encode()))
        if o0 > i0:
            es.append((i0, o0, b""))
        if i1 > o1:
            es.append((o1, i1, b""))
        for cv in v.get("conv", []):
            es.append((cv[0], cv[1], cv[2].encode()))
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
    if decisions:
        # one bad declaration, call or use stops the whole function (every name of its address)
        bad_groups = {group_of[u]: w for u, w in bad_usr.items() if u in group_of}
        if "-v" in a:
            for gi, w in sorted(bad_groups.items()):
                g = dec["params"][gi]
                print(f"  CAUSE {g.get('family') or g['usrs'][0]} ({len(g['usrs'])}): {w}")
        for u, gi in group_of.items():
            if gi in bad_groups:
                bad_usr.setdefault(u, bad_groups[gi])
    if "--params" in a or decisions:
        for v in extra:
            if v["kind"] == "edit":
                held.setdefault(v["usr"], {}).setdefault(v["file"], []).extend(
                    (cv[0], cv[1], cv[2].encode()) for cv in v["edits"])
        n = 0
        for u, byfile in held.items():
            if u in bad_usr or (u not in forcedp and u not in forcedr):
                continue
            n += 1
            for f, es in byfile.items():
                edits.setdefault(f, []).extend(es)
            if "-v" in a:
                print(f"  {u}: {forcedp[u]}")
        for u, w in sorted(bad_usr.items()):
            if "-v" in a:
                print(f"  NOT {u}: {w}")
        print(f"{n} function(s) get typed parameters; {len(bad_usr)} left (a declaration, call or use cannot be changed)")
        for f in edits:
            edits[f] = sorted(set(edits[f]))
        # forward declarations: before the top-level declaration that needs the name, once per file and class,
        # at the earliest line asked for; only in files that change anyway or declare a changed function
        first = {}
        for f, ln, tx in fwd:
            if (f, tx) not in first or ln < first[(f, tx)]:
                first[(f, tx)] = ln
        for (f, tx), ln in first.items():
            t = text(f)
            # the start of the line; a comment block right above belongs to the declaration: go above it
            ls = t.split(b"\n")
            i = ln - 1
            while i > 0 and ls[i - 1].lstrip().startswith(b"//"):
                i -= 1
            o = sum(len(x) + 1 for x in ls[:i])
            edits.setdefault(f, []).append((o, o, (tx + "\n").encode()))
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
