"""Symbolic lifter for small straight-line functions (used by leaf.py).
run(ins) executes the normalised objdump lines (lowhang.body) over a tiny value model and returns
a Run; emit(...) turns a Run plus a variant into C++ text. Anything outside the model raises
Unsupported, so every lifted function is a plausible source; the compile + byte compare decides.

Model
  registers  eax ecx edx (+ al/ax.. partials), esi edi ebx (callee-saved: `push` at entry = save)
  this       ecx at entry; [this+K] = field_K of the caller's placeholder class
  args       [ebp+8+4i] (frame) / [esp+4+4i] (frameless); [arg+K] makes the arg a pointer to the class
  globals    ds:G = extern g_<G> (`// 0x` decl comment); float/double constants in .rdata = literals
  locals     [ebp-K] (after `push ecx` / `sub esp,N`): only as temporaries (int -> float via fild,
             float rounding via fstp/fld)
  ALU        add sub and or xor imul shl shr sar neg not inc dec lea, on registers and on memory (rmw)
  x87        fld fild fldz fld1 fstp fst fadd fsub fmul fdiv fsubr fdivr (memory operand), fchs
  compare    cmp/test + setcc -> bool
  calls      direct `call T` / tail `jmp T` to functions that are not annotated yet: free Func_T
             (cdecl: `add esp,N` after; stdcall when T pops and reads no ecx) or member Func_T of
             CUnk_<row of T> (T reads ecx before writing it) on this / a global object / a global or
             field pointer / an arg pointer. The callee's return type comes from how eax/al/st0 is used.
"""
import re, struct, sys
sys.path.insert(0, "tools"); sys.path.insert(0, "tools/lowhang")
import match

EXE = open(match.EXE, "rb").read()
SECS = match.pe_sections(EXE)
def section(a):
    return next((n for n, va, sz, _ in SECS if va <= a < va + sz), None)

class Unsupported(Exception): pass

R32 = {"eax": "eax", "ax": "eax", "al": "eax", "ecx": "ecx", "cx": "ecx", "cl": "ecx",
       "edx": "edx", "dx": "edx", "dl": "edx", "esi": "esi", "edi": "edi", "ebx": "ebx",
       "si": "esi", "di": "edi", "bx": "ebx", "bl": "ebx"}
W = {"al": 1, "cl": 1, "dl": 1, "bl": 1, "ax": 2, "cx": 2, "dx": 2, "si": 2, "di": 2, "bx": 2,
     "eax": 4, "ecx": 4, "edx": 4, "esi": 4, "edi": 4, "ebx": 4}
SZ = {"BYTE": 1, "WORD": 2, "DWORD": 4, "QWORD": 8}
MEM = re.compile(r"(?:(BYTE|WORD|DWORD|QWORD) PTR )?(?:(?:ds:)?\[(\w+)(?:\+(\w+)\*([1248]))?(?:([+-])0x([0-9a-f]+))?\]|ds:0x([0-9a-f]+)|\[(\w+)\*([1248])\+0x([0-9a-f]+)\])$")
CC = {"e": "==", "ne": "!=", "l": "<", "le": "<=", "g": ">", "ge": ">=", "b": "<u", "be": "<=u", "a": ">u", "ae": ">=u"}

_callee = {}
def callee_info(t, depth=0):
    """(pops, reads_ecx) of function t (a tail `jmp` is followed)."""
    if t in _callee: return _callee[t]
    from lowhang import body
    ins = body(t)
    pops, reads = None, None
    if ins and re.fullmatch(r"jmp 0x[0-9a-f]+", ins[-1]) and not any(re.fullmatch(r"ret(?: 0x[0-9a-f]+)?", x) for x in ins) and depth < 3:
        t2 = int(ins[-1].split()[1], 16)
        if 0x401000 <= t2 < 0x85325f:
            p2, r2 = callee_info(t2, depth + 1)
            pops = p2
    for x in ins:
        op, _, rest = x.partition(" ")
        a = rest.split(",")
        if reads is None and re.search(r"\b(ecx|cx|cl|ch)\b", rest):
            if op == "push" and rest == "ecx": pass
            elif op in ("mov", "lea", "movzx", "movsx", "pop") and a[0] in ("ecx", "cx", "cl") and not re.search(r"\b(ecx|cx|cl)\b", ",".join(a[1:])): reads = False
            elif op == "xor" and a == ["ecx", "ecx"]: reads = False
            else: reads = True
        m = re.fullmatch(r"ret(?: 0x([0-9a-f]+))?", x)
        if m: pops = int(m.group(1) or "0", 16); break
    _callee[t] = (pops, bool(reads))
    return _callee[t]

_nargs = {}
def cdecl_nargs(t):
    """Highest [ebp+8+4i] the function reads + 1 (frame functions only), or None."""
    if t in _nargs: return _nargs[t]
    from lowhang import body
    ins = body(t)
    n = None
    if ins[:2] == ["push ebp", "mov ebp,esp"]:
        offs = [int(o, 16) for x in ins for o in re.findall(r"\[ebp\+0x([0-9a-f]+)\]", x)]
        n = max([(o - 8) // 4 + 1 for o in offs if o >= 8] or [0])
    _nargs[t] = n
    return n

# CRT functions the game calls: address -> (C++ call name, return type, param types, #include)
CRT = {0x8534bd: ("operator delete", "void", ["void*"], None),
       0x8535ae: ("operator new", "void*", ["unsigned int"], None),
       0x853e0c: ("rand", "int", [], "<stdlib.h>"),
       0x854800: ("memset", "void*", ["void*", "int", "unsigned int"], "<string.h>"),
       0x854880: ("strncpy", "char*", ["char*", "const char*", "unsigned int"], "<string.h>"),
       0x8534c8: ("strncmp", "int", ["const char*", "const char*", "unsigned int"], "<string.h>"),
       0x8551a0: ("strstr", "char*", ["char*", "const char*"], "<string.h>"),
       # harvest3 (evidence: tools/exe/build.py CRT_MANUAL, build/libcmt_hits.txt, or masked bytes of
       # msvc/lib/libcmt.lib + the callee they reach; recorded in docs/binary-facts.md "CRT callees")
       0x8533b5: ("operator delete[]", "void", ["void*"], "<new>"),  # ??_V; <new>'s declaration makes delete[] call it
       0x856580: ("memmove", "void*", ["void*", "const void*", "unsigned int"], "<string.h>"),
       0x855f40: ("memcpy", "void*", ["void*", "const void*", "unsigned int"], "<string.h>"),
       0x8533d0: ("strchr", "char*", ["char*", "int"], "<string.h>"),
       0x853490: ("strrchr", "char*", ["char*", "int"], "<string.h>"),
       0x8559f4: ("_stricmp", "int", ["const char*", "const char*"], "<string.h>"),
       0x856e69: ("fopen", "FILE*", ["const char*", "const char*"], "<stdio.h>"),
       0x857528: ("fwrite", "unsigned int", ["const void*", "unsigned int", "unsigned int", "FILE*"], "<stdio.h>"),
       0x8573b4: ("fread", "unsigned int", ["void*", "unsigned int", "unsigned int", "FILE*"], "<stdio.h>"),
       0x857808: ("ferror", "int", ["FILE*"], "<stdio.h>"),
       0x858b4a: ("malloc", "void*", ["unsigned int"], "<stdlib.h>"),
       0x858ad1: ("free", "void", ["void*"], "<stdlib.h>"),
       0x853dfa: ("srand", "void", ["unsigned int"], "<stdlib.h>"),
       0x854fa2: ("atoi", "int", ["const char*"], "<stdlib.h>"),
       0x854f73: ("atol", "int", ["const char*"], "<stdlib.h>")}
# members of header classes called on fields: address -> (class, name, return type, param types, header)
HDRM = {0x568cf0: ("CReferenced", "RemoveReference", "void", ["CReferenced**"], "Referenced.h"),
        0x568e60: ("CReferenced", "AddReference", "void", ["CReferenced**"], "Referenced.h")}
# x87 CRT intrinsics (__CI*): args on the FPU stack (first arg deepest), result in st0
FCRT = {0x853d40: ("sqrt", 1), 0x854480: ("sin", 1), 0x854350: ("cos", 1), 0x8545b0: ("asin", 1),
        0x854db0: ("acos", 1), 0x857060: ("tan", 1), 0x855090: ("log10", 1), 0x858970: ("log", 1),
        0x854700: ("atan", 1), 0x854b20: ("pow", 2), 0x8547ea: ("atan2", 2), 0x85b71a: ("fmod", 2)}

_anndecl = None
def ann_decl(t):
    """Declaration info of an annotated function we can call: free functions and CUnk_ placeholder members."""
    global _anndecl
    if _anndecl is None:
        _anndecl = {}
        for a, src, target, prefix in match.annotations():
            if target: continue
            ls = open(src).read().split("\n")
            i = next((j for j, l in enumerate(ls) if re.match(rf"\s*//\s*0x{a:x}\s*$", l)), None)
            if i is None or i + 1 >= len(ls): continue
            m = re.match(r"^((?:const )?[\w ]+?\**)\s+(?:(\w+)::)?(\w+)\(([^)]*)\)\s*\{", ls[i + 1])
            if not m: continue
            rt, cls, name, params = m.groups()
            if cls and not cls.startswith("CUnk_"): continue
            if any(w in rt for w in ("WINAPI", "__stdcall", "static", "inline", "virtual")): continue
            types = [re.sub(r"\s*\b[ap]\d+$|\s+\w+$", "", x.strip()) for x in params.split(",") if x.strip() and x.strip() != "void"]
            _anndecl[a] = dict(rt=rt.strip(), cls=cls, name=name, types=types, src=src)
    return _anndecl.get(t)

class Run:
    pass

def lin(v):
    """v as an affine sum: ({repr(atom): (atom, coeff)}, const)."""
    if v[0] == "imm": return {}, v[1]
    if v[0] == "lea" and v[1][0] in ("this", "arg"): return {repr(v[1]): (v[1], 1)}, v[2]
    if v[0] == "bin" and v[1] in ("+", "-"):
        a, ca = lin(v[2]); b, cb = lin(v[3]); sg = 1 if v[1] == "+" else -1
        out = dict(a)
        for k, (x, c) in b.items(): out[k] = (x, out.get(k, (x, 0))[1] + sg * c)
        return {k: xc for k, xc in out.items() if xc[1]}, ca + sg * cb
    if v[0] == "bin" and v[1] in ("*", "<<"):
        x, n = (v[2], v[3]) if v[3][0] == "imm" else (v[3], v[2])
        if n[0] == "imm":
            m = n[1] if v[1] == "*" else (1 << n[1] if v[3][0] == "imm" else None)
            if m is not None:
                a, c = lin(x); return {k: (y, q * m) for k, (y, q) in a.items()}, c * m
    return {repr(v): (v, 1)}, 0

def isptrval(x):
    return x[0] in ("this", "arg") or (x[0] == "mem" and x[2] == 4 and x[1][0] in ("field", "glob"))

def addr_loc(terms, const):
    """An address from its affine form: a global, or an element field of a struct array (`sarr`)."""
    const &= 0xffffffff
    try: terms = dict(terms.values())  # atom -> coeff (atoms compared by value, they hold no dicts here)
    except TypeError: raise Unsupported("base value phi")  # an atom holding a list (`||` condition)
    ptrs = [k for k, c in terms.items() if c == 1 and isptrval(k)]
    if len(ptrs) > 1: ptrs = [k for k in ptrs if k[0] == "this"] or ptrs
    idx = [(k, c) for k, c in terms.items() if k not in ptrs[:1]]
    if not terms:
        sec = section(const)
        if sec in (".data", ".rdata"): return ("const" if sec == ".rdata" else "glob", const)
        raise Unsupported("base value imm")
    if len(idx) != 1 or len(ptrs) > 1 or idx[0][1] <= 0: raise Unsupported("base value bin")
    (ix, S), = idx
    if ix[0] in ("phi", "conflict"): raise Unsupported("base value phi")
    if not ptrs:
        if section(const) != ".data": raise Unsupported("base value bin")
        return ("sarr", "g", None, const, ix, S)
    if const >= 0x80000000: raise Unsupported("neg off")
    return ("sarr", "o", ptrs[0], const, ix, S)

class State:
    def __init__(self):
        self.regs, self.width, self.saved, self.st, self.stack, self.locals_, self.flags = {"ecx": ("this",)}, {}, set(), [], [], {}, None
    def copy(self):
        n = State()
        n.regs, n.width, n.saved, n.st, n.stack, n.locals_, n.flags = dict(self.regs), dict(self.width), set(self.saved), list(self.st), list(self.stack), dict(self.locals_), self.flags
        n.unclean = getattr(self, "unclean", 0)
        return n

# x87 compares: (test ah mask, jcc) -> relation of st0 to the compared operand; "!f<" = `!(a < b)` (NaN-exact)
FCC = {(0x41, "e"): "f>", (0x41, "ne"): "!f>", (0x41, "p"): "!f<=", (0x41, "np"): "f<=", (0x5, "p"): "!f<", (0x5, "np"): "f<",
       (0x1, "ne"): "!f>=", (0x1, "e"): "f>=", (0x44, "p"): "f!=", (0x44, "np"): "f=="}
FSWAP = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}
def fcc_taken(f, cc):
    """C condition of a jcc after `fcom..; fnstsw ax; test ah,N`: written `src OP st0` (MSVC loads the left operand first)."""
    rel = FCC.get((f[1], cc))
    if rel is None: raise Unsupported(f"fcc {f[1]:#x} j{cc}")
    neg = rel.startswith("!"); r = rel.lstrip("!")[1:]
    return ("cmpv", ("!f" if neg else "f") + FSWAP[r], f[3], f[2])
def u2f(taken, a1, a2):
    """`fild u; test r,r; jns L; fadd 2^32; L:` = (float)u (DWORD 2^32) / (double)u (QWORD): ("u2f", int value, size)."""
    if taken[:2] != ("cmpv", ">=") or taken[3] != ("imm", 0) or a1[:3] != ("fbin", "+", a2): return None
    c = a1[3]
    if c[0] != "mem" or c[1][0] != "const" or a2[0] not in ("mem", "argi"): return None
    iv = a2 if a2[0] == "argi" else ("mem", a2[1], a2[2], "int")
    if repr(taken[2]) != repr(iv) and not (taken[2][0] == "arg" and a2[0] == "argi" and taken[2][1] == a2[1]): return None
    return ("u2f", a2, c[2], c)
NEG = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", "<=": ">", ">": "<=", "<u": ">=u", ">=u": "<u", "<=u": ">u", ">u": "<=u",
       **{f"f{o}": f"!f{o}" for o in ("<", "<=", ">", ">=")}, **{f"!f{o}": f"f{o}" for o in ("<", "<=", ">", ">=")}, "f==": "f!=", "f!=": "f=="}
