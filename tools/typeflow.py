#!/usr/bin/env python3
"""Whole-program type inference for untyped pointers (libclang): which class does each `char*` / `void*` / `int`
variable, parameter, return value, field and global really hold?

    tools/typeflow.py             report: build/typeflow/slots.tsv, summary on stdout
    tools/typeflow.py --why NAME  the evidence for the slots whose key contains NAME

A SLOT is one declared place a value lives in: a local, a parameter, a function's return value, a field, a global.
It is UNTYPED when declared `char*`, `unsigned char*`, `void*`, `int` or `unsigned`. Every unit is read once and
gives the FLOWS: an initializer, an assignment, an argument passed to a parameter, a returned value. A flow starts
at a class-typed expression (`ped`, `this`, `(CPed*)x`, `&obj`, a typed call) or at another untyped slot.

    CPed* ped = ...; char* p = (char*)ped; Foo(p);      CPed -> p -> Foo's parameter 0

The class of a slot is the nearest common base of everything that flows into it (CPed and CVehicle give
CPhysical), computed to a fixed point over all units at once. A slot nothing flows into takes the class its uses
name (`((CPed*)p)->...`, or the typed slot it flows into) when they name exactly one.

A slot is left alone (POISONED) when the code uses it as a number: `*`, `/`, `%`, shifts, bit operations, a
comparison with or an assignment of a nonzero literal, `++` / `--`.

One function at one address is one function, whatever each unit calls it: declarations are joined by their
`// 0x` comment (the definition's line above, a declaration's own line).

The result is a decision per slot; `tools/retypevar.py --decisions` applies the locals and the parameters (it
rewrites the declaration, every declaration of the function, the callers and the uses), `./match` decides.
"""
import collections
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
OUT = os.path.join(ROOT, "build/typeflow")
K = ci.CursorKind
T = ci.TypeKind
BO = ci.BinaryOperator
FUNCS = (K.FUNCTION_DECL, K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR)
CASTS = (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_STATIC_CAST_EXPR, K.CXX_FUNCTIONAL_CAST_EXPR)
TRANSPARENT = (K.UNEXPOSED_EXPR, K.PAREN_EXPR)
BYTES = (T.CHAR_S, T.CHAR_U, T.UCHAR, T.SCHAR, T.VOID)
ADDR = re.compile(r"//\s*0x([0-9a-f]{6,8})\b")
ADDR_ALONE = re.compile(r"^\s*//\s*0x([0-9a-f]{6,8})\b")
NUMERIC = (BO.Mul, BO.Div, BO.Rem, BO.Shl, BO.Shr, BO.And, BO.Or, BO.Xor)
COMPARE = (BO.LT, BO.GT, BO.LE, BO.GE, BO.EQ, BO.NE)
OTHER = "<other>"  # a source that is not an object of a class: a string, a buffer, a computed address
NOT_A_CLASS = re.compile(r"PoolSlot$|_[0-9a-f]{5,8}$")  # raw pool memory, address-named placeholder classes


def kids(c):
    return list(c.get_children())


def untyped(t):
    ct = t.get_canonical()
    if ct.kind == T.POINTER:
        return ct.get_pointee().get_canonical().kind in BYTES
    return ct.kind in (T.INT, T.UINT, T.LONG, T.ULONG)


def class_of(t):
    """The class name when t is a pointer to a named top-level class / struct."""
    ct = t.get_canonical()
    if ct.kind != T.POINTER:
        return None
    pt = ct.get_pointee().get_canonical()
    if pt.kind != T.RECORD:
        return None
    d = pt.get_declaration()
    if pt.get_num_template_arguments() > 0:
        return None  # a template instance has no plain name to declare a variable with
    if not d.spelling or d.semantic_parent is None or d.semantic_parent.kind not in (
            K.TRANSLATION_UNIT, K.NAMESPACE, K.LINKAGE_SPEC):
        return None
    return d.spelling


def strip(c):
    while c.kind in TRANSPARENT:
        ch = kids(c)
        if len(ch) != 1:
            break
        c = ch[0]
    return c


