#!/usr/bin/env python3
"""Rewrite raw-offset field accesses into named field accesses, from clang's 32-bit MSVC record layout.

    *(float*)((char*)this + 0x4b0)      ->  this->m_fSteerAngle
    AF(float, 0x4b0)                    ->  this->m_fSteerAngle          (accessor macros: the call is replaced)
    *(int*)((intptr_t)veh + 0x10)       ->  veh->m_nFlags
    *(short*)((char*)p + 0x10)          ->  (*(short*)&p->m_nFlags)      (field there, other type: offset named)
    (CDoor*)((char*)veh + 0x5b0)        ->  &veh->m_doors[0]             (the address form: only when the field is a T)
    *(char**)((char*)e + 0x14)          ->  (char*)e->m_matrix           (a read of a pointer/integer field as another
                                                                          pointer/integer type of the same size)

Why: an offset is right for one layout only. A named field is right for every layout (the macOS port's
64-bit one too), and it is the decomp's own goal. For 32-bit MSVC both spellings are the same lvalue, so the
code should not change; ./match decides (see "Verify" below).

How: libclang parses each unit as i686-pc-windows-msvc (the MSVC record layout; tools/clangdb.py flags when
msvc/ exists, else port/posix/check.py --abi32 flags). A site is `*` of a cast to `T*` of `B + K`, where K is
an integer constant and B is a pointer to a class, cast to a char pointer or to an integer. K is looked up in
the class's layout (bases, nested structs, arrays): a field that starts at K and has T's size gives
`p->field`, a field that starts at K with another type or size gives `(*(T*)&p->field)`. Anything else is
reported, not changed: no field at K (the header needs it), K inside a field, the vtable pointer, a base
that is an int/char* variable (drafts: `int self`), a macro that does more than the access.
Only sites in .cpp files are changed (a header site is reported). After the edit each changed file must
still compile in every gate (check.py arm64 and --abi32 where port/posix exists, else clangdb flags); a
file that fails is bisected and the failing sites are left as they were.

Usage:
  python3 -I tools/fieldify.py [FILE...]            report only: build/fieldify/sites.tsv + summary
                                                    (with FILE: build/fieldify/sites-<first file's name>.tsv)
  python3 -I tools/fieldify.py --apply [FILE...]    rewrite, gate-check, keep what compiles
  python3 -I tools/fieldify.py --apply --exact      only sites where the field has the read's type (no puns, no pads)
  python3 -I tools/fieldify.py --why NOFIELD        list the classes/offsets that need a field (header work)
  python3 -I tools/fieldify.py --retyped            list fields read as pointers (`*(T**)&p->field`) but declared
                                                    as integers: they must become pointers for 64-bit

Verify (on the machine with the exe and MSVC):
  python3 -I tools/rename.py --baseline   # before --apply
  python3 -I tools/fieldify.py --apply
  python3 -I tools/rename.py --verify     # every address keeps its ./match status
  python3 -I tools/relocs.py && python3 -I tools/declcheck.py

Needs libclang's Python bindings: `pip install libclang`, or Homebrew LLVM / Debian python3-clang (found
automatically); LIBCLANG=/path/to/libclang.{so,dylib} overrides the library, CLANG_RESOURCE_DIR its builtin
headers (default: next to the library, else `clang -print-resource-dir`).

Sites it leaves (see sites.tsv): no-field (the class needs a field there: --why lists them), base-charptr-var /
base-int-var (a char*/int that is not a copy of a class pointer: give the variable its class type first),
vtable-slot calls through raw offsets (`*(char**)p + 0x10`) want real virtual calls, and file buffers
(collision, IPL, ...) must stay offset-based: their layout is the file's.
"""
import collections, glob, os, re, subprocess, sys
from concurrent.futures import ProcessPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "build", "fieldify")


# ---------------------------------------------------------------- libclang

_RP = {}


def rpath(name):
    """os.path.realpath, cached: it is asked once per syntax node (it was 64% of the scan time)."""
    r = _RP.get(name)
    if r is None:
        r = _RP[name] = os.path.realpath(name)
    return r


def load_clang():
    try:
        import clang.cindex as ci
    except ImportError:
        cands = sorted(glob.glob("/opt/homebrew/opt/llvm/lib/python3*/site-packages"))
        cands += sorted(glob.glob("/usr/lib/llvm-*/lib/python3*/site-packages")) + ["/usr/lib/python3/dist-packages"]
        for c in reversed(cands):
            if os.path.isdir(os.path.join(c, "clang")):
                sys.path.insert(0, c)
                break
        import clang.cindex as ci
    lib = os.environ.get("LIBCLANG")
    if not lib:
        for c in ["/opt/homebrew/opt/llvm/lib/libclang.dylib", *sorted(glob.glob("/usr/lib/llvm-*/lib/libclang.so*"))]:
            if os.path.exists(c):
                lib = c
    if lib and not ci.Config.loaded:
        ci.Config.set_library_file(lib)
    global RESOURCE_ARGS
    libdir = os.path.dirname(lib) if lib else ""
    res = sorted(glob.glob(os.path.join(libdir, "clang", "*"))) if libdir else []
    rd = os.environ.get("CLANG_RESOURCE_DIR") or (res[-1] if res else None)
    if not rd:
        try:
            rd = subprocess.run(["clang", "-print-resource-dir"], capture_output=True, text=True).stdout.strip() or None
        except OSError:
            rd = None
    RESOURCE_ARGS = ["-resource-dir", rd] if rd else []  # libclang does not find its builtin headers itself
    return ci


