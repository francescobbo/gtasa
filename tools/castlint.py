#!/usr/bin/env python3
"""Type-aware cast lint (libclang): what tools/lint.py cannot see without types.

  tools/castlint.py                 all rules, counts vs tools/castlint-baseline.txt; exit 1 if a count rose
  tools/castlint.py --rule NAME     list the findings of one rule
  tools/castlint.py --update-baseline
  tools/castlint.py FILE...         only these units (no baseline check, parse errors still fail)

Rules for expressions written in src/ or include/:

  scalar-as-array   indexing from the address of a scalar, e.g. `(&gbExitCam0)[i]`. Separate variables
                    need not be adjacent. Declare the original table with its full extent.
  pointer-hex-offset  adding or subtracting a hex literal on a pointer, even without a cast.
                    The displacement counts elements of the pointer's type.
  pointer-offset-math  converting a pointer to an integer, adding or subtracting a byte displacement,
                    and converting back to a pointer. Even intptr_t arithmetic can encode the wrong layout.
                    Recovering a containing record with only offsetof(Type, member) uses the native layout.

  object-as-bytes   a pointer to a class object cast to a pointer to a scalar: `(char*)ped`, `(float*)this`,
                    `(int*)&vec`. The bytes of an object are its fields: this is offset math on a known type.
  pointer-as-int    a pointer cast to an integer type that is not `intptr_t` / `uintptr_t` (`(int)p`, `(unsigned)p`).
  int-as-pointer    an integer expression that is not a literal cast to a pointer: `(CPed*)handle`, `(char*)(x + 4)`.
  bytes-as-typed    a scalar pointer with arithmetic cast to another pointer type: `*(float*)(p + 0x10)`,
                    `(CVector*)(buf + 0x30)`: a typed read at a computed offset; the pointer has a real type.
                    Not when the base is `(char*)object`: that site is an object-as-bytes finding (counted once).
  scaled-offset     the sum of a class pointer and an integer, converted to another type: `*(float*)(ped + 0x47c)`.
                    Pointer arithmetic scales by sizeof(class): this is what is left when a `char*` variable gets
                    its class type and a use (often in a macro) still adds a byte offset. It compiles, and reads
                    far outside the object. `./match` sees it only in a function that matched before.
  same-type-cast    a cast of a pointer to the type it already has: `((CPed*)ped)->SetupLighting()` with `ped` a
                    `CPed*`. Left over when a variable gets its class type. `--fix-same-type` removes them.
  ctor-overload     a cast between unrelated record pointers selects a constructor when another public
                    constructor accepts the original pointer with identical remaining parameters.
                    Check which constructor the original used, including its inlined field stores.

  sentinel-width    0xffffffff used directly with a pointer, long or pointer-sized integer in a cast,
                    initialization, assignment, argument, return or comparison. On macOS arm64 it only
                    sets the low 32 bits. Use -1 if all bits should be set. Review unsigned uses for
                    intentional 32-bit limits. An int parameter stays 32 bits on both targets.
  intptr-narrowed   a pointer's value as `intptr_t` / `uintptr_t` (`(intptr_t)p`, `(intptr_t)a - (intptr_t)b`) that goes
                    on, with no cast, into a 32-bit integer: a variable, an assignment, an argument, a return value
                    (`int f = (intptr_t)FileOpen(...)`). The cast keeps pointer-as-int quiet, the conversion after it
                    cuts the pointer to 32 bits on a 64-bit build. A mask (`(uintptr_t)p & 3`) and an element index (`((intptr_t)p - (intptr_t)base) / 0x28`) are not this rule.
  literal-sizeof    a literal that is the 32-bit size of the type the code uses it for, where that size changes on a
                    64-bit build (the type holds a pointer or a vtable, or is a pointer):
                    an allocation cast to `T*` whose byte count is `n * sizeof(T)` or `sizeof(T)` as a literal
                    (`(CPathNode*)RwMalloc(n * 0x1c, 0)`, `(void**)RwMalloc(n * 4, 0)`), a byte stride over
                    `T` objects (`(T*)((char*)base + i * 0x1c)`, `(char*)nodes + i * 0x1c` with nodes a `T*`), and an
                    element index from a byte distance (`((intptr_t)fire - (intptr_t)this) / 0x28`, a CFire*).
                    Write `sizeof(T)`, or index the `T*`. Reported at the literal.
  file-record       a pointer-in-file finding (a struct with pointer slots read from or written to a file as bytes)
                    whose 32-bit record is in include/FileRecords32.h, named on the line or right above it
                    (`// file32: CPickup_File32`). Counted apart: the 64-bit build converts through that record.
  helper-no-arg     a call of an MSVC compiler helper that takes its operands on the x87 stack (`_ftol2_sse`, `_ftol2`,
                    `_CIsqrt`, `__CIpow`, `__CIatan2`, ...) written with fewer arguments than the helper has:
                    `int price = _ftol2_sse();`. The value it converts is missing from the source: wrong in every build
                    (a default argument does not count: `__CIsqrt()` with `double x = 0.0` is sqrt(0)).
                    Pass the operands the asm loads before the call (`_ftol2_sse(x)`, `__CIatan2(y, x)`); the port maps
                    the helpers to portable code in a header.
  variadic-cast     a cast to a function pointer whose variadic-ness is not the target's: a `void*` or a non-variadic
                    function made variadic (`(*(int (**)(char*, const char*, ...))&p)(buf, fmt, x)`), or a variadic one
                    made fixed. On Apple arm64 variadic arguments go on the stack and fixed ones in registers: the callee
                    reads garbage. Declare the pointer with its real type.
  float-to-unsigned a float or double converted to an unsigned integer, by a cast or implicitly
                    (`(unsigned)f`, `unsigned char c = f;`). A value out of range (a negative one) wraps on x86 (MSVC
                    converts through a 64-bit integer) and is 0 or saturates on arm64. Not when the value goes through
                    a signed integer first (`(unsigned char)(int)f`).
  fptr-cast         a cast to a function pointer type (or a pointer to one) from anything that is not that function
                    type: a `void*` field or an integer called through a cast (`((int (*)(int, void*))p)(a, b)`,
                    `(*(size_t (**)(const char*))&funcs.vecStrlen)(s)`), or a function cast to another signature
                    (`((void (*)(int, int, int))FindPlayerWanted)(-1, 0, 0)`, `(RpMaterialCallBack)Func`). The
                    signature is written at each use, so two uses can disagree and none is checked against the callee;
                    another ABI passes the arguments differently. Give the field or the function its real type.
                    Not counted again when it is a variadic-cast finding.
  byte-array-pun    a byte-array member read or written as another type at a literal index:
                    `*(unsigned int*)&field_b65[4] = 0`. The bytes hide a field of another type (or a hand-unrolled
                    memset); with a pointer among them the 64-bit layout is wrong. Name the field, or use memset.
  pad-index         a filler array (`pad*`, `unk*`, `slotEnd*`, `gap*`, `rest*`, `filler*`) read or written at a literal
                    index: `slot->slotEnd[712] |= 0x10`. The byte is a field, reached by its 32-bit position: it moves on
                    64-bit when anything before it in the filler grows. Name the field (in the class it belongs to).

Findings are per source location; a header is counted once. Uses the compile db of tools/clangdb.py.
"""
import collections
import re
import glob
import json
import multiprocessing
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
for sp in sorted(glob.glob("/opt/homebrew/opt/llvm/lib/python3*/site-packages"), reverse=True):
    sys.path.insert(0, sp)
    break
