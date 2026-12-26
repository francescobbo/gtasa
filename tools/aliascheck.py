#!/usr/bin/env python3
"""Find functions that use two names for overlapping pinned data.

Usage: aliascheck.py [--out FILE] [--selftest]      (default out: build/parallel/aliascheck.txt)

Our data declarations are pinned to original addresses (`extern float gStats_c0c5a8_572[0x52]; // 0xc0c5a8`).
Two different symbols never alias for the compiler, so when one function writes through one name and
reads/writes/clears through another whose bytes overlap it, the compiler may reorder the accesses
(InitStats 0x572b60: the store to gStat_c0c608 moved before the `rep stos` clearing gStats_c0c5a8_572).

1. every data declaration with a `// 0x<addr>` comment in src/ and include/: name, address, byte size
   (scalar/pointer size, struct size from `X_size_check` or the last sizecheck probe, times array extents)
2. pairs of different names whose byte ranges overlap
3. every annotated function (our objects: build/exe/obj read only, else compiled into build/abicheck/obj)
   whose relocations use both names on overlapping bytes (symbol address + the relocation's addend, the
   operand width; an address use or an indexed access counts as the rest of the declaration), with how
   each is used: write (a store), addr (address in a register: rep stos / inline pointer), arg (pushed or
   passed as `this` to a call, which orders the accesses), read
Report: WRITE = the same bytes written through one name and written or address-taken through the other
(exit 1); `read` = otherwise. MATCHing functions are listed but harmless (the original's order).
Sorted by first hit (build/trace/coverage.tsv); owner from build/claims.txt.
"""
import bisect, collections, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "exe"))
sys.path.insert(0, HERE)
import abicheck, build, declcheck, match, relocs, vtcheck  # noqa: E402

ROOT = match.ROOT
SCALARS = {"char": 1, "signed char": 1, "unsigned char": 1, "bool": 1, "BYTE": 1, "uint8": 1, "int8": 1,
           "short": 2, "unsigned short": 2, "signed short": 2, "wchar_t": 2, "WORD": 2, "uint16": 2, "int16": 2,
           "int": 4, "unsigned": 4, "unsigned int": 4, "signed int": 4, "long": 4, "unsigned long": 4, "float": 4,
           "DWORD": 4, "BOOL": 4, "LONG": 4, "UINT": 4, "HANDLE": 4, "HWND": 4, "uint32": 4, "int32": 4,
           "double": 8, "__int64": 8, "long long": 8, "unsigned __int64": 8, "unsigned long long": 8}
DECL = re.compile(r"^\s*(?:extern\s+)?(?:static\s+)?(?:const\s+|volatile\s+)*"
                  r"(?P<type>(?:(?:struct|class|union|unsigned|signed)\s+)?\w+(?:\s+(?:int|long|char|short|__int64))?)(?=[\s*])\s*"
                  r"(?P<decls>[^;(){}=]+?)\s*(?:=[^;]*)?;\s*$")
DECLARATOR = re.compile(r"^\s*(?P<ptr>[*\s]*)(?P<name>\w+)\s*(?P<dims>(?:\[[^\]]*\]\s*)*)$")


def load_struct_sizes():
    p = os.path.join(ROOT, "build", "sizecheck", "sizes.json")
    out = {}
    if os.path.exists(p):
        for k, v in json.load(open(p)).items():
            out.setdefault(k.split("|")[1].split("::")[-1], v)
    return out


def type_size(t, probed):
    t = re.sub(r"^(struct|class|union)\s+", "", t.strip())
    if t in SCALARS:
        return SCALARS[t]
    return declcheck.struct_size(t) or probed.get(t)


def dims_size(dims):
    n = 1
    for d in re.findall(r"\[([^\]]*)\]", dims):
        if not re.fullmatch(r"[\s0-9a-fA-Fx+\-*/()]+", d):
            return None
        try:
            n *= int(eval(d, {"__builtins__": {}}))  # noqa: S307 (digits and operators only)
        except Exception:
            return None
    return n


