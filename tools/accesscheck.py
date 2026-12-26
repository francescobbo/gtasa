#!/usr/bin/env python3
"""Memory-access footprint of our non-matching functions against the original's (order-free, register-free).

Usage: accesscheck.py [--file SRC]... [--addr 0x...]... [--out FILE] [--raw] [--jobs N] [--baseline FILE]
       (default out: build/parallel/accesscheck.txt; MATCHes are skipped; exit 1 on any row not in the baseline)
Baseline (tools/accesscheck-baseline.txt): lines `0xADDR KIND  # why this row is harmless`, one per function and
class. A reviewed row needs the original's instruction and the reason; a real difference is fixed in the source.

A behavioural function can differ from the original in instruction order, registers and stack slots, but
it must still touch the same fields. Per function, both sides are reduced to sets that the allocator does
not decide, and the sets are compared:
  FAR      ours addresses a field displacement far beyond every displacement of the original
           (typed-pointer arithmetic `(CBike*)p + 0x384`, an index scaled by the wrong size)
  WRITE    ours stores to a byte of `this` or of a pointer argument that the original never stores to
           (`if (m = 0)`, a wrong field, a store through the wrong object)
  NOWRITE  the original stores to such a byte and ours does not (an initializer or state update that
           the draft lost, a narrower store that leaves the other bytes stale)
           WRITE / NOWRITE / FIELD follow `this` (ecx at entry) and `[ebp+8+4N]` through copies, lea/add
           and frame slots in one forward pass, and compare byte by byte. Rows marked `[calls: ...]`
           have a callee that one side inlines (tools/calldiff.py): the accesses moved, review last
  STRIDE   the element sizes differ: the `imul r, K` constants and `add r, K` / `[r+r*K]` steps of one
           side are absent from the other (records walked at stride 1 instead of 0x14)
  FIELD    ours reads a byte of `this` / a pointer argument that the original never names
  SIGNFIELD  one field (displacement and width) is loaded with movsx by the original and with movzx by
           ours, or the reverse: the field's type has the wrong signedness (a negative index or count
           then reads other memory)
  SIGN     the original only has the signed form of an operation (movsx / sar / idiv / jl..jg) and ours
           only the unsigned one, or the reverse (a Ghidra `uint` / `byte` where the original had `int` / `char`)
Only `[reg+disp]` operands count (base not ebp/esp, no relocation in the instruction): fields of objects.
Globals (relocated operands) are not compared. Jump tables and a following function are cut off.
This is triage, not proof: each row needs the original's instruction (the address is printed).
"""
import bisect, collections, concurrent.futures, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "exe"))
sys.path.insert(0, HERE)
import abicheck, match, vtcheck  # noqa: E402

ROOT = match.ROOT
MEM = re.compile(r"\[([^\]]+)\]")
READ_ONLY = {"cmp", "test", "push", "call", "jmp", "fld", "fild", "fadd", "fsub", "fsubr", "fmul", "fdiv", "fdivr",
             "fcom", "fcomp", "fucom", "fucomp", "fiadd", "fisub", "fisubr", "fimul", "fidiv", "fidivr", "ficom",
             "ficomp", "fldcw", "bt", "div", "idiv", "mul", "imul", "comiss", "ucomiss"}
SIGNED = {"movsx": "ext", "sar": "shift", "idiv": "div", "jl": "jcc", "jge": "jcc", "jle": "jcc", "jg": "jcc"}
UNSIGNED = {"movzx": "ext", "shr": "shift", "div": "div", "jb": "jcc", "jae": "jcc", "jbe": "jcc", "ja": "jcc"}


def num(s):
    return int(s, 16) if s.startswith("0x") else int(s)


def mem_operand(ops):
    """(position, base, has index, scale, disp) of the memory operand, or None. Position 0 = destination."""
    m = MEM.search(ops)
    if not m:
        return None
    pos = ops[:m.start()].count(",")
    base, idx, scale, disp = None, False, 1, 0
    for sign, term in re.findall(r"([+-]?)([^+-]+)", m.group(1)):
        if "*" in term:
            idx, scale = True, int(term.split("*")[1])
        elif re.fullmatch(r"e?[a-ds][xipl]", term):
            if base is None:
                base = term
            else:
                idx = True
        elif re.fullmatch(r"0x[0-9a-f]+|\d+", term):
            disp = -num(term) if sign == "-" else num(term)
        else:
            return None
    if disp >= 0x80000000:
        disp -= 1 << 32
    return pos, base, idx, scale, disp