import clang.cindex as ci  # noqa: E402

ci.Config.set_library_file("/opt/homebrew/opt/llvm/lib/libclang.dylib")
DB = os.path.join(ROOT, "build/clang/compile_commands.json")
BASELINE = os.path.join(ROOT, "tools/castlint-baseline.txt")
RULES = ["object-as-bytes", "pointer-as-int", "int-as-pointer", "bytes-as-typed", "scaled-offset", "same-type-cast",
         "original-pun", "pointer-bytes", "pointer-in-file", "file-record", "intptr-narrowed", "literal-sizeof",
         "sentinel-width", "helper-no-arg", "variadic-cast", "float-to-unsigned",
         "fptr-cast", "byte-array-pun", "pad-index", "scalar-as-array", "pointer-offset-math", "pointer-hex-offset",
         "ctor-overload"]
BYTES = {ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U, ci.TypeKind.UCHAR, ci.TypeKind.SCHAR}
# pad-index: an array named as filler, read or written at a literal index: the byte is a field the header does not name
PAD_NAME = re.compile(r"^(pad|unk|slotEnd|gap|rest|filler|_pad)\w*$", re.I)
# pointer-bytes: memset / memcpy / memmove / memcmp / operator new with a LITERAL byte count over an object that
# holds a pointer or a vtable (`memset(this, 0, 0x34)`, `memcpy(&a, &b, 0x18)`): the count is the 32-bit size.
# pointer-in-file: a stream or file read / write of such an object, whatever the count: the record on disk holds
# 32-bit pointer slots (`RwStreamRead(s, &hdr, 0x34)` into a struct with pointer fields).
MEM_FUNCS = {"memset", "memcpy", "memmove", "memcmp"}
FILE_FUNCS = re.compile(r"^(RwStreamRead|RwStreamWrite|fread|fwrite|Read|Write|FileRead|FileWrite|ReadFile|WriteFile|"
                        r"Func_5eccb0|Func_5ecd30)$")
# the buffer is the first argument (else the second: the stream or file handle comes first). Func_5eccb0 / Func_5ecd30:
# the save game's work buffer, written / read (unit_5ead60.cpp); the save file holds the 32-bit record
BUF_FIRST = {"fread", "fwrite", "Func_5eccb0", "Func_5ecd30"}
# file-record: a pointer-in-file finding whose record has its 32-bit layout in include/FileRecords32.h, named on the
# line or right above it (`// file32: CPickup_File32`): the 64-bit build reads and writes that record and converts.
# original-pun: a finding of the first four rules that the original source has too, counted apart: a read of the
# script image at a byte position (gScriptSpace / gScriptJump), a line marked `// sic` (on it or right above), or
# a record taken out of raw memory at a run-time byte position, marked `// raw: <what the bytes are>` (a file
# image, a heap block, a recording). The evidence is in that comment.
PUN_RULES = ("object-as-bytes", "pointer-as-int", "int-as-pointer", "bytes-as-typed")
# never an original pun, whatever the comment says: a literal byte offset from an object (`(char*)this + 0x14f`).
# The offset is the 32-bit layout's; a pun the original has is anchored at its field: `*(int*)&m_nMaxHealth`.
LITERAL_OFFSET = re.compile(r"\(\s*(?:(?:const|unsigned|signed)\s+)*(?:char|void)\s*\*\s*\)\s*\(?\s*[A-Za-z_][\w.>\-]*\s*\)?"
                            r"\s*[+-]\s*(?:0[xX][0-9a-fA-F]+|\d+)\b")
SCRIPT_SPACE = re.compile(r"\bgScript(Space|Jump)\w*")
K = ci.CursorKind
T = ci.TypeKind
INTS = {T.BOOL, T.CHAR_U, T.UCHAR, T.CHAR_S, T.SCHAR, T.SHORT, T.USHORT, T.INT, T.UINT, T.LONG, T.ULONG, T.LONGLONG,
        T.ULONGLONG, T.WCHAR, T.ENUM}
SCALARS = INTS | {T.FLOAT, T.DOUBLE, T.VOID}
ARITH = {K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR}
SKIP = {K.UNEXPOSED_EXPR, K.PAREN_EXPR}
PTR_INTS = ("intptr_t", "uintptr_t", "INT_PTR", "UINT_PTR", "DWORD_PTR", "ULONG_PTR", "LONG_PTR", "size_t", "ptrdiff_t",
            "LPARAM", "WPARAM", "LRESULT", "OAHWND")  # Win32 message arguments carry pointers by design; OAHWND: LONG_PTR


def strip(c):
    while c.kind in SKIP:
        ch = list(c.get_children())
        if len(ch) != 1:
            break
        c = ch[0]
    return c


def has_arith(c, depth=0):
    c = strip(c)
    if c.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
        return True
    if c.kind in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_STATIC_CAST_EXPR) and depth < 3:
        ch = [x for x in c.get_children() if x.kind != K.TYPE_REF]
        return bool(ch) and has_arith(ch[-1], depth + 1)
    return False


def object_base(c, depth=0):
    """Is the leftmost leaf of this arithmetic a cast of a class pointer (`(char*)ped + K`)? That cast is an
    object-as-bytes finding already: the site is counted once."""
    c = strip(c)
    if depth > 6:
        return False
    if c.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
        ch = list(c.get_children())
        return bool(ch) and object_base(ch[0], depth + 1)
    if c.kind in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_STATIC_CAST_EXPR):
        ch = [x for x in c.get_children() if x.kind != K.TYPE_REF]
        if not ch:
            return False
        t = strip(ch[-1]).type.get_canonical()
        if t.kind == T.POINTER and t.get_pointee().get_canonical().kind == T.RECORD:
            return True
        return object_base(ch[-1], depth + 1)
    return False


def source_bytes(c):
    # Macro expansions can have an empty token range. Read their spelling from the file.
    tu = c.translation_unit
    cache = vars(tu).setdefault("_castlint_sources", {})
    st = c.extent.start
    if not st.file:
        return b""
    path = st.file.name
    if path not in cache:
        try:
            with open(path, "rb") as stream:
                cache[path] = stream.read()
        except OSError:
            cache[path] = b""
    return cache[path]