def literal(c):
    """The value of an integer literal under parens and casts, else None."""
    for _ in range(6):
        c = strip(c)
        if c.kind in CASTS:
            ch = [k for k in kids(c) if k.kind.is_expression()]
            if len(ch) != 1:
                return None
            c = ch[0]
        else:
            break
    if c.kind in (K.CXX_NULL_PTR_LITERAL_EXPR, K.GNU_NULL_EXPR):
        return 0
    if c.kind == K.INTEGER_LITERAL:
        try:
            return int("".join(t.spelling for t in c.get_tokens()).rstrip("uUlL"), 0)
        except ValueError:
            return None
    if c.kind == K.CHARACTER_LITERAL:
        return 1
    return None


def scan(entry):
    """One unit: {'slots': {key: info}, 'flows': [(source, slot)], 'uses': [(slot, class)], 'poison': {slot: why},
    'addr': {usr: address}, 'bases': {class: [bases]}}. A source is a slot key or ('C', class)."""
    res = dict(slots={}, flows=collections.Counter(), uses=set(), poison={}, addr={}, bases={}, rtype={}, family={}, kinds={}, offs={}, layout={}, err=None)
    try:
        args = [a for a in entry["arguments"][1:] if a != "-c"]
        src = args.pop()
        tu = ci.Index.create().parse(src, args=args)
    except Exception as e:  # noqa: BLE001
        res["err"] = str(e)[:100]
        return res
    pre = ROOT + "/"
    lines = {}

    def line_of(f, n):
        if f not in lines:
            try:
                lines[f] = open(f, encoding="latin-1").read().split("\n")
            except OSError:
                lines[f] = []
        return lines[f][n - 1] if 0 < n <= len(lines[f]) else ""

    def rel(f):
        return f[len(pre):] if f.startswith(pre) else f

    def note_addr(d):
        """The `// 0x` address of a declaration: on its line, or alone on the line above (a definition)."""
        loc = d.location
        if loc.file is None:
            return
        f = loc.file.name
        m = ADDR.search(line_of(f, d.extent.end.line)) or ADDR.search(line_of(f, loc.line)) or \
            ADDR_ALONE.match(line_of(f, d.extent.start.line - 1))
        if m:
            res["addr"][d.get_usr()] = m.group(1)
        if d.kind in FUNCS:
            res["rtype"][d.get_usr()] = d.result_type.get_canonical().spelling
        if d.kind in (K.CXX_METHOD, K.DESTRUCTOR) and d.is_virtual_method():
            fam = family_of(d)
            if fam:
                res["family"][d.get_usr()] = fam

    fam_cache = {}

    def family_of(m):
        """A virtual method and its overrides are one function for the types: `V:<root class>::<name>/<n>`,
        the root being the furthest base that declares a virtual method of that name and parameter count."""
        u = m.get_usr()
        if u in fam_cache:
            return fam_cache[u]
        try:
            n = len(list(m.get_arguments()))
        except Exception:  # noqa: BLE001
            n = 0
        root, cls, depth = None, m.semantic_parent, 0
        if cls is not None:
            cls = cls.get_definition() or cls
        while cls is not None and depth < 16:
            depth += 1
            for c in cls.get_children():
                if c.kind == m.kind and c.spelling == m.spelling and c.is_virtual_method():
                    try:
                        if len(list(c.get_arguments())) == n:
                            root = cls.spelling
                    except Exception:  # noqa: BLE001
                        pass
            nxt = None
            for b in cls.get_children():
                if b.kind == K.CXX_BASE_SPECIFIER:
                    nxt = b.type.get_canonical().get_declaration()
                    nxt = nxt.get_definition() or nxt  # the declaration can be a forward one: no members
                    break
            cls = nxt
        fam_cache[u] = "V:%s::%s/%d" % (root, m.spelling, n) if root else None
        return fam_cache[u]

    def slot_of_decl(d):
        """The key of the slot a declaration is, or None (typed, or not a slot)."""
        if d is None:
            return None
        k = d.kind
        if k == K.PARM_DECL:
            fn = d.semantic_parent
            if fn is None or fn.kind not in FUNCS or not untyped(d.type):
                return None
            try:
                ps = list(fn.get_arguments())
            except Exception:  # noqa: BLE001
                return None
            for i, p in enumerate(ps):
                if p == d:
                    return "P|%s|%d" % (fn.get_usr(), i)
            return None
        if k == K.VAR_DECL:
            if not untyped(d.type) or d.location.file is None:
                return None
            sp = d.semantic_parent
            if sp is not None and sp.kind in FUNCS and d.storage_class not in (
                    ci.StorageClass.STATIC, ci.StorageClass.EXTERN):
                return "L|%s|%d|%s" % (rel(d.location.file.name), d.location.line, d.spelling)
            return "G|" + d.get_usr()
        if k == K.FIELD_DECL:
            if not untyped(d.type) or d.semantic_parent is None or not d.semantic_parent.spelling:
                return None
            return "F|%s::%s" % (d.semantic_parent.spelling, d.spelling)
        return None

    def declare(key, d, fn=None):
        if key in res["slots"]:
            return
        loc = d.location
        ct = d.type.get_canonical() if key[0] != "R" else d.result_type.get_canonical()
        res["slots"][key] = dict(file=rel(loc.file.name) if loc.file else "", line=loc.line, name=d.spelling,
                                 is_int=ct.kind != T.POINTER, fn=fn.spelling if fn is not None else "")

    def terms(e, out, depth=0):
        """The sources an expression's value comes from: ('C', class) and slot keys. A cast to a class is a
        source of that class and a USE of what is under it."""
        if depth > 12:
            return
        e = strip(e)
        cls = class_of(e.type)
        if e.kind in CASTS:
            ch = [k for k in kids(e) if k.kind.is_expression()]
            if len(ch) != 1:
                return
            if cls is not None:
                out.append(("C", cls))
                inner = []
                terms(ch[0], inner, depth + 1)
                for t in inner:
                    if isinstance(t, str):
                        res["uses"].add((t, cls))
                return
            ct = e.type.get_canonical()
            if untyped(e.type) or ct.kind in (T.LONGLONG, T.ULONGLONG):
                terms(ch[0], out, depth + 1)  # (char*)x, (intptr_t)x: the same value
            return
        if cls is not None:
            out.append(("C", cls))
            return
        if e.kind == K.STRING_LITERAL:
            out.append(("C", OTHER))
            return
        if e.kind in (K.BINARY_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR, K.UNARY_OPERATOR, K.CXX_NEW_EXPR):
            out.append(("C", OTHER))  # a computed address / value: not one object of a class
            return
        if e.kind == K.CONDITIONAL_OPERATOR:
            ch = kids(e)
            if len(ch) == 3:
                terms(ch[1], out, depth + 1)
                terms(ch[2], out, depth + 1)
            return
        if e.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
            d = e.referenced
            s = slot_of_decl(d)
            if s is not None:
                declare(s, d, d.semantic_parent if d.kind == K.PARM_DECL else None)
                out.append(s)
            elif d is not None and d.kind in (K.VAR_DECL, K.PARM_DECL, K.FIELD_DECL):
                ct = d.type.get_canonical()
                if ct.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY, T.POINTER, T.RECORD):
                    out.append(("C", OTHER))  # a buffer, a typed pointer of another kind (float*, char**)
            return
        if e.kind == K.CALL_EXPR:
            d = e.referenced
            if d is not None and d.kind in FUNCS and untyped(d.result_type):
                note_addr(d)
                key = "R|" + d.get_usr()
                declare(key, d)
                out.append(key)
            return

    def direct_slot(e):
        """The slot an operand IS (no cast between), for the number tests."""
        e = strip(e)
        if e.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
            return slot_of_decl(e.referenced)
        if e.kind == K.CALL_EXPR:  # a call result used as a number: the return value is a number
            d = e.referenced
            if d is not None and d.kind in FUNCS and untyped(d.result_type):
                return "R|" + d.get_usr()
        return None

    def poison(e, why):
        s = direct_slot(e)
        if s is not None:
            res["poison"].setdefault(s, why)

    def flow_into(dst, e):
        v = literal(e)
        if v is not None:
            if v != 0:
                res["poison"].setdefault(dst, "assigned a nonzero literal")
            return
        ts = []
        terms(e, ts)
        for t in ts:
            if t != dst:
                res["flows"][(t, dst)] += 1

    def do_func(fn):
        note_addr(fn)
        rkey = None
        if fn.kind in (K.FUNCTION_DECL, K.CXX_METHOD) and untyped(fn.result_type):
            rkey = "R|" + fn.get_usr()
            declare(rkey, fn)
            res["slots"][rkey]["defined"] = True
        try:
            for i, p in enumerate(fn.get_arguments()):
                if untyped(p.type):
                    key = "P|%s|%d" % (fn.get_usr(), i)
                    declare(key, p, fn)
                    res["slots"][key]["defined"] = True
        except Exception:  # noqa: BLE001
            pass

        def offset_use(x):
            """`(T*)(slot + K)`, `(T*)((char*)slot + K)`: the slot is an object with a T at offset K."""
            ct = x.type.get_canonical()
            if ct.kind != T.POINTER:
                return
            pt = ct.get_pointee().get_canonical()
            ops = [y for y in kids(x) if y.kind.is_expression()]
            add = strip(ops[-1]) if ops else None
            if add is None or add.kind != K.BINARY_OPERATOR or pt.kind in BYTES or pt.kind == T.RECORD:
                return
            try:
                if add.binary_operator != BO.Add:
                    return
            except Exception:  # noqa: BLE001
                return
            a, b = kids(add)
            kv, other = literal(b), a
            if kv is None:
                kv, other = literal(a), b
            if kv is None or kv < 0:
                return
            o = strip(other)
            ot = o.type.get_canonical()
            if ot.kind == T.POINTER and ot.get_pointee().get_canonical().kind not in BYTES:
                return  # scaled arithmetic
            for _ in range(3):
                if o.kind in CASTS:
                    ch = [y for y in kids(o) if y.kind.is_expression()]
                    if len(ch) != 1:
                        return
                    o = strip(ch[0])
            if o.kind not in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
                return
            d = o.referenced
            sl = slot_of_decl(d)
            if sl is None or sl[0] not in "LP":
                return
            declare(sl, d, d.semantic_parent if d.kind == K.PARM_DECL else None)
            res["offs"].setdefault(sl, set()).add((kv, pt.spelling, pt.get_size()))
            exempt.add(add.hash)
            if strip(other).hash != add.hash:
                exempt.add(strip(other).hash)

        exempt = set()

        def walk(c):
            for x in kids(c):
                k = x.kind
                if k == K.VAR_DECL:
                    s = slot_of_decl(x)
                    if s is not None:
                        declare(s, x, fn)
                        ini = [y for y in kids(x) if y.kind.is_expression()]
                        if len(ini) == 1:
                            flow_into(s, ini[0])
                elif k == K.BINARY_OPERATOR:
                    ch = kids(x)
                    try:
                        op = x.binary_operator
                    except Exception:  # noqa: BLE001
                        op = None
                    if len(ch) == 2:
                        if op == BO.Assign:
                            s = direct_slot(ch[0])
                            if s is not None:
                                d = strip(ch[0]).referenced
                                declare(s, d, d.semantic_parent if d.kind == K.PARM_DECL else None)
                                flow_into(s, ch[1])
                        elif op in (BO.Add, BO.Sub) and direct_slot(ch[0]) and direct_slot(ch[1]) and \
                                ch[0].type.get_canonical().kind != T.POINTER and \
                                ch[1].type.get_canonical().kind != T.POINTER:
                            poison(ch[0], "added to another variable")  # `pluginOffset + object`: no one class
                            poison(ch[1], "added to another variable")
                        elif op in NUMERIC and x.hash in exempt:
                            pass  # `slot + K` under a pointer cast: an offset in an object
                        elif op in NUMERIC:
                            poison(ch[0], "arithmetic")
                            poison(ch[1], "arithmetic")
                        elif op in COMPARE:
                            for a, b in ((ch[0], ch[1]), (ch[1], ch[0])):
                                v = literal(b)
                                if v is not None and v != 0:
                                    poison(a, "compared with a number")
                elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
                    ch = kids(x)
                    if ch:
                        poison(ch[0], "compound assignment")
                elif k == K.UNARY_OPERATOR:
                    ch = kids(x)
                    if ch and direct_slot(ch[0]) is not None:
                        toks = [t.spelling for t in x.get_tokens()]
                        if toks and (toks[0] in ("++", "--", "-", "~") or toks[-1] in ("++", "--")):
                            poison(ch[0], "++ / -- / unary")
                elif k == K.CALL_EXPR:
                    d = x.referenced
                    if d is not None and d.kind in FUNCS:
                        note_addr(d)
                        try:
                            ps = list(d.get_arguments())
                            al = list(x.get_arguments())
                        except Exception:  # noqa: BLE001
                            ps, al = [], []
                        for i, a_ in enumerate(al):
                            if i >= len(ps):
                                break
                            pc = class_of(ps[i].type)
                            if untyped(ps[i].type):
                                key = "P|%s|%d" % (d.get_usr(), i)
                                declare(key, ps[i], d)
                                flow_into(key, a_)
                            elif pc is not None:
                                ts = []
                                terms(a_, ts)  # records the cast uses
                elif k == K.RETURN_STMT and rkey is not None:
                    ch = [y for y in kids(x) if y.kind.is_expression()]
                    if len(ch) == 1:
                        flow_into(rkey, ch[0])
                elif k in CASTS:
                    ts = []
                    terms(x, ts)  # records the use `(CPed*)p`
                    offset_use(x)
                walk(x)

        walk(fn)

    def polymorphic(d, depth=0):
        d = d.get_definition() or d
        for m_ in kids(d):
            if m_.kind in (K.CXX_METHOD, K.DESTRUCTOR) and m_.is_virtual_method():
                return True
            if m_.kind == K.CXX_BASE_SPECIFIER and depth < 10 and \
                    polymorphic(m_.type.get_canonical().get_declaration(), depth + 1):
                return True
        return False

    def flat_layout(rt, base, depth, out):
        """(offset, type, size) of every scalar in the record, bases and member records included. False when the
        layout cannot be told simply (several bases, a vptr before a base without one)."""
        d = rt.get_declaration()
        d = d.get_definition() or d
        nb = 0
        for b in kids(d):
            if b.kind == K.CXX_BASE_SPECIFIER:
                nb += 1
                bt = b.type.get_canonical()
                if nb > 1 or (polymorphic(d) and not polymorphic(bt.get_declaration())):
                    return False
                if not flat_layout(bt, base, depth + 1, out):
                    return False

        def add(ft, off, dp):
            if ft.kind == T.RECORD:
                if dp < 4:
                    flat_layout(ft, off, dp + 1, out)
            elif ft.kind == T.CONSTANTARRAY:
                et = ft.get_array_element_type().get_canonical()
                es = et.get_size()
                if es > 0:
                    for i in range(min(ft.get_array_size(), 64)):
                        add(et, off + i * es, dp + 1)
            else:
                out.append((off, ft.spelling, ft.get_size()))

        for f_ in rt.get_fields():
            if f_.is_bitfield() or not f_.spelling or re.match(r"_?pad|unk|gap", f_.spelling):
                continue
            off = rt.get_offset(f_.spelling)
            if off < 0 or off % 8:
                continue
            add(f_.type.get_canonical(), base + off // 8, depth)
        return True

    def top(c, depth=0):
        for x in kids(c):
            f = x.location.file
            if f is None or not f.name.startswith(pre) or "/third_party/" in f.name or "/msvc/" in f.name \
                    or "/build/" in f.name:
                continue
            k = x.kind
            if k in FUNCS:
                note_addr(x)
                if x.is_definition():
                    do_func(x)
            elif k == K.CLASS_TEMPLATE:
                for m_ in kids(x):
                    if m_.kind in FUNCS:
                        note_addr(m_)
            elif k in (K.CLASS_DECL, K.STRUCT_DECL) and x.is_definition():
                if x.spelling and depth == 0:
                    res["kinds"][x.spelling] = "class" if k == K.CLASS_DECL else "struct"
                    lay = []
                    try:
                        ok_ = flat_layout(x.type.get_canonical(), 0, 0, lay)
                    except Exception:  # noqa: BLE001
                        ok_ = False
                    res["layout"][x.spelling] = sorted(set(lay)) if ok_ else None
                if x.spelling:
                    bs = [b.type.get_canonical().get_declaration().spelling for b in kids(x)
                          if b.kind == K.CXX_BASE_SPECIFIER]
                    res["bases"][x.spelling] = [b for b in bs if b]
                for m_ in kids(x):
                    if m_.kind in FUNCS:
                        note_addr(m_)
                if depth < 3:
                    top(x, depth + 1)
            elif k in (K.NAMESPACE, K.LINKAGE_SPEC) and depth < 3:
                top(x, depth + 1)
            elif k == K.VAR_DECL:
                note_addr(x)

    top(tu.cursor)
    res["flows"] = sorted(res["flows"].items(), key=str)
    res["uses"] = sorted(res["uses"])
    res["offs"] = {k_: sorted(v_) for k_, v_ in res["offs"].items()}
    return res


def main():
    a = sys.argv[1:]
    db = json.load(open(DB))
    with multiprocessing.Pool(max(2, os.cpu_count() - 2)) as p:
        parts = p.map(scan, db, chunksize=2)
    slots, flows, uses, poison, addr, bases, rtype = {}, collections.Counter(), set(), {}, {}, {}, {}
    family = {}
    kinds_all = {}
    errs = 0
    for r in parts:
        if r["err"]:
            errs += 1
            continue
        addr.update(r["addr"])
        rtype.update(r["rtype"])
        family.update(r["family"])
        kinds_all.update(r["kinds"])
        bases.update({k: v for k, v in r["bases"].items() if v or k not in bases})
    # one function = one address: P|usr|i and R|usr and G|usr become P|@addr|i ...
    usrs_of = collections.defaultdict(set)  # normalised function key -> its USRs

    def norm(key):
        kind, rest = key[0], key[2:]
        if kind == "P":
            u, i = rest.rsplit("|", 1)
            g = family[u] if u in family else ("@" + addr[u] if u in addr else u)
            usrs_of[g].add(u)
            return "P|%s|%s" % (g, i)
        if kind in "RG":
            g = "@" + addr[rest] if rest in addr else rest
            if kind == "R" and rest in family:
                g = family[rest]
            if kind == "R":
                usrs_of[g].add(rest)
            return "%s|%s" % (kind, g)
        return key

    for r in parts:
        if r["err"]:
            continue
        for k, info in r["slots"].items():
            n = norm(k)
            old = slots.get(n)
            if old is None or (info.get("defined") and not old.get("defined")):
                slots[n] = dict(info, key=k)
        for (s, d), n in r["flows"]:
            s = tuple(s) if not isinstance(s, str) else norm(s)
            if s != norm(d):
                flows[(s, norm(d))] += n
        for s, c in r["uses"]:
            uses.add((norm(s), c))
        for s, why in r["poison"].items():
            poison.setdefault(norm(s), why)

    # class lattice
    def ancestors(c):
        out, todo = [], [c]
        while todo:
            x = todo.pop(0)
            if x in out:
                continue
            out.append(x)
            todo += bases.get(x, [])
        return out

    anc = {}

    def lca(x, y):
        if x == y:
            return x
        if x is TOP or y is TOP or OTHER in (x, y):
            return TOP
        ax = anc.setdefault(x, ancestors(x))
        ay = set(anc.setdefault(y, ancestors(y)))
        for c in ax:
            if c in ay:
                return c
        return TOP

    TOP = "<several>"
    incoming = collections.defaultdict(list)
    outgoing = collections.defaultdict(list)
    for (s, d), n in flows.items():
        incoming[d].append((s, n))
        if isinstance(s, str):
            outgoing[s].append(d)

    def is_a(c, base):
        return base in anc.setdefault(c, ancestors(c))

    def decide(d):
        """The class of slot d from what flows in, by weight: the most specific class that covers at least 90 %
        of the flows (itself and its subclasses), with at most max(1, 10 %) flows of anything else. A few odd
        calls (a wrong declaration somewhere, a computed pointer) do not stop 300 others; they get a cast."""
        tally = collections.Counter()
        for s, n in incoming[d]:
            sv = s[1] if not isinstance(s, str) else (None if s in poison else val.get(s))
            if sv is None:
                continue
            tally[TOP if sv == OTHER else sv] += n
        total = sum(tally.values())
        if not total:
            return None, 0
        cands = set()
        for c in tally:
            if c is not TOP:
                cands.update(anc.setdefault(c, ancestors(c)))
        best = None
        for c in cands:
            cov = sum(n for k, n in tally.items() if k is not TOP and is_a(k, c))
            odd = total - cov
            if cov * 10 >= total * 9 and (odd == 0 or (odd <= max(1, total // 10) and cov >= 5)):
                depth = len(anc.setdefault(c, ancestors(c)))
                if best is None or depth > best[0]:
                    best = (depth, c, odd)
        if best is None:
            return TOP, 0
        return best[1], best[2]

    val, odd_of = {}, {}
    for _ in range(40):
        changed = 0
        for d in incoming:
            if d in poison:
                continue
            v, odd = decide(d)
            if v != val.get(d):
                val[d] = v
                changed += 1
            odd_of[d] = odd
        if not changed:
            break
    # slots nothing flows into: the single class their uses (or the slots they flow into) name
    use_of = collections.defaultdict(set)
    for s, c in uses:
        use_of[s].add(c)
    how = {}
    for s in slots:
        if s in poison:
            continue
        if val.get(s) is not None:
            how[s] = "flow"
    changed = True
    rounds = 0
    while changed and rounds < 20:
        changed = False
        rounds += 1
        for s in slots:
            if s in poison or val.get(s) is not None:
                continue
            cs = set(use_of.get(s, ()))
            for n in outgoing.get(s, ()):
                if val.get(n) not in (None, TOP) and how.get(n) != "use":
                    cs.add(val[n])
            if len(cs) == 1:
                val[s] = next(iter(cs))
                how[s] = "use"
                changed = True
            elif len(cs) > 1:
                # a base and its subclasses: the uses downcast, the slot is the base
                c0 = None
                for c in cs:
                    c0 = c if c0 is None else lca(c0, c)
                if c0 is not TOP and c0 in cs:
                    val[s] = c0
                    how[s] = "use"
                    changed = True

    # class by layout fit: an undecided local / parameter whose offset accesses all land on fields of one class
    # (and its subclasses) with the access's type. Strict: 3 offsets or more, 2 exact types or more, no miss,
    # one class chain only.
    layouts, clash = {}, set()
    offs = collections.defaultdict(set)
    for r in parts:
        if r["err"]:
            continue
        for c, lay in r["layout"].items():
            lay = None if lay is None else tuple(tuple(x) for x in lay)
            if c in layouts and layouts[c] != lay:
                clash.add(c)
            layouts[c] = lay
        for sl, v in r["offs"].items():
            offs[norm(sl)].update(tuple(x) for x in v)
    INTLIKE = re.compile(r"^(unsigned int|int|long|unsigned long|.*\*)$")
    bymap = {}
    for c, lay in layouts.items():
        if lay is None or c in clash or NOT_A_CLASS.search(c):
            continue
        m = collections.defaultdict(set)
        for off, t, sz in lay:
            m[off].add((t, sz))
        if len(m) >= 3:
            bymap[c] = m
    fit_rows = []
    for sl, acc in sorted(offs.items()):
        if sl in poison or val.get(sl) not in (None, TOP) or sl not in slots:
            continue
        if len({k for k, _, _ in acc}) < 4:  # 3 offsets fit unrelated classes too often
            continue
        fits = []
        for c, m in bymap.items():
            exact = 0
            for k, t, sz in acc:
                fs = m.get(k)
                if not fs:
                    break
                if (t, sz) in fs:
                    exact += 1
                elif not (sz == 4 and INTLIKE.match(t) and any(INTLIKE.match(ft) for ft, _ in fs)):
                    break
            else:
                if exact >= 2:
                    fits.append(c)
        root = None
        for c in fits:
            if all(c in anc.setdefault(o, ancestors(o)) for o in fits):
                root = c
        fit_rows.append((sl, root or "", len(acc), ",".join(sorted(fits)[:6])))
        if root:
            val[sl] = root
            how[sl] = "fit"
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, "fit.tsv"), "w") as o:
        o.write("slot\tclass\toffsets\tfitting\n")
        for r_ in fit_rows:
            o.write("\t".join(map(str, r_)) + "\n")
    print(f"layout fit: {len(offs)} slots with offset accesses, {len(fit_rows)} undecided with 3+ offsets, "
          f"{sum(1 for r_ in fit_rows if r_[1])} get one class, "
          f"{sum(1 for r_ in fit_rows if not r_[1] and r_[3])} fit several unrelated classes")
    kinds = {"L": "local", "P": "parameter", "R": "return", "F": "field", "G": "global"}
    summary = collections.defaultdict(collections.Counter)
    rows = []
    for s, info in sorted(slots.items()):
        k = kinds[s[0]]
        if s in poison:
            st, c = "number", ""
        elif val.get(s) is TOP:
            st, c = "several", ""
        elif val.get(s) is None:
            st, c = "unknown", ""
        else:
            st, c = how.get(s, "flow"), val[s]
        summary[k][st] += 1
        tl = collections.Counter()
        for x, n_ in incoming.get(s, []):
            tl[x[1] if not isinstance(x, str) else x] += n_
        ev = ["%s x%d" % (k_, n_) for k_, n_ in tl.most_common(6)]
        rows.append((s, k, st, c, info["file"], str(info["line"]), info["name"], info.get("fn", ""),
                     poison.get(s, ""), "; ".join(ev), "; ".join(sorted(use_of.get(s, ())))))
    with open(os.path.join(OUT, "slots.tsv"), "w") as o:
        o.write("key\tkind\tstatus\tclass\tfile\tline\tname\tfunction\tpoison\tflows_in\tuses\n")
        for r in rows:
            o.write("\t".join(r) + "\n")
    # decisions for retypevar: locals, and parameters of functions defined in the tree
    for u, fam in family.items():
        usrs_of[fam].add(u)
    dec = dict(locals=[], params=[])
    groups = {}
    for s, info in slots.items():
        if s in poison or val.get(s) in (None, TOP) or NOT_A_CLASS.search(val[s]):
            continue
        if s[0] == "L":
            dec["locals"].append([info["file"], info["line"], info["name"], val[s]])
        elif s[0] == "P" and info.get("defined"):
            g, i = s[2:].rsplit("|", 1)
            groups.setdefault(g, {})[i] = val[s]
        elif s[0] == "R" and info.get("defined"):
            groups.setdefault(s[2:], {})["ret"] = val[s]
    for g, classes in sorted(groups.items()):
        us = sorted(usrs_of.get(g, ()))
        if len({rtype.get(u) for u in us if u in rtype}) > 1:
            continue  # its declarations disagree on the return type: unify them first (tools/unifydecl.py)
        ret = classes.pop("ret", None)
        dec["params"].append(dict(usrs=us, classes=classes, ret=ret, family=g if g.startswith("V:") else ""))
    dec["kinds"] = kinds_all
    json.dump(dec, open(os.path.join(OUT, "decisions.json"), "w"), indent=0)
    if "--why" in a:
        name = a[a.index("--why") + 1]
        for r in rows:
            if name in r[0] or name == r[6]:
                print("\n".join(f"  {h}: {v}" for h, v in zip(
                    "key kind status class file line name function poison flows_in uses".split(), r) if v))
                print()
        return
    print(f"{len(db) - errs}/{len(db)} units, {len(slots)} untyped slots, {len(flows)} flows, {len(uses)} cast uses")
    print(f"{'':<11}{'flow':>7}{'use':>7}{'several':>9}{'unknown':>9}{'number':>8}")
    for k in ("local", "parameter", "return", "field", "global"):
        c = summary[k]
        print(f"{k:<11}{c['flow']:>7}{c['use']:>7}{c['several']:>9}{c['unknown']:>9}{c['number']:>8}")
    print(f"decisions: {sum(1 for g in dec['params'] if g['ret'])} return values, "
          f"{len(dec['locals'])} locals, {sum(len(g['classes']) for g in dec['params'])} parameters "
          f"of {len(dec['params'])} functions defined in the tree -> build/typeflow/decisions.json")


if __name__ == "__main__":
    main()
