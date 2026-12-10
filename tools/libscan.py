#!/usr/bin/env python3
"""Find the functions of a COFF .lib (e.g. libcmt.lib) inside gta-sa.exe.

Usage: libscan.py <lib> [--min 16] [--stats] [--why ADDR] [--sections FILE]
Prints one line per function: addr, size, kind (asm/c/cpp), name, evidence.
--sections writes the accepted sections (addr, size, member, section name, evidence): labels and
SEH blocks inside them have no symbol but are library code too. --why lists the candidates at ADDR.

The linker copies whole sections, so the unit of the search is a code section of a member (all of
it, relocated fields masked), not one symbol. A place in the exe where a section's bytes fit is a
candidate. Each relocation of a candidate also says where its target symbol has to be
("claim": `_memcpy` = 0x855f40). Candidates are accepted in rounds, strongest evidence first:

  unique  the bytes fit in one place only, no other member has the same bytes, >= --min bytes
  ref     an accepted function's relocation names a symbol at this address, and this candidate
          defines that symbol exactly there (tells memcpy from memmove, fopen from _wfopen,
          finds short functions and statics)
  chain   as unique, after the candidates with an impossible callee chain are gone: `_fopen` and
          `__wfopen` both fit at 0x856e69, but only one callee chain ends in bytes that fit
  callee  short or common bytes, but one place only agrees with accepted claims (its callee is
          known and sits where this place calls)
  order   k sections of one member with the same bytes, and the same k places: in section order
  member  another section of the same member is accepted (a member is linked whole), and this is
          the only place left where the section fits without contradicting an accepted claim
  claims  every relocation target of this candidate is confirmed by accepted sections and it has one
          place left; rivals at the address have an unconfirmed target (same code, another class)
  copy    as claims, but several such candidates differ in name only. One is taken: the name may be a
          twin's (tools that need names skip these)

Copies of one function in several members (COMDATs, shared helpers: same size, same global names,
same claims) count as one candidate. A claim also fails when it puts a code symbol inside an
accepted section that does not define it.
A claim on `__imp__X@N` at an import slot of another function fails too (access / _waccess).
A candidate whose claims contradict accepted ones, or that overlaps an accepted section, is out.
Static functions have no global name: they print as `member.obj:name`.
"""
import bisect, collections, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from match import pe_sections, EXE
import relocs

KIND = {0x9e: "asm", 0xaa: "c", 0xab: "cpp"}  # VS2010 prodids (Masm1000/Utc1600_C/CPP)
DIR32, DIR32NB, REL32 = 6, 7, 0x14
CAP = 4096


def members(lib):
    """(member name, COFF bytes) of every i386 object."""
    d = open(lib, "rb").read()
    assert d[:8] == b"!<arch>\n"
    off, longnames = 8, b""
    while off + 60 <= len(d):
        name = d[off:off + 16].decode(errors="replace").strip()
        size = int(d[off + 48:off + 58])
        body = d[off + 60:off + 60 + size]
        if name == "//":
            longnames = body
        elif name != "/" and body[:2] == b"\x4c\x01":
            if name.startswith("/") and name[1:].isdigit():
                s = int(name[1:])
                name = longnames[s:longnames.index(b"\0", s)].decode(errors="replace")
            yield os.path.basename(name.rstrip("/").replace("\\", "/")), body
        off += 60 + size + (size & 1)


def coff(data):
    """Sections (data, relocations by raw symbol index) and symbols by raw index."""
    nsec = struct.unpack_from("<H", data, 2)[0]
    symptr, nsym = struct.unpack_from("<II", data, 8)
    secs = []
    for i in range(nsec):
        off = 20 + i * 40
        name = data[off:off + 8].rstrip(b"\0").decode(errors="replace")
        size, raw, relptr = struct.unpack_from("<III", data, off + 16)
        nrel = struct.unpack_from("<H", data, off + 32)[0]
        flags = struct.unpack_from("<I", data, off + 36)[0]
        rels = [struct.unpack_from("<IIH", data, relptr + j * 10) for j in range(nrel)]
        secs.append(dict(name=name, data=data[raw:raw + size] if raw else b"", rels=rels, code=bool(flags & 0x20)))
    strtab = symptr + nsym * 18
    syms, i = {}, 0
    while i < nsym:
        off = symptr + i * 18
        raw = data[off:off + 8]
        if raw[:4] == b"\0\0\0\0":
            s = strtab + struct.unpack_from("<I", raw, 4)[0]
            name = data[s:data.index(b"\0", s)].decode(errors="replace")
        else:
            name = raw.rstrip(b"\0").decode(errors="replace")
        value, secno, typ, cls, naux = struct.unpack_from("<IhHBB", data, off + 8)
        syms[i] = dict(name=name, value=value, sec=secno, func=(typ >> 4) == 2, cls=cls, naux=naux)
        i += 1 + naux
    return secs, syms