def named_offset(e, *, allow_index=False):
    # MSVC expands offsetof via a null pointer's member address, clang uses a builtin.
    # A dotted member path follows the native layout. Never accept indices or extra arithmetic.
    if e.kind not in (K.CSTYLE_CAST_EXPR, K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        return False
    span = e.extent
    text = source_bytes(e)[span.start.offset:span.end.offset]
    # Even an indexed offsetof is a distance for provenance purposes, but only
    # plain field paths qualify for the containing-record exemption.
    path = rb"\w+(?:\s*\.\s*\w+|\s*\[\s*\d+\s*\])*" if allow_index else rb"\w+(?:\s*\.\s*\w+)*"
    return bool(re.fullmatch(rb"(?:\(\s*(?:u?intptr_t|size_t)\s*\)\s*)?(?:__builtin_)?offsetof\s*"
                             rb"\(\s*\w+\s*,\s*" + path + rb"\s*\)", text))


def from_pointer(c, depth=0):
    """Does this integer expression hold a pointer's own value: `(uintptr_t)p`, alone or under arithmetic
    (`((uintptr_t)p + 3) & ~3`: an aligned or moved address)? This checks provenance, not layout."""
    c = strip(c)
    if depth > 8:
        return False
    if c.kind in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_STATIC_CAST_EXPR):
        if c.type.spelling == "size_t" and named_offset(c, allow_index=True):
            return False
        ch = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.NAMESPACE_REF, K.TEMPLATE_REF)]
        if not ch:
            return False
        ft = strip(ch[-1]).type.get_canonical()
        o = strip(ch[-1])
        if ft.kind == T.POINTER and ft.get_pointee().kind == T.VOID and o.kind == K.DECL_REF_EXPR \
                and o.referenced is not None and o.referenced.kind == K.PARM_DECL:
            return False  # a callback's `void* data` parameter carrying a small value (RwRenderState-style): not an address
        if ft.kind in (T.POINTER, T.CONSTANTARRAY, T.FUNCTIONPROTO, T.FUNCTIONNOPROTO):  # a function decays too
            return c.type.spelling.replace("const ", "") in PTR_INTS
        return from_pointer(ch[-1], depth + 1)
    if c.kind == K.BINARY_OPERATOR:
        ch = list(c.get_children())
        if len(ch) != 2:
            return False
        if c.binary_operator == ci.BinaryOperator.Add:  # the pointer on either side: `(i << 5) + (intptr_t)base`
            return from_pointer(ch[0], depth + 1) or from_pointer(ch[1], depth + 1)
        if c.binary_operator == ci.BinaryOperator.Sub:  # `(intptr_t)a - (intptr_t)b` is a distance, `(intptr_t)p - 4` an address
            return from_pointer(ch[0], depth + 1) and not from_pointer(ch[1], depth + 1)
        return from_pointer(ch[0], depth + 1)
    if c.kind == K.CONDITIONAL_OPERATOR:  # `p ? (intptr_t)p->x + 0x10 : 0`
        ch = list(c.get_children())
        return any(from_pointer(x, depth + 1) for x in ch[1:])
    if c.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.CALL_EXPR):  # a variable / field / result declared as a pointer holder
        return c.type.spelling.replace("const ", "").replace("volatile ", "").strip() in ("intptr_t", "uintptr_t")
    return False


_HP = {}


def holds_pointer(t, depth=0):
    """Does an object of this type hold a pointer (a pointer, a vtable, in a field or a base, at any depth)?"""
    t = t.get_canonical()
    if t.kind in (T.POINTER, T.MEMBERPOINTER, T.FUNCTIONPROTO, T.LVALUEREFERENCE):
        return True
    if t.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY):
        return holds_pointer(t.element_type, depth + 1)
    if t.kind != T.RECORD or depth > 8:
        return False
    d = t.get_declaration()
    d = d.get_definition() or d
    k = d.get_usr()
    if k not in _HP:
        _HP[k] = False
        r = False
        for c in d.get_children():
            if c.kind == K.CXX_METHOD and c.is_virtual_method():
                r = True
            elif c.kind in (K.FIELD_DECL, K.CXX_BASE_SPECIFIER) and holds_pointer(c.type, depth + 1):
                r = True
            if r:
                break
        _HP[k] = r
    return _HP[k]


def mem_call(x):
    """memset(obj, 0, 0x34) and friends over a pointer-holding object -> rule name, else None."""
    name = x.spelling
    mem, fil = name in MEM_FUNCS, bool(FILE_FUNCS.match(name))
    if not (mem or fil):
        return None
    args = list(x.get_arguments())
    if len(args) < 2:
        return None
    def has_literal(e, depth=0):  # `0x34`, `n * 4`, `0x200 * 4`; not sizeof
        e = strip(e)
        if e.kind == K.INTEGER_LITERAL:
            return True
        if e.kind == K.BINARY_OPERATOR and depth < 4:
            return any(has_literal(c, depth + 1) for c in e.get_children())
        return False
    lit = has_literal(args[-1])
    if fil:  # not the stream or the file handle itself
        args = args[:1] if name in BUF_FIRST else args[1:2]  # the buffer
    for a in args:
        at = strip(a).type.get_canonical()
        if at.kind == T.POINTER:
            pt = at.get_pointee().get_canonical()
            if pt.kind in SCALARS or pt.kind == T.FUNCTIONPROTO:
                continue
            if holds_pointer(pt):
                return "pointer-in-file" if fil else ("pointer-bytes" if lit else None)
    return None


def int_literal(e):
    e = strip(e)
    if e.kind != K.INTEGER_LITERAL:
        return None
    try:
        return int("".join(t.spelling for t in e.get_tokens()).rstrip("uUlL"), 0)
    except ValueError:
        return None


def widens_on_mac(t):
    # The compile db targets i686. Preserve typedefs until we know which ones the port remaps.
    kind = t.get_canonical().kind
    if kind == T.POINTER:
        return True
    if kind not in (T.INT, T.UINT, T.LONG, T.ULONG):
        return False
    while True:
        decl = t.get_declaration()
        if decl.kind not in (K.TYPEDEF_DECL, K.TYPE_ALIAS_DECL):
            return kind in (T.LONG, T.ULONG)
        if decl.spelling in PTR_INTS or decl.spelling in ("SIZE_T", "SSIZE_T"):
            return True
        if decl.spelling in ("DWORD", "LONG", "ULONG", "HRESULT", "int32_t", "uint32_t"):
            return False
        t = decl.underlying_typedef_type


def pointer_value(e):
    """intptr-narrowed: is this `intptr_t` expression a pointer's value (not a mask of its low bits)?"""
    e = strip(e)
    if e.kind == K.BINARY_OPERATOR and e.binary_operator in (ci.BinaryOperator.And, ci.BinaryOperator.Rem, ci.BinaryOperator.Div):
        return False
    return from_pointer(e)


def narrow_int(t):
    """A destination type of 32 bits or less that is not one of the pointer-sized integer names."""
    if t.get_canonical().kind not in INTS or t.get_canonical().kind == T.BOOL:
        return False
    return t.spelling.replace("const ", "").replace("volatile ", "").strip() not in PTR_INTS


def strides(e, depth=0, top=True):
    """literal-sizeof: (literal cursor, value) of each element size in a byte count or byte offset: the literal of
    `n * K` / `K * n`, `n << k` (1 << k), and with top=True a bare literal (one element: `RwMalloc(0x1c)`)."""
    e = strip(e)
    if depth > 6:
        return
    if e.kind == K.INTEGER_LITERAL and top:
        v = int_literal(e)
        if v:
            yield e, v
        return
    if e.kind in (K.CSTYLE_CAST_EXPR, K.CXX_STATIC_CAST_EXPR, K.CXX_FUNCTIONAL_CAST_EXPR):
        ch = [x for x in e.get_children() if x.kind != K.TYPE_REF]
        if ch:
            yield from strides(ch[-1], depth + 1, top)
        return
    if e.kind != K.BINARY_OPERATOR:
        return
    ch = list(e.get_children())
    if len(ch) != 2:
        return
    BO = ci.BinaryOperator
    op = e.binary_operator
    if op == BO.Mul:
        for a in ch:
            v = int_literal(a)
            if v:
                yield strip(a), v
    elif op == BO.Shl:
        v = int_literal(ch[1])
        if v is not None and 0 < v < 16:
            yield strip(ch[1]), 1 << v
    elif op in (BO.Add, BO.Sub):
        for a in ch:
            yield from strides(a, depth + 1, False)


EXPLICIT_CASTS = {K.CSTYLE_CAST_EXPR, K.CXX_STATIC_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_FUNCTIONAL_CAST_EXPR}