RESOURCE_ARGS = []


ci = None
K = None


def init():
    global ci, K
    if ci is None:
        import ctypes
        ci = load_clang()
        K = ci.CursorKind
        lib = ci.conf.lib  # constant evaluation is not wrapped by the bindings: declare it
        lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
        lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
        lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
        lib.clang_EvalResult_getKind.restype = ctypes.c_int
        lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
        lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
        lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]


# ---------------------------------------------------------------- flags

def gate_flags():
    """[(name, clang args without the compiler, -fsyntax-only or the file)]: every gate a changed file must pass."""
    # the port folder was port/macos, now port/posix (branch macos-port): take whichever exists
    port = next((q for q in (os.path.join(ROOT, "port", d, "check.py") for d in ("posix", "macos"))
                 if os.path.exists(q)), os.path.join(ROOT, "port", "posix", "check.py"))
    gates = []
    if os.path.exists(port):
        sys.path.insert(0, os.path.dirname(port))
        import check
        saved = list(sys.argv)
        sys.argv = [a for a in sys.argv if a != "--abi32"]
        check.ABI32 = False
        gates.append(("arm64", check.flags()[1:-1]))
        check.ABI32 = True
        gates.append(("abi32", check.flags()[1:-1]))
        check.ABI32 = False
        sys.argv = saved
    if os.path.isdir(os.path.join(ROOT, "msvc")):
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import clangdb
        clangdb.build_shim()
        gates.append(("msvc-headers", clangdb.flags()[1:]))
    return gates


def layout_flags(gates):
    """The 32-bit MSVC parse: real MSVC headers if there, else the port's --abi32 setup."""
    d = dict(gates)
    if not d.get("msvc-headers") and not d.get("abi32"):
        sys.exit("fieldify: no 32-bit MSVC parse available: needs msvc/ (tools/clangdb.py) or port/posix/check.py")
    return d.get("msvc-headers") or d["abi32"]


# ---------------------------------------------------------------- matching

TRANSPARENT = None


def strip(c):
    while c is not None and c.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR):
        kids = [k for k in c.get_children()]
        if len(kids) != 1:
            break
        c = kids[0]
    return c


def operand(cast):
    """The expression a cast converts (the last child that is an expression)."""
    kids = [k for k in cast.get_children() if k.kind.is_expression()]
    return kids[-1] if kids else None


def is_cast(c):
    return c is not None and c.kind in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_STATIC_CAST_EXPR,
                                        K.CXX_FUNCTIONAL_CAST_EXPR)


def canon(t):
    return t.get_canonical()


def int_value(c):
    c = strip(c)
    if c is None:
        return None
    if c.kind == K.INTEGER_LITERAL:
        r = ci.conf.lib.clang_Cursor_Evaluate(c)
        if not r:
            return None
        try:
            if ci.conf.lib.clang_EvalResult_getKind(r) != 1:  # CXEval_Int
                return None
            return ci.conf.lib.clang_EvalResult_getAsLongLong(r)
        finally:
            ci.conf.lib.clang_EvalResult_dispose(r)
    if c.kind == K.UNARY_OPERATOR:  # -K
        kids = list(c.get_children())
        toks = [t.spelling for t in c.get_tokens()]
        if len(kids) == 1 and toks[:1] == ["-"]:
            v = int_value(kids[0])
            return -v if v is not None else None
    return None


def record_of_pointer(t):
    t = canon(t)
    if t.kind != ci.TypeKind.POINTER:
        return None
    p = canon(t.get_pointee())
    return p if p.kind == ci.TypeKind.RECORD else None


MODIFIED = set()  # declarations (file, offset) written after their initialiser, or whose address is taken


def dkey(decl):
    return (decl.location.file.name if decl.location.file else "", decl.extent.start.offset)


def traced(ref):
    """A char*/int variable initialised from a class pointer and never modified (nor the pointer it copies):
    the class pointer expression (`this`, or a reference to an unmodified variable/parameter), else None."""
    decl = ref.referenced
    if decl is None or decl.kind != K.VAR_DECL or dkey(decl) in MODIFIED:
        return None
    inits = [k for k in decl.get_children() if k.kind.is_expression()]
    if len(inits) != 1:
        return None
    init_ = strip(inits[0])
    if not is_cast(init_):
        return None
    x = strip(operand(init_))
    if x is None or record_of_pointer(x.type) is None:
        return None
    if x.kind == K.CXX_THIS_EXPR:
        return x
    if x.kind == K.DECL_REF_EXPR and x.referenced is not None and dkey(x.referenced) not in MODIFIED \
            and x.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
        return x
    return None


