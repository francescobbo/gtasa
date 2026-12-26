#!/usr/bin/env python3
"""Order-free "shape" difference of one function against the original: the stage-1 score for big functions.

Usage: shape.py <addr> [FILE ...] [--vs]        per file: instructions missing / extra after canonicalisation
                                                (first FILE = base; default: the unit). --vs: what each variant
                                                adds/removes against the first file
       shape.py <addr> --where [--src FILE]     the local places (mnemonic alignment) where the shape differs,
                                                with the original's addresses, for the net differences only
       shape.py <addr> --dump LO HI [--src FILE]   our disassembly for original addresses LO..HI (absolute)
       --end ADDR sets the exclusive original end in any mode, as in score.py.

Canonicalisation removes what later compiler stages decide: registers, stack-slot offsets (incl. indexed
`[ebp+r*s-N]`), x87 stack positions, memory folds (`fop [m]` = `fld [m]; fop`), reversed ops (fsubr = fsub),
fxch and st(i) shuffles, unconditional jumps, branch direction, padding, the frame size. Instructions that carry a
relocation compare their operands as addresses: ours via match.extract's masked bytes (those bytes are copied from
the original by position and are garbage once code shifted), the original's via its .reloc table. It keeps
field displacements, immediates, calls and op kinds. Driving this to ~0 before tuning slots/registers is the method
in docs/matching-patterns.md ("Big functions: fix shape before allocation").
"""
import collections, concurrent.futures, difflib, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match as M  # noqa: E402
import stackmap as SM  # noqa: E402

EXE = os.path.expanduser(os.environ.get("GTA_EXE", "~/Projects/gta-sa/gta-sa.exe"))
REG = r"\b(e[a-d]x|e[sd]i|ebx|[a-d][lh]|[a-d]x|[sd]i)\b"
FOLD = {"fsubr": "fsub", "fdivr": "fdiv", "fcomp": "fcom", "fcompp": "fcom", "fucomp": "fcom", "fucompp": "fcom",
        "fucom": "fcom", "fsubrp": "fsub", "fdivrp": "fdiv"}


def canon(ins, rel=None):
    """The canonical tokens of one instruction (0, 1 or 2)."""
    if rel is None:
        rel = bool(re.search(r"0x[0-9a-f]{5,}", ins))
    if rel:
        ins = re.sub(r"0x[0-9a-f]{3,}", "0xaaaaaa", ins)
    s = ins.strip()
    if s == "mov    edi,edi" or re.fullmatch(r"lea\s+(\w+),\[\1\+0x0\]", s):
        return []  # padding
    m = s.split(None, 1)
    op, args = m[0], (m[1] if len(m) > 1 else "")
    if op == "sub" and args.startswith("esp,0x") and int(args[6:], 16) >= 0x100:
        return ["sub esp,FRAME"]
    if op in ("jmp", "fxch", "nop", "int3"):
        return []
    if op.startswith("j"):
        return ["jcc"]
    if op == "push" and re.fullmatch(r"0x[0-9a-f]{3,}", args.strip()):
        return ["push A"]
    if op == "call":
        return ["call " + ("R" if re.search(REG, args) else "T")]
    args = re.sub(r"\[ebp(\+e\w\w\*\d)?-0x[0-9a-f]+\]", "[S]", args)
    args = re.sub(r"ds:0x[0-9a-f]+", "G", args)
    args = re.sub(r"\b0x[0-9a-f]{5,}\b", "A", args)
    args = re.sub(r"\[esp(\+0x[0-9a-f]+)?\]", "[P]", args)
    args = re.sub(REG, "R", args).replace("*4-A]", "*4+A]")  # jump-table bytes decoded as code
    if op.startswith("f"):
        base = FOLD.get(re.sub(r"p$", "", op), re.sub(r"p$", "", op))
        if base in ("fst", "fld") and args.startswith("st("):
            return []
        mem = [a for a in args.split(",") if "PTR" in a]
        if base in ("fadd", "fsub", "fmul", "fdiv", "fcom"):
            return (["fld " + mem[0].strip()] if mem else []) + [base]
        return [base + " " + args]
    return [op + " " + args]