def uncast_integer(e):
    """Look through integer casts only. Leave pointer casts and real arithmetic intact."""
    e = strip(e)
    while e.kind in EXPLICIT_CASTS and e.type.get_canonical().kind in INTS:
        operands = [k for k in e.get_children() if k.kind.is_expression()]
        if len(operands) != 1:
            break
        e = strip(operands[0])
    return e


def address_term(e):
    """A pointer used as an integer base, possibly with earlier displacements."""
    if named_offset(e, allow_index=True):
        return False
    e = uncast_integer(e)
    if e.kind == K.BINARY_OPERATOR and e.binary_operator in (ci.BinaryOperator.Add, ci.BinaryOperator.Sub):
        return address_offset(e)
    return e.type.get_canonical().kind in (T.POINTER, T.CONSTANTARRAY, T.INCOMPLETEARRAY) or from_pointer(e)


def containing_record(e):
    if e.kind != K.BINARY_OPERATOR or e.binary_operator != ci.BinaryOperator.Sub:
        return False
    left, right = e.get_children()
    return named_offset(right) and uncast_integer(left).kind != K.BINARY_OPERATOR and address_term(left)


def address_offset(e):
    left, right = e.get_children()
    # Subtracting two addresses gives a distance. An address can be the RHS of addition only.
    if address_term(right):
        return e.binary_operator == ci.BinaryOperator.Add and not address_term(left)
    return address_term(left)


def pointer_operand(e, depth=0):
    """The pointee type of the pointer under integer casts (`(intptr_t)p`, `(int)(char*)p` -> no: char), else None."""
    e = strip(e)
    if depth > 4:
        return None
    t = e.type.get_canonical()
    if t.kind == T.POINTER:
        return t.get_pointee()
    if e.kind in (K.CSTYLE_CAST_EXPR, K.CXX_STATIC_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR):
        ch = [x for x in e.get_children() if x.kind != K.TYPE_REF]
        return pointer_operand(ch[-1], depth + 1) if ch else None
    return None


def size32(t):
    """The 32-bit size of T where it is not the 64-bit size (T holds a pointer or a vtable, or is a pointer), else 0."""
    t = t.get_canonical()
    if t.kind == T.POINTER:
        return 4
    if t.kind == T.RECORD and holds_pointer(t):
        n = t.get_size()
        return n if n > 1 else 0
    return 0


# MSVC compiler helpers with x87 operands: the number of operands each takes (st0, st1)
HELPER = re.compile(r"^(_ftol\w*|_?_CI(sqrt|pow|atan2|atan|asin|acos|sin|cos|tan|fmod|log|log10|exp)\w*)$")
HELPER_ARGS = {"pow": 2, "atan2": 2, "fmod": 2}


def helper_arity(name):
    m = HELPER.match(name)
    if not m:
        return 0
    return HELPER_ARGS.get(m.group(2) or "", 1)


UNSIGNED = {T.UINT, T.UCHAR, T.USHORT, T.ULONG, T.ULONGLONG, T.CHAR_U}
FLOATS = {T.FLOAT, T.DOUBLE, T.LONGDOUBLE}
CASTS = (K.CSTYLE_CAST_EXPR, K.CXX_STATIC_CAST_EXPR, K.CXX_FUNCTIONAL_CAST_EXPR, K.UNEXPOSED_EXPR)


def function_type(t, depth=0):
    """The function type behind a function pointer (or a pointer to one), else None."""
    t = t.get_canonical()
    if t.kind == T.FUNCTIONPROTO:
        return t
    if t.kind == T.POINTER and depth < 2:
        return function_type(t.get_pointee(), depth + 1)
    return None


ALLOC_FUNCS = {"RwMalloc": 0, "malloc": 0, "operator new": 0, "operator new[]": 0, "RwRealloc": 1, "realloc": 1,
               "RwCalloc": 1, "calloc": 1}  # the argument that holds the byte count (calloc: the element size)


def classify(cast):
    ch = [x for x in cast.get_children() if x.kind not in (K.TYPE_REF, K.NAMESPACE_REF, K.TEMPLATE_REF)]
    if not ch:
        return None
    op = ch[-1]
    to = cast.type.get_canonical()
    frm = op.type.get_canonical()
    if frm.kind == T.CONSTANTARRAY or frm.kind == T.INCOMPLETEARRAY:
        frm_ptr, frm_pointee = True, frm.element_type.get_canonical()
    else:
        frm_ptr = frm.kind == T.POINTER
        frm_pointee = frm.get_pointee().get_canonical() if frm_ptr else None
    if to.kind == T.POINTER:
        tp = to.get_pointee().get_canonical()
        if frm_ptr:
            if frm_pointee.kind == T.RECORD and tp.kind in SCALARS and tp.kind != T.VOID:
                return "object-as-bytes"
            if frm_pointee.kind == T.POINTER and tp.kind in INTS and tp.kind not in (T.CHAR_S, T.CHAR_U, T.UCHAR, T.SCHAR) \
                    and to.spelling.replace("const ", "").rstrip(" *") not in PTR_INTS:
                return "pointer-as-int"  # `(int*)pointerArray`: pointer slots read as 32-bit integers
            if frm_pointee.kind in SCALARS and frm_pointee.kind != T.VOID and tp.kind != T.VOID \
                    and tp.spelling != frm_pointee.spelling and has_arith(op) and not object_base(op):
                return "bytes-as-typed"
        elif frm.kind in INTS:
            o = strip(op)
            if op.type.spelling.replace("const ", "") in PTR_INTS or o.type.spelling.replace("const ", "") in PTR_INTS:
                # `(CPed*)(intptr_t)i` with `int i`: the intptr_t cast widens a 32-bit integer, it does not make it a pointer
                if o.kind in (K.CSTYLE_CAST_EXPR, K.CXX_STATIC_CAST_EXPR, K.CXX_FUNCTIONAL_CAST_EXPR):
                    inner = [k for k in o.get_children() if k.kind != K.TYPE_REF]
                    # (`(void*)(intptr_t)v` stays allowed: RenderWare passes render-state values through void*)
                    lit = inner and (int_literal(inner[-1]) is not None or strip(inner[-1]).kind == K.INTEGER_LITERAL)
                    if inner and not lit and narrow_int(strip(inner[-1]).type) and not from_pointer(inner[-1]) \
                            and tp.get_canonical().kind != T.VOID:
                        return "int-as-pointer"
                return None
            if o.kind == K.INTEGER_LITERAL:
                try:
                    v = int("".join(t.spelling for t in o.get_tokens()).rstrip("uUlL"), 0)
                except ValueError:
                    v = 0
                return "int-as-pointer" if v >= 0x10000 else None  # `(double*)0x8a2238`: an address of the exe
            if o.kind in (K.CXX_NULL_PTR_LITERAL_EXPR, K.CXX_BOOL_LITERAL_EXPR):
                return None
            if o.kind == K.UNARY_OPERATOR and all(strip(k).kind == K.INTEGER_LITERAL for k in o.get_children()):
                return None  # `(HWND)-1`: a constant handle (HWND_TOPMOST)
            if from_pointer(op) or containing_record(o):
                return None
            return "int-as-pointer"
    elif to.kind in INTS and frm_ptr:
        if cast.type.spelling.replace("const ", "") in PTR_INTS or "volatile" in cast.type.spelling:  # offsetof()
            return None
        return "pointer-as-int"
    elif to.kind in INTS and to.kind not in (T.BOOL,) and frm.kind in INTS and \
            cast.type.spelling.replace("const ", "") not in PTR_INTS and from_pointer(op):
        return "pointer-as-int"  # `(unsigned)((intptr_t)p + 0x18)`: the pointer's value cut to 32 bits
    return None