SUB = {"eax": ("ax", "al"), "ebx": ("bx", "bl"), "ecx": ("cx", "cl"), "edx": ("dx", "dl"), "esi": ("si", ""), "edi": ("di", "")}


def effective_ext(ins, order, i, mn, dst):
    """The signedness the program really uses: a movzx whose register is next used only as its 16/8-bit part
    (`cmp ax, cx`) does not care, and one followed by `movsx r, ax` is a signed load (MSVC emits both for a short).
    None = indifferent."""
    if dst not in SUB:
        return mn
    names = SUB[dst]
    for a in order[i + 1:i + 9]:
        n, m2, ops = ins[a]
        if m2 in ("call", "ret") or m2.startswith("j"):
            break
        d2, _, s2 = ops.partition(",")
        if m2 in ("cwde", "cbw", "cwd") and dst in ("eax", "ax"):
            return "movsx"
        if m2 in ("movsx", "movzx") and s2.strip() in names and d2.strip() in SUB:
            return m2
        if re.search(r"\b" + dst + r"\b", ops):
            return mn  # the 32-bit register is used
        if any(x and re.search(r"\b" + x + r"\b", ops) for x in names):
            return None  # only the low part is used
    return mn


def features(ins, lo, hi, has_reloc):
    """Order-free features of the instructions in [lo, hi)."""
    order = [a for a in sorted(ins) if lo <= a < hi]
    pos_of = {a: i for i, a in enumerate(order)}
    f = dict(read={}, write={}, lea={}, step=set(), imul=set(), scale=set(), sign=collections.Counter(), at={}, gidx=False, ext={})
    for a in sorted(ins):
        if not lo <= a < hi:
            continue
        n, mn, ops = ins[a]
        if mn in SIGNED:
            f["sign"]["s" + SIGNED[mn]] += 1
            f["at"].setdefault("s" + SIGNED[mn], []).append(a)
        elif mn in UNSIGNED:
            f["sign"]["u" + UNSIGNED[mn]] += 1
            f["at"].setdefault("u" + UNSIGNED[mn], []).append(a)
        if has_reloc(a, n):
            m = MEM.search(ops)
            if m and re.search(r"e[a-ds][xipl]", m.group(1)) and mn != "jmp":
                f["gidx"] = True  # an element of a global array: its offsets are not visible here
            continue
        if mn == "imul":
            m = re.search(r",(0x[0-9a-f]+|\d+)$", ops)
            if m and num(m.group(1)) > 1:
                f["imul"].add(num(m.group(1)))
        if mn in ("add", "sub") and not ops.startswith(("esp", "ebp")) and "[" not in ops:
            m = re.fullmatch(r"e\w\w,(0x[0-9a-f]+|\d+)", ops)
            if m and 4 < num(m.group(1)) < 0x10000:
                f["step"].add(num(m.group(1)))
        mo = mem_operand(ops)
        if not mo:
            continue
        pos, base, idx, scale, disp = mo
        if base in ("ebp", "esp") or base is None and not idx:
            continue
        if mn in ("movsx", "movzx") and base is not None:
            w = WIDTH.search(ops)
            kind = effective_ext(ins, order, pos_of[a], mn, ops.split(",")[0])
            if kind:
                f["ext"].setdefault((disp, w.group(1).lower() if w else "?"), {}).setdefault(kind, a)
        if idx and scale > 1:
            f["scale"].add(scale)
        if mn == "lea":
            if base is not None:
                f["lea"].setdefault(disp, a)
            continue
        if base is None:
            continue
        kind = "write" if pos == 0 and mn not in READ_ONLY else "read"
        f[kind].setdefault(disp, a)
    return f


DEAD = ("dead", 0)  # an argument slot that holds something else on this path
WIDTH = re.compile(r"\b(BYTE|WORD|DWORD|QWORD|TBYTE) PTR")
R32 = {"eax", "ebx", "ecx", "edx", "esi", "edi"}
PARENT = {r: "e" + r[0] + "x" for r in ("al", "ah", "bl", "bh", "cl", "ch", "dl", "dh", "ax", "bx", "cx", "dx")}
PARENT.update({"si": "esi", "di": "edi"}, **{r: r for r in R32})
NO_DEST = READ_ONLY | {"push", "nop", "ret", "fstp", "fst", "fistp", "fnstcw", "fstcw"}
STRING = {"movs", "stos", "cmps", "scas", "lods"}