def parse_decl(line, probed):
    """[(name, addr, size or None)] for a `decl; // 0x… [0x…]` line (several declarators pair with several addresses)."""
    code, _, comment = line.partition("//")
    addrs = [int(a, 16) for a in re.findall(r"\b0x([0-9a-fA-F]{6,8})\b", comment)]
    m = DECL.match(code)
    if not addrs or not m or m.group("type") in ("return", "typedef", "using", "goto", "delete", "case"):
        return []
    parts = [DECLARATOR.match(p) for p in m.group("decls").split(",")]
    if not all(parts) or (len(parts) > 1 and len(addrs) != len(parts)):
        return []
    out = []
    for p, a in zip(parts, addrs):
        el = 4 if "*" in p.group("ptr") else type_size(m.group("type"), probed)
        n = dims_size(p.group("dims"))
        out.append((p.group("name"), a, el * n if el and n else None))
    return out


def declarations(files, probed):
    """{(file, name): (addr, size)} and name -> [(file, addr, size)]."""
    by_file, by_name = {}, collections.defaultdict(list)
    for f in files:
        depth = 0
        for i, l in enumerate(open(f, errors="replace")):
            code = l.split("//")[0]
            if depth == 0 or re.match(r"\s*extern\b", l):  # file scope only (not members or locals)
                for name, a, size in parse_decl(l.rstrip("\n"), probed):
                    by_file[(f, name)] = (a, size, i + 1)
                    by_name[name].append((f, a, size, i + 1))
            depth += code.count("{") - code.count("}")
            depth = max(depth, 0)
    return by_file, by_name


def overlaps(a, b):
    (x, xs), (y, ys) = a, b
    return x < y + (ys or 1) and y < x + (xs or 1)


def use_kind(ins, off):
    """(write / addr / read, byte width or None = unknown extent) for the instruction covering byte off."""
    starts = sorted(ins)
    i = bisect.bisect_right(starts, off) - 1
    if i < 0:
        return "read", None
    n, mn, ops = ins[starts[i]]
    dst = ops.partition(",")[0]
    w = re.search(r"\b(BYTE|WORD|DWORD|QWORD|TBYTE) PTR", ops)
    reg = re.search(r"\b(?:([abcd][lh])|([abcd]x|[sd]i|[sb]p))\b", ops)  # `mov ds:0x10,ax` has no PTR
    width = None if re.search(r"\[[^\]]*[a-z]{3}", ops) else {"BYTE": 1, "WORD": 2, "DWORD": 4, "QWORD": 8, "TBYTE": 10}.get(
        w.group(1) if w else "", 1 if reg and reg.group(1) else 2 if reg and reg.group(2) else 4)  # indexed: any element
    if "PTR" in dst or "ds:" in dst:  # memory destination
        return ("read" if mn in ("cmp", "test", "push", "fld", "fild", "jmp", "call") else "write"), width
    if (mn == "push" or (mn == "mov" and dst == "ecx")) and "PTR" not in ops and "ds:" not in ops:
        return "arg", None  # passed to a call (argument / this): the call orders the accesses
    if mn == "lea" or (mn == "mov" and "PTR" not in ops and "ds:" not in ops):
        return "addr", None  # the address itself in a register: rep stos / inline pointer use
    return "read", width


def conflict(un, um):
    """Do two names' accesses [(kind, lo, hi)] touch the same bytes with a write on one side and a write
    or address use on the other?"""
    return any(a[1] < b[2] and b[1] < a[2] and ((a[0] == "write" and b[0] in ("write", "addr")) or (b[0] == "write" and a[0] in ("write", "addr")))
               for a in un for b in um)