BYTES = (T.CHAR_S, T.CHAR_U, T.UCHAR, T.SCHAR, T.VOID)


def bytes_cast(e):
    """`(char*)obj` with obj a pointer to a class: (cast, operand, class declaration), else None."""
    e = strip(e)
    if e.kind != K.CSTYLE_CAST_EXPR:
        return None
    t = e.type.get_canonical()
    if t.kind != T.POINTER or t.get_pointee().get_canonical().kind not in BYTES:
        return None
    ch = list(e.get_children())
    if not ch:
        return None
    ot = strip(ch[-1]).type.get_canonical()
    if ot.kind != T.POINTER or ot.get_pointee().get_canonical().kind != T.RECORD:
        return None
    return e, ch[-1], ot.get_pointee().get_canonical().get_declaration()


def first_bases(d):
    """The class and its first bases (single inheritance: the same address)."""
    out = []
    for _ in range(12):
        if d is None:
            break
        d = d.get_definition() or d
        out.append(d.get_usr())
        nxt = None
        for b in d.get_children():
            if b.kind == K.CXX_BASE_SPECIFIER:
                nxt = b.type.get_canonical().get_declaration()
                break
        d = nxt
    return out


def is_null(e):
    e = strip(e)
    if e.kind in (K.CXX_NULL_PTR_LITERAL_EXPR, K.GNU_NULL_EXPR):
        return True
    if e.kind == K.INTEGER_LITERAL:
        return "".join(t.spelling for t in e.get_tokens()) in ("0", "")
    if e.kind == K.CSTYLE_CAST_EXPR:
        ch = list(e.get_children())
        return bool(ch) and is_null(ch[-1])
    return False


def record_family(record):
    """Include secondary bases too. An incomplete hierarchy cannot prove two types unrelated."""
    seen = set()
    todo = [record]
    while todo:
        decl = todo.pop().get_definition()
        if not decl:
            return set()
        if decl.get_usr() in seen:
            continue
        seen.add(decl.get_usr())
        todo.extend(b.type.get_canonical().get_declaration() for b in decl.get_children()
                    if b.kind == K.CXX_BASE_SPECIFIER)
    return seen


def ctor_overload(ctor, params, i, arg):
    cast = strip(arg)
    if cast.kind not in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR):
        return
    dst = cast.type.get_canonical()
    if dst.kind != T.POINTER or dst.get_pointee().kind != T.RECORD or dst != params[i].type.get_canonical():
        return
    operands = [c for c in cast.get_children() if c.kind.is_expression()]
    if len(operands) != 1 or is_null(operands[0]):
        return
    src = strip(operands[0]).type.get_canonical()
    if src.kind != T.POINTER or src.get_pointee().kind != T.RECORD or src == dst:
        return
    wanted = [p.type.get_canonical() for p in params]
    wanted[i] = src
    for other in ctor.semantic_parent.get_children():
        if other.kind != K.CONSTRUCTOR or other.access_specifier != ci.AccessSpecifier.PUBLIC:
            continue
        if other.is_deleted_method() or other.type.is_function_variadic():
            continue
        if [p.type.get_canonical() for p in other.get_arguments()] != wanted:
            continue
        left = record_family(src.get_pointee().get_declaration())
        right = record_family(dst.get_pointee().get_declaration())
        if left and right and left.isdisjoint(right):
            return cast, f"{ctor.spelling} argument {i + 1}: {src.spelling} -> {dst.spelling}"