def objects(ins, lo, hi, has_reloc):
    """Accesses by object: {"read"/"write"/"addr": {(origin, offset): address}}, origin = "this" or "argN".
    One forward pass: a register is tagged (origin, offset) by `mov r, ecx` at entry, `mov r, [ebp+8+4N]`,
    copies, `lea` / `add` and frame slots that hold a tagged register. The state follows forward jumps;
    back edges and jump tables are not followed (after them the state of the last jump is used)."""
    acc = dict(read={}, write={}, addr={}, calls=0, indexed={})
    addrs = [a for a in sorted(ins) if lo <= a < hi]
    if not addrs:
        return acc
    framed = len(addrs) > 1 and ins[addrs[0]][1:] == ("push", "ebp") and ins[addrs[1]][1:] == ("mov", "ebp,esp")
    tags, slots = {"ecx": ("this", 0)}, {}
    pending, last_jump, fall = {}, None, True
    for a in addrs:
        n, mn, ops = ins[a]
        if a in pending:
            pt, ps = pending.pop(a)
            if fall:
                tags = {r: t for r, t in tags.items() if pt.get(r) == t}
                slots = {k: t for k, t in slots.items() if ps.get(k) == t}
            else:
                tags, slots = dict(pt), dict(ps)
        elif not fall and last_jump:
            tags, slots = dict(last_jump[0]), dict(last_jump[1])
        fall = True
        dst, _, src = ops.partition(",")
        dst, src = dst.strip(), src.strip()
        mo = None if has_reloc(a, n) else mem_operand(ops)
        if mo and mo[2] and mo[1] in tags and mn != "nop":
            acc["indexed"].setdefault(tags[mo[1]][0], a)  # [base+idx*s+disp]: an element, not a field of the object
        elif mo and mo[1] in tags and mn != "nop":
            o, off = tags[mo[1]]
            key = (o, off + mo[4])
            if mn == "lea":
                acc["addr"].setdefault(key, a)
            else:
                w = WIDTH.search(ops)
                kind = acc["write" if mo[0] == 0 and mn not in READ_ONLY else "read"]
                for b in range({"BYTE": 1, "WORD": 2, "QWORD": 8, "TBYTE": 10}.get(w.group(1), 4) if w else 4):
                    kind.setdefault((o, off + mo[4] + b), a)  # per byte: `mov dword [+0x1a]` = two word stores
        if mn == "call":
            acc["calls"] += 1
            for r in ("eax", "ecx", "edx"):
                tags.pop(r, None)
        elif mn == "ret" or mn.startswith("j"):
            t = abicheck.target(ops) if mn != "ret" else None
            if t is not None and t > a:
                if t in pending:
                    pending[t] = ({r: v for r, v in pending[t][0].items() if tags.get(r) == v},
                                  {k: v for k, v in pending[t][1].items() if slots.get(k) == v})
                else:
                    pending[t] = (dict(tags), dict(slots))
            if mn != "ret":
                last_jump = (dict(tags), dict(slots))
            if mn in ("ret", "jmp"):
                fall = False
        elif mn == "mov" and dst in R32:
            m = re.fullmatch(r"DWORD PTR \[ebp([+-]0x[0-9a-f]+)\]", src)
            if src in R32 and src in tags:
                tags[dst] = tags[src]
            elif m and int(m.group(1), 16) in slots:
                if slots[int(m.group(1), 16)] is DEAD:
                    tags.pop(dst, None)
                else:
                    tags[dst] = slots[int(m.group(1), 16)]
            elif m and framed and int(m.group(1), 16) >= 8:
                tags[dst] = (f"arg{(int(m.group(1), 16) - 8) // 4}", 0)
            else:
                tags.pop(dst, None)
        elif mn == "mov" and re.fullmatch(r"DWORD PTR \[ebp\+0x[0-9a-f]+\]", dst):
            k = int(dst[15:-1], 16)
            slots[k] = tags[src] if src in tags else DEAD  # the argument slot is reused on this path (per-path state)
        elif mn == "mov" and re.fullmatch(r"DWORD PTR \[ebp-0x[0-9a-f]+\]", dst):
            k = -int(dst[15:-1], 16)
            if src in tags:
                slots[k] = tags[src]
            else:
                slots.pop(k, None)
        elif mn == "lea" and dst in R32:
            if mo and mo[1] in tags and not mo[2]:
                tags[dst] = (tags[mo[1]][0], tags[mo[1]][1] + mo[4])
            else:
                tags.pop(dst, None)
        elif mn in ("add", "sub") and dst in tags and re.fullmatch(r"0x[0-9a-f]+|\d+", src):
            k = num(src) if num(src) < 0x80000000 else num(src) - (1 << 32)
            tags[dst] = (tags[dst][0], tags[dst][1] + (k if mn == "add" else -k))
        else:
            if mn in STRING or mn.rstrip("bwd") in STRING:
                for r in ("esi", "edi", "ecx"):
                    tags.pop(r, None)
            if mn in ("cdq", "mul", "div", "idiv") or mn == "imul" and not src:
                tags.pop("eax", None), tags.pop("edx", None)
            if mn == "xchg" and src in PARENT:
                tags.pop(PARENT[src], None)
            if dst in PARENT and mn not in NO_DEST:
                tags.pop(PARENT[dst], None)
    return acc