def base_of(e):
    """B + K with B = (char*)X or (intptr_t)X, X a pointer to a class: (X cursor, record type) or a reason."""
    e = strip(e)
    if not is_cast(e) and e.kind == K.DECL_REF_EXPR:
        x = traced(e)
        if x is not None:
            return x, record_of_pointer(x.type)
    if not is_cast(e):
        t = canon(e.type)
        if t.kind == ci.TypeKind.POINTER and canon(t.get_pointee()).kind in (ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U,
                                                                             ci.TypeKind.SCHAR, ci.TypeKind.UCHAR):
            return None, "base-charptr-var"
        if t.kind in (ci.TypeKind.INT, ci.TypeKind.UINT, ci.TypeKind.LONG, ci.TypeKind.ULONG):
            return None, "base-int-var"
        return None, "base-other"
    x = strip(operand(e))
    if x is None:
        return None, "base-other"
    rec = record_of_pointer(x.type)
    if rec is None:
        return None, "base-not-class"
    return x, rec


def match_deref(u):
    """u: UNARY_OPERATOR. ((cast T*), X, record, K) or (None, reason)."""
    kids = list(u.get_children())
    if len(kids) != 1:
        return None
    inner = strip(kids[0])
    it = canon(inner.type)
    if it.kind != ci.TypeKind.POINTER or canon(it.get_pointee()).spelling != canon(u.type).spelling:
        return None  # not a dereference
    if not is_cast(inner):
        return None
    return match_cast(inner)


def match_cast(inner):
    """inner: a cast to T* of `B + K`. ((cast T*), X, record, K), (None, reason) or None."""
    add = strip(operand(inner))
    if add is None or add.kind != K.BINARY_OPERATOR:
        return None
    try:
        op = add.binary_operator
    except Exception:
        return None
    if op not in (ci.BinaryOperator.Add, ci.BinaryOperator.Sub):
        return None
    a, b = list(add.get_children())
    kv = int_value(b)
    other = a
    if kv is None and op == ci.BinaryOperator.Add:
        kv, other = int_value(a), b
    if kv is None or (strip(other).kind == K.BINARY_OPERATOR and not is_cast(strip(other))):
        return match_indexed(inner, add)
    ot = canon(strip(other).type)
    if ot.kind == ci.TypeKind.POINTER:
        # pointer arithmetic scales by the element size: `(char*)(ip + 0x2e)` with int* ip is byte 0xb8, not 0x2e
        ps = canon(ot.get_pointee())
        sz = 1 if ps.kind == ci.TypeKind.VOID else ps.get_size()
        if sz > 1:
            kv *= sz
    if op == ci.BinaryOperator.Sub:
        kv = -kv
    x, rec = base_of(other)
    if x is None:
        return (None, rec)
    return (inner, x, rec, kv)


def match_indexed(inner, add):
    """`(T*)((char*)X + K + E * S)` in any order: one byte-pointer base, literals, one product with a literal
    stride. ((cast), X, record, K, (E cursor, S)) or None. A record array: `X->array[E].field`."""
    terms = []

    def flat(e, sign):
        e = strip(e)
        if e.kind == K.BINARY_OPERATOR and not is_cast(e):
            try:
                op = e.binary_operator
            except Exception:
                return False
            if op in (ci.BinaryOperator.Add, ci.BinaryOperator.Sub):
                x, y = list(e.get_children())
                return flat(x, sign) and flat(y, sign if op == ci.BinaryOperator.Add else -sign)
        terms.append((e, sign))
        return True

    if not flat(add, 1):
        return None
    k, base, idx = 0, None, None
    for e, sign in terms:
        v = int_value(e)
        if v is not None:
            k += sign * v
            continue
        t = canon(e.type)
        if t.kind == ci.TypeKind.POINTER:
            if base is not None or sign < 0 or not is_cast(e) or canon(t.get_pointee()).kind not in (
                    ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U, ci.TypeKind.SCHAR, ci.TypeKind.UCHAR):
                return None
            base = e
            continue
        if e.kind == K.BINARY_OPERATOR and idx is None and sign > 0:
            try:
                op = e.binary_operator
            except Exception:
                return None
            if op == ci.BinaryOperator.Mul:
                x, y = list(e.get_children())
                sv, ev = int_value(y), x
                if sv is None:
                    sv, ev = int_value(x), y
                if sv is not None and sv > 1:
                    idx = (ev, sv)
                    continue
        return None
    if base is None or idx is None:
        return None
    x = strip(operand(base))
    rec = record_of_pointer(x.type) if x is not None else None
    if rec is None:
        return None
    return (inner, x, rec, k, idx)


# ---------------------------------------------------------------- layout lookup