def scan(entry):
    out = set()
    try:
        args = [a for a in entry["arguments"][1:] if a not in ("-c",)]
        src = args.pop()
        tu = ci.Index.create().parse(src, args=args)
    except Exception as e:  # noqa: BLE001
        return [("ERROR", entry["arguments"][-1], 0, 0, str(e)[:80])]
    # clang returns a partial tree for a unit with errors: whatever it dropped is not linted, silently
    # (unit_439140.cpp hid 6 findings this way until 2026-12-07). A unit with an error is a failure.
    clang_errors = [d for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error]
    pre = ROOT + "/"

    def sdk_macro(x):
        st = x.extent.start
        return source_bytes(x)[st.offset:st.offset + 16].startswith((b"RWPLUGINOFFSET(", b"rwLLLinkGetData(", b"va_start(", b"va_arg(",
                                                                        b"HKEY_", b"MAKEINTRESOURCE", b"IDC_", b"IDI_"))  # Windows SDK handle constants

    def flag(rule, at, text):
        loc = at.location
        if loc.file is not None and loc.file.name.startswith(pre):
            out.add((rule, loc.file.name[len(pre):], loc.line, loc.column, text))

    def sentinel(dst, e, what):
        lit = strip(e)
        if lit.kind == K.INTEGER_LITERAL and lit.type.kind in (T.UINT, T.ULONG) and widens_on_mac(dst) \
                and int_literal(lit) == 0xffffffff:
            flag("sentinel-width", lit, f"{what} {dst.spelling}")

    def conversion(dst, e, what):
        sentinel(dst, e, what)
        if narrow_int(dst) and pointer_value(e):
            flag("intptr-narrowed", strip(e), f"{what} {dst.spelling}")

    def layout_arithmetic(x):
        BO = ci.BinaryOperator
        xt = x.type.get_canonical()
        if xt.kind == T.POINTER and x.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and \
                x.binary_operator in (BO.Add, BO.Sub, BO.AddAssign, BO.SubAssign):
            for operand in x.get_children():
                if operand.type.get_canonical().kind not in INTS:
                    continue
                offset = strip(operand)
                token = next(iter(offset.get_tokens()), None)
                if token and token.spelling.lower().startswith("0x") and int_literal(offset) != 0:
                    flag("pointer-hex-offset", x, x.type.spelling)
        if x.kind in EXPLICIT_CASTS and xt.kind == T.POINTER:
            ch = [k for k in x.get_children() if k.kind.is_expression()]
            if not ch:
                return
            op = uncast_integer(ch[-1])
            if op.kind == K.BINARY_OPERATOR and op.binary_operator in (BO.Add, BO.Sub) and \
                    op.type.get_canonical().kind in INTS and address_offset(op) and not containing_record(op):
                flag("pointer-offset-math", x, x.type.spelling)
            n = size32(xt.get_pointee())
            if not n:
                return
            if op.kind == K.CALL_EXPR and op.spelling in ALLOC_FUNCS:
                args = list(op.get_arguments())
                i = ALLOC_FUNCS[op.spelling]
                if i < len(args):
                    for lit, v in strides(args[i]):
                        # a bare literal that is k elements: any k for a pointer array (`(T**)RwMalloc(0x50)`),
                        # for a class only from 0x10 bytes (small sizes divide too many counts)
                        many = xt.get_pointee().get_canonical().kind == T.POINTER or n >= 0x10
                        if v == n or (many and v > n and v % n == 0 and int_literal(args[i]) is not None):
                            flag("literal-sizeof", lit, f"{x.type.spelling}: {v:#x} = {v // n} x {n:#x}")
            elif op.kind == K.BINARY_OPERATOR and op.binary_operator in (BO.Add, BO.Sub):
                for lit, v in strides(op, top=False):
                    if v == n:
                        flag("literal-sizeof", lit, f"{x.type.spelling}: stride {v:#x}")
        elif x.kind == K.BINARY_OPERATOR and x.binary_operator == BO.Div:
            # `((intptr_t)p - (intptr_t)base) / 0x28`: an element index computed with the 32-bit size of *p
            ch = list(x.get_children())
            v = int_literal(ch[1]) if len(ch) == 2 else None
            d = strip(ch[0]) if v else None
            if d is not None and d.kind == K.BINARY_OPERATOR and d.binary_operator == BO.Sub:
                for side in d.get_children():
                    pt = pointer_operand(side)
                    if pt is not None and size32(pt) == v:
                        flag("literal-sizeof", strip(ch[1]), f"{pt.spelling}: index stride {v:#x}")
                        break
        elif x.kind == K.BINARY_OPERATOR and x.binary_operator in (BO.Add, BO.Sub):
            ch = list(x.get_children())
            if len(ch) == 2:
                b = bytes_cast(ch[0])
                if b:
                    n = size32(strip(b[1]).type.get_canonical().get_pointee())
                    if n:
                        for lit, v in strides(ch[1], top=False):
                            if v == n:
                                flag("literal-sizeof", lit, f"{strip(b[1]).type.spelling}: stride {v:#x}")

    FUNCS = (K.FUNCTION_DECL, K.CXX_METHOD, K.FUNCTION_TEMPLATE, K.CONVERSION_FUNCTION)

    def scalar_as_array(x):
        if x.kind != K.ARRAY_SUBSCRIPT_EXPR:
            return
        ch = list(x.get_children())
        if len(ch) != 2:
            return
        base = strip(ch[0])
        if base.kind != K.UNARY_OPERATOR or base.type.get_canonical().kind != T.POINTER:
            return
        operands = list(base.get_children())
        if len(operands) != 1:
            return
        obj = strip(operands[0])
        if obj.kind not in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) or obj.referenced is None:
            return
        # Check the declaration, not just the expression. A reference may name an array element.
        typ = obj.referenced.type.get_canonical()
        if typ.kind not in SCALARS and typ.kind != T.POINTER:
            return
        token = next(iter(base.get_tokens()), None)
        if token and token.spelling == "&" and int_literal(ch[1]) != 0:
            flag("scalar-as-array", x, obj.spelling)

    def byte_member(e):
        # `obj->arr[k]` with arr a byte-array member and k a literal: (the array, k)
        e = strip(e)
        if e.kind != K.ARRAY_SUBSCRIPT_EXPR:
            return None
        ch = list(e.get_children())
        if len(ch) != 2:
            return None
        base, t = strip(ch[0]), strip(ch[0]).type.get_canonical()
        k = int_literal(ch[1])
        if base.kind != K.MEMBER_REF_EXPR or t.kind != T.CONSTANTARRAY or k is None or \
                t.element_type.get_canonical().kind not in BYTES:
            return None
        return base, k

    def byte_array_access(x):
        if x.kind in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR) and x.type.get_canonical().kind == T.POINTER:
            ch = [k for k in x.get_children() if k.kind != K.TYPE_REF]
            op = strip(ch[-1]) if ch else None
            if op is not None and op.kind == K.UNARY_OPERATOR and \
                    op.extent.start.offset < x.extent.end.offset and op.spelling in ("", "&"):
                kids = list(op.get_children())
                bm = byte_member(kids[0]) if len(kids) == 1 else None
                pointee = x.type.get_canonical().get_pointee().get_canonical()
                if bm and pointee.kind not in BYTES and pointee.kind != T.VOID:
                    flag("byte-array-pun", x, f"{bm[0].spelling}[{bm[1]}] as {x.type.spelling}")
        elif x.kind == K.ARRAY_SUBSCRIPT_EXPR:
            bm = byte_member(x)
            if bm and PAD_NAME.match(bm[0].spelling):
                flag("pad-index", x, f"{bm[0].spelling}[{bm[1]}]")

    def walk(c, ret=None):
        for x in c.get_children():
            f = x.location.file
            if f is None or not f.name.startswith(pre) or "/third_party/" in f.name or "/msvc/" in f.name \
                    or "/build/" in f.name:
                if x.kind != K.NAMESPACE and f is not None:
                    continue
            helper = x.kind == K.CALL_EXPR and x.spelling.startswith("_to_")  # draft helpers: template casts
            if x.kind in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.UNEXPOSED_EXPR) or helper:
                # scaled-offset: `(T*)(obj + K)`: the sum of a class pointer and an integer, converted to another type
                ch = list(x.get_children())
                op = strip(ch[-1]) if ch else None
                BO = ci.BinaryOperator
                if op is not None and op.kind == K.BINARY_OPERATOR and op.binary_operator in (BO.Add, BO.Sub) and \
                        x.type.get_canonical() != op.type.get_canonical():
                    a, b = list(op.get_children())
                    if a.type.get_canonical().kind != T.POINTER:
                        a, b = b, a
                    at = a.type.get_canonical()
                    xt = x.type.get_canonical()
                    # to a typed pointer (`(float*)`, `(char**)`): `(char*)(table + i)` and `(intptr_t)(table + n)`
                    # are an element's address; and a literal offset: `(T*)(base + count)` is an element too
                    typed = xt.kind == T.POINTER and xt.get_pointee().get_canonical().kind != T.VOID
                    sb = strip(b)
                    val = 0
                    if sb.kind == K.INTEGER_LITERAL:
                        try:
                            val = int("".join(t.spelling for t in sb.get_tokens()).rstrip("uUlL"), 0)
                        except ValueError:
                            pass
                    if at.kind == T.POINTER and typed and val >= 2:
                        pt = at.get_pointee().get_canonical()
                        if pt.kind == T.RECORD and pt.get_size() > 1:
                            loc = op.location
                            if loc.file is not None:
                                out.add(("scaled-offset", loc.file.name[len(pre):], loc.line, loc.column, at.spelling))
            if x.kind == K.CSTYLE_CAST_EXPR:
                ch = list(x.get_children())
                op = ch[-1] if ch else None
                xt = x.type.get_canonical()
                # strip(): clang puts an implicit derived-to-base node of the cast's type under `(CEntity*)veh`
                if op is not None and xt.kind == T.POINTER and strip(op).type.get_canonical() == xt and \
                        xt.get_pointee().get_canonical().kind == T.RECORD:
                    e, oe = x.extent, op.extent
                    if e.start.file and oe.start.file and e.start.file.name == oe.start.file.name == f.name:
                        out.add(("same-type-cast", f.name[len(pre):], x.location.line, x.location.column,
                                 f"{x.type.spelling}@{e.start.offset},{oe.start.offset},{oe.end.offset},{e.end.offset}"))
            # through-cast: `(char*)obj` where the bytes are not used: under another pointer cast, tested for null,
            # compared with a pointer of a related class. `--fix-through` removes the cast.
            thr = []
            kids_ = list(x.get_children())
            if x.kind == K.CSTYLE_CAST_EXPR and kids_ and x.type.get_canonical().kind == T.POINTER and \
                    x.type.get_canonical().get_pointee().get_canonical().kind not in BYTES:
                b_ = bytes_cast(kids_[-1])
                if b_:
                    thr.append((b_, 1))
            elif x.kind == K.UNARY_OPERATOR and kids_:
                tk = [t.spelling for t in x.get_tokens()][:1]
                b_ = bytes_cast(kids_[0])
                if b_ and tk == ["!"]:
                    thr.append((b_, 0))
            elif x.kind in (K.IF_STMT, K.WHILE_STMT) and kids_:
                b_ = bytes_cast(kids_[0])
                if b_:
                    thr.append((b_, 0))
            elif x.kind == K.BINARY_OPERATOR and len(kids_) == 2:
                BO = ci.BinaryOperator
                if x.binary_operator in (BO.LAnd, BO.LOr):
                    thr += [(b_, 0) for b_ in map(bytes_cast, kids_) if b_]
                elif x.binary_operator in (BO.EQ, BO.NE):
                    ba, bb = bytes_cast(kids_[0]), bytes_cast(kids_[1])
                    if ba and bb:
                        fa, fb = first_bases(ba[2]), first_bases(bb[2])
                        if fa and fb and (fa[0] in fb or fb[0] in fa):
                            thr += [(ba, 0), (bb, 0)]
                    elif (ba and is_null(kids_[1])) or (bb and is_null(kids_[0])):
                        thr.append((ba or bb, 0))
                    else:
                        for b_, o_ in ((ba, kids_[1]), (bb, kids_[0])):
                            ot_ = strip(o_).type.get_canonical()
                            if b_ and ot_.kind == T.POINTER and ot_.get_pointee().get_canonical().kind == T.RECORD:
                                fa = first_bases(b_[2])
                                fb = first_bases(ot_.get_pointee().get_canonical().get_declaration())
                                if fa and fb and (fa[0] in fb or fb[0] in fa):
                                    thr.append((b_, 0))
            for (ce_, op_, _d), under_cast in thr:
                e, oe = ce_.extent, op_.extent
                if e.start.file and oe.start.file and e.start.file.name == oe.start.file.name == f.name:
                    out.add(("through-cast", f.name[len(pre):], ce_.location.line, ce_.location.column,
                             f"{under_cast}@{e.start.offset},{oe.start.offset},{oe.end.offset},{e.end.offset}"))
            layout_arithmetic(x)
            if x.kind == K.VAR_DECL:
                ch = [k for k in x.get_children() if k.kind.is_expression()]
                if ch:
                    conversion(x.type, ch[-1], x.spelling + ":")
            elif x.kind == K.BINARY_OPERATOR and x.binary_operator == ci.BinaryOperator.Assign:
                ch = list(x.get_children())
                if len(ch) == 2:
                    conversion(ch[0].type, ch[1], "=")
            elif x.kind == K.BINARY_OPERATOR and x.binary_operator in (ci.BinaryOperator.EQ, ci.BinaryOperator.NE,
                    ci.BinaryOperator.LT, ci.BinaryOperator.LE, ci.BinaryOperator.GT, ci.BinaryOperator.GE):
                # Usual arithmetic conversions can erase the typedef on either side.
                ch = list(x.get_children())
                if len(ch) == 2:
                    left, right = map(strip, ch)
                    sentinel(left.type, right, "compare with")
                    sentinel(right.type, left, "compare with")
            elif x.kind in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_STATIC_CAST_EXPR,
                            K.CXX_FUNCTIONAL_CAST_EXPR):
                ch = [k for k in x.get_children() if k.kind.is_expression()]
                if ch:
                    sentinel(x.type, ch[-1], "cast to")
            elif x.kind == K.RETURN_STMT:
                ch = list(x.get_children())
                if ch and ret is not None:
                    conversion(ret, ch[0], "return")
            elif x.kind == K.CALL_EXPR and x.referenced is not None:
                callee = x.referenced
                params = list(callee.get_arguments()) if callee.kind in FUNCS + (K.CONSTRUCTOR,) else []
                for i, (a, p) in enumerate(zip(x.get_arguments(), params)):
                    conversion(p.type, a, f"argument {p.spelling or '?'}:")
                    if callee.kind == K.CONSTRUCTOR:
                        finding = ctor_overload(callee, params, i, a)
                        if finding:
                            flag("ctor-overload", *finding)
            if x.kind in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR):
                to_f = function_type(x.type)
                ch = [k for k in x.get_children() if k.kind not in (K.TYPE_REF, K.PARM_DECL)]
                if to_f is not None and ch:
                    frm_t = strip(ch[-1]).type
                    frm_f = function_type(frm_t)
                    if frm_f is None:
                        if to_f.is_function_variadic():  # from void* / an integer: the target is not known
                            flag("variadic-cast", x, f"{frm_t.spelling} -> {x.type.spelling}")
                        elif not is_null(ch[-1]) and not sdk_macro(x):
                            flag("fptr-cast", x, f"{frm_t.spelling} -> {x.type.spelling}")
                    elif frm_f.is_function_variadic() != to_f.is_function_variadic():
                        flag("variadic-cast", x, f"{frm_t.spelling} -> {x.type.spelling}")
                    elif frm_f.get_canonical() != to_f.get_canonical():
                        flag("fptr-cast", x, f"{frm_t.spelling} -> {x.type.spelling}")
            if x.kind in CASTS and x.type.get_canonical().kind in UNSIGNED:
                ch = [k for k in x.get_children() if k.kind != K.TYPE_REF]
                if len(ch) == 1:
                    inner = ch[0]
                    while inner.kind == K.PAREN_EXPR:
                        k_ = list(inner.get_children())
                        inner = k_[0] if k_ else inner
                        if not k_:
                            break
                    if inner.type.get_canonical().kind in FLOATS:
                        flag("float-to-unsigned", x, f"{inner.type.spelling} -> {x.type.spelling}")
            if x.kind == K.CALL_EXPR and HELPER.match(x.spelling):
                n_ = helper_arity(x.spelling)
                # written arguments only: a default argument (`__CIsqrt(double x = 0.0)`) has no tokens at the call
                got = sum(1 for a_ in x.get_arguments() if next(iter(a_.get_tokens()), None) is not None)
                if got < n_:
                    flag("helper-no-arg", x, f"{x.spelling}: {got} of {n_} operand(s)")
            if x.kind == K.CALL_EXPR:
                r = mem_call(x)
                if r and x.location.file is not None:
                    out.add((r, x.location.file.name[len(pre):], x.location.line, x.location.column, x.spelling))
            if x.kind in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR):
                r = classify(x)
                if r and sdk_macro(x):
                    r = None  # RWPLUGINOFFSET(type, object, offset): the RenderWare SDK's own plugin data access;
                    # va_start / va_arg: the CRT's own macros (an address as an int in MSVC's stdarg.h)
                if r:
                    loc = x.location
                    out.add((r, loc.file.name[len(pre):], loc.line, loc.column, x.type.spelling))
            byte_array_access(x)
            scalar_as_array(x)
            walk(x, x.result_type if x.kind in FUNCS else (None if x.kind in (K.LAMBDA_EXPR, K.CONSTRUCTOR,
                                                                               K.DESTRUCTOR) else ret))

    walk(tu.cursor)
    found = sorted(out)
    if clang_errors:
        first = clang_errors[0]
        found.append(("ERROR", src, 0, 0, str(first)))
    return found


