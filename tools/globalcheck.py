#!/usr/bin/env python3
"""Global-data footprint of our non-matching functions against the original's.

Usage: globalcheck.py [--file SRC]... [--addr 0x...]... [--out FILE] [--jobs N] [--baseline FILE] [-v]
       (default out: build/parallel/globalcheck.txt; MATCHes are skipped; exit 1 on any row not in the baseline)

`relocs.py` proves that every global of a MATCHED function is the original's. A behavioural function has no byte
match, so a wrong global, a lost update of a global or a write to the wrong one goes unseen until the game
misbehaves. Both sides reduce to sets that the register allocator does not decide:
  original  the operands the exe's .reloc table marks inside the function (their values are absolute addresses)
  ours      the relocations of our object, resolved to addresses by the `// 0x` declarations (relocs.py)
Each address is mapped to the declared global it falls in (the nearest declaration at or below it, within
MAX_SPAN), so `gArr[3].x` and `gArr` are one object, and every use is classified: `write` (the instruction
stores to the operand), `read`, `addr` (the address is loaded or pushed: the callee or a pointer may write).
  OWRITE   the original writes global G; ours never names G (a lost state update, e.g. a flag or counter)
  WWRITE   ours writes G; the original only reads it or never names it (a wrong target, or a typo'd global)
  GREAD    ours reads or takes G; the original never names it (a wrong global; a read of stale data)
  GLOST    the original reads G; ours never names it (a lost condition or input)
Rows with `[calls: ...]` have a callee that one side inlines (tools/calldiff.py): the global use moved, so read
them last. Jump tables, string and float constants (`__real@`, `??_C@`) and unresolved names are ignored.
Baseline (tools/globalcheck-baseline.txt): `0xADDR KIND  # reason` per function and class.
"""
import bisect, collections, concurrent.futures, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "exe"))
sys.path.insert(0, HERE)
import abicheck, accesscheck as AC, match, relocs, vtcheck  # noqa: E402

ROOT = match.ROOT
MAX_SPAN = 0x10000
DIR32 = 6


def split_operands(ops):
    """Operand list of an objdump Intel line, bracket-aware."""
    out, depth, cur = [], 0, ""
    for ch in ops:
        if ch == "[":
            depth += 1
        elif ch == "]":
            depth -= 1
        if ch == "," and not depth:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    return out + [cur.strip()] if cur.strip() else out


def classify(mn, ops):
    """How the instruction uses its relocated 32-bit operand: write / read / addr."""
    parts = split_operands(ops)
    imm = [i for i, p in enumerate(parts) if re.fullmatch(r"0x[0-9a-f]{5,}|-?0x[0-9a-f]+", p)]
    mem = [i for i, p in enumerate(parts) if "[" in p or "ds:" in p]
    if mn == "lea":
        return "addr"  # lea r,[idx*s+G]: forms an address; a later store through it is not a store to G itself
    if mem:
        if mem[0] == 0 and mn not in AC.READ_ONLY and not mn.startswith(("cmp", "test")):
            return "write"
        return "read"
    if imm:
        return "addr"  # push G / mov r,G / add r,G / cmp r,G+end: an address, not a read of the value
    return "read"


def uses(ins, relpos, lo, hi, data_of):
    """{(address, use)} for the relocated operands of ins[lo:hi): data_of(position) -> address or None."""
    out = {}
    order = [a for a in sorted(ins) if lo <= a < hi]
    for a in order:
        n, mn, ops = ins[a]
        for p in relpos(a, n):
            addr = data_of(p)
            if addr is None:
                continue
            u = classify(mn, ops)
            out.setdefault(addr, {})
            prev = out[addr].get(u)
            out[addr][u] = prev or a
    return out


_STATE = {}


def state():
    if not _STATE:
        exe = relocs.Exe(match.EXE)
        ck = relocs.Checker(exe)
        text = [(va, va + size) for name, va, size, raw in exe.secs if name == ".text"]
        lo, hi = (text[0] if text else (0x401000, 0x85f000))
        pe = struct.unpack_from("<I", exe.data, 0x3c)[0]
        base_, nsec, opt = struct.unpack_from("<I", exe.data, pe + 24 + 28)[0], struct.unpack_from("<H", exe.data, pe + 6)[0], struct.unpack_from("<H", exe.data, pe + 20)[0]
        writable = []  # only writable sections: .rdata holds the float / string constants that our code spells as literals
        for k in range(nsec):
            o = pe + 24 + opt + k * 40
            vs, va = struct.unpack_from("<II", exe.data, o + 8)
            if struct.unpack_from("<I", exe.data, o + 36)[0] & 0x80000000:
                writable.append((base_ + va, base_ + va + vs))
        decl = {}
        for (scopes, nm), addrs in ck.decl.items():
            for a in addrs:
                if any(x <= a < y for x, y in writable):
                    decl[a] = (scopes, nm)
        _STATE.update(writable=writable, exe=exe, ck=ck, lo=lo, hi=hi, starts=sorted(decl), decl=decl,
                      relocs=sorted(match.base_relocs(exe.data)))
    return _STATE