def fields_of(rt):
    """[(name, offset bytes, type, is_bitfield)] of direct fields; anonymous members get name ''."""
    out = []
    for f in rt.get_fields():
        off = f.get_field_offsetof()
        if off < 0:
            continue
        out.append((f.spelling if not f.is_anonymous() else "", off // 8, canon(f.type), f.is_bitfield()))
    return out


def resolve(rt, k, size, depth=0):
    """Path to the field at byte k of record rt: ([steps], exact) or (None, reason). steps: ('.', name)|('[]', i)."""
    if depth > 12:
        return None, "too-deep"
    decl = rt.get_declaration()
    decl = decl.get_definition() or decl  # a forward declaration earlier in the unit has no bases
    for ch in decl.get_children():
        if ch.kind == K.CXX_BASE_SPECIFIER:
            bt = canon(ch.type)
            bo = ch.get_base_offsetof(decl) // 8
            if bo <= k < bo + bt.get_size():
                r = resolve(bt, k - bo, size, depth + 1)
                if r[0] is not None:
                    return r
    fail = None  # union members overlap: a miss in one must not hide a hit in the next
    for name, off, ft, bit in fields_of(rt):
        fs = ft.get_size()
        if not (off <= k < off + max(fs, 1)):
            continue
        if bit:
            fail = (None, "bitfield")
            continue
        rel = k - off
        if ft.kind == ci.TypeKind.RECORD and (rel != 0 or fs != size or not name):   # an anonymous union/struct has no name to stop at: go in
            r = resolve(ft, rel, size, depth + 1)
            if r[0] is not None:
                return ([("." , name)] if name else []) + r[0], r[1]
            if rel != 0:
                fail = r
                continue
        if ft.kind == ci.TypeKind.CONSTANTARRAY and (rel != 0 or fs != size):
            et = canon(ft.element_type)
            es = et.get_size()
            if es > 0:
                i, rem = divmod(rel, es)
                step = [("." , name), ("[]", i)]
                if rem == 0 and es == size:
                    return step, et
                if et.kind == ci.TypeKind.RECORD:
                    r = resolve(et, rem, size, depth + 1)
                    if r[0] is not None:
                        return step + r[0], r[1]
                    fail = r
                    continue
                if rem == 0:
                    return step, et
                fail = (None, "inside-field")
                continue
        if rel == 0:
            return ([("." , name)] if name else []), ft
        fail = (None, "inside-field")
    if fail:
        return fail
    if k < 4 and any(c.kind == K.CXX_METHOD and c.is_virtual_method() for c in decl.get_children()):
        return None, "vptr"
    return None, "no-field"


def path_text(steps):
    s = ""
    for kind, v in steps:
        s += f"[{v}]" if kind == "[]" else ("." + v)
    return s[1:] if s.startswith(".") else s


# ---------------------------------------------------------------- per unit

ACCESSOR = re.compile(r"^\(?\s*\*\s*\(")
TYPE_WORDS = {"char", "int", "short", "long", "float", "double", "unsigned", "signed", "void", "const", "intptr_t",
              "uintptr_t", "bool"}
SIMPLE = re.compile(r"^(this|[A-Za-z_]\w*(\s*(->|\.)\s*[A-Za-z_]\w*|\[[^\[\]]*\])*)$")


def ext_text(src, c):
    e = c.extent
    if e.start.file is None or e.end.file is None or e.start.file.name != e.end.file.name:
        return None
    return src[e.start.offset:e.end.offset]


def scan_unit(path):
    """Every candidate site of one unit: dicts with file/offsets/replacement or reason."""
    init()
    gates = gate_flags()
    args = [a for a in layout_flags(gates) if a not in ("-fsyntax-only",)] + RESOURCE_ARGS
    idx = ci.Index.create()
    opts = ci.TranslationUnit.PARSE_DETAILED_PROCESSING_RECORD
    tu = idx.parse(path, args=args, options=opts)
    if any(d.severity >= ci.Diagnostic.Error for d in tu.diagnostics):
        return [{"file": path, "reason": "parse-error", "line": 0}]
    srcs = {}
    accessors = set()  # macros whose body is one raw-offset access and nothing else
    for c in tu.cursor.get_children():
        if c.kind == K.MACRO_DEFINITION and c.location.file is not None \
                and rpath(c.location.file.name).startswith(ROOT):
            toks = [t.spelling for t in c.get_tokens()]
            if len(toks) < 2:
                continue
            body = toks[1:]
            name_tok = list(c.get_tokens())
            # function-like: `(` right after the name, no space (source columns adjacent)
            if body and body[0] == "(" and name_tok[1].extent.start.offset == name_tok[0].extent.end.offset:
                body = body[body.index(")") + 1:]
            text = " ".join(body)
            calls = [m.group(1) for m in re.finditer(r"([A-Za-z_]\w*)\s*\(", text)]
            if ACCESSOR.match(text) and not [x for x in calls if x not in TYPE_WORDS] and text.count("+") + text.count("-") == 1:
                accessors.add(toks[0])
    sites = []
    MODIFIED.clear()
    ASSIGN = {getattr(ci.BinaryOperator, n) for n in ("Assign", "MulAssign", "DivAssign", "RemAssign", "AddAssign",
                                                      "SubAssign", "ShlAssign", "ShrAssign", "AndAssign", "XorAssign",
                                                      "OrAssign") if hasattr(ci.BinaryOperator, n)}

    def text_of(fname):
        if fname not in srcs:
            srcs[fname] = open(fname, encoding="latin-1").read()
        return srcs[fname]

    def mark(c):
        c = strip(c)
        if c is not None and c.kind == K.DECL_REF_EXPR and c.referenced is not None:
            MODIFIED.add(dkey(c.referenced))

    casts = []  # (cast, its parents): the address form `(T*)((char*)p + K)` -> `&p->field`
    pending = []  # (unary operator, its parents): matched after the walk, when MODIFIED is complete
    subs = []  # (array subscript, its parents): the byte form `((char*)p)[K]`

    def walk(c, parents, depth):
        # one walk for both jobs. The file test only near the top: what is inside a declaration is in its file.
        if depth <= 2:
            loc = c.location
            if loc.file is not None and not rpath(loc.file.name).startswith(ROOT):
                return
        kind = c.kind
        kids = list(c.get_children())
        if kind == K.BINARY_OPERATOR or kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
            try:
                op = c.binary_operator
            except Exception:
                op = None
            if kids and (kind == K.COMPOUND_ASSIGNMENT_OPERATOR or op in ASSIGN):
                mark(kids[0])
        elif kind == K.UNARY_OPERATOR:
            # anything but a plain read: ++/--/&. The operator comes from the source text (tokenising every
            # unary operator was most of the scan time).
            e = c.extent
            txt = None
            if e.start.file is not None and e.end.file is not None and e.start.file.name == e.end.file.name:
                txt = text_of(rpath(e.start.file.name))[e.start.offset:e.end.offset].strip()
            if kids and (not txt or txt[:2] in ("++", "--") or txt[:1] == "&" or txt[-2:] in ("++", "--")
                         or not re.match(r"[-+!~*&(]", txt)):  # not an operator at the start: a macro, be careful
                mark(kids[0])
            pending.append((c, parents))
        elif kind == K.CSTYLE_CAST_EXPR or kind == K.CXX_REINTERPRET_CAST_EXPR:
            casts.append((c, parents))
        elif kind == K.ARRAY_SUBSCRIPT_EXPR:
            subs.append((c, parents))
        elif kind == K.VAR_DECL and canon(c.type).kind in (ci.TypeKind.LVALUEREFERENCE,):
            for k in kids:
                if k.kind.is_expression():
                    mark(k)  # bound to a non-const reference: may be written through it
        if kids:
            below = parents + [c]
            for k in kids:
                walk(k, below, depth + 1)

    def visit_pending():
        done = set()
        for c, parents in pending:
            m = match_deref(c)
            if m is not None:
                sites.append(site(c, m, parents))
                e = strip(list(c.get_children())[0]).extent
                done.add((e.start.offset, e.end.offset))
            else:
                r = retyped(c)
                if r is not None:
                    sites.append(r)
        for c, parents in subs:
            # `((char*)p)[K]` is `*(char*)((char*)p + K)`: one byte of the object
            kids = list(c.get_children())
            if len(kids) != 2:
                continue
            base = strip(kids[0])
            kv = int_value(kids[1])
            if kv is None or not is_cast(base):
                continue
            bt = canon(base.type)
            if bt.kind != ci.TypeKind.POINTER or canon(bt.get_pointee()).kind not in (
                    ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U, ci.TypeKind.SCHAR, ci.TypeKind.UCHAR):
                continue
            x = strip(operand(base))
            rec = record_of_pointer(x.type) if x is not None else None
            if rec is None:
                continue
            sites.append(site(c, (base, x, rec, kv), parents, sub=True))
            e = base.extent
            done.add((e.start.offset, e.end.offset))
        for c, parents in casts:
            e = c.extent
            if (e.start.offset, e.end.offset) in done or canon(c.type).kind != ci.TypeKind.POINTER:
                continue
            pt = canon(c.type.get_pointee())
            if pt.kind in (ci.TypeKind.VOID, ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U, ci.TypeKind.SCHAR,
                           ci.TypeKind.UCHAR, ci.TypeKind.FUNCTIONPROTO) or pt.get_size() <= 0:
                continue  # not a typed view
            m = match_cast(c)
            if m is not None and m[0] is not None:
                sites.append(site(c, m, parents, addr=True))

    def retyped(u):
        """`*(T*)&p->field` where T is a pointer and the field is not (left by --apply's retype form, or
        written by hand): right on 32-bit, but on 64-bit it reads 8 bytes from a 4-byte field. The field
        must be declared as a pointer."""
        kids = list(u.get_children())
        if len(kids) != 1:
            return None
        cast = strip(kids[0])
        if not is_cast(cast) or canon(cast.type).kind != ci.TypeKind.POINTER:
            return None
        if canon(u.type).spelling != canon(cast.type.get_pointee()).spelling:
            return None  # not a dereference
        addr = strip(operand(cast))
        if addr is None or addr.kind != K.UNARY_OPERATOR:
            return None
        akids = list(addr.get_children())
        toks = [t.spelling for t in addr.get_tokens()]
        if len(akids) != 1 or toks[:1] != ["&"]:
            return None
        mem = strip(akids[0])
        if mem is None or mem.kind not in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            return None
        tt, ft = canon(cast.type.get_pointee()), canon(mem.type)
        if tt.kind != ci.TypeKind.POINTER or ft.kind == ci.TypeKind.POINTER:
            return None
        e = u.extent
        fname = rpath(e.start.file.name) if e.start.file else path
        field = mem.referenced
        arr = ""
        while field is None and mem.kind == K.ARRAY_SUBSCRIPT_EXPR:  # pad_7c[98]: name the array
            mem = strip(list(mem.get_children())[0])
            field, arr = mem.referenced, "[]"
        owner = field.semantic_parent.spelling if field is not None and field.semantic_parent else ""
        return {"file": fname, "line": e.start.line, "start": e.start.offset, "end": e.end.offset,
                "reason": "retyped-ptr-in-int", "class": owner,
                "offset": field.get_field_offsetof() // 8 if field is not None and field.kind == K.FIELD_DECL
                and field.get_field_offsetof() >= 0 else 0,
                "old": text_of(fname)[e.start.offset:e.end.offset],
                "field": f"{owner}::{field.spelling}{arr}" if field is not None else "?"}

    TK = ci.TypeKind
    VALUE_KINDS = {TK.POINTER, TK.INT, TK.UINT, TK.LONG, TK.ULONG, TK.SHORT, TK.USHORT, TK.CHAR_S, TK.CHAR_U,
                   TK.SCHAR, TK.UCHAR, TK.ENUM}

    def up(u, parents):
        """(the first ancestor that is not a paren / implicit node, the child of it on the way to u)."""
        child = u
        for p in reversed(parents):
            if p.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                child = p
                continue
            return p, child
        return None, child

    def is_read(u, parents):
        p, child = up(u, parents)
        if p is None:
            return False
        if p.kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
            return list(p.get_children())[0] != child
        if p.kind == K.BINARY_OPERATOR:
            try:
                op = p.binary_operator
            except Exception:
                return False
            return not (op in ASSIGN and list(p.get_children())[0] == child)
        if p.kind == K.UNARY_OPERATOR:
            e = p.extent
            if e.start.file is None:
                return False
            txt = text_of(rpath(e.start.file.name))[e.start.offset:e.end.offset].strip()
            return not (txt[:2] in ("++", "--") or txt[:1] == "&" or txt[-2:] in ("++", "--"))
        if p.kind in (K.MEMBER_REF_EXPR, K.VAR_DECL) and canon(p.type).kind == TK.LVALUEREFERENCE:
            return False
        return True

    def postfix_parent(u, parents):
        if parents and parents[-1].kind == K.PAREN_EXPR:
            return False
        p, _ = up(u, parents)
        return p is not None and p.kind in (K.ARRAY_SUBSCRIPT_EXPR, K.MEMBER_REF_EXPR, K.CALL_EXPR)

    def site(u, m, parents, addr=False, sub=False):
        e = u.extent
        fname = rpath(e.start.file.name) if e.start.file else path
        d = {"file": fname, "line": e.start.line, "start": e.start.offset, "end": e.end.offset}
        if m[0] is None:
            d["reason"] = m[1]
            return d
        cast, x, rec, k = m[:4]
        index = m[4] if len(m) > 4 else None
        tsize = canon(cast.type.get_pointee()).get_size()
        d["class"] = rec.spelling
        d["offset"] = k
        d["ctype"] = canon(cast.type.get_pointee()).spelling
        d["size"] = tsize
        d["csize"] = rec.get_size()  # sizeof the class: 1 = a method-only placeholder
        for par in reversed(parents):  # the enclosing function: placeholder classes bundle methods of different classes
            if par.kind in (K.FUNCTION_DECL, K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR):
                owner = par.semantic_parent.spelling if par.semantic_parent is not None and par.semantic_parent.kind in (K.CLASS_DECL, K.STRUCT_DECL) else ""
                d["func"] = (owner + "::" if owner else "") + par.spelling
                break
        steps, how = resolve(rec, k, tsize)
        if steps is None:
            # past the end of the class: the pointer's type is wrong (Phase 4), not a missing field
            d["reason"] = "beyond-size" if how == "no-field" and k >= rec.get_size() else how
            return d
        src = text_of(fname)
        whole = src[e.start.offset:e.end.offset]
        macro = not whole.lstrip("(").startswith("*")
        if sub:  # `((char*)p)[K]`
            macro = not re.match(r"\(\s*\(\s*(unsigned |signed )?char\s*\*\s*\)", whole) or not whole.rstrip().endswith("]")
            if macro:
                d["reason"] = "macro-nested"
                return d
        if addr:
            d["addr"] = True
            if not re.match(r"\(\s*(const\s+)?[A-Za-z_]", whole) or not whole.rstrip().endswith(")"):
                d["reason"] = "macro-nested"
                return d
            macro = False
        if macro:
            name = re.match(r"[A-Za-z_]\w*", whole)
            if not name or name.group(0) not in accessors or not whole.rstrip().endswith(")"):
                d["reason"] = "macro-nested"
                return d
            # the macro call must be only this access: no enclosing node spans the same call with more in it
            for p in reversed(parents):
                pe = p.extent
                if pe.start.offset != e.start.offset or pe.end.offset != e.end.offset:
                    break
                if p.kind not in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                    d["reason"] = "macro-does-more"
                    return d
            if x.kind == K.CXX_THIS_EXPR:
                xt = "this"
            elif x.kind == K.DECL_REF_EXPR:
                xt = x.spelling  # the class pointer itself (a traced char*/int copy resolves to it)
            else:
                d["reason"] = "macro-base-expr"
                return d
        elif x.kind == K.CXX_THIS_EXPR:
            xt = "this"
        elif x.kind == K.DECL_REF_EXPR:
            xt = x.spelling
        else:
            xt = ext_text(src, x)
            if xt is None:
                d["reason"] = "base-text"
                return d
            xt = xt.strip()
            if not SIMPLE.match(xt):
                xt = f"({xt})"
        if index is not None:
            # the array whose element is `stride` bytes: the same path one stride further differs in that index only
            ev, stride = index
            steps2, _ = resolve(rec, k + stride, tsize)
            pos = None
            if steps2 is not None and len(steps2) == len(steps):
                diff = [i for i, (p, q) in enumerate(zip(steps, steps2)) if p != q]
                if len(diff) == 1 and steps[diff[0]][0] == "[]" and steps2[diff[0]][1] == steps[diff[0]][1] + 1:
                    pos = diff[0]
            et = ext_text(src, ev)
            if pos is None or et is None or macro or addr and False:
                d["reason"] = "indexed-no-array"
                return d
            et = et.strip()
            if not re.match(r"^[A-Za-z_]\w*((->|\.)\w+|\[\w+\])*$", et):
                et = et if steps[pos][1] == 0 else f"({et})"
            steps = list(steps)
            steps[pos] = ("[]", et if steps[pos][1] == 0 else f"{et} + {steps[pos][1]}")
        path_s = path_text(steps)
        if not path_s:
            d["reason"] = "whole-object"
            return d
        tt = cast.type.get_pointee()
        same = canon(tt).spelling == canon(how).spelling if not isinstance(how, str) else False
        if addr and not same:
            d["reason"] = "addr-other-type"  # `(T*)((char*)p + K)` and the field at K is not a T
            d.update(path=path_s, ftype=how.spelling if not isinstance(how, str) else "")
            return d
        vcast = False
        if not addr and not same and not isinstance(how, str):
            # a pointer or integer field read as another pointer or integer type of the same size: the value, cast
            # (`*(char**)((char*)e + 0x14)` -> `(char*)e->m_matrix`): same code, and the field keeps its real type
            tk, fk = canon(tt), canon(how)
            if tk.kind in VALUE_KINDS and fk.kind in VALUE_KINDS and tk.get_size() == fk.get_size() and is_read(u, parents):
                spell = tt.spelling.replace(" *", "*")
                if fk.kind == ci.TypeKind.POINTER and tk.kind != ci.TypeKind.POINTER:
                    spell = "uintptr_t" if tk.kind in (ci.TypeKind.UINT, ci.TypeKind.ULONG) else "intptr_t"
                new = f"({spell}){xt}->{path_s}"
                if postfix_parent(u, parents):
                    new = f"({new})"
                vcast = True
        if vcast:
            pass
        elif addr:
            new = f"&{xt}->{path_s}"
        elif same:
            new = f"{xt}->{path_s}"
        else:
            new = f"(*({tt.spelling}*)&{xt}->{path_s})"
        d.update(new=new, old=whole, exact=same, macro=macro, vcast=vcast, path=path_s,
                 ftype=how.spelling if not isinstance(how, str) else "")
        if not same and canon(tt).kind == ci.TypeKind.POINTER and not isinstance(how, str) \
                and canon(how).kind != ci.TypeKind.POINTER:
            d["ptr_in_int"] = True  # 32-bit fine; for 64-bit the field must be declared as a pointer
        if not fname.endswith((".cpp", ".c")):
            d["reason"] = "in-header"
        return d

    walk(tu.cursor, [], 0)
    visit_pending()
    # a header site shows up in every unit that includes it: keep one copy per position
    uniq = {}
    for s in sites:
        uniq[(s["file"], s.get("start"), s.get("end"))] = s
    return list(uniq.values())


# ---------------------------------------------------------------- apply + gate

def compiles(path, gates):
    for name, fl in gates:
        r = subprocess.run(["clang++", *fl, "-fsyntax-only", path], capture_output=True, text=True)
        if r.returncode != 0:
            return False
    return True


def write_with(path, original, sites):
    s = original
    for st in sorted(sites, key=lambda d: -d["start"]):
        s = s[:st["start"]] + st["new"] + s[st["end"]:]
    open(path, "w", encoding="latin-1").write(s)


def apply_file(args):
    path, sites = args
    init()
    gates = gate_flags()
    original = open(path, encoding="latin-1").read()
    # nested sites (one inside another's text) can't both be replaced: keep the outer
    sites = sorted(sites, key=lambda d: (d["start"], -d["end"]))
    flat, last_end = [], -1
    for st in sites:
        if st["start"] >= last_end:
            flat.append(st)
            last_end = st["end"]
    good, bad = [], []

    def trial(group):
        write_with(path, original, good + group)
        return compiles(path, gates)

    def bisect(group):
        if not group:
            return
        if trial(group):
            good.extend(group)
            return
        if len(group) == 1:
            bad.extend(group)
            return
        mid = len(group) // 2
        bisect(group[:mid])
        bisect(group[mid:])

    bisect(flat)
    write_with(path, original, good)
    if not good:
        open(path, "w", encoding="latin-1").write(original)
    return path, len(good), [b["line"] for b in bad]


# ---------------------------------------------------------------- main

def sources():
    out = []
    for d, _, fs in os.walk(os.path.join(ROOT, "src")):
        out += [os.path.join(d, f) for f in fs if f.endswith(".cpp")]
    return sorted(out)


def progress(what, i, n, _t0=[None]):
    import time
    _t0[0] = _t0[0] or time.time()
    if i % 10 == 0 or i == n:
        el = time.time() - _t0[0]
        print(f"[{what}] {i}/{n} {el:.0f}s, eta {el / i * (n - i):.0f}s", file=sys.stderr, flush=True)
        if i == n:
            _t0[0] = None


def skip_funcs():
    """Functions the rewrite makes worse (a named field changes the compiler's alias/scheduling decisions): tools/fieldify-skip.txt."""
    p = os.path.join(ROOT, "tools", "fieldify-skip.txt")
    return {l.split("#")[0].strip() for l in open(p)} - {""} if os.path.exists(p) else set()


def main():
    argv = sys.argv[1:]
    if "--suggest" in argv:  # evidence for the class of char*/int variables: tools/suggest.py
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # -I: no script dir on sys.path
        import suggest
        return suggest.main([os.path.realpath(a) for a in argv if not a.startswith("-")])
    apply = "--apply" in argv
    files = [os.path.realpath(a) for a in argv if not a.startswith("-")] or sources()
    os.makedirs(OUT, exist_ok=True)
    allsites = {}
    with ProcessPoolExecutor(os.cpu_count()) as ex:
        for i, res in enumerate(ex.map(scan_unit, files, chunksize=1), 1):
            progress("scan", i, len(files))
            for s in res:
                allsites[(s["file"], s.get("start"), s.get("end"))] = s
    sites = list(allsites.values())
    rows = []
    for s in sorted(sites, key=lambda d: (d["file"], d.get("start") or 0)):
        rel = os.path.relpath(s["file"], ROOT)
        status = s.get("reason") or ("exact" if s.get("exact") else "value-cast" if s.get("vcast") else "retype-ptr-in-int" if s.get("ptr_in_int") else "retype")
        rows.append(f"{rel}:{s['line']}\t{status}\t{s.get('class', '')}\t"
                    f"{hex(s['offset']) if 'offset' in s else ''}\t{(s.get('old') or '').strip()[:100]}\t{s.get('new', '')}\t{s.get('ctype', '')}\t{s.get('size', '')}\t{s.get('func', '')}\t{s.get('csize', '')}\t{s.get('path', '')}\t{s.get('ftype', '')}")
    open(os.path.join(OUT, "sites.tsv" if not [a for a in argv if not a.startswith("-")] else
                      "sites-" + os.path.splitext(os.path.basename([a for a in argv if not a.startswith("-")][0]))[0] + ".tsv"), "w").write("\n".join(rows) + "\n")
    c = collections.Counter(r.split("\t")[1] for r in rows)
    print(f"{len(rows)} sites: " + ", ".join(f"{k} {v}" for k, v in c.most_common()))
    if "--retyped" in argv:
        need = collections.Counter(s.get("field") for s in sites if s.get("reason") == "retyped-ptr-in-int")
        print(f"{len(need)} fields read as pointers but declared as integers (declare them as pointers):")
        for f, n in need.most_common():
            print(f"{n:5d}  {f}")
    if "--why" in argv:
        need = collections.Counter((s["class"], s["offset"]) for s in sites if s.get("reason") in ("no-field", "beyond-size"))
        for (cls, off), n in need.most_common(60):
            print(f"{n:5d}  {cls} +{off:#x}")
    if not apply:
        return 0
    byfile = collections.defaultdict(list)
    skip = skip_funcs()
    exact_only = "--exact" in argv  # only a field of the same type and size, never a pad: no `(*(T*)&p->f)` puns
    for s in sites:
        if exact_only and (not (s.get("exact") or s.get("vcast")) or re.search(r"\b_?pad", s.get("new", ""))):
            continue
        if "new" in s and not s.get("reason") and not any(s.get("func", "").endswith(f) for f in skip):
            byfile[s["file"]].append(s)
    total, failed = 0, 0
    with ProcessPoolExecutor(os.cpu_count()) as ex:
        for i, (path, n, bad) in enumerate(ex.map(apply_file, sorted(byfile.items()), chunksize=1), 1):
            progress("apply", i, len(byfile))
            total += n
            failed += len(bad)
            if bad:
                print(f"  {os.path.relpath(path, ROOT)}: {len(bad)} left as they were (don't compile): lines {bad[:10]}")
    print(f"rewritten {total} sites in {len(byfile)} files; {failed} left (gate failures)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