def runs(keys):
    """Sorted byte keys -> [(first key, length)] of contiguous runs."""
    out = []
    for k in sorted(keys):
        if out and out[-1][0][0] == k[0] and out[-1][0][1] + out[-1][1] == k[1]:
            out[-1][1] += 1
        else:
            out.append([k, 1])
    return out


def name_of(run):
    key, n = run
    return f"{key[0]}{'+' if key[1] >= 0 else '-'}{abs(key[1]):#x}" + (f"[{n}]" if n != 4 else "")


def compare_objects(oa, ma):
    """Per object (`this`, each pointer argument) that both sides address: stores and reads on one side only."""
    out = []
    both = {k[0] for kind in ("read", "write") for k in oa[kind]} & {k[0] for kind in ("read", "write") for k in ma[kind]}
    both -= set(oa["indexed"]) | set(ma["indexed"])  # an element reached by index on one side and by a moved pointer on the other: not comparable
    inline = "" if oa["calls"] == ma["calls"] else f" [calls: original {oa['calls']}, ours {ma['calls']}: an inlined callee can explain it]"

    def taken(side, key):  # an address passed on: the callee can touch what follows it
        return any(o == key[0] and 0 <= key[1] - d < 0x40 for o, d in side["addr"])
    wr = [k for k in ma["write"] if k[0] in both and k not in oa["write"] and not taken(oa, k)]
    only_read = runs(k for k in wr if k in oa["read"])
    never = runs(k for k in wr if k not in oa["read"])
    if only_read:
        out.append(("WRITE", "ours stores to " + ", ".join(f"{name_of(r)} (the original reads it at {oa['read'][r[0]]:#x})" for r in only_read[:6]) + inline))
    if never:
        out.append(("WRITE", "ours stores to " + ", ".join(name_of(r) for r in never[:8]) + ", which the original never names" + inline))
    # a wider read-modify-write of the original (a 16-bit bitfield unit where ours has 8 bits) keeps the other bytes
    partial = {a for k, a in oa["write"].items() if k in ma["write"]}
    lost = runs(k for k in oa["write"] if k[0] in both and k not in ma["write"] and not taken(ma, k)
                and not (oa["write"][k] in partial and k in oa["read"]))
    if lost:
        out.append(("NOWRITE", "the original stores to " + ", ".join(f"{name_of(r)} (at {oa['write'][r[0]]:#x})" for r in lost[:8]) + "; ours does not" + inline))
    seen = set(oa["read"]) | set(oa["write"])
    rd = runs(k for k in ma["read"] if k[0] in both and k not in seen and k not in ma["write"] and not taken(oa, k))
    if rd:
        out.append(("FIELD", "ours reads " + ", ".join(name_of(r) for r in rd[:8]) + ", which the original never names" + inline))
    return out


def known(f):
    """Every displacement a side can name: direct, or a lea/add base plus a direct one."""
    direct = set(f["read"]) | set(f["write"]) | set(f["lea"])
    bases = set(f["lea"]) | f["step"]
    return direct | {b + d for b in bases for d in direct if -0x100 <= d <= 0x400}


def strides(f):
    s = set(f["imul"])
    return s