_FILE_DECLS = {}


def file_decls(src):
    """The `// 0x` declarations of one file (several functions can have a static of the same name)."""
    if src not in _FILE_DECLS:
        out = collections.defaultdict(set)
        st = state()
        relocs._scan(src, out, st["lo"], 0x1000000)
        _FILE_DECLS[src] = out
    return _FILE_DECLS[src]


def floor(addr):
    st = state()
    i = bisect.bisect_right(st["starts"], addr) - 1
    if i >= 0 and addr - st["starts"][i] < MAX_SPAN:
        return st["starts"][i]
    return None


def work(task):
    addr, osz, mine, theirs, name, src, rels, objdata, rawfn = task
    st = state()
    exe, ck = st["exe"], st["ck"]
    syms = relocs.obj_symbols(objdata)
    oi, mi = abicheck.decode(theirs, addr), abicheck.decode(mine, addr)
    base = st["relocs"]
    i, j = bisect.bisect_left(base, addr), bisect.bisect_left(base, addr + osz)
    oend = AC.code_end(oi, addr, AC.table_start(base[i:j], addr + osz))
    mrel_pos = sorted(addr + va for va, _, _ in rels)
    mend = AC.code_end(mi, addr, AC.table_start(mrel_pos, addr + len(mine)))

    def orel(a, n):
        k = bisect.bisect_left(base, a)
        while k < len(base) and base[k] < a + n:
            yield base[k]
            k += 1

    def odata(p):
        v = exe.u32(p)
        return v if v is not None and any(x <= v < y for x, y in st["writable"]) and floor(v) is not None else None

    relmap = {addr + va: (symidx, typ) for va, symidx, typ in rels}

    def mrel(a, n):
        return [p for p in range(a, a + n) if p in relmap and relmap[p][1] == DIR32]

    sec_data = rawfn  # the object's own bytes: `mine` has the original's values in its relocation slots
    unresolved = set()

    def mdata(p):
        symidx, _ = relmap[p]
        sym = syms.get(symidx)
        if not sym or sym["func"] or sym["name"].startswith(("__real@", "??_C@", "__imp_", "$", "__xmm@", "??_7", "??_R")):
            return None
        addrs, _ = ck.known_addr(sym["name"], src)
        if not addrs:  # a function-local static: ?name@?1??Func@Class@@QAEMH@Z@4MA, declared `static T name; // 0x...`
            m_ = re.match(r"\?(\w+)@\?(?:\d|[A-P]+@)\?\?", sym["name"])
            if m_:
                addrs = file_decls(src).get(((), m_.group(1))) or ck.decl.get(((), m_.group(1)))
        if not addrs or len(addrs) != 1:
            unresolved.add(sym["name"])
            return None
        a = next(iter(addrs))
        if not any(x <= a < y for x, y in st["writable"]):
            return None
        add = struct.unpack_from("<i", sec_data, p - addr)[0]
        return a + add

    o = uses(oi, orel, addr, oend, odata)
    m = uses(mi, mrel, addr, mend, mdata)
    if "-v" in sys.argv:
        for tag, t in (("original", o), ("ours", m)):
            for a_, us in sorted(t.items()):
                print(f"  {addr:#x} {tag:8} {a_:#x} -> {floor(a_) and hex(floor(a_))} {', '.join(f'{u}@{at:#x}' for u, at in us.items())}")
    og, mg = collections.defaultdict(dict), collections.defaultdict(dict)
    for table, g in ((o, og), (m, mg)):
        for a, us in table.items():
            if floor(a) is None:
                continue
            for u, at in us.items():
                g[floor(a)].setdefault(u, at)
    out = []
    ours_names = {st["decl"][k][1] for k in mg if k in st["decl"]}
    nm = lambda k: st["decl"].get(k, (None, f"{k:#x}"))[1] + (f"@{k:#x}")
    for k, us in sorted(og.items()):
        if "write" in us and k not in mg:
            out.append(("OWRITE", f"the original writes {nm(k)} (at {us['write']:#x}); ours never names it"))
        elif "read" in us and k not in mg:
            out.append(("GLOST", f"the original reads {nm(k)} (at {us['read']:#x}); ours never names it"))
    for k, us in sorted(mg.items()):
        if k in og:
            if "write" in us and "write" not in og[k] and "addr" not in og[k]:
                out.append(("WWRITE", f"ours writes {nm(k)}; the original only reads it (at {next(iter(og[k].values())):#x})"))
        elif "write" in us:
            out.append(("WWRITE", f"ours writes {nm(k)}; the original never names it"))
        else:
            out.append(("GREAD", f"ours {'reads' if 'read' in us else 'takes the address of'} {nm(k)}; the original never names it"))
    return addr, name, src, out, len(unresolved)