def selftest():
    p = {}
    assert parse_decl("extern float gStats_c0c5a8_572[0x52];  // 0xc0c5a8 (float stats)", p) == [("gStats_c0c5a8_572", 0xc0c5a8, 0x148)]
    assert parse_decl("extern float gStat_c0c608;             // 0xc0c608", p) == [("gStat_c0c608", 0xc0c608, 4)]
    assert parse_decl("extern float a_1, b_2; // 0x93bf84 0x93bf88", p) == [("a_1", 0x93bf84, 4), ("b_2", 0x93bf88, 4)]
    assert parse_decl("extern CPtrNode_57c* gSectors_57c[120 * 120][2];  // 0xc103f0", p)[0][2] == 4 * 120 * 120 * 2
    assert parse_decl("void f(int x); // 0x401000", p) == [] and parse_decl("return x; // 0x401000", p) == []
    assert overlaps((0xc0c5a8, 0x148), (0xc0c608, 4)) and not overlaps((0x10, 4), (0x14, 4))
    ins = abicheck.decode(bytes.fromhex("c70508c6c00000000000" "bfa8c5c000" "f3ab" "a108c6c000"), 0)
    assert use_kind(ins, 2) == ("write", 4) and use_kind(ins, 11) == ("addr", None) and use_kind(abicheck.decode(bytes.fromhex("68a8c5c000"), 0), 1) == ("arg", None) and use_kind(ins, 18) == ("read", 4)
    assert use_kind(abicheck.decode(bytes.fromhex("66a30e000000"), 0), 2) == ("write", 2)
    # InitStats: rep stos over the array (address) + a store to a member of it; disjoint fields don't conflict
    assert conflict([("addr", 0xc0c5a8, 0xc0c6f0)], [("write", 0xc0c608, 0xc0c60c)])
    assert not conflict([("write", 0xbf0a38, 0xbf0a3c)], [("write", 0xbf0a28, 0xbf0a2c)])
    assert not conflict([("read", 0x10, 0x14)], [("addr", 0x10, 0x20)])
    print("selftest ok")