def compare(of, mf):
    out = []
    ok, mk = known(of), known(mf)
    odirect = set(of["read"]) | set(of["write"]) | set(of["lea"])
    omax = max([abs(d) for d in ok] + [0])
    far = sorted(d for d in set(mf["read"]) | set(mf["write"]) if abs(d) > max(2 * omax, omax + 0x400) and d not in ok)
    if far:
        out.append(("FAR", f"ours reaches {', '.join(hex(d) for d in far[:6])}; the original's largest displacement is {omax:#x}"))
    oi, mi = of["imul"], mf["imul"]
    if (oi or mi) and oi != mi and not (oi and mi and (oi <= mi or mi <= oi)):
        out.append(("STRIDE", f"imul constants: original {sorted(map(hex, oi)) or '-'}, ours {sorted(map(hex, mi)) or '-'}"))
    flips = [(k, o["movsx" if "movsx" in o else "movzx"], "movsx" in o) for k, o in sorted(of["ext"].items())
             if len(o) == 1 and len(mf["ext"].get(k, {})) == 1 and set(o) != set(mf["ext"][k])]
    if flips:
        out.append(("SIGNFIELD", "; ".join(f"{w} +{d:#x}: the original loads it {'signed' if sg else 'unsigned'} (at {a:#x}), ours {'unsigned' if sg else 'signed'}"
                                             for (d, w), a, sg in flips[:6])))
    for kind, text in (("ext", "movsx/movzx"), ("shift", "sar/shr"), ("div", "idiv/div"), ("jcc", "signed/unsigned jcc")):
        os_, ou, ms, mu = of["sign"]["s" + kind], of["sign"]["u" + kind], mf["sign"]["s" + kind], mf["sign"]["u" + kind]
        if os_ and not ou and mu and not ms:
            out.append(("SIGN", f"{text}: the original is signed only ({os_}: {', '.join(hex(a) for a in of['at']['s' + kind][:4])}), ours unsigned only ({mu})"))
        elif ou and not os_ and ms and not mu:
            out.append(("SIGN", f"{text}: the original is unsigned only ({ou}: {', '.join(hex(a) for a in of['at']['u' + kind][:4])}), ours signed only ({ms})"))
    return out


def code_end(ins, lo, hi):
    """The first int3 after a ret/jmp: Ghidra's list misses some starts, so the range can hold the next function."""
    prev = ""
    for a in sorted(ins):
        if lo <= a < hi:
            if ins[a][1] == "int3" and prev in ("ret", "jmp"):
                return a
            prev = ins[a][1]
    return hi


def table_start(relocs, end):
    """Where the code stops: the first run of 3 relocations 4 bytes apart is a jump table (MSVC puts the
    tables, and the byte tables after them, behind the last instruction)."""
    for k in range(len(relocs) - 2):
        if relocs[k + 1] - relocs[k] == 4 and relocs[k + 2] - relocs[k + 1] == 4:
            return relocs[k]
    return end


_RELOCS = None


def work(task):
    global _RELOCS
    addr, osz, mine, theirs, relstarts, name, src = task
    if _RELOCS is None:
        _RELOCS = sorted(match.base_relocs(open(match.EXE, "rb").read()))
    oi, mi = abicheck.decode(theirs, addr), abicheck.decode(mine, addr)

    def orel(a, n):
        i = bisect.bisect_left(_RELOCS, a)
        return i < len(_RELOCS) and _RELOCS[i] < a + n
    mrel_sorted = sorted(addr + r for r in relstarts)

    def mrel(a, n):
        i = bisect.bisect_left(mrel_sorted, a)
        return i < len(mrel_sorted) and mrel_sorted[i] < a + n
    i = bisect.bisect_left(_RELOCS, addr)
    j = bisect.bisect_left(_RELOCS, addr + osz)
    oend = code_end(oi, addr, table_start(_RELOCS[i:j], addr + osz))
    mend = code_end(mi, addr, table_start(mrel_sorted, addr + len(mine)))
    of, mf = features(oi, addr, oend, orel), features(mi, addr, mend, mrel)
    oa, ma = objects(oi, addr, oend, orel), objects(mi, addr, mend, mrel)
    return addr, name, src, compare(of, mf) + compare_objects(oa, ma), (oa, ma)