def main():
    a = sys.argv[1:]
    rule = a[a.index("--rule") + 1] if "--rule" in a else None
    only = [os.path.abspath(x) for x in a if x.endswith((".cpp", ".c"))]
    with open(DB) as stream:
        db = json.load(stream)
    if only:
        db = [e for e in db if e["arguments"][-1] in only]
        missing = set(only) - {e["arguments"][-1] for e in db}
        if missing:
            sys.exit("Missing compile commands for " + ", ".join(sorted(missing)))
        if "--update-baseline" in a:
            sys.exit("--update-baseline requires the whole compile database")
    if not db:
        sys.exit("Empty compile database")
    with multiprocessing.Pool(min(len(db), max(2, os.cpu_count() - 2))) as p:
        res = p.map(scan, db, chunksize=2)
    found = set()
    for r in res:
        found.update(r)
    errs = [f for f in found if f[0] == "ERROR"]
    if errs:
        for _, path, _, _, message in sorted(errs)[:5]:
            print(message if message.startswith(path) else f"{path}: {message}", file=sys.stderr)
        if any(arg in a for arg in ("--fix-same-type", "--fix-through", "--update-baseline", "--status")):
            sys.exit(1)
    found = sorted(f for f in found if f[0] != "ERROR")
    lines_cache = {}

    def src_line(f, n):
        if f not in lines_cache:
            lines_cache[f] = open(os.path.join(ROOT, f), encoding="latin-1").read().split("\n")
        return lines_cache[f][n - 1].strip()[:110] if n <= len(lines_cache[f]) else ""

    def raw_line(f, n):
        src_line(f, 1)
        return lines_cache[f][n - 1] if 0 < n <= len(lines_cache[f]) else ""

    def original(f, n):
        here, above = raw_line(f, n), raw_line(f, n - 1).strip()
        if LITERAL_OFFSET.search(here.split("//")[0]) and not SCRIPT_SPACE.search(here):
            return False
        return bool(SCRIPT_SPACE.search(here)) or "// sic" in here or "// raw:" in here \
            or (above.startswith("//") and ("sic" in above.split() or above.startswith("// raw:")))

    with open(os.path.join(ROOT, "include/FileRecords32.h")) as stream:
        records = set(re.findall(r"^struct (\w+_File32) \{", stream.read(), re.M))

    def file_record(f, n):
        for line in (raw_line(f, n), raw_line(f, n - 1).strip()):
            m = re.search(r"// file32: (\w+)", line)
            if m and m.group(1) in records:
                return True
        return False

    def classify(r, f, ln):
        if r in PUN_RULES and original(f, ln):
            return "original-pun"
        if r == "pointer-in-file" and file_record(f, ln):
            return "file-record"
        return r

    found = sorted((classify(r, f, ln), f, ln, col, t) for r, f, ln, col, t in found)
    fix_rule = "through-cast" if "--fix-through" in a else "same-type-cast"
    if "--fix-same-type" in a or "--fix-through" in a:
        # `(T*)expr` -> `expr`; `((T*)name)->` -> `name->`. Text edits from the end of each file backwards.
        byfile = collections.defaultdict(set)
        for r, f, ln, col, t in found:
            if r == fix_rule:
                byfile[f].add(tuple(int(v) for v in t.rsplit("@", 1)[1].split(",")) + (t.split("@")[0] == "1",))
        n = 0
        for f, spans in byfile.items():
            path = os.path.join(ROOT, f)
            data = open(path, "rb").read()
            spans = sorted(spans, reverse=True)
            last = len(data) + 1
            if f.endswith(".h"):
                continue  # a header is seen by units with other complete types: a cast there can be needed
            for cs, os_, oe, ce, under_cast in spans:
                if ce > last or data[cs:cs + 1] != b"(" or oe != ce:
                    continue  # nested in one already done (next run), a macro, or not a plain prefix cast
                inner = data[os_:oe]
                simple = re.fullmatch(rb"[A-Za-z_]\w*", inner) is not None
                before = data[max(0, cs - 40):cs - 1].rstrip()[-1:]
                kw = re.search(rb"\b(if|while|for|switch|return|sizeof)\s*$", data[max(0, cs - 40):cs - 1])
                # `((T*)name)` -> `name`, but not a call's or a statement's own parentheses: `f((T*)name)`, `if ((T*)p)`
                if under_cast and re.fullmatch(rb"[A-Za-z_]\w*((->|\.)\w+)*", inner) and \
                        data[cs - 1:cs] == b"(" and data[ce:ce + 1] == b")" and before == b")":
                    cs, ce = cs - 1, ce + 1  # `(T*)((char*)a->b)` -> `(T*)a->b`
                elif simple and data[cs - 1:cs] == b"(" and data[ce:ce + 1] == b")" and not kw and \
                        not re.match(rb"[\w)\]>]", before or b"x"):
                    cs, ce = cs - 1, ce + 1  # `((T*)name)` -> `name`
                data = data[:cs] + inner + data[ce:]
                last = cs
                n += 1
            tmp = path + ".tmp"
            open(tmp, "wb").write(data)
            os.replace(tmp, path)
        print(f"{n} {fix_rule}s removed in {len(byfile)} files")
        return
    if "--status" in a:
        # findings by the ./match status of the function they are in: `--status <saved ./match output>`
        import bisect
        st = {}
        for l in open(a[a.index("--status") + 1], errors="replace"):
            m = re.match(r"(0x[0-9a-f]+)\s+(MATCH|[\d.]+%)", l)
            if m:
                st[int(m.group(1), 16)] = m.group(2)
        ann = {}
        cols = ["MATCH", "80-99%", "30-80%", "<30%", "other"]
        tab = collections.defaultdict(collections.Counter)
        for r, f, ln, col, t in found:
            if r not in RULES:
                continue
            if f not in ann:
                ann[f] = [(i, int(m.group(1), 16)) for i, l in enumerate(open(os.path.join(ROOT, f), errors="replace"), 1)
                          for m in [re.match(r"\s*//\s*0x([0-9a-f]{6,8})\b", l)] if m]
            i = bisect.bisect_right(ann[f], (ln, 1 << 40)) - 1
            v = st.get(ann[f][i][1], "") if i >= 0 else ""
            k = "MATCH" if v == "MATCH" else "other" if not v.endswith("%") else \
                "<30%" if float(v[:-1]) < 30 else "30-80%" if float(v[:-1]) < 80 else "80-99%"
            tab[r][k] += 1
        print(f"{'':<18}" + "".join(f"{c:>8}" for c in cols))
        for r in RULES:
            print(f"{r:<18}" + "".join(f"{tab[r][c]:>8}" for c in cols))
        print(f"{'sum':<18}" + "".join(f"{sum(tab[r][c] for r in RULES):>8}" for c in cols))
        return
    if rule:
        for r, f, ln, col, t in found:
            if r == rule:
                print(f"{f}:{ln}:{col}: {r}: ({t})  | {src_line(f, ln)}")
    counts = collections.Counter(f[0] for f in found)
    base = {}
    if os.path.exists(BASELINE):
        for l in open(BASELINE):
            if l.strip() and not l.startswith("#"):
                k, v = l.split()
                base[k] = int(v)
    if "--update-baseline" in a:
        with open(BASELINE, "w") as o:
            o.write("# tools/castlint.py: findings per rule; a count may only go down\n")
            for r in RULES:
                o.write(f"{r} {counts[r]}\n")
        base = dict(counts)
    bad = False
    for r in RULES:
        if rule and r != rule:
            continue
        b = base.get(r, 0)
        note = ""
        if not only:
            if counts[r] > b:
                note, bad = "  <-- MORE THAN THE BASELINE", True
            elif counts[r] < b:
                note = "  (lower: run --update-baseline)"
        print(f"{r:<18}{counts[r]:>6} finding(s)  (baseline {b}){note}")
    if errs:
        print(f"{len(errs)} unit(s) failed to parse", file=sys.stderr)
    sys.exit(1 if bad or errs else 0)


if __name__ == "__main__":
    main()