def main():
    args = sys.argv[1:]
    if "--selftest" in args:
        return selftest()
    out_path = args[args.index("--out") + 1] if "--out" in args else os.path.join(ROOT, "build", "parallel", "aliascheck.txt")
    files = sorted(os.path.join(dp, f) for top in ("src", "include") for dp, _, fs in os.walk(os.path.join(ROOT, top))
                   for f in fs if f.endswith((".h", ".hpp", ".c", ".cpp")))
    by_file, by_name = declarations(files, load_struct_sizes())
    # overlapping pairs of different names (by address range)
    flat = sorted({(a, s or 1, n) for (f, n), (a, s, _) in by_file.items()})
    starts = [x[0] for x in flat]
    pairs = set()
    for a, s, n in flat:
        j = bisect.bisect_left(starts, a - 0x100000)
        for b, t, m in flat[j:bisect.bisect_left(starts, a + s)]:
            if m != n and overlaps((a, s), (b, t)):
                pairs.add(tuple(sorted((n, m))))
    print(f"{len(by_file)} pinned data declarations, {len(pairs)} overlapping name pairs", file=sys.stderr)

    exe = open(match.EXE, "rb").read()
    vtcheck.SCRATCH = os.path.join(ROOT, "build", "abicheck", "obj")
    objs, _ = vtcheck.objects()
    objmap = dict(objs)
    infos, hits = {}, abicheck.first_hits()
    unit_starts, own = abicheck.unit_starts(), abicheck.owners()
    partners = collections.defaultdict(set)
    for n, m in pairs:
        partners[n].add(m)
        partners[m].add(n)

    def decl_of(src, name):
        d = by_file.get((src, name))
        if d:
            return (src,) + d
        c = by_name.get(name)
        return c[0] if c else None

    rows, file_lo = [], {}
    for addr, src, tgt, prefix in sorted(match.annotations()):
        file_lo[src] = min(addr, file_lo.get(src, addr))
        if src not in objmap:
            continue
        if src not in infos:  # (+ the parsed object: once per object, not once per function)
            oi = tuple(build.obj_info(objmap[src]))
            infos[src] = oi + (match.coff(oi[0]),)
        data, secs, syms, parsed = infos[src]
        got = match.extract(addr, parsed, tgt, prefix, exe)
        if isinstance(got, str):
            continue
        mine, theirs, _, fn = got
        sec = secs[fn["sec"] - 1]
        lo, hi = fn["value"], fn["value"] + len(mine)
        uses = collections.defaultdict(set)
        ins = None
        for va, si, typ in sec["rels"]:
            if not lo <= va < hi or si not in syms:
                continue
            k = relocs.name_key(syms[si]["name"])
            name = k[1] if k else syms[si]["name"]
            if name not in partners:
                continue
            if ins is None:
                ins = abicheck.decode(bytes(mine), 0)
            d = decl_of(src, name)
            if not d:
                continue
            kind, width = use_kind(ins, va - lo)
            addend = int.from_bytes(sec["data"][va:va + 4], "little", signed=True) if typ == 6 else 0  # DIR32
            a0 = d[1] + addend
            # unknown extent (address taken, indexed): the whole declaration from the addend on
            uses[name].add((kind, a0, a0 + width) if width else (kind, a0, d[1] + max(d[2] or 1, addend + 1)))
        for n in sorted(uses):
            for m in sorted(partners[n] & set(uses)):
                if n >= m:
                    continue
                dn, dm = decl_of(src, n), decl_of(src, m)
                if not dn or not dm or not overlaps(dn[1:3], dm[1:3]):
                    continue  # this file's declarations of the two names don't overlap
                un, um = uses[n], uses[m]
                if not any(a[1] < b[2] and b[1] < a[2] for a in un for b in um):
                    continue  # the bytes actually touched through the two names are disjoint
                kn, km = {u[0] for u in un}, {u[0] for u in um}
                bad = conflict(un, um)
                ex = next(f"{a[0]} {a[1]:#x}-{a[2]:#x} vs {b[0]} {b[1]:#x}-{b[2]:#x}" for a in sorted(un) for b in sorted(um)
                          if a[1] < b[2] and b[1] < a[2] and (not bad or conflict([a], [b])))
                rows.append((hits.get(addr, 10 ** 9), "WRITE" if bad else "read", addr, src, fn["name"],
                             (n, dn, kn), (m, dm, km), mine == theirs, ex))
    def owner(src):
        lo = file_lo.get(src)
        if lo is None:
            return "?"
        row = unit_starts[bisect.bisect_right(unit_starts, lo) - 1]
        return next((o for a, b, o in own if a <= row <= b), "?")

    rows.sort(key=lambda r: (r[1] != "WRITE", r[0], r[2]))
    c = collections.Counter(r[1] for r in rows)
    lines = [f"# aliascheck: {len(by_file)} pinned data declarations, {len(pairs)} overlapping name pairs; "
             f"functions using both names of a pair: WRITE {c['WRITE']}, read {c['read']}"]
    for ms, kind, addr, src, fname, (n, dn, un), (m, dm, um), same, ex in rows:
        hit = f"{ms} ms" if ms < 10 ** 9 else "not hit"
        d = lambda name, dd, u: (f"{name} [{dd[1]:#x}+{dd[2] or 0:#x}] {'/'.join(sorted(u))} "  # noqa: E731
                                 f"({os.path.relpath(dd[0], ROOT)}:{dd[3]})")
        lines.append(f"{kind:5}  {hit:>9}  {addr:#x} {fname}{' (MATCH)' if same else ''}  {os.path.relpath(src, ROOT)}"
                     f"  owner {owner(src)}  ({ex})\n         {d(n, dn, un)}\n         {d(m, dm, um)}")
    open(out_path, "w").write("\n".join(lines) + "\n")
    print(lines[0])
    print("written", os.path.relpath(out_path, ROOT))
    sys.exit(1 if c["WRITE"] else 0)


if __name__ == "__main__":
    main()