def main():
    args = sys.argv[1:]
    opt = lambda k: [args[i + 1] for i, a in enumerate(args) if a == k]
    files = {os.path.realpath(f) for f in opt("--file")}
    addrs = {int(a, 16) for a in opt("--addr")}
    out_path = (opt("--out") or [os.path.join(ROOT, "build", "parallel", "accesscheck.txt")])[0]
    jobs = int((opt("--jobs") or [os.cpu_count()])[0])
    exe = open(match.EXE, "rb").read()
    sizes = {int(l.split("\t")[0], 16): int(l.split("\t")[1]) for l in open(os.path.join(ROOT, "build", "functions.tsv"))}
    order = sorted(sizes)
    vtcheck.SCRATCH = os.path.join(ROOT, "build", "abicheck", "obj")
    objmap = dict(vtcheck.objects()[0])
    hits = abicheck.first_hits()
    parsed, tasks, n_skip = {}, [], 0
    for addr, src, tgt, prefix in sorted(match.annotations()):
        if files and os.path.realpath(src) not in files or addrs and addr not in addrs or src not in objmap:
            continue
        if src not in parsed:
            parsed[src] = match.coff(open(objmap[src], "rb").read())
        got = match.extract(addr, parsed[src], tgt, prefix, exe)
        if isinstance(got, str):
            continue
        mine, theirs, _, fn = got
        i = bisect.bisect_right(order, addr)
        osz = max(sizes.get(addr, 0), len(mine)) if i == len(order) else order[i] - addr
        if mine == theirs:
            n_skip += 1
            continue
        tasks.append((addr, osz, bytes(mine), match.exe_bytes(exe, addr, osz), sorted(fn["relstarts"]), fn["name"], src))
    rows = []
    with concurrent.futures.ProcessPoolExecutor(jobs) as ex:
        for addr, name, src, found, raw in ex.map(work, tasks, chunksize=16):
            for kind, text in found:
                rows.append((kind, addr, os.path.relpath(src, ROOT), name, text))
            if "--raw" in args:
                print(hex(addr), name, raw)
    # a callee that one side inlines moves its accesses into the function: tools/calldiff.py knows them
    cd = os.path.join(ROOT, "build", "calldiff.tsv")
    differ = {int(l.split("\t")[0], 16) for l in open(cd) if l.startswith("0x")} if os.path.exists(cd) else set()
    rows = [(k, a, sf, nm, t + (" [calls: build/calldiff.tsv lists a callee difference]" if a in differ and "[calls:" not in t and k in ("WRITE", "NOWRITE", "FIELD") else ""))
            for k, a, sf, nm, t in rows]
    base_path = (opt("--baseline") or [os.path.join(HERE, "accesscheck-baseline.txt")])[0]
    accepted = {}
    if os.path.exists(base_path):
        for l in open(base_path):
            l = l.split("#", 1)[0].split()
            if len(l) >= 2:
                accepted[(int(l[0], 16), l[1])] = False
    kept = []
    for r in rows:
        if (r[1], r[0]) in accepted:
            accepted[(r[1], r[0])] = True
        else:
            kept.append(r)
    stale = sorted(k for k, used in accepted.items() if not used and (not files and not addrs))
    n_acc = sum(accepted.values())
    rows = kept
    count = collections.Counter(r[0] for r in rows)
    order_k = ["FAR", "STRIDE", "WRITE", "NOWRITE", "FIELD", "SIGNFIELD", "SIGN"]
    lines = [f"# accesscheck: {len(tasks)} non-matching functions checked, {n_skip} MATCH skipped; "
             + ", ".join(f"{k} {count[k]}" for k in order_k) + f"; {n_acc} accepted in the baseline"]
    for k in order_k:
        lines.append(f"\n== {k}")
        for kind, addr, src, name, text in sorted((r for r in rows if r[0] == k), key=lambda r: ("[calls:" in r[4], hits.get(r[1]) is None, hits.get(r[1]) or 0, r[1])):
            hit = f"{hits[addr]} ms" if hits.get(addr) is not None else "not hit"
            lines.append(f"  {addr:#x}  {hit:>9}  {src}  {text}  {name}")
    os.makedirs(os.path.dirname(out_path), exist_ok=True)
    open(out_path, "w").write("\n".join(lines) + "\n")
    print(lines[0])
    print("written", os.path.relpath(out_path, ROOT))
    for a, k in stale:
        print(f"stale baseline entry: {a:#x} {k} (the function now matches or the finding is gone)")
    if rows:
        sys.exit(1)


if __name__ == "__main__":
    main()