class Cand:
    """One place (addr) in the exe where section `sec` of member `mem` fits."""
    __slots__ = ("mem", "sec", "addr", "size", "claims", "defs", "ok")


def load(lib, text, va):
    """All candidates, with the claims their relocations make."""
    objs, cands, wild, incode = {}, [], set(), set()  # incode: symbols defined in code; wild: those of sections with too many places to list
    u32 = lambda b, o: struct.unpack_from("<I", b, o)[0]
    for mi, (mname, body) in enumerate(members(lib)):
        secs, syms = coff(body)
        comp = next((s["value"] for s in syms.values() if s["name"] == "@comp.id"), 0)
        key = (mi, mname)
        objs[key] = dict(secs=secs, syms=syms, kind=KIND.get(comp >> 16, f"id{comp >> 16}"))
        for si, sec in enumerate(secs, 1):
            blob = sec["data"]
            if not sec["code"]:
                continue
            here = [symkey(key, idx, sy) for idx, sy in syms.items() if sy["sec"] == si and sy["cls"] in (2, 3)]
            incode.update(here)
            if len(blob) < 2:
                wild.update(here)
                continue
            mask = bytearray(len(blob))
            for r, _, typ in sec["rels"]:
                if typ in (DIR32, DIR32NB, REL32):
                    mask[r:r + 4] = b"\1\1\1\1"
            # the longest unmasked run finds the places, the full masked compare confirms them
            runs = [(m.end() - m.start(), m.start()) for m in re.finditer(rb"\0+", bytes(mask))]
            if not runs:
                continue
            rl, ro = max(runs)
            needle, places, p = blob[ro:ro + rl], [], -1
            keep = [i for i in range(len(blob)) if not mask[i]]
            while True:
                p = text.find(needle, p + 1)
                if p < 0:
                    break
                s = p - ro
                if s >= 0 and s + len(blob) <= len(text) and all(text[s + i] == blob[i] for i in keep):
                    places.append(s)
                if len(places) > CAP:  # a pattern this common says nothing by its bytes
                    break
            if len(places) > CAP:
                wild.update(here)
                continue
            for s in places:
                c = Cand()
                c.mem, c.sec, c.addr, c.size, c.ok = key, si, va + s, len(blob), True
                c.defs = {}  # symbol key -> address, for the symbols this section defines
                for idx, sy in syms.items():
                    if sy["sec"] == si and sy["cls"] in (2, 3):
                        c.defs[symkey(key, idx, sy)] = c.addr + sy["value"]
                c.claims = {}  # symbol key -> address, for the targets of its relocations
                for r, idx, typ in sec["rels"]:
                    sy = syms.get(idx)
                    if sy is None or typ not in (DIR32, REL32):
                        continue
                    add, val = u32(blob, r), u32(text, s + r)
                    t = (val - add if typ == DIR32 else val + c.addr + r + 4 - add) & 0xffffffff
                    k = symkey(key, idx, sy)
                    if c.claims.setdefault(k, t) != t or c.defs.get(k, t) != t:
                        c.ok = False  # the place contradicts itself
                cands.append(c)
    return objs, cands, wild, incode


def symkey(mem, idx, sy):
    """Global symbols are one name for the whole lib; anything else belongs to its member."""
    return sy["name"] if sy["cls"] == 2 else (mem, idx)