def load(addr, path, exe, original=None):
    """(original, ours) as lists of (offset, text, relocated?) up to the original's int3 padding, or an error."""
    _, target, prefix = SM.find(addr)
    parsed, _ = M.compile_unit(path, M.DEFAULT_FLAGS)
    got = M.extract(addr, parsed, target, prefix, exe) if parsed else "compile error"
    if isinstance(got, str):
        return got
    masked = got[2]

    def lst(raw, rel):
        d = SM.disasm(bytes(raw))
        out = []
        for k, (off, i) in enumerate(d):
            if i.startswith("int3"):
                break
            end = d[k + 1][0] if k + 1 < len(d) else off + 16
            out.append((off, i, any(off <= b < end for b in rel)))
        return out
    if original is None:
        original = SM.orig_bytes(addr, exe=exe)
    # the original's relocated bytes from its .reloc table, not guessed from the operand's size (an immediate
    # like 0x20000 is no address)
    orel = {r - addr + j for r in M.base_relocs(exe) if 0 <= r - addr < len(original) for j in range(4)}
    return lst(original, orel), lst(got[0], masked)


def multiset(l):
    c = collections.Counter()
    for _, i, rel in l:
        c.update(canon(i, rel))
    return c


def diff(addr, path, exe, original=None):
    r = load(addr, path, exe, original)
    if isinstance(r, str):
        return path, r
    co, cu = multiset(r[0]), multiset(r[1])
    return path, (co - cu, cu - co)


def where(addr, path, exe, original=None):
    o, u = load(addr, path, exe, original)
    sm = difflib.SequenceMatcher(None, [i.split()[0] for _, i, _ in o], [i.split()[0] for _, i, _ in u], autojunk=False)
    rows, tm, te = [], collections.Counter(), collections.Counter()
    tok = lambda xs: collections.Counter(t for _, i, r in xs for t in canon(i, r))
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        pairs = zip(o[i1:i2], u[j1:j2]) if op == "equal" else [(o[i1:i2], u[j1:j2])]
        for a, b in pairs:
            a, b = (a, b) if op != "equal" else ([a], [b])
            ca, cb = tok(a), tok(b)
            if ca != cb:
                at = addr + (a[0][0] if a else (o[i1 - 1][0] if i1 else 0))
                rows.append((at, a, b))
                tm += ca - cb
                te += cb - ca
    gm, ge = tm - te, te - tm
    print(f"net shape: {sum(gm.values())} missing, {sum(ge.values())} extra")
    for at, a, b in rows:
        if any(gm[t] for _, i, r in a for t in canon(i, r)) or any(ge[t] for _, i, r in b for t in canon(i, r)):
            print(f"--- {at:#x}")
            for k in range(max(len(a), len(b))):
                print(f"    {a[k][1] if k < len(a) else '':40s} | {b[k][1] if k < len(b) else ''}")


def main():
    a = sys.argv[1:]
    if not a or a[0] in ("-h", "--help"):
        sys.exit(__doc__)
    addr = int(a.pop(0), 16)
    exe = open(EXE, "rb").read()
    original = SM.orig_bytes(addr, a, exe=exe)
    if "--end" in a:
        i = a.index("--end")
        del a[i:i + 2]
    src = a[a.index("--src") + 1] if "--src" in a else SM.find(addr)[0]
    if "--where" in a:
        return where(addr, src, exe, original)
    if "--dump" in a:
        k = a.index("--dump")
        lo, hi = int(a[k + 1], 16), int(a[k + 2], 16)
        r = load(addr, src, exe, original)
        for off, i, _ in (r[1] if not isinstance(r, str) else []):
            if lo <= addr + off < hi:
                print(f"{addr + off:#x}  {i}")
        return
    vs = "--vs" in a
    files = [x for x in a if x != "--vs"] or [src]
    with concurrent.futures.ThreadPoolExecutor(8) as ex:
        res = list(ex.map(lambda p: diff(addr, p, exe, original), files))
    base = res[0][1]
    for path, r in res:
        if isinstance(r, str):
            print("ERR", path, r[:200])
            continue
        miss, extra = r
        print(f"{sum(miss.values()):4d} missing {sum(extra.values()):4d} extra  {os.path.relpath(path)}")
        if vs and path != res[0][0] and not isinstance(base, str):
            for name, cur, old in (("missing", miss, base[0]), ("extra", extra, base[1])):
                if cur - old:
                    print(f"   +{name}:", dict(cur - old))
                if old - cur:
                    print(f"   -{name}:", dict(old - cur))
        elif path == res[0][0]:
            print("   missing:", dict(miss.most_common()))
            print("   extra:  ", dict(extra.most_common()))


if __name__ == "__main__":
    main()