def main():
    args = sys.argv[1:]
    opt = lambda k: [args[i + 1] for i, a in enumerate(args) if a == k]
    files = {os.path.realpath(f) for f in opt("--file")}
    addrs = {int(a, 16) for a in opt("--addr")}
    out_path = (opt("--out") or [os.path.join(ROOT, "build", "parallel", "globalcheck.txt")])[0]
    jobs = int((opt("--jobs") or [os.cpu_count()])[0])
    exe = open(match.EXE, "rb").read()
    sizes = {int(l.split("\t")[0], 16): int(l.split("\t")[1]) for l in open(os.path.join(ROOT, "build", "functions.tsv"))}
    order = sorted(sizes)
    vtcheck.SCRATCH = os.path.join(ROOT, "build", "abicheck", "obj")
    objmap = dict(vtcheck.objects()[0])
    hits = abicheck.first_hits()
    parsed, rawobj, tasks, n_skip = {}, {}, [], 0
    for addr, src, tgt, prefix in sorted(match.annotations()):
        if files and os.path.realpath(src) not in files or addrs and addr not in addrs or src not in objmap:
            continue
        if src not in parsed:
            rawobj[src] = open(objmap[src], "rb").read()
            parsed[src] = match.coff(rawobj[src])
        got = match.extract(addr, parsed[src], tgt, prefix, exe)
        if isinstance(got, str):
            continue
        mine, theirs, _, fn = got
        i = bisect.bisect_right(order, addr)
        osz = max(sizes.get(addr, 0), len(mine)) if i == len(order) else order[i] - addr
        if mine == theirs:
            n_skip += 1
            continue
        secs, syms = parsed[src]
        sec = secs[fn["sec"] - 1]
        end = fn["value"] + len(mine)
        rels = [(va - fn["value"], idx, typ) for va, idx, typ in sec["rels"] if fn["value"] <= va < end]
        tasks.append((addr, osz, bytes(mine), match.exe_bytes(exe, addr, osz), fn["name"], src, rels, rawobj[src], bytes(sec["data"][fn["value"]:end])))
    rows, unres = [], 0
    with concurrent.futures.ProcessPoolExecutor(jobs) as ex:
        for addr, name, src, found, nun in ex.map(work, tasks, chunksize=16):
            unres += nun
            for kind, text in found:
                rows.append((kind, addr, os.path.relpath(src, ROOT), name, text))
    cd = os.path.join(ROOT, "build", "calldiff.tsv")
    differ = {int(l.split("\t")[0], 16) for l in open(cd) if l.startswith("0x")} if os.path.exists(cd) else set()
    rows = [(k, a, sf, nm, t + (" [calls: build/calldiff.tsv lists a callee difference]" if a in differ else "")) for k, a, sf, nm, t in rows]
    base_path = (opt("--baseline") or [os.path.join(HERE, "globalcheck-baseline.txt")])[0]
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
    rows = kept
    kinds = ["WWRITE", "OWRITE", "GREAD", "GLOST"]
    count = collections.Counter(r[0] for r in rows)
    lines = [f"# globalcheck: {len(tasks)} non-matching functions checked, {n_skip} MATCH skipped; "
             + ", ".join(f"{k} {count[k]}" for k in kinds) + f"; {sum(accepted.values())} accepted in the baseline"]
    for k in kinds:
        lines.append(f"\n== {k}")
        for kind, addr, src, name, text in sorted((r for r in rows if r[0] == k),
                                                  key=lambda r: ("[calls:" in r[4], hits.get(r[1]) is None, hits.get(r[1]) or 0, r[1])):
            hit = f"{hits[addr]} ms" if hits.get(addr) is not None else "not hit"
            lines.append(f"  {addr:#x}  {hit:>9}  {src}  {text}  {name}")
    os.makedirs(os.path.dirname(out_path), exist_ok=True)
    open(out_path, "w").write("\n".join(lines) + "\n")
    print(lines[0])
    print("written", os.path.relpath(out_path, ROOT), f"({unres} symbol names without a unique address)" if unres else "")
    if not files and not addrs:
        for (a, k), used in sorted(accepted.items()):
            if not used:
                print(f"stale baseline entry: {a:#x} {k}")
    if rows:
        sys.exit(1)


if __name__ == "__main__":
    main()