def solve(objs, cands, wild, incode, minlen, iat):
    known = {}  # symbol key -> address
    taken = []  # sorted (start, end) of accepted sections
    placed = {}  # (mem, sec) -> candidate
    why = {}
    by_addr = collections.defaultdict(list)
    by_sec = collections.defaultdict(list)
    for c in cands:
        by_addr[c.addr].append(c)
        by_sec[(c.mem, c.sec)].append(c)

    def free(c):
        i = bisect.bisect_right(taken, (c.addr, 1 << 40))
        return not (i and taken[i - 1][1] > c.addr) and not (i < len(taken) and taken[i][0] < c.addr + c.size)

    def foreign(k, a):
        """A code symbol claimed inside an accepted section that does not define it there."""
        if k in known or k not in incode or k in wild:
            return False
        i = bisect.bisect_right(taken, (a, 1 << 40))
        return bool(i) and taken[i - 1][1] > a

    def imports(k, a):
        """`__imp__GetFileAttributesA@4` claimed at an import slot of another function."""
        return isinstance(k, str) and k.startswith("__imp_") and a in iat and re.sub(r"@\d+$", "", k[6:]).lstrip("_") != iat[a][1].lstrip("_")

    def fits(c):
        return (c.ok and not any(imports(k, a) for k, a in c.claims.items()) and (c.mem, c.sec) not in placed and free(c)
                and all(known.get(k, a) == a for k, a in c.claims.items())
                and all(known.get(k, a) == a for k, a in c.defs.items())
                and not any(foreign(k, a) for k, a in c.claims.items()))

    def same(c, o):
        """Two members carry the same function (COMDAT copies, shared helpers): either one will do."""
        g = lambda d: sorted((k, a) for k, a in d.items() if isinstance(k, str))
        return c.size == o.size and g(c.defs) == g(o.defs) and g(c.claims) == g(o.claims) and bool(g(c.defs))

    # A claim on a symbol that the lib defines in code needs a live candidate that defines it there:
    # `_fopen` at 0x856e69 claims `__fsopen` = 0x856dad, `__wfopen` claims `__wfsopen` = 0x856dad, and
    # only one of the two has bytes that fit at 0x856dad. Pruned to a fixed point.
    live = set()

    def prune():
        live.clear()
        live.update(id(c) for c in cands if fits(c) or placed.get((c.mem, c.sec)) is c)
        while True:
            have = collections.defaultdict(set)
            for c in cands:
                if id(c) in live:
                    for k, a in c.defs.items():
                        have[k].add(a)
            dead = [c for c in cands if id(c) in live and placed.get((c.mem, c.sec)) is not c
                    and any(k in incode and k not in wild and k not in known and a not in have[k] for k, a in c.claims.items())]
            if not dead:
                return
            live.difference_update(id(c) for c in dead)

    def alone(c):
        """c is the one live place of its section and the one live candidate at its address."""
        return (id(c) in live and fits(c)
                and not any(id(o) in live and o is not c for o in by_sec[(c.mem, c.sec)])
                and not any(id(o) in live and o is not c and not same(c, o) for o in by_addr[c.addr]))

    def accept(c, reason):
        placed[(c.mem, c.sec)] = c
        why[(c.mem, c.sec)] = reason
        bisect.insort(taken, (c.addr, c.addr + c.size))
        known.update(c.defs)
        known.update(c.claims)

    # 1: the bytes fit in one place, and no other member's section has the same bytes at that place
    for c in cands:
        if c.size >= minlen and len(by_sec[(c.mem, c.sec)]) == 1 and len(by_addr[c.addr]) == 1 and fits(c):
            accept(c, "unique")
    changed = True
    while changed:
        changed = False
        prune()
        # 1b: the same, after the candidates with an impossible callee chain are gone
        for c in cands:
            if c.size >= minlen and alone(c):
                accept(c, "chain")
                changed = True
        if changed:
            continue
        # 2b: short or common bytes, but one place only agrees with an accepted claim
        for c in cands:
            # 8: not a 6-byte import thunk. A 6-byte `jmp [table + N]` is fine: its claim on the table (value
            # minus addend) fits one N only (D3DX: `jmp [g_D3DXFastTable + N]`, one stub per API function)
            if (c.size >= 8 or (c.size >= 6 and c.claims and not any(str(k).startswith("__imp_") or "__imp_" in str(k) for k in c.claims))) \
                    and alone(c) and any(known.get(k) == a for k, a in c.claims.items()):
                accept(c, "callee")
                changed = True
        if changed:
            continue
        # 2: an accepted relocation names a symbol that this candidate defines exactly there
        for c in cands:
            if id(c) in live and fits(c) and any(known.get(k) == a for k, a in c.defs.items()):
                accept(c, "ref")
                changed = True
        if changed:
            continue
        # 2c: k sections of one member have the same bytes and the same k places, and nothing else
        # fits there: a member's sections keep their order in the exe
        groups = collections.defaultdict(list)
        for (mem, sec), cs in by_sec.items():
            left = sorted((c.addr, id(c)) for c in cs if id(c) in live and fits(c))
            if len(left) > 1 and (mem, sec) not in placed:
                groups[(mem, tuple(a for a, _ in left))].append(sec)
        for (mem, addrs), secs in groups.items():
            if len(secs) != len(addrs) or len({objs[mem]["secs"][x - 1]["name"] for x in secs}) != 1 or len(objs[mem]["secs"][secs[0] - 1]["data"]) < minlen:
                continue
            pick = [next(c for c in by_sec[(mem, x)] if c.addr == a) for x, a in zip(sorted(secs), addrs)]
            if all(id(o) not in live or o.mem == mem for a in addrs for o in by_addr[a]) and all(fits(c) for c in pick):
                for c in pick:
                    if fits(c):
                        accept(c, "order")
                        changed = True
        if changed:
            continue
        # 3: the member is linked, and one place is left for this section
        linked = {m for m, _ in placed}
        for (mem, sec), cs in by_sec.items():
            if mem not in linked or (mem, sec) in placed:
                continue
            left = [c for c in cs if id(c) in live and fits(c)]
            if len(left) == 1 and left[0].size >= minlen:
                if alone(left[0]):
                    accept(left[0], "member")
                    changed = True
                    break
        if changed:
            continue
        # 4: at one address, the candidates whose every relocation target is confirmed by accepted sections
        # (a constructor whose vtable an accepted caller already pinned), each with no other place left.
        # A rival with an unconfirmed target (the same code for another class) loses. If the confirmed ones
        # are one function under one name: "claims". If they differ in name only (two constructors with the
        # same code), the bytes are library code whichever is linked: one is taken, "copy", and the printed
        # name may be a twin's.
        for a0, cs in sorted(by_addr.items()):
            left = [c for c in cs if id(c) in live and fits(c) and c.claims and all(known.get(k) == t for k, t in c.claims.items())]
            if not left or len({c.size for c in left}) != 1 or left[0].size < 8:
                continue
            if any(o is not c and id(o) in live and fits(o) for c in left for o in by_sec[(c.mem, c.sec)]):
                continue
            left.sort(key=lambda c: (c.mem not in linked, str(c.mem), c.sec))
            accept(left[0], "claims" if all(same(left[0], o) for o in left[1:]) else "copy")
            changed = True
    return placed, why, known