EPI = re.compile(r"(pop (esi|edi|ebx|ebp|ecx)|mov esp,ebp|ret(?: 0x[0-9a-f]+)?)$")

def run(ins, ann=frozenset(), rowof=None, ctor=None):
    """ins: [(addr, text)] or [text] (straight-line only)."""
    if ins and isinstance(ins[0], str): ins = [(i, x) for i, x in enumerate(ins)]
    addrs = [a for a, _ in ins]
    index = {a: i for i, a in enumerate(addrs)}
    S0 = State()
    frame, i0, nlocal = False, 0, 0
    used_this = [False]
    calls = []
    texts = [x for _, x in ins]
    if texts[:2] == ["push ebp", "mov ebp,esp"]:
        frame, i0 = True, 2
        if i0 < len(texts) and texts[i0] == "push ecx": nlocal, i0 = 4, i0 + 1
        elif i0 < len(texts) and (m := re.fullmatch(r"sub esp,0x([0-9a-f]+)", texts[i0])): nlocal, i0 = int(m.group(1), 16), i0 + 1
    # successors for the join search (forward jumps only)
    back = {}  # loop header index -> index of its back edge (a jump to the header from below)
    for i, x in enumerate(texts):
        m = re.fullmatch(r"j(\w+) 0x([0-9a-f]+)", x)
        if m and int(m.group(2), 16) in index and index[int(m.group(2), 16)] <= i:
            h = index[int(m.group(2), 16)]
            if h in back or h == i: raise Unsupported("loop shape")
            back[h] = i
    for h1, j1 in back.items():
        for h2, j2 in back.items():
            if h1 < h2 <= j1 < j2: raise Unsupported("overlapping loops")
    tables = {}  # index of `jmp [r*4+T]` -> [target index per case value]
    for i, x in enumerate(texts):
        m = re.fullmatch(r"jmp DWORD PTR \[(\w+)\*4\+0x([0-9a-f]+)\]", x)
        if not m: continue
        mc = re.fullmatch(rf"cmp {m.group(1)},0x([0-9a-f]+)", texts[i - 2]) if i >= 2 else None
        if not (mc and re.fullmatch(r"ja 0x[0-9a-f]+", texts[i - 1])): raise Unsupported("jump table shape")
        n = int(mc.group(1), 16) + 1
        if n > 64: raise Unsupported("jump table size")
        raw = match.exe_bytes(EXE, int(m.group(2), 16), 4 * n)
        ts = [struct.unpack_from("<I", raw, 4 * q)[0] for q in range(n)]
        if not all(t in index and index[t] > i for t in ts): raise Unsupported("jump table target")
        tables[i] = [index[t] for t in ts]
    def succ(i):
        if i in tables: return sorted(set(tables[i]))
        return [y for y in succ0(i) if y < len(texts)]
    def succ0(i):
        x = texts[i]
        if re.fullmatch(r"ret(?: 0x[0-9a-f]+)?", x): return []
        m = re.fullmatch(r"j(\w+) 0x([0-9a-f]+)", x)
        if m:
            t = int(m.group(2), 16)
            if t not in index: return [] if m.group(1) == "mp" else [i + 1]
            if index[t] <= i: return [] if m.group(1) == "mp" else [i + 1]  # back edge: only the loop exit
            return [index[t]] if m.group(1) == "mp" else [i + 1, index[t]]
        return [i + 1] if i + 1 < len(texts) else []
    _reach = {}
    def reach(i):
        if i not in _reach:
            out, todo = set(), [i]
            while todo:
                j = todo.pop()
                if j in out: continue
                out.add(j); todo += succ(j)
            _reach[i] = out
        return _reach[i]
    def epilogue(i):
        return all(EPI.match(texts[j]) for j in range(i, len(texts)) if j in reach(i)) and len(reach(i)) <= 4
    rets = []
    argsz, argzx = {}, set()
    R = Run()

    active, loops, nloop = set(), [], [0]
    WR = re.compile(r"(?:mov|movzx|movsx|lea|add|sub|and|or|xor|imul|shl|shr|sar|inc|dec|neg|not|pop|set\w+|sbb|adc|cdq|cwde) (\w+)")
    def doloop(h, S, out):
        """A loop at header h with its back edge at back[h]: induction registers (one unconditional
        inc/dec/add/sub imm per iteration) become expressions of the loop counter `i`; other registers
        written in the body are temporaries. Returns (state after the loop, index to continue at)."""
        j = back[h]
        body = range(h, j + 1)
        writes = {}
        for q in body:
            mm = WR.match(texts[q])
            if mm and mm.group(1) in R32: writes.setdefault(R32[mm.group(1)], []).append(q)
            if texts[q].startswith("call"):
                for r in ("eax", "ecx", "edx"): writes.setdefault(r, []).append(q)
        def on_all_paths(q):  # every path h -> j passes q
            seen, todo = set(), [h]
            while todo:
                x = todo.pop()
                if x in seen or x == q or not (h <= x <= j): continue
                if x == j: return False
                seen.add(x); todo += [y for y in succ(x) if h <= y <= j]
            return True
        ivs = {}
        for r, qs in writes.items():
            if len(qs) != 1: continue
            mm = re.fullmatch(r"(inc|dec) (\w+)|(add|sub) (\w+),0x([0-9a-f]+)|lea (\w+),\[(\w+)\+0x([0-9a-f]+)\]", texts[qs[0]])
            if not mm: continue
            if mm.group(1) and W[mm.group(2)] == 4: st = 1 if mm.group(1) == "inc" else -1
            elif mm.group(3) and W.get(mm.group(4)) == 4: st = int(mm.group(5), 16) * (1 if mm.group(3) == "add" else -1)
            elif mm.group(6) and mm.group(6) == mm.group(7) and W.get(mm.group(6)) == 4: st = int(mm.group(8), 16)
            else: continue
            if r not in S.regs or S.regs[r][0] in ("conflict", "loopvar") or not on_all_paths(qs[0]): continue
            ivs[r] = (S.regs[r], st)
        nloop[0] += 1
        L = ("loopi", nloop[0])
        prim = next((r for r, (iv, st) in ivs.items() if st == 1 and iv[0] == "imm"), None)
        c0 = ivs[prim][0][1] if prim else 0
        S2 = S.copy(); S2.flags = None
        for r in writes:
            if r in ivs:
                init, st = ivs[r]
                if r == prim: S2.regs[r] = L
                else:
                    e = ("bin", "*", L, ("imm", st)) if st != 1 else L
                    if c0: e = ("bin", "-", e, ("imm", c0 * st))
                    S2.regs[r] = e if init == ("imm", 0) else ("bin", "+", init, e)
            else: S2.regs[r] = ("loopvar", r)
        entry = dict(S2.regs)
        bodyout = []
        active.add(h); loops.append((h, j))
        try: Se = walk(h, j, S2, bodyout)
        finally: active.discard(h); loops.pop()
        if Se is None: raise Unsupported("loop body never loops")
        x = texts[j]
        mj = re.fullmatch(r"j(\w+) 0x([0-9a-f]+)", x)
        if mj.group(1) == "mp": cond = None
        else:
            f = Se.flags
            if not f or mj.group(1) not in CC: raise Unsupported("loop condition")
            l, r = (f[1], f[2]) if f[0] == "cmp" else (f[1], ("imm", 0))
            cond = ("cmpv", CC[mj.group(1)], l, r)
        if Se.stack != S.stack or Se.st != S.st: raise Unsupported("loop stack")
        # state after the loop: induction registers as at the body entry (i has been incremented), temporaries dead
        Sp = Se.copy(); Sp.flags = None
        for r in writes: Sp.regs[r] = entry[r] if r in ivs else ("conflict",)
        # exits: to the loop's fall-through = break; to a block that ends the function = inlined there
        post = j + 1
        def fix(stmts):
            res = []
            for st_ in stmts:
                if st_[0] == "exit":
                    _, t, Sx = st_
                    if t == post:
                        for r in ivs:
                            if Sx.regs.get(r) != entry[r]: Sp.regs[r] = ("conflict",)
                        res.append(("break",)); continue
                    if t in reach(post): raise Unsupported("loop exit into the code after it")
                    xo = []
                    if walk(t, None, Sx.copy(), xo) is not None: raise Unsupported("loop exit falls through")
                    res += xo; continue
                if st_[0] == "if": res.append(("if", st_[1], fix(st_[2]), fix(st_[3]))); continue
                res.append(st_)
            return res
        bodyout = fix(bodyout)
        out.append(("loop", L, c0, cond, bodyout, prim is not None))
        if post >= len(texts): return Sp, None
        return Sp, post

    def walk(i, stop, S, out, probe=False):
        def reg(o):
            v = S.regs.get(R32[o])
            if v is None: raise Unsupported("undef reg " + o)
            if v[0] == "conflict": raise Unsupported("join conflict")
            if v[0] == "loopvar": raise Unsupported("loop-carried " + o)
            if v[0] == "this": used_this[0] = True
            if v[0] == "callret":
                v[1]["used"] = max(v[1].get("used", 0), W[o]); v[1]["usedw"] = max(v[1].get("usedw", 0), W[o])
            return v
        def mem(o):
            m = MEM.match(o)
            if not m: return None
            size = SZ.get(m.group(1))
            if m.group(7):
                a = int(m.group(7), 16)
                return ("const" if section(a) == ".rdata" else "glob", a), size
            if m.group(8):  # [idx*s+K]: global array
                iv = reg(m.group(8)); return ("garr", int(m.group(10), 16), iv, int(m.group(9))), size
            base, idx, scale, sign, off = m.group(2), m.group(3), m.group(4), m.group(5), int(m.group(6) or "0", 16)
            if sign == "-": off = -off
            if base == "ebp" and not idx:
                if not frame: raise Unsupported("ebp")
                if off < 0:
                    if -off > nlocal: raise Unsupported("local beyond frame")
                    return ("local", off), size
                if off < 8 or off % 4: raise Unsupported("ebp slot")
                if size: argsz[(off - 8) // 4] = min(size, argsz.get((off - 8) // 4, 4))
                return ("argslot", (off - 8) // 4), size
            if base == "esp" and not idx:
                if off == 0 and S.stack: return ("stacktop",), size
                if off % 4 == 0 and off // 4 < len(S.stack): return ("stackslot", off // 4), size  # an outgoing arg (after `sub esp,N`)
                if frame or off < 4 or off % 4 or S.stack: raise Unsupported("esp slot")
                return ("argslot", (off - 4) // 4), size
            if base not in R32: raise Unsupported("base " + base)
            v = reg(base)
            def computed():
                t, c = lin(v)
                if idx:
                    t2, c2 = lin(reg(idx)); sc = int(scale)
                    for kk, (x, cc) in t2.items(): t[kk] = (x, t.get(kk, (x, 0))[1] + cc * sc)
                    c += c2 * sc
                if any("{" in kk for kk in t): raise Unsupported("call result address")
                return addr_loc({kk: xc for kk, xc in t.items() if xc[1]}, c + off), size
            if idx and not (v[0] == "this" or isptrval(v) or isptrval(reg(idx))): return computed()
            if idx:
                iv = reg(idx)
                isptr = lambda x: x[0] == "mem" and x[2] == 4 and x[1][0] in ("field", "glob")
                if v[0] == "this": return ("farr", v, off, iv, int(scale)), size
                if isptr(v) and not isptr(iv): return ("parr", v, off, iv, int(scale)), size
                if scale == "1" and isptr(iv) and not isptr(v): return ("parr", iv, off, v, 1), size
                return computed()
            if v[0] in ("this", "arg") or (v[0] == "mem" and v[2] == 4 and v[1][0] in ("field", "glob", "parr", "farr", "garr")) or v[0] == "callret":
                if off < 0: raise Unsupported("neg off")
                return ("field", v, off), size
            if v[0] == "lea" and v[1][0] in ("this", "arg"):
                return ("field", v[1], v[2] + off), size
            if v[0] in ("bin", "imm"): return computed()
            raise Unsupported("base value " + v[0])
        def val(o, size=None):
            if o in W: return reg(o)
            if re.fullmatch(r"0x[0-9a-f]+", o):
                return ("imm", int(o, 16))
            loc = mem(o)
            if loc is None: raise Unsupported("operand " + o)
            l, s = loc
            if l[0] == "argslot": return S.locals_.get(("a", l[1]), ("arg", l[1]))
            if l[0] == "local":
                if l[1] not in S.locals_: raise Unsupported("undef local")
                return S.locals_[l[1]]
            if l[0] in ("stacktop", "stackslot"): raise Unsupported("read stacktop")
            if l[0] == "field" and l[1][0] == "this": used_this[0] = True
            return ("mem", l, s or size, "int")
        def fsrc(o):  # a memory operand of an x87 op
            v = val(o)
            if v[0] == "arg": return ("argf", v[1], 4)
            if v[0] == "mem": return ("mem", v[1], v[2], "float")
            if v[0] == "localv": return ("fround", v[1]) if v[3] == "float" else v[1]
            raise Unsupported("fop src")
        def setreg(r, v, w):
            S.regs[R32[r]] = v; S.width[R32[r]] = w
        def store(dst, v, kind, s=None):
            loc = mem(dst)
            if loc is None: raise Unsupported("dst " + dst)
            l, sz = loc
            if l[0] == "const": raise Unsupported("store to const")
            if l[0] == "argslot": S.locals_[("a", l[1])] = ("localv", v, sz or s, kind); return  # a dead parameter slot reused as a temporary
            if l[0] == "local": S.locals_[l[1]] = ("localv", v, sz or s, kind); return
            if l[0] == "stacktop": S.stack[-1] = v; return
            if l[0] == "stackslot":
                if (sz or s or 4) != 4: raise Unsupported("wide stack arg")
                S.stack[-1 - l[1]] = v; return
            if l[0] == "field" and l[1][0] == "this": used_this[0] = True
            if ctor and l == ("field", ("this",), 0) and v == ("imm", ctor["vt"]): out.append(("vtstore",)); return
            out.append(("store", l, sz or s, v, kind))
        def ret(n):
            if S.stack: raise Unsupported("ret with pushes")
            if getattr(S, "unclean", 0): raise Unsupported("ret before cleanup")
            rets.append(n)
            out.append(("ret", S.regs.get("eax"), S.width.get("eax"), S.st[-1] if S.st else None, len(S.st)))
        k = i
        while k < len(texts):
            if stop is not None and k == stop: return S
            if k in back and k not in active and not probe:
                S, k = doloop(k, S, out)
                if k is None: return None
                continue
            x = texts[k]; k += 1
            op, _, rest = x.partition(" ")
            if re.fullmatch(r"lea (\w+),\[\1\+0x0\]|mov (\w+),\2|nop.*|xchg ax,ax", x): continue  # alignment padding
            a = rest.split(",") if rest else []
            if probe:
                if re.fullmatch(r"j(?!mp)\w+ 0x[0-9a-f]+", x): return ("probe", k - 1, S)
                if not (op in ("cmp", "test") or (op in ("mov", "movzx", "movsx") and a and a[0] in W)
                        or op in ("fld", "fldz", "fld1", "fcom", "fcomp", "fcompp", "fucom", "fucomp", "fucompp", "fnstsw")): return None
            if x in ("pop ebp", "mov esp,ebp"):
                if not frame: raise Unsupported("pop ebp")
                continue
            m = re.fullmatch(r"ret(?: 0x([0-9a-f]+))?", x)
            if m: ret(int(m.group(1) or "0", 16)); return None
            if op == "push" and len(a) == 1:
                r = a[0]
                if r in ("esi", "edi", "ebx") and r not in S.regs: S.saved.add(r); continue
                if r == "ecx" and k < len(texts) and re.match(r"f(st|stp) DWORD PTR \[esp\]$", texts[k]): S.stack.append(("junk",)); continue
                S.stack.append(val(r, 4)); continue
            if op == "pop" and len(a) == 1:
                if a[0] in S.saved: continue
                if a[0] == "ecx" and getattr(S, "unclean", 0) > 0: S.unclean -= 1; S.regs.pop("ecx", None); continue
                raise Unsupported("pop")
            if op == "call" and rest == "0x853e30":  # _ftol2_sse: (int) of st0
                if not S.st: raise Unsupported("ftol underflow")
                S.regs["eax"] = ("ftol", S.st.pop()); S.width["eax"] = 4
                S.regs.pop("edx", None); S.regs.pop("ecx", None)
                continue
            if op == "call" and re.fullmatch(r"0x[0-9a-f]+", rest) and int(rest, 16) in FCRT:
                nm, n = FCRT[int(rest, 16)]
                if len(S.st) < n: raise Unsupported("fpu underflow")
                fa = S.st[len(S.st) - n:]; del S.st[len(S.st) - n:]
                S.st.append(("fcall", nm, fa))
                for r in ("eax", "ecx", "edx"): S.regs.pop(r, None)
                continue
            if op == "call" and ctor and rest == f"0x{ctor['base_ctor']:x}":
                if S.regs.get("ecx") != ("this",) or S.stack or any(x[0] != "basector" for x in out) or out: raise Unsupported("base ctor call")
                out.append(("basector",))
                for r in ("ecx", "edx"): S.regs.pop(r, None)
                S.regs["eax"] = ("this",); S.width["eax"] = 4
                continue
            if op == "call" and re.fullmatch(r"0x[0-9a-f]+", rest):
                t = int(rest, 16)
                ci = docall(t, S.regs, S.stack, ann, texts, k, used_this)
                S.unclean = getattr(S, "unclean", 0) + ci.get("pending_cleanup", 0)
                calls.append(ci); out.append(("call", ci))
                for r in ("eax", "ecx", "edx"): S.regs.pop(r, None)
                S.regs["eax"] = ("callret", ci); S.width["eax"] = 4
                ci["st"] = len(S.st)
                continue
            if op == "call" and not re.fullmatch(r"0x[0-9a-f]+", rest):
                fv = None
                if rest in W: fv = reg(rest)
                else:
                    mm = re.fullmatch(r"DWORD PTR \[(\w+)(?:\+0x([0-9a-f]+))?\]", rest)
                    if mm and mm.group(1) in R32:
                        bv = reg(mm.group(1)); fv = ("mem", ("field", bv, int(mm.group(2) or "0", 16)), 4, "int")
                if not (fv and fv[0] == "mem" and fv[1][0] == "field" and fv[1][1][0] == "mem" and fv[1][1][1][0] == "field" and fv[1][1][1][2] == 0):
                    raise Unsupported("indirect call")
                obj = fv[1][1][1][1]
                if S.regs.get("ecx") != obj: raise Unsupported("vcall ecx")
                ci = dict(target=None, vcall=fv[1][2] // 4, obj=obj, conv="this", tail=False, args=list(reversed(S.stack)))
                S.stack = []
                if obj[0] == "this": used_this[0] = True
                calls.append(ci); out.append(("call", ci))
                for r in ("eax", "ecx", "edx"): S.regs.pop(r, None)
                S.regs["eax"] = ("callret", ci); S.width["eax"] = 4
                ci["st"] = len(S.st)
                continue
            m = re.fullmatch(r"j(\w+) 0x([0-9a-f]+)", x)
            if m and m.group(1) == "mp":
                t = int(m.group(2), 16)
                if t in index and loops and not (loops[-1][0] <= index[t] <= loops[-1][1]):
                    out.append(("exit", index[t], S.copy())); return None
                if t in index and any(h < index[t] <= jj and not h <= k - 1 <= jj for h, jj in back.items()): raise Unsupported("jump into a loop")
                if t in index:
                    if index[t] < k: raise Unsupported("backward jump")
                    if stop is not None and index[t] == stop: return S
                    if epilogue(index[t]) or stop is None or index[t] < stop: k = index[t]; continue
                    raise Unsupported("jump past join")
                if S.stack: raise Unsupported("tail with pushes")
                ci = docall(t, S.regs, [], ann, texts, k, used_this, tail=True)
                calls.append(ci); out.append(("tail", ci)); rets.append(None)
                return None
            if m:
                cc, t = m.group(1), int(m.group(2), 16)
                f = S.flags
                if cc not in CC and cc not in ("s", "ns") and not (f and f[0] == "fcc"): raise Unsupported("j" + cc)
                if t not in index: raise Unsupported("branch target")
                if not f or f[0] == "fcmp": raise Unsupported("branch flags")
                l, r = (f[1], f[2]) if f[0] == "cmp" else (f[1], ("imm", 0))
                if f[0] == "fcc": taken = fcc_taken(f, cc)
                elif cc in ("s", "ns"): taken = ("cmpv", "<" if cc == "s" else ">=", l, ("imm", 0))
                else: taken = ("cmpv", CC[cc], l, r)
                if cc == "a" and k in tables and f[0] == "cmp" and f[2][0] == "imm":  # switch: bounds check + jump table
                    tgt = tables[k]; dflt = index[t]
                    allt = sorted(set(tgt) | {dflt})
                    common = set.intersection(*[reach(x) for x in allt])
                    common = {x for x in common if not epilogue(x)}
                    if stop is not None: common = {x for x in common if x <= stop} | ({stop} if all(stop in reach(x) for x in allt) else set())
                    J = min(common) if common else None
                    cases, ends = [], []
                    for x in allt:
                        vals = [v for v, y in enumerate(tgt) if y == x]
                        if x == J and (x != dflt or not vals): continue
                        b = []
                        Sx = walk(x, J, S.copy(), b) if x != J else S.copy()
                        if Sx is not None: Sx.flags = None; ends.append(Sx)
                        cases.append((vals, x == dflt, b, Sx is not None))
                    out.append(("switch", l, cases))
                    if J is None:
                        if ends: raise Unsupported("open switch")
                        return None
                    if not ends: return None
                    M = ends[0].copy()
                    for E2 in ends[1:]:
                        if E2.st != M.st or E2.stack != M.stack: raise Unsupported("join stack")
                        for rr in set(M.regs) | set(E2.regs):
                            if M.regs.get(rr) != E2.regs.get(rr): M.regs[rr] = ("conflict",)
                    if J not in [x for x in allt] and len(ends) < len(cases) + (0 if dflt in allt else 1): pass
                    S = M; k = J
                    if stop is not None and k == stop: return S
                    continue
                if loops and not (loops[-1][0] <= index[t] <= loops[-1][1]):  # leaves the innermost loop
                    out.append(("if", taken, [("exit", index[t], S.copy())], [])); S.flags = None; continue
                if index[t] < k: raise Unsupported("branch target")
                fi, ti = k, index[t]
                conds, Sc = [taken], S
                while True:  # || chain: following tests that jump to the same target
                    try: pr = walk(fi, None, Sc.copy(), [], probe=True)
                    except Unsupported: pr = None
                    if not pr or (stop is not None and pr[1] >= stop): break
                    mj = re.fullmatch(r"j(\w+) 0x([0-9a-f]+)", texts[pr[1]])
                    f2 = pr[2].flags
                    if not f2 or f2[0] == "fcmp" or (mj.group(1) not in CC and f2[0] != "fcc"): break
                    t2 = int(mj.group(2), 16)
                    # `if (a || b || c)`: the last test jumps past the body (at t) with the inverted condition
                    lastinv = t2 != t and index.get(t) == pr[1] + 1 and t2 in index and index[t2] > index[t]
                    if t2 != t and not lastinv: break
                    if f2[0] == "fcc":
                        try: c2 = fcc_taken(f2, mj.group(1))
                        except Unsupported: break
                    else:
                        l2, r2 = (f2[1], f2[2]) if f2[0] == "cmp" else (f2[1], ("imm", 0))
                        c2 = ("cmpv", CC[mj.group(1)], l2, r2)
                    conds.append(("not", c2) if lastinv else c2)
                    Sc = pr[2]; fi = index[t2] if lastinv else pr[1] + 1
                    if lastinv: break
                if len(conds) > 1:
                    taken = ("or", conds)
                    ST0 = Sc.copy()
                    for rr in set(S.regs) | set(Sc.regs):
                        if S.regs.get(rr) != Sc.regs.get(rr): ST0.regs[rr] = ("conflict",)
                    ST0.flags = None
                else: ST0 = S
                S = Sc
                common = (reach(fi) & reach(ti)) - {j for j in reach(fi) & reach(ti) if epilogue(j)}
                if stop is not None: common = {j for j in common if j <= stop} | ({stop} if stop in reach(fi) and stop in reach(ti) else set())
                J = min(common) if common else None
                if J is not None and stop is not None and J > stop: J = stop
                thenb, elseb = [], []
                SF = walk(fi, J, S.copy(), thenb)
                ST = walk(ti, J, ST0.copy(), elseb)
                out.append(("if", ("not", taken), thenb, elseb))
                if J is None:
                    if SF is not None or ST is not None: raise Unsupported("open branch")
                    return None
                ends = [x for x in (SF, ST) if x is not None]
                if not ends: return None
                if len(ends) == 2:
                    M = SF.copy()
                    for rr in set(SF.regs) | set(ST.regs):
                        a1, a2 = SF.regs.get(rr), ST.regs.get(rr)
                        if a1 != a2:  # a value chosen by the branch: `c ? a : b` (unusable if either side is undefined)
                            M.regs[rr] = ("phi", ("not", taken), a1, a2) if a1 is not None and a2 is not None and "conflict" not in (a1[0], a2[0]) else ("conflict",)
                    if len(SF.st) != len(ST.st) or SF.stack != ST.stack: raise Unsupported("join stack")
                    M.st = [a1 if a1 == a2 else u2f(taken, a1, a2) or ("phi", ("not", taken), a1, a2) for a1, a2 in zip(SF.st, ST.st)]  # x87 value chosen by the branch
                    M.flags = None
                    S = M
                else:
                    S = ends[0]
                k = J
                if stop is not None and k == stop: return S
                continue
            if op == "sub" and a[0] == "esp" and re.fullmatch(r"0x[0-9a-f]+", a[1]) and int(a[1], 16) % 4 == 0:
                S.stack += [("junk",)] * (int(a[1], 16) // 4); continue  # room for outgoing args, filled by fstp/mov [esp+K]
            if op == "add" and a[0] == "esp" and re.fullmatch(r"0x[0-9a-f]+", a[1]):
                n = int(a[1], 16) // 4
                if n > getattr(S, "unclean", 0): raise Unsupported("add esp")
                S.unclean -= n; continue
            if op == "mov" and len(a) == 2 and a[0] in W:
                v = val(a[1], W[a[0]])
                if v[0] == "mem" and v[2] is None: v = ("mem", v[1], W[a[0]], "int")
                setreg(a[0], v, W[a[0]])
            elif op == "mov" and len(a) == 2:
                v = val(a[1])
                store(a[0], v, "int", W.get(a[1]))
            elif op in ("movzx", "movsx") and len(a) == 2 and a[0] in W:
                v = val(a[1])
                if v[0] == "arg":  # a char/short parameter (its width is in argsz)
                    if op == "movzx": argzx.add(v[1])
                elif v[0] == "mem": v = ("mem", v[1], v[2], "zx" if op == "movzx" else "sx")
                elif v[0] == "localv": v = ("cast", "zx" if op == "movzx" else "sx", v)
                elif a[1] in W: v = ("cast", ("zx" if op == "movzx" else "sx") + str(W[a[1]]), v)
                else: raise Unsupported("movx")
                setreg(a[0], v, W[a[0]])
            elif op == "xor" and len(a) == 2 and a[0] == a[1] and a[0] in W:
                setreg(a[0], ("imm", 0), W[a[0]])
            elif op == "or" and len(a) == 2 and a[0] in W and a[1] == "0xffffffff":
                setreg(a[0], ("imm", -1), W[a[0]])
            elif op == "lea" and len(a) == 2 and a[0] in W:
                mm = re.fullmatch(r"\[(\w+)(?:\+(\w+)\*([1248]))?(?:([+-])0x([0-9a-f]+))?\]", a[1])
                m2 = re.fullmatch(r"\[(\w+)\*([1248])\+0x([0-9a-f]+)\]", a[1])
                if mm and not mm.group(2) and mm.group(1) in R32 and S.regs.get(R32[mm.group(1)], ("x",))[0] in ("this", "arg"):
                    b = reg(mm.group(1)); off = int(mm.group(5) or "0", 16) * (-1 if mm.group(4) == "-" else 1)
                    setreg(a[0], ("lea", b, off), 4)
                elif mm and mm.group(1) in R32:
                    b = reg(mm.group(1)); e = b
                    if mm.group(2): e = ("bin", "+", e, ("bin", "*", reg(mm.group(2)), ("imm", int(mm.group(3)))) if mm.group(3) != "1" else reg(mm.group(2)))
                    if mm.group(5): e = ("bin", "+" if mm.group(4) != "-" else "-", e, ("imm", int(mm.group(5), 16)))
                    setreg(a[0], e, 4)
                elif m2:
                    e = ("bin", "*", reg(m2.group(1)), ("imm", int(m2.group(2))))
                    if int(m2.group(3), 16): e = ("bin", "+", e, ("imm", int(m2.group(3), 16)))
                    setreg(a[0], e, 4)
                else: raise Unsupported("lea")
            elif op in ("add", "sub", "and", "or", "xor", "imul", "shl", "shr", "sar") and len(a) in (2, 3):
                if op == "imul" and len(a) == 3:
                    if a[0] not in W: raise Unsupported("imul")
                    setreg(a[0], ("bin", "*", val(a[1], W[a[0]]), val(a[2])), W[a[0]]); S.flags = None; continue
                sym = {"add": "+", "sub": "-", "and": "&", "or": "|", "xor": "^", "imul": "*", "shl": "<<", "shr": ">>u", "sar": ">>"}[op]
                if a[0] in W:
                    if a[0] == "esp": raise Unsupported("esp arith")
                    cur = reg(a[0])
                    if op == "add" and cur[0] in ("this", "arg") and re.fullmatch(r"0x[0-9a-f]+", a[1]) and W[a[0]] == 4:
                        setreg(a[0], ("lea", cur, int(a[1], 16)), 4); S.flags = None; continue
                    if op == "add" and cur[0] == "lea" and re.fullmatch(r"0x[0-9a-f]+", a[1]):
                        setreg(a[0], ("lea", cur[1], cur[2] + int(a[1], 16)), 4); S.flags = None; continue
                    setreg(a[0], ("bin", sym, cur, val(a[1], W[a[0]])), W[a[0]])
                    S.flags = ("test0", S.regs[R32[a[0]]]) if op in ("and", "or", "xor", "sub", "add") else None
                else:
                    loc = mem(a[0])
                    if loc is None or loc[0][0] not in ("field", "glob", "farr", "garr", "parr", "sarr"): raise Unsupported("rmw dst")
                    v = val(a[1])
                    if loc[0][0] == "field" and loc[0][1][0] == "this": used_this[0] = True
                    out.append(("rmw", loc[0], loc[1] or W.get(a[1]), sym, v)); S.flags = None
            elif op in ("neg", "not", "inc", "dec") and len(a) == 1:
                if a[0] in W:
                    v = reg(a[0])
                    setreg(a[0], {"neg": ("un", "-", v), "not": ("un", "~", v), "inc": ("bin", "+", v, ("imm", 1)), "dec": ("bin", "-", v, ("imm", 1))}[op], W[a[0]])
                    if op in ("inc", "dec"): S.flags = ("test0", S.regs[R32[a[0]]]); continue
                else:
                    loc = mem(a[0])
                    if loc is None or loc[0][0] not in ("field", "glob", "sarr"): raise Unsupported("rmw1 dst")
                    if loc[0][0] == "field" and loc[0][1][0] == "this": used_this[0] = True
                    if op in ("inc", "dec"): out.append(("rmw", loc[0], loc[1], "+" if op == "inc" else "-", ("imm", 1)))
                    else: raise Unsupported("neg mem")
                S.flags = None
            elif op == "test" and a and a[0] == "ah" and S.flags and S.flags[0] == "fsw" and re.fullmatch(r"0x[0-9a-f]+", a[1]):
                S.flags = ("fcc", int(a[1], 16), S.flags[1], S.flags[2])
            elif x == "fnstsw ax":
                if not S.flags or S.flags[0] != "fcmp": raise Unsupported("fnstsw flags")
                S.flags = ("fsw",) + S.flags[1:]; S.regs.pop("eax", None)
            elif op in ("fcom", "fcomp", "fcompp", "fucom", "fucomp", "fucompp") and len(a) <= 1:
                if not a or re.fullmatch(r"st\(\d\)", a[0]):
                    n = int(a[0][3]) if a else 1
                    if len(S.st) <= n or (op.endswith("pp") and n != 1): raise Unsupported("fpu underflow")
                    src = S.st[-1 - n]
                else:
                    if not S.st: raise Unsupported("fpu underflow")
                    src = fsrc(a[0])
                S.flags = ("fcmp", S.st[-1], src)
                del S.st[len(S.st) - (2 if op.endswith("pp") else 1 if op.endswith("p") else 0):]
            elif op in ("cmp", "test") and len(a) == 2:
                l = val(a[0]); r = val(a[1], W.get(a[0]))
                if l[0] == "mem" and l[2] is None: raise Unsupported("cmp size")
                if op == "test":
                    if a[0] == a[1]: S.flags = ("cmp", l, ("imm", 0))
                    else: S.flags = ("cmp", ("bin", "&", l, r), ("imm", 0))
                else: S.flags = ("cmp", l, r)
            elif op.startswith("set") and len(a) == 1 and a[0] in W and op[3:] in CC:
                f = S.flags
                if not f or f[0] not in ("cmp", "test0"): raise Unsupported("setcc flags")
                l, r = (f[1], f[2]) if f[0] == "cmp" else (f[1], ("imm", 0))
                setreg(a[0], ("cmpv", CC[op[3:]], l, r), 1)
            elif op in ("fld", "fxch", "fstp") and len(a) == 1 and (m := re.fullmatch(r"st\((\d)\)", a[0])):
                n = int(m.group(1))  # register forms; st(n) = S.st[-1 - n]
                if len(S.st) <= n: raise Unsupported("fpu underflow")
                if op == "fld": S.st.append(S.st[-1 - n])
                elif op == "fxch": S.st[-1], S.st[-1 - n] = S.st[-1 - n], S.st[-1]
                else:
                    if n == 0:  # discard st0
                        if S.st[-1][0] in ("fcall", "callretf"): raise Unsupported("discarded float call")
                        S.st.pop(); continue
                    S.st[-1 - n] = S.st[-1]; S.st.pop()
            elif op in ("fld", "fild") and len(a) == 1:
                v = val(a[0])
                if v[0] == "arg": v = ("argf", v[1], 4 if "DWORD" in a[0] else 8) if op == "fld" else ("argi", v[1])
                elif v[0] == "mem": v = ("mem", v[1], v[2], "float" if op == "fld" else "int")
                elif v[0] == "localv":
                    if op == "fild": v = v[1]  # int -> x87 through a stack temporary
                    else: v = ("fround", v[1]) if v[3] == "float" else v[1]
                else: raise Unsupported("fld")
                S.st.append(v)
            elif op in ("fldz", "fld1") and not a:
                S.st.append(("fimm", 0.0 if op == "fldz" else 1.0))
            elif op in ("fstp", "fst") and len(a) == 1:
                if not S.st:
                    c = calls[-1] if calls else None
                    if c and c.get("st") == 0 and out and out[-1] == ("call", c): c["fret"] = True; S.st.append(("callretf", c))
                    else: raise Unsupported("fpu underflow")
                store(a[0], S.st[-1], "float")
                if op == "fstp": S.st.pop()
            elif op in ("fadd", "fsub", "fmul", "fdiv", "fsubr", "fdivr") and len(a) == 1:
                if not S.st: raise Unsupported("fpu underflow")
                v = fsrc(a[0])
                sy = {"fadd": "+", "fsub": "-", "fmul": "*", "fdiv": "/", "fsubr": "-", "fdivr": "/"}[op]
                S.st[-1] = ("fbin", sy, v, S.st[-1]) if op.endswith("r") else ("fbin", sy, S.st[-1], v)
            elif op.rstrip("p") in ("fadd", "fsub", "fmul", "fdiv", "fsubr", "fdivr") and len(a) == 2 \
                    and all(re.fullmatch(r"st(\(\d\))?", x) for x in a):
                d, src = [int(x[3]) if len(x) > 2 else 0 for x in a]
                pop = op.endswith("p"); base = op.rstrip("p")
                if pop and src != 0: raise Unsupported("fpu pop form")
                if len(S.st) <= max(d, src): raise Unsupported("fpu underflow")
                sy = {"fadd": "+", "fsub": "-", "fmul": "*", "fdiv": "/", "fsubr": "-", "fdivr": "/"}[base]
                x, y = S.st[-1 - d], S.st[-1 - src]  # Intel: dest = dest op src (r: src op dest)
                S.st[-1 - d] = ("fbin", sy, y, x) if base.endswith("r") else ("fbin", sy, x, y)
                if pop: S.st.pop()
            elif op == "fchs" and S.st: S.st[-1] = ("fneg", S.st[-1])
            else:
                raise Unsupported(op)
        if stop is not None and k == stop: return S
        raise Unsupported("no ret")

    stmts = []
    if walk(i0, None, S0, stmts) is not None: raise Unsupported("falls off")
    nr = {x for x in rets if x is not None}
    if len(nr) > 1: raise Unsupported("ret sizes")
    R.__dict__.update(stmts=stmts, argsz=argsz, argzx=argzx, retn=(nr.pop() if nr else None), frame=frame, this=used_this[0], calls=calls,
                      rets=[s for s in flat(stmts) if s[0] in ("ret", "tail")])
    return R

def flat(stmts):
    for s in stmts:
        yield s
        if s[0] == "switch":
            for c in s[2]: yield from flat(c[2])
        if s[0] == "if":
            yield from flat(s[2]); yield from flat(s[3])
        if s[0] == "loop": yield from flat(s[4])


def docall(t, regs, stack, ann, ins, k, used_this, tail=False):
    known = None
    if t in CRT:
        nm, rt, types, inc = CRT[t]
        known = dict(rt=rt, cls=None, name=nm, types=types, crt=True, inc=inc)
        if tail: raise Unsupported("tail into the CRT")
        n = len(types)
        if n > len(stack): raise Unsupported("call args")
        ci = dict(target=t, tail=False, conv="cdecl", known=known, args=list(reversed(stack[len(stack) - n:])) if n else [])
        del stack[len(stack) - n:]
        ci["pending_cleanup"] = n
        return ci
    if t in HDRM:
        cls_, nm, rt, types, hdr = HDRM[t]
        known = dict(rt=rt, cls=cls_, name=nm, types=types, hdr=hdr)
    elif t in ann:
        known = ann_decl(t)
        if not known: raise Unsupported("annotated callee")
    if not (0x401000 <= t < 0x85325f): raise Unsupported("callee in the CRT")
    pops, reads = callee_info(t)
    if pops is None: raise Unsupported("callee shape")
    ci = dict(target=t, tail=tail, known=known)
    if known and bool(known["cls"]) != bool(reads): raise Unsupported("annotated callee convention")
    nst = pops // 4
    if reads:
        obj = regs.get("ecx")
        if obj is None: raise Unsupported("thiscall obj")
        if obj[0] == "this": used_this[0] = True
        ci["obj"] = obj
    if not tail:
        if pops:
            n = nst
            ci["conv"] = "this" if reads else "std"
        else:
            if k < len(ins) and (m := re.fullmatch(r"add esp,0x([0-9a-f]+)", ins[k])) and int(m.group(1), 16) // 4 <= len(stack):
                n = int(m.group(1), 16) // 4
            elif known: n = len(known["types"])
            else:
                n = cdecl_nargs(t)
                if n is None: n = len(stack)
            ci["conv"] = "this" if reads else "cdecl"
            ci["pending_cleanup"] = n
        if known and n != len(known["types"]): raise Unsupported("annotated callee arg count")
        if n > len(stack): raise Unsupported("call args")
        ci["args"] = list(reversed(stack[len(stack) - n:])) if n else []
        del stack[len(stack) - n:]
    else:
        ci["conv"] = "this" if reads else ("std" if pops else "cdecl")
        ci["args"] = None if not pops else nst  # forwarded caller args
    return ci

# ---------------------------------------------------------------- emission

FTYPE = {(1, "int"): "char", (1, "zx"): "unsigned char", (1, "sx"): "char", (2, "int"): "short", (2, "zx"): "unsigned short",
         (2, "sx"): "short", (4, "int"): "int", (4, "float"): "float", (8, "float"): "double", (4, "zx"): "int", (4, "sx"): "int",
         (8, "int"): "__int64"}
SIZE = {"char": 1, "unsigned char": 1, "signed char": 1, "bool": 1, "short": 2, "unsigned short": 2, "double": 8, "__int64": 8}

def fmt_float(v, dbl=False):
    r = repr(float(v))
    if "e" not in r and "." not in r: r += ".0"
    if "inf" in r or "nan" in r: raise Unsupported("float literal")
    return r if dbl else r + "f"

def nice_float(bits):
    f = struct.unpack("<f", struct.pack("<I", bits & 0xffffffff))[0]
    if bits == 0 or not (1e-4 <= abs(f) <= 1e6): return None
    s = f"{f:.6g}"
    return float(s) if struct.unpack("<I", struct.pack("<f", float(s)))[0] == bits and len(s.replace("-", "").replace(".", "")) <= 6 else None

PREC = {"?": 15, "*": 5, "/": 5, "%": 5, "+": 6, "-": 6, "<<": 7, ">>": 7, "<": 9, "<=": 9, ">": 9, ">=": 9, "==": 10, "!=": 10, "&": 11, "^": 12, "|": 13}

class Emit:
    def __init__(self, a, r, cls, member, mode, nargs, rowcls, fixed=None):
        self.fixed = fixed
        self.a, self.r, self.cls, self.member, self.mode, self.nargs = a, r, cls, member, mode, nargs
        self.rowcls = rowcls  # callee address -> placeholder class name of its row
        self.fields, self.globs, self.argt = {}, {}, {}
        self.more = {}  # other class -> {decl lines}
        self.ownmore = []  # decls for self.cls
        self.ext = []
        self.vars = []
        self.ptrs = {}  # p variant: (loop counter, array) -> (name, element type, array text, counter)
        self.sgroups = {}  # struct arrays: (kind, owner, index, stride) -> lowest offset seen
        self.xfields, self.xinfo = {}, {}  # element classes: {cls: {off: type}}, {cls: stride}
        if fixed:  # an override of a header-declared virtual slot: signature and inherited fields are given
            for i, t in enumerate(fixed["types"]): self.argt[i] = t
            self.fields.update(fixed["known"])
        self.prescan(r.stmts)
        for i, sz in getattr(r, "argsz", {}).items():
            if sz in (1, 2) and i not in self.argt:
                zx = i in getattr(r, "argzx", ())
                self.argt[i] = ("unsigned char" if zx else "char") if sz == 1 else ("unsigned short" if zx else "short")
    def prescan(self, v):
        """args/fields/globals that are dereferenced are pointers to the class (decided before any use)."""
        if isinstance(v, tuple) and len(v) == 6 and v[0] == "sarr":
            k = (v[1], v[2], v[4], v[5])
            self.sgroups.setdefault(k, set()).add(v[3])
        if isinstance(v, (list, tuple)):
            if isinstance(v, tuple) and len(v) == 3 and v[0] == "field" and isinstance(v[1], tuple):
                o = v[1]
                if self.fixed and (o[0] == "arg" or (o[0] == "mem" and o[1][0] == "field" and o[1][1] == ("this",) and o[1][2] in self.fixed["known"])):
                    raise Unsupported("deref of a typed arg/base field")
                if o[0] == "arg": self.argt[o[1]] = f"{self.cls}*"
                elif o[0] == "mem" and o[2] == 4 and o[1][0] == "field" and o[1][1] == ("this",): self.fields[o[1][2]] = f"{self.cls}*"
                elif o[0] == "mem" and o[2] == 4 and o[1][0] == "glob": self.globs[o[1][1]] = f"{self.cls}*"
            for x in v: self.prescan(x)
        elif isinstance(v, dict):
            self.prescan(v.get("args") if isinstance(v.get("args"), list) else None); self.prescan(v.get("obj"))
    def ptr_arg(self, i, t=None):
        t = t or f"{self.cls}*"
        if self.argt.get(i, t) != t: raise Unsupported("arg type clash")
        self.argt[i] = t
    def field(self, owner, off, t):
        if self.fixed and owner[0] == "this":
            if off in self.fixed["known"]:
                kt = self.fixed["known"][off]
                if kt != t and not (kt.endswith("*") and t == "int") and SIZE.get(kt, 4) != SIZE.get(t, 4): raise Unsupported("base field type")
                return f"field_{off:x}"
            if off < self.fixed["minoff"]: raise Unsupported("unknown base field")
        if owner[0] == "this" or (owner[0] == "arg"):
            if owner[0] == "arg": self.ptr_arg(owner[1])
            old = self.fields.get(off)
            if old and old != t: raise Unsupported("field clash")
            self.fields[off] = t
            return (f"p{owner[1]}->" if owner[0] == "arg" else "") + f"field_{off:x}"
        if owner[0] == "callret":  # a call returning a pointer to the class
            txt, _ = self.call(owner[1], f"{self.cls}*")
            old = self.fields.get(off)
            if old and old != t: raise Unsupported("field clash")
            self.fields[off] = t
            return f"{txt}->field_{off:x}"
        if owner[0] == "mem" and owner[1][0] in ("field", "glob", "parr", "farr", "garr"):  # through a pointer member/global
            base, bt = self.loc(owner[1], 4, "int", ptr=f"{self.cls}*")
            old = self.fields.get(off)
            if old and old != t: raise Unsupported("field clash")
            self.fields[off] = t
            return f"{base}->field_{off:x}"
        raise Unsupported("field owner")
    def loc(self, l, size, kind, ptr=None):
        t = ptr or (FTYPE.get((size, kind)) if size else None)
        if not ptr and size == 4 and kind == "int":  # a dword already known as a pointer stays one
            if l[0] == "field" and l[1] == ("this",) and str(self.fields.get(l[2], "")).endswith("*"): t = self.fields[l[2]]
            if l[0] == "glob" and str(self.globs.get(l[1], "")).endswith("*"): t = self.globs[l[1]]
        if t is None: raise Unsupported(f"type {size} {kind}")
        if l[0] == "field":
            return self.field(l[1], l[2], t), t
        if l[0] == "glob":
            old = self.globs.get(l[1])
            if old and old != t: raise Unsupported("glob clash")
            self.globs[l[1]] = t
            return f"g_{l[1]:x}", t
        if l[0] == "const":
            raw = match.exe_bytes(EXE, l[1], size)
            if kind == "float" and not ptr:
                v = struct.unpack("<f" if size == 4 else "<d", raw)[0]
                return fmt_float(v, size == 8), t
            self.globs[l[1]] = t
            return f"g_{l[1]:x}", t
        if l[0] == "sarr": return self.sarr(l, t)
        if l[0] == "parr":
            pv, off, iv, sc = l[1], l[2], l[3], l[4]
            if off: raise Unsupported("parr off")
            if sc != SIZE.get(t, 4): raise Unsupported("array scale")
            base, _ = self.loc(pv[1], 4, "int", ptr=t + "*")
            ix, _ = self.expr(iv)
            return f"{base}[{ix}]", t
        if l[0] in ("farr", "garr"):
            if l[0] == "farr":
                owner, off, iv, sc = l[1], l[2], l[3], l[4]
                if sc != (SIZE.get(t, 4)): raise Unsupported("array scale")
                at = t + "[1]"
                nm = self.field(owner, off, at)
            else:
                off, iv, sc = l[1], l[2], l[3]
                if sc != SIZE.get(t, 4): raise Unsupported("array scale")
                old = self.globs.get(off)
                if old and old != t + "[]": raise Unsupported("glob clash")
                self.globs[off] = t + "[]"; nm = f"g_{off:x}"
            ix, _ = self.expr(iv)
            return f"{nm}[{ix}]", t
        raise Unsupported("loc " + l[0])
    def sarr(self, l, t):
        """g_<base>[i].field_<off> / this->field_<base>[i].field_<off> / ptr[i].field_<off>: element class of size stride."""
        _, kind, owner, const, iv, S = l
        offs = self.sgroups.get((kind, owner, iv, S), {const})
        ptrown = owner is not None and owner[0] == "mem"
        base = 0 if ptrown else min(offs)
        off = const - base
        if not 0 <= off < S or (ptrown and max(offs) >= S) or max(offs) - base >= S: raise Unsupported("element offset")
        ix, _ = self.expr(iv)
        plain = len(offs) == 1 and off == 0 and S == SIZE.get(t, 4) and not t.endswith("]")
        if kind == "g":
            if plain: et = t
            else: et = f"SUnk_{base:x}"
            old = self.globs.get(base)
            if old and old != et + "[]": raise Unsupported("glob clash")
            self.globs[base] = et + "[]"; arr = f"g_{base:x}"
        elif ptrown:
            nm = {"field": lambda o: f"{self.cls}_p{o[1][2]:x}x{S:x}", "glob": lambda o: f"SUnk_p{o[1][1]:x}"}.get(owner[1][0])
            if nm is None or (owner[1][0] == "field" and owner[1][1] != ("this",)): raise Unsupported("element pointer owner")
            et = t if plain else nm(owner)
            arr, _ = self.loc(owner[1], 4, "int", ptr=et + "*")
        else:
            if owner[0] not in ("this", "arg"): raise Unsupported("element owner")
            et = t if plain else f"{self.cls}_e{base:x}x{S:x}"
            if not plain: self.xinfo[et] = S
            arr = self.field(owner, base, et + "[1]")
        pv = None
        if "p" in flags(self.mode) and iv[0] == "loopi":  # a pointer walking the array: `E* p = arr; ...; p++`
            key = (iv, kind, repr(owner), S, base)
            if key not in self.ptrs: self.ptrs[key] = ("pqsuvw"[len(self.ptrs)] if len(self.ptrs) < 6 else f"p{len(self.ptrs)}", et, arr, iv)
            pv = self.ptrs[key][0]
        if plain: return (f"*{pv}" if pv else f"{arr}[{ix}]"), t
        self.xinfo[et] = S
        f = self.xfields.setdefault(et, {})
        if f.get(off, t) != t: raise Unsupported("element field clash")
        f[off] = t
        return (f"{pv}->field_{off:x}" if pv else f"{arr}[{ix}].field_{off:x}"), t
    def bitfield(self, l, size, lo, w):
        """Name of the bitfield [lo, lo+w) in the size-byte unit at loc l (a field of this / an arg / a pointer)."""
        if l[0] == "parr" and size == 1 and (lo, w) in ((0, 7), (7, 1)) and not l[2] and l[4] == 1:
            # ObjectPool flag bytes (include/Pool.h: PoolFlags id:7, free:1)
            base, _ = self.loc(l[1][1], 4, "int", ptr="PoolFlags*")
            ix, _ = self.expr(l[3])
            self.ext.append('#include "Pool.h"')
            return f"{base}[{ix}].{'id' if lo == 0 else 'free'}"
        if l[0] != "field" or size not in (1, 2, 4): raise Unsupported("bitfield loc")
        if self.fixed and l[1][0] == "this" and l[2] < self.fixed["minoff"]: raise Unsupported("base bitfield")
        t = f"bits{size}:{lo}+{w}"
        owner, off = l[1], l[2]
        old = self.fields.get(off)
        if old and old != t:
            import lowhang
            u = lowhang.bits_union(old, t)
            if not u: raise Unsupported("field clash")
            t = u
        if owner[0] == "arg": self.ptr_arg(owner[1])
        elif owner[0] != "this": raise Unsupported("bitfield owner")
        self.fields[off] = t
        return (f"p{owner[1]}->" if owner[0] == "arg" else "") + f"field_{off:x}_b{lo}"
    def bitread(self, v):
        """(text, type) if v reads a bitfield: (mem >> lo) & mask, or mem >> lo up to the unit's top."""
        def m_(x): return x[0] == "mem" and x[1][0] in ("field", "parr") and x[2] in (1, 2, 4)
        if v[0] == "bin" and v[1] == "&" and v[3][0] == "imm" and v[2][0] == "bin" and v[2][1] == ">>u" and m_(v[2][2]) and v[2][3][0] == "imm":
            mask, lo, mv = v[3][1], v[2][3][1], v[2][2]
            w = mask.bit_length()
            if mask != (1 << w) - 1 or lo + w > 8 * mv[2]: return None
            return self.bitfield(mv[1], mv[2], lo, w), "bool" if w == 1 else "unsigned char" if w <= 8 else "unsigned int"
        if v[0] == "bin" and v[1] == ">>u" and m_(v[2]) and v[3][0] == "imm" and 0 < v[3][1] < 8 * v[2][2]:
            lo = v[3][1]; return self.bitfield(v[2][1], v[2][2], lo, 8 * v[2][2] - lo), "bool" if 8 * v[2][2] - lo == 1 else "unsigned char"
        return None
    def wrap(self, e, prec):
        txt, t, p = e
        return (f"({txt})" if p > prec else txt), t
    def ex(self, v, want=None):
        """(text, type, precedence)"""
        k = v[0]
        if k == "this": return "this", f"{self.cls}*", 0
        if k == "loopi": return "ijkmn"[v[1] - 1] if v[1] <= 5 else f"i{v[1]}", "unsigned" if "u" in flags(self.mode) else "int", 0
        if k in ("arg", "argi"):
            t = self.argt.get(v[1]) or (want if want and want not in ("bool",) else None) or "int"
            self.argt.setdefault(v[1], t)
            t = self.argt[v[1]]
            return (f"p{v[1]}" if t.endswith("*") else f"a{v[1]}"), t, 0
        if k == "argf":
            t = self.argt.setdefault(v[1], "float" if v[2] == 4 else "double")
            if t not in ("float", "double"): raise Unsupported("argf clash")
            return f"a{v[1]}", t, 0
        if k == "imm":
            n = v[1]
            if want == "float":
                return fmt_float(struct.unpack("<f", struct.pack("<I", n & 0xffffffff))[0]), "float", 0
            if want and want.endswith("*"): return ("0" if n == 0 else f"({want}){n:#x}"), want, 1
            if want == "bool": return ("true" if n else "false"), "bool", 0
            if n == -1 or (want in ("int", None) and n == 0xffffffff): return "-1", want or "int", 1
            if want in ("char", "short", "int", None) and n >= 0x80000000: n -= 1 << 32
            return (str(n) if -0x10000 < n < 0x10000 else (f"{n:#x}" if n > 0 else f"-{-n:#x}")), want or "int", 0
        if k == "fimm": return fmt_float(v[1]), "float", 0
        if k == "mem":
            txt, t = self.loc(v[1], v[2], v[3])
            return txt, t, 0
        if k == "lea":
            owner, off = v[1], v[2]
            t = self.fields.get(off) or "int"
            return "&" + self.field(owner, off, t), t + "*", 1
        if k == "bin" and "b" in flags(self.mode):
            br = self.bitread(v)
            if br: return br[0], br[1], 0
        if k == "bin" and v[1] == "*" and v[3] == ("imm", 1 << (v[2][3][1] if v[2][0] == "bin" and v[2][1] == ">>" and v[2][3][0] == "imm" else 9)):
            e = self.ex(v[2])
            if (e[0].startswith("p") and " - p" in e[0]) or e[0] == "n":  # count * sizeof(element): the STL copy idiom
                return f"{e[0] if e[0] == 'n' else '(' + e[0] + ')'} * sizeof({self.argt[v[2][2][2][1]][:-1]})", "unsigned int", PREC["*"]
        if k == "bin" and v[1] == ">>" and v[3][0] == "imm" and v[3][1] in (1, 2, 3) and v[2][0] == "bin" and v[2][1] == "-" \
                and all(x[0] in ("arg", "argi") for x in v[2][2:]) and v[2][2][1] != v[2][3][1]:
            # pointer difference: sar after sub of two pointer args (exact division by the element size)
            et = {1: "short", 2: "int", 3: "double"}[v[3][1]] + "*"
            for x in v[2][2:]:
                if self.argt.setdefault(x[1], et) != et: raise Unsupported("ptrdiff arg type")
            if getattr(self, "ptrn", None) == (v[2][2][1], v[2][3][1]): return "n", "int", 0
            return f"p{v[2][2][1]} - p{v[2][3][1]}", "int", PREC["-"]
        if k == "bin":
            op = v[1]
            uns = op.endswith("u"); op = op.rstrip("u")
            l = self.ex(v[2], want if not (want or "").endswith("*") else "int")
            if l[1].endswith("*"): l = (f"(int){l[0]}" if l[2] <= 1 else f"(int)({l[0]})", "int", 1)
            r = self.ex(v[3], "int" if op in ("<<", ">>") or l[1].endswith("*") else l[1])
            if r[1].endswith("*"): r = (f"(int){r[0]}" if r[2] <= 1 else f"(int)({r[0]})", "int", 1)
            lt, rt = self.wrap(l, PREC[op] if op not in ("<<", ">>") else 6), self.wrap(r, PREC[op] - 1)
            ltxt = lt[0]
            if uns and not l[1].startswith("unsigned"):
                ut = {"char": "unsigned char", "short": "unsigned short"}.get(l[1], "unsigned")
                ltxt = f"({ut}){ltxt}" if l[2] <= 1 else f"({ut})({l[0]})"
            return f"{ltxt} {op} {rt[0]}", l[1], PREC[op]
        if k == "un":
            e = self.ex(v[2], want)
            return f"{v[1]}{self.wrap(e, 1)[0]}", e[1], 1
        if k == "cast":
            e = self.ex(v[2])
            return e[0], "int", e[2]
        if k == "cmpv":
            op = v[1]; uns = op.endswith("u"); op = op.rstrip("u")
            fneg = op.startswith("!f"); fl = op.startswith(("f", "!f")); op = op[2:] if fneg else op[1:] if fl else op
            if fl and "y" in flags(self.mode): v = (v[0], v[1], v[3], v[2]); op = FSWAP[op]  # variant: st0 on the left
            l = self.ex(v[2]); r = self.ex(v[3], l[1])
            lt = l[0] if l[2] <= PREC[op] - 1 else f"({l[0]})"
            if uns and not l[1].startswith("unsigned"): lt = f"(unsigned){lt}" if l[2] <= 1 else f"(unsigned)({l[0]})"
            rt = r[0] if r[2] < PREC[op] else f"({r[0]})"
            if fneg: return f"!({lt} {op} {rt})", "bool", 1
            return f"{lt} {op} {rt}", "bool", PREC[op]
        if k == "fbin":
            l = self.ex(v[2]); r = self.ex(v[3])
            if "x" in flags(self.mode) and v[1] in ("+", "*") and v[2][0] == "mem" and v[3][0] == "mem": l, r = r, l
            p = PREC[v[1]]
            lt = self.wrap(l, p)[0]; rt = r[0] if r[2] < p else f"({r[0]})"
            t = "double" if "double" in (l[1], r[1]) else "float"
            return f"{lt} {v[1]} {rt}", t, p
        if k == "phi":
            a = self.ex(v[2], want); b = self.ex(v[3], want or a[1])
            return f"{self.wrapc(self.cond(v[1]))} ? {a[0]} : {b[0]}", a[1], 15
        if k == "fcall":
            es = [self.ex(x) for x in v[2]]
            self.ext.append("#include <math.h>")
            return f"{v[1]}({', '.join(e[0] for e in es)})", "double" if any(e[1] == "double" for e in es) else "float", 0
        if k == "u2f":
            e = self.ex(v[1])
            return f"({'double' if v[2] == 8 else 'float'})(unsigned){self.wrap(e, 1)[0]}", "double" if v[2] == 8 else "float", 1
        if k == "ftol":
            e = self.ex(v[1]); return f"(int){self.wrap(e, 1)[0]}", "int", 1
        if k == "fneg":
            e = self.ex(v[1]); return f"-{self.wrap(e, 1)[0]}", e[1], 1
        if k == "fround":  # a float temporary (store + reload): MSVC rounds x87 intermediates only at casts/assignments
            e = self.ex(v[1])
            if e[2] > 0 and v[1][0] in ("fbin", "fneg"): return f"(float)({e[0]})", "float", 1
            return e[0], "float", e[2]
        if k == "localv":
            return self.ex(v[1], want)
        if k in ("callret", "callretf"):
            if v[1].get("var"): return v[1]["var"], v[1].get("rt", "int"), 0
            if k == "callret" and not want: want = {1: "char", 2: "short"}.get(v[1].get("usedw"), "int")
            return self.call(v[1], want if k == "callret" else "float") + (0,)
        raise Unsupported("expr " + k)
    def expr(self, v, want=None):
        e = self.ex(v, want)
        return e[0], e[1]
    def vcall(self, ci, rt):
        import slotsig
        obj = ci["obj"]
        if obj[0] == "this": txt, ty = "this", f"{self.cls}*"; pre = ""
        else:
            txt, ty = self.expr(obj)
            pre = (txt if self.ex(obj)[2] <= 1 else f"({txt})") + "->"
        if not ty.endswith("*"): raise Unsupported("vcall object type")
        c = ty[:-1].strip()
        tab = slotsig.slots(c)
        if tab is None and self.fixed and c == self.cls: tab = slotsig.slots(self.fixed["base"]) if self.fixed.get("base") else None
        if not tab or ci["vcall"] >= len(tab) or not tab[ci["vcall"]] or tab[ci["vcall"]][0] == "~": raise Unsupported("vcall slot")
        nm, srt, types = tab[ci["vcall"]]
        if len(types) != len(ci["args"]): raise Unsupported("vcall arg count")
        args = []
        for v, t in zip(ci["args"], types):
            a, at = self.expr(v, t if not t.endswith("*") else None)
            if t.endswith("*") and not at.endswith("*"):
                if v[0] == "imm" and v[1] == 0: a = "0"
                else: raise Unsupported("vcall pointer arg")
            args.append(a)
        if rt and rt != srt and not (rt in ("int", "char", "short", "bool") and srt in ("int", "char", "short", "bool")) and not (srt.endswith("*") and rt in ("int", None)):
            if srt == "void" or rt in ("float", "double"): raise Unsupported("vcall return")
        ci["rt"] = srt
        return f"{pre}{nm}({', '.join(args)})", srt

    def call(self, ci, rt=None):
        if ci.get("vcall") is not None: return self.vcall(ci, rt)
        t = ci["target"]
        kn = ci.get("known")
        if kn:
            rt0 = kn["rt"]
            if rt and rt != rt0 and not (rt in ("int", "char", "short", "bool") and rt0 in ("int", "char", "short", "bool", "unsigned char", "unsigned short", "unsigned int")) and not rt0.endswith("*"):
                if rt0 == "void" or rt in ("float", "double") or rt0 in ("float", "double"): raise Unsupported("known callee return")
            rt = rt0
        rt = rt or "void"
        ci["rt"] = rt
        if kn and not ci["tail"]:
            args = []
            for v, ty in zip(ci["args"], kn["types"]):
                if v[0] == "junk": raise Unsupported("junk arg")
                txt, t2 = self.expr(v, ty if not ty.endswith("*") else None)
                if ty.endswith("*") and (not t2.endswith("*") or (kn.get("hdr") and t2 != ty)): txt = f"({ty}){txt}" if self.ex(v)[2] <= 1 else f"({ty})({txt})"
                args.append(txt)
            if kn.get("crt"):
                if kn["inc"]: self.ext.append(f"#include {kn['inc']}")
                return f"{kn['name']}({', '.join(args)})", rt
        if kn and ci["tail"]:
            n = len(kn["types"])
            args = [f"a{i}" if not self.argt.get(i, "int").endswith("*") else f"p{i}" for i in range(n)]
            for i, ty in enumerate(kn["types"]): self.argt.setdefault(i, ty)
        if kn:
            name = kn["name"]
            if ci["conv"] == "this":
                obj = ci["obj"]; cc = kn["cls"]
                if obj[0] == "this":
                    if cc != self.cls: raise Unsupported("known this call into another class")
                    pre = ""
                elif obj[0] == "mem" and obj[1][0] == "glob": self.globs_ptr(obj[1][1], cc); pre = f"g_{obj[1][1]:x}->"
                elif obj[0] == "imm" and section(obj[1]) in (".data", ".rdata"):
                    g = obj[1]; old = self.globs.get(g)
                    if old and old != cc: raise Unsupported("glob clash")
                    self.globs[g] = cc; pre = f"g_{g:x}."
                elif obj[0] == "mem" and obj[1][0] == "field" and obj[1][1][0] == "this" and cc != self.cls:
                    if self.fields.get(obj[1][2]) == "int" and (self.fixed or {}).get("have", {}).get(obj[1][2]) == "int":
                        pre = f"(({cc}*){self.field(obj[1][1], obj[1][2], 'int')})->"
                    else: pre = self.field(obj[1][1], obj[1][2], cc + "*") + "->"
                elif obj[0] == "arg": self.ptr_arg(obj[1], cc + "*"); pre = f"p{obj[1]}->"
                else: raise Unsupported("known thiscall object")
                if kn.get("hdr"): self.ext.append(f'#include "{kn["hdr"]}"')
                elif cc != self.cls: self.more.setdefault(cc, []).append(f"    {rt} {name}({', '.join(kn['types'])}); // 0x{t:x}")
                return f"{pre}{name}({', '.join(args)})", rt
            self.ext.append(f"{rt} {name}({', '.join(kn['types'])}); // 0x{t:x}")
            return f"{name}({', '.join(args)})", rt
        if ci["tail"]:
            n = ci["args"] if ci["args"] is not None else self.nargs
            args = [f"a{i}" if not self.argt.get(i, "int").endswith("*") else f"p{i}" for i in range(n)]
            types = [self.argt.get(i, "int") for i in range(n)]
            for i in range(n): self.argt.setdefault(i, "int")
        else:
            args, types = [], []
            for v in ci["args"]:
                if v[0] == "junk": raise Unsupported("junk arg")
                txt, ty = self.expr(v)
                args.append(txt); types.append(ty if ty != "bool" else "bool")
        params = ", ".join(types)
        name = f"Func_{t:x}"
        conv = ci["conv"]
        if conv == "this":
            obj = ci["obj"]
            cc = self.rowcls(t)
            if obj[0] == "this":
                if not self.fixed and cc.split("_")[1] != self.cls.split("_")[1]: raise Unsupported("this call into another row")
                cc = self.cls; pre = ""
            elif obj[0] == "mem" and obj[1][0] == "glob":
                self.globs_ptr(obj[1][1], cc); pre = f"g_{obj[1][1]:x}->"
            elif obj[0] == "imm" and section(obj[1]) in (".data", ".rdata"):
                g = obj[1]
                old = self.globs.get(g)
                if old and old != cc: raise Unsupported("glob clash")
                self.globs[g] = cc; pre = f"g_{g:x}."
            elif obj[0] == "mem" and obj[1][0] == "field" and obj[1][1][0] == "this":
                if cc == self.cls: raise Unsupported("self pointer field")
                if self.fields.get(obj[1][2]) == "int" and (self.fixed or {}).get("have", {}).get(obj[1][2]) == "int":
                    pre = f"(({cc}*){self.field(obj[1][1], obj[1][2], 'int')})->"
                else: f = self.field(obj[1][1], obj[1][2], cc + "*"); pre = f + "->"
            elif obj[0] == "arg":
                self.ptr_arg(obj[1], cc + "*"); pre = f"p{obj[1]}->"
            else: raise Unsupported("thiscall object " + obj[0])
            decl = f"    {rt} {name}({params}); // 0x{t:x}"
            if cc == self.cls: self.ownmore.append(decl)
            else: self.more.setdefault(cc, []).append(decl)
            return f"{pre}{name}({', '.join(args)})", rt
        cv = " __stdcall" if conv == "std" else ""
        self.ext.append(f"{rt}{cv} {name}({params}); // 0x{t:x}")
        return f"{name}({', '.join(args)})", rt
    def globs_ptr(self, g, cc):
        old = self.globs.get(g)
        if old and old != cc + "*": raise Unsupported("glob clash")
        self.globs[g] = cc + "*"

    def build(self):
        mode = basemode(self.mode)
        self.rmode, self.rt = mode, None
        self.decide_rt()
        seen = set()
        def scan(x):  # pointer differences type their args before any other use names them
            if isinstance(x, dict): x = tuple(x.values())
            if not isinstance(x, (tuple, list)) or id(x) in seen: return
            seen.add(id(x))
            if len(x) == 4 and x[0] == "bin" and x[1] == ">>" and isinstance(x[3], tuple) and x[3][0] == "imm" and x[3][1] in (1, 2, 3) \
                    and isinstance(x[2], tuple) and x[2][0] == "bin" and x[2][1] == "-" and all(isinstance(y, tuple) and y[0] in ("arg", "argi") for y in x[2][2:]):
                for y in x[2][2:]: self.argt.setdefault(y[1], {1: "short", 2: "int", 3: "double"}[x[3][1]] + "*")
                pd.append((x[2][2][1], x[2][3][1]))
            for y in x: scan(y)
        pd = []
        scan(self.r.stmts)
        for st in flat(self.r.stmts):  # fields a header member is called on get that class's pointer type first
            if st[0] == "call" and st[1].get("conv") == "this" and st[1].get("target") and (st[1].get("obj") or ("",))[0] == "mem":
                o, t = st[1]["obj"][1], st[1]["target"]
                kn = st[1].get("known")
                try: cc = HDRM[t][0] if t in HDRM else (kn["cls"] if kn else self.rowcls(t))
                except Unsupported: continue
                if cc and cc != self.cls and o[0] == "field" and o[1] == ("this",) and o[2] not in (self.fixed or {}).get("known", {}):
                    hv = (self.fixed or {}).get("have", {}).get(o[2])
                    self.fields.setdefault(o[2], "int" if hv == "int" else cc + "*")  # an int member the file has: cast at the call
        self.ptrn = pd[0] if len(set(pd)) == 1 else None  # one pointer difference: a local count `n`, as in the STL copy
        lines = self.block(self.r.stmts, 1, top=True)
        if self.ptrn: lines.insert(0, f"    int n = p{self.ptrn[0]} - p{self.ptrn[1]};")
        params = []
        for i in range(self.nargs):
            t = self.argt.get(i, "int")
            params.append(f"{t} {'p' if t.endswith('*') else 'a'}{i}")
        return self.rt, ", ".join(params), lines

    def decide_rt(self):
        if self.fixed: self.rt = self.fixed["rt"]; return
        mode = self.rmode
        rets = self.r.rets
        if mode == "void": self.rt = "void"; return
        if mode == "st":
            if any(s[0] == "ret" and s[3] is None for s in rets): raise Unsupported("ret without st")
            dbl = any(s[0] == "ret" and s[3][0] == "mem" and s[3][2] == 8 for s in rets)
            self.rt = "double" if dbl else "float"; return
        if mode == "bool":
            if any(s[0] == "ret" and (s[1] is None or s[2] != 1) for s in rets): raise Unsupported("bool ret")
            self.rt = "bool"; return
        if any(s[0] == "ret" and s[1] is None for s in rets): raise Unsupported("ret without eax")
        r0 = next((s for s in rets if s[0] == "ret"), None)
        if r0 is None: self.rt = "int"; return
        w = r0[2]
        v = r0[1]
        if "b" in flags(self.mode) and v[0] == "bin":
            try:
                br = self.bitread(v)
                if br and br[1] == "bool": self.rt = "bool"; return
            except Unsupported: pass
        if v[0] == "this": self.rt = f"{self.cls}*"; return
        if v[0] == "arg" and self.argt.get(v[1], "int").endswith("*"): self.rt = self.argt[v[1]]; return
        self.rt = {1: "char", 2: "short", 4: "int"}.get(w, "int")

    def cond(self, c):
        if c[0] == "not":
            x = c[1]
            if x[0] == "or": return " && ".join(self.wrapc(self.cond(("not", y))) for y in x[1])
            if x[0] == "and": return " || ".join(self.wrapc(self.cond(("not", y))) for y in x[1])
            if x[0] == "not": return self.cond(x[1])
            return self.cond(("cmpv", NEG[x[1]], x[2], x[3]))
        if c[0] == "or": return " || ".join(self.wrapc(self.cond(y)) for y in c[1])
        op = c[1]
        if c[3] == ("imm", 0) and op in ("!=", "=="):
            e = self.ex(c[2])
            if e[1] in ("float", "double"): raise Unsupported("float cond")
            t = e[0] if e[2] <= 1 else f"({e[0]})"
            return t if op == "!=" else f"!{t}"
        return self.ex(c)[0]

    def after_use(self, s):
        """the loop counter is read by a statement after this loop (or outside it)."""
        L = s[1]
        def walk(stmts):
            for x in stmts:
                if x is s: continue
                if x[0] == "loop":
                    if repr(L) in repr((x[3],)) or walk(x[4]): return True
                elif x[0] == "if":
                    if repr(L) in repr(x[1]) or walk(x[2]) or walk(x[3]): return True
                elif repr(L) in repr(x): return True
            return False
        return walk(self.r.stmts)
    def loopcond(self, L, cond):
        """The for-condition in terms of the incremented counter (the back edge tests the next iteration)."""
        if cond is None: return ""
        op = cond[1]
        if repr(L) not in repr(cond): return self.cond(cond)
        tl, cl = lin(cond[2]); tr, cr = lin(cond[3])
        terms = {k: (x, c) for k, (x, c) in tl.items()}
        for k, (x, c) in tr.items(): terms[k] = (x, terms.get(k, (x, 0))[1] - c)
        terms = {k: xc for k, xc in terms.items() if xc[1]}
        const = cl - cr
        a = terms.pop(repr(L), (L, 0))[1]
        if not a or op.endswith("u") and False: raise Unsupported("loop condition shape")
        const -= a  # in terms of i + 1
        if op.endswith("u"): raise Unsupported("unsigned loop condition")
        if a < 0:
            a, const = -a, -const; terms = {k: (x, -c) for k, (x, c) in terms.items()}
            op = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}[op]
        if a != 1 or any(abs(c) != 1 for x, c in terms.values()): raise Unsupported("loop condition scale")
        # i + R + const op 0  ->  i op -(R + const)
        parts = []
        for x, c in terms.values():
            if repr(x).count("loopi"): raise Unsupported("loop condition atom")
            t = self.ex(x)
            parts.append(("-" if c > 0 else "+", t[0] if t[2] <= 6 else f"({t[0]})"))
        if not parts:
            b = -const
            if op == "!=" and b > 0: op = "<"
            return f"{self.ex(L)[0]} {op} {b}"
        txt = ""
        for sg, t in parts:
            txt = (t if sg == "+" else f"-{t}") if not txt else f"{txt} {sg} {t}"
        if txt.startswith("-"): raise Unsupported("loop bound sign")
        if const: txt += f" - {const}" if const > 0 else f" + {-const}"
        if op == "!=": op = "<"
        return f"{self.ex(L)[0]} {op} {txt}"

    def wrapc(self, t):
        return f"({t})" if (" && " in t or " || " in t) else t

    def block(self, stmts, ind, top=False):
        pad = "    " * ind
        out = []
        if "i" in flags(self.mode): stmts = invert(stmts)
        stmts = tidy(stmts, basemode(self.mode) == "void")
        pending = [None]
        def flush():
            if pending[0] is not None:
                ci = pending[0]; pending[0] = None
                if ci.get("used") and "t" in flags(self.mode):  # result kept in a local for a later use
                    t = {1: "char", 2: "short"}.get(ci.get("usedw"), "int")
                    txt, rt = self.call(ci, t)
                    if rt == "void": raise Unsupported("void result used")
                    ci["var"] = f"r{len(self.vars)}"; self.vars.append(ci["var"])
                    out.append(f"{pad}{rt} {ci['var']} = {txt};"); return
                if ci.get("used"): raise Unsupported("call result used later")
                txt, _ = self.call(ci, "float" if ci.get("fret") else None)
                out.append(pad + txt + ";")
        for n, s in enumerate(stmts):
            if s[0] in ("basector", "vtstore"): continue
            if s[0] == "break": flush(); out.append(f"{pad}break;"); continue
            if s[0] == "switch":
                us = [u for u in repr_uses(("x", s[1])) if not u.get("var")]
                if us and not (pending[0] is not None and all(u is pending[0] for u in us)): raise Unsupported("call result used later")
                if pending[0] is not None and pending[0] in us: pending[0]["used"] = 0; pending[0] = None
                else: flush()
                x = s[1]; sh = 0
                sg = lambda n: n - (1 << 32) if n >= 0x80000000 else n
                if x[0] == "bin" and x[1] in ("+", "-") and x[3][0] == "imm": sh = -sg(x[3][1]) if x[1] == "+" else sg(x[3][1]); x = x[2]
                elif x[0] == "lea": sh = -sg(x[2] & 0xffffffff); x = x[1]
                xt = self.ex(x)[0]
                out.append(f"{pad}switch ({xt}) {{")
                for vals, isdef, b, falls in s[2]:
                    for v in vals: out.append(f"{pad}case {v + sh}:")
                    if isdef: out.append(f"{pad}default:")
                    out += self.block(b, ind + 1)
                    if falls: out.append(f"{pad}    break;")
                out.append(f"{pad}}}"); continue
            if s[0] == "loop":
                flush()
                _, L, c0, cond, body, prim = s
                iv = self.ex(L)[0]
                ct = self.loopcond(L, cond)
                rest = [x for x in self.r.stmts if x is not s]
                hoist = repr(L) in repr(rest) or self.after_use(s)
                ty = "unsigned" if "u" in flags(self.mode) else "int"
                bl = self.block(body, ind + 1)
                ps = [x for x in self.ptrs.values() if x[3] == L]
                if c0 and ps: raise Unsupported("pointer loop from a nonzero counter")
                for nm, et, arr, _ in ps: out.append(f"{pad}{et}* {nm} = {arr};")
                if hoist: out.append(f"{pad}{ty} {iv};")
                inc = ", ".join([f"{iv}++"] + [f"{nm}++" for nm, *_ in ps])
                out.append(f"{pad}for ({'' if hoist else ty + ' '}{iv} = {c0}; {ct}; {inc}) {{")
                out += bl
                out.append(f"{pad}}}"); continue
            if s[0] == "ret" and self.fixed and self.fixed.get("ctor"):
                if not (top and n == len(stmts) - 1): raise Unsupported("ctor early return")
                flush(); continue
            if s[0] == "call":
                flush(); pending[0] = s[1]; continue
            if s[0] == "ret":  # only the returned register is a use (eax of a void function is not)
                rv = None if self.rt == "void" or (self.fixed and self.fixed.get("ctor")) else s[3] if self.rt in ("float", "double") else s[1]
                uses = [u for u in repr_uses(("ret", rv)) if not u.get("var")]
            else: uses = [u for u in repr_uses(s) if not u.get("var")]
            if uses and not (pending[0] is not None and all(u is pending[0] for u in uses)): raise Unsupported("call result used later")
            if pending[0] is not None and pending[0] in uses: pending[0]["used"] = 0; pending[0] = None
            else: flush()
            if s[0] == "store":
                _, l, sz, v, kind = s
                if kind == "float":
                    lhs, lt = self.loc(l, sz, "float")
                    rhs, _ = self.expr(v, lt)
                elif v[0] == "imm" and sz == 4 and l[0] == "field" and self.fields.get(l[2]) is None and "f" in flags(self.mode) and nice_float(v[1]) is not None:
                    lhs, lt = self.loc(l, sz, "float")
                    rhs = fmt_float(nice_float(v[1]))
                else:
                    if v[0] == "callret" and v[1].get("usedw", 4) < (sz or 4): raise Unsupported("width")
                    lhs, lt = self.loc(l, sz, "int")
                    rhs, _ = self.expr(v, lt)
                out.append(f"{pad}{lhs} = {rhs};")
            elif s[0] == "rmw" and s[3] == "^" and bitstore(s):
                l, sz, lo, w, X = bitstore(s)
                if "b" not in flags(self.mode): raise Unsupported("bitfield store needs the b variant")
                lhs = self.bitfield(l, sz, lo, w)
                rhs, _ = self.expr(X, "unsigned char" if sz == 1 else "unsigned int")
                out.append(f"{pad}{lhs} = {rhs};")
            elif s[0] == "rmw":
                _, l, sz, op, v = s
                op = op.rstrip("u")
                t = {1: "unsigned char", 2: "unsigned short", 4: "unsigned int"}.get(sz) if op in ("&", "|", "^", ">>") else None
                lhs, lt = self.loc(l, sz, "int", ptr=t)
                rhs, _ = self.expr(v, lt)
                if v[0] == "imm" and op in ("+", "-") and v[1] == 1: out.append(f"{pad}{lhs}{op}{op};")
                else: out.append(f"{pad}{lhs} {op}= {rhs};")
            elif s[0] == "if":
                c, th, el = s[1], s[2], s[3]
                if not th and el: c, th, el = (c[1] if c[0] == "not" else ("not", c)), el, []
                ct = self.cond(c)
                tl = self.block(th, ind + 1)
                out.append(f"{pad}if ({ct}) {{"); out += tl
                if el:
                    out.append(f"{pad}}} else {{"); out += self.block(el, ind + 1)
                out.append(f"{pad}}}")
            elif s[0] == "ret":
                last = top and n == len(stmts) - 1
                rt = self.rt
                if rt == "void":
                    if not last: out.append(f"{pad}return;")
                    continue
                if rt in ("float", "double"): v = s[3]
                else: v = s[1]
                if v[0] == "callret": txt, _ = self.call(v[1], rt)
                elif v[0] == "callretf": txt, _ = self.call(v[1], rt)
                elif v[0] == "imm":
                    txt, _ = self.expr(v, rt)
                else:
                    txt, t = self.expr(v, {"char": "char", "short": "short"}.get(rt))
                    if rt in ("char", "short") and v[0] == "mem" and SIZE.get(t, 4) != SIZE[rt]: raise Unsupported("ret width")
                    if rt in ("float", "double") and t not in ("float", "double", "int", "short", "char", "unsigned char", "unsigned short"): raise Unsupported("st type")
                out.append(f"{pad}return {txt};")
            elif s[0] == "tail":
                last = top and n == len(stmts) - 1
                rt = self.rt
                if rt == "void":
                    txt, _ = self.call(s[1], "void"); out.append(f"{pad}{txt};")
                    if not last: out.append(f"{pad}return;")
                else:
                    txt, _ = self.call(s[1], rt); out.append(f"{pad}return {txt};")
        flush()
        return out

def unshift(x):
    if x[0] == "bin" and x[1] == "<<" and x[3][0] == "imm": y, n = unshift(x[2]); return y, n + x[3][1]
    if x[0] == "bin" and x[1] == "+" and x[2] == x[3]: y, n = unshift(x[2]); return y, n + 1
    return x, 0

def bitstore(s):
    """rmw `x ^= ((v ^ x) & M)` = bitfield store of v into the bits of M: (loc, size, lo, width, value)."""
    _, l, sz, op, v = s
    if not (v[0] == "bin" and v[1] == "&" and v[3][0] == "imm" and v[2][0] == "bin" and v[2][1] == "^"): return None
    a, b = v[2][2], v[2][3]
    same = lambda x: x[0] == "mem" and x[1] == l
    if same(a): X = b
    elif same(b): X = a
    else: return None
    M = v[3][1] & ((1 << (8 * (sz or 4))) - 1)
    if not M: return None
    lo = (M & -M).bit_length() - 1; w = bin(M).count("1")
    if M != ((1 << w) - 1) << lo: return None
    X0, sh = unshift(X)
    if sh != lo: return None
    return l, sz, lo, w, X0

def basemode(m):
    """'eaxb' -> 'eax': the return kind of a variant name (suffix letters are flags)."""
    return next(b for b in ("void", "bool", "eax", "st") if m.startswith(b))

def flags(m):
    return m[len(basemode(m)):]

def invert(stmts):
    """Variant source order: an if whose both branches return is written with the other branch first."""
    out = []
    for s in stmts:
        if s[0] == "if" and ends_ret(s[2]) and ends_ret(s[3]):
            c = s[1][1] if s[1][0] == "not" else ("not", s[1])
            out.append(("if", c, s[3], s[2]))
        else: out.append(s)
    return out

def ends_ret(b):
    return bool(b) and b[-1][0] in ("ret", "tail")

def tidy(stmts, void=False):
    """Source shape of nested ifs: a ret shared by both branches moves after the if; when the then-branch
    returns, the else-branch follows the if without `else`."""
    out = list(stmts)
    if out and out[-1][0] == "if":
        _, c, th, el = out[-1]
        if th and el and th[-1][0] == "ret" and el[-1][0] == "ret" and (th[-1] == el[-1] or void):
            n = 1  # the common tail (statements + ret) of both branches moves after the if
            while n < min(len(th), len(el)) and th[-1 - n] == el[-1 - n] and th[-1 - n][0] in ("store", "call"): n += 1
            out[-1] = ("if", c, th[:-n], el[:-n]); out += th[-n:]
            return tidy(out, void)
    res = []
    for s in out:
        if s[0] == "if" and not s[2] and not s[3]: continue
        if s[0] == "if" and s[3] and ends_ret(s[2]):
            res.append(("if", s[1], s[2], [])); res += tidy(s[3], void); continue
        if s[0] == "if" and s[2] and not s[3] and False: pass
        res.append(s)
    return res

def repr_uses(s):
    """callinfo dicts used by a statement's values (an if: its condition only)."""
    out = []
    if s[0] == "if": s = (s[0], s[1])
    def walk(v):
        if isinstance(v, tuple):
            if v and v[0] in ("callret", "callretf"): out.append(v[1]); return
            for x in v: walk(x)
    walk(s[1:])
    return out

def variants(r):
    rets = [s for s in r.rets if s[0] == "ret"]
    tails = [s for s in r.rets if s[0] == "tail"]
    out = []
    if tails and not rets: out = ["void", "eax", "st"]
    else:
        if rets and all(s[3] is not None for s in rets): out.append("st")
        if rets and all(s[1] is not None for s in rets):
            if all(s[2] == 1 for s in rets) and any(s[1][0] in ("imm", "cmpv") for s in rets): out.append("bool")
            used = set()
            def walkv(v):
                if isinstance(v, tuple):
                    used.add(id(v))
                    for x in v: walkv(x)
                elif isinstance(v, list):
                    for x in v: walkv(x)
            for s in flat(r.stmts):
                if s[0] != "ret": walkv(s[1:] if s[0] != "if" else s[1])
            stored = any(id(x[1]) in used for x in rets if x[1] is not None and x[1][0] not in ("imm", "cmpv", "callret"))
            out += ["void", "eax"] if stored else ["eax", "void"]
        else: out.append("void")
    res = []
    def two_mem(v):
        if isinstance(v, tuple):
            if v and v[0] == "fbin" and v[1] in ("+", "*") and v[2][0] == "mem" and v[3][0] == "mem": return True
            return any(two_mem(x) for x in v)
        return False
    swap = two_mem(tuple(r.stmts))
    def has_bits(v):
        if isinstance(v, tuple):
            if v and v[0] == "rmw" and v[3] == "^" and bitstore(v): return True
            if v and v[0] == "bin" and v[1] in ("&", ">>u") and len(v) == 4 and isinstance(v[2], tuple) and v[2] and (v[2][0] == "mem" or (v[2][0] == "bin" and v[2][1] == ">>u")): return True
            return any(has_bits(x) for x in v)
        if isinstance(v, list): return any(has_bits(x) for x in v)
        return False
    bits = has_bits(r.stmts)
    fl = any(s[0] == "store" and s[3][0] == "imm" and s[2] == 4 and nice_float(s[3][1]) is not None for s in flat(r.stmts))
    inv = any(s[0] == "if" and ends_ret(s[2]) and ends_ret(s[3]) for s in r.stmts)
    tmp = any(c.get("used") for c in r.calls)
    uloop = any(s[0] == "loop" and s[3] is not None for s in flat(r.stmts))
    fcmp = re.search(r"'!?f[<>=!]", repr(r.stmts)) is not None
    for m in out:
        if fl: res.append(m + "f")
        if bits: res.append(m + "b")
        res.append(m)
        if swap: res.append(m + "x")
        if inv: res.append(m + "i"); bits and res.append(m + "bi")
        if tmp: res.append(m + "t")
        if fcmp: res.append(m + "y")
        if uloop: res.append(m + "u")
        if any(s[0] == "loop" for s in flat(r.stmts)): res += [m + "p"] + ([m + "pu"] if uloop else [])
    return res

def lift(a, ins, ann, ctor=None):
    r = run(ins, ann, ctor=ctor)
    if ctor:
        st = [x[0] for x in flat(r.stmts)]
        if st.count("basector") != 1 or st.count("vtstore") != 1 or st[0] != "basector": raise Unsupported("ctor shape")
        if any(x[0] == "ret" and x[1] != ("this",) for x in r.rets) or any(x[0] == "tail" for x in r.rets): raise Unsupported("ctor ret")
    used = set()
    def scan(v):
        if isinstance(v, tuple):
            if v and v[0] in ("arg", "argf", "argi") and isinstance(v[1], int): used.add(v[1])
            for x in v: scan(x)
        elif isinstance(v, list):
            for x in v: scan(x)
        elif isinstance(v, dict):
            if isinstance(v.get("args"), list): scan(tuple(v["args"]))
            scan(v.get("obj"))
    for s in flat(r.stmts): scan(s[1:] if s[0] != "if" else s[1])
    tails = [s[1] for s in r.rets if s[0] == "tail"]
    member = r.this or (r.retn or 0) > 0
    if tails:
        t = tails[0]
        if isinstance(t["args"], int): nargs_opts = [t["args"]]
        elif r.retn is not None: nargs_opts = [r.retn // 4] if member else [max(used) + 1 if used else 0]
        else: nargs_opts = [0] if not r.frame else [1, 2, 3]
        if t["conv"] == "this" and t["obj"][0] == "this": member = True
        if r.retn and nargs_opts != [r.retn // 4]: raise Unsupported("tail arg count")
    else:
        if member: nargs_opts = [(r.retn or 0) // 4]
        else: nargs_opts = [max(used) + 1 if used else 0]
        if member and used and max(used) >= nargs_opts[0]: raise Unsupported("arg beyond ret n")
    out = []
    for n in nargs_opts:
        for mode in variants(r):
            out.append((mode, member, n))
    return r, out