def functions(objs, placed, why):
    """(addr, size, kind, name, evidence) of the functions in the accepted sections."""
    out = {}
    for (mem, si), c in placed.items():
        o = objs[mem]
        inside = sorted((sy["value"], idx) for idx, sy in o["syms"].items()
                        if sy["sec"] == si and sy["cls"] in (2, 3, 6) and not (sy["cls"] == 3 and sy["naux"] and not sy["func"] and sy["value"] == 0))
        offs = sorted({v for v, _ in inside})
        for v, idx in inside:
            sy = o["syms"][idx]
            if sy["cls"] == 6 or (sy["cls"] == 3 and not sy["func"] and o["kind"] != "asm"):
                continue
            j = bisect.bisect_right(offs, v)
            size = (offs[j] if j < len(offs) else c.size) - v
            name = sy["name"] if sy["cls"] == 2 else f"{mem[1]}:{sy['name']}"
            out[(c.addr + v, name)] = (c.addr + v, size, o["kind"], name, why[(mem, si)])
    return sorted(out.values())


def main():
    lib = sys.argv[1]
    minlen = int(sys.argv[sys.argv.index("--min") + 1]) if "--min" in sys.argv else 16
    exe = open(EXE, "rb").read()
    name, va, size, raw = next(s for s in pe_sections(exe) if s[0] == ".text")
    text = exe[raw:raw + size]
    objs, cands, wild, incode = load(lib, text, va)
    placed, why, known = solve(objs, cands, wild, incode, minlen, relocs.Exe(EXE).iat)
    if "--why" in sys.argv:
        a = int(sys.argv[sys.argv.index("--why") + 1], 16)
        for c in cands:
            if c.addr <= a < c.addr + c.size:
                state = why.get((c.mem, c.sec)) if placed.get((c.mem, c.sec)) is c else "-"
                bad = [(k if isinstance(k, str) else f"{k[0][1]}#{k[1]}", hex(t), hex(known[k]))
                       for k, t in list(c.claims.items()) + list(c.defs.items()) if known.get(k, t) != t]
                print(f"{c.addr:#x}+{c.size:<5} {c.mem[1]} sec {c.sec}: {state}  places {sum(1 for o in cands if (o.mem, o.sec) == (c.mem, c.sec))}"
                      + (f"  contradicts {bad[:3]}" if bad else ""))
        return
    rows = functions(objs, placed, why)
    if "--stats" in sys.argv:
        print(collections.Counter(why.values()), "sections;", len(rows), "functions at", len({r[0] for r in rows}), "addresses;",
              sum(e - s for s, e in sorted((c.addr, c.addr + c.size) for c in placed.values())), "bytes", file=sys.stderr)
    if "--sections" in sys.argv:  # every byte of an accepted section is library code, named or not
        with open(sys.argv[sys.argv.index("--sections") + 1], "w") as f:
            for c in sorted(placed.values(), key=lambda c: c.addr):
                f.write(f"{c.addr:#x} {c.size:6} {c.mem[1]} {objs[c.mem]['secs'][c.sec - 1]['name']} {why[(c.mem, c.sec)]}\n")
    for a, size, kind, name, ev in rows:
        print(f"{a:#x} {size:6} {kind:4} {name}  {ev}")


if __name__ == "__main__":
    main()
