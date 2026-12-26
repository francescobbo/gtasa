#!/usr/bin/env python3
"""Call targets of every non-matching function: ours vs the original's.

Usage: calldiff.py [addr] [--all]   (default: only functions with a difference; writes build/calldiff.tsv)

For each annotated function that does not MATCH, collects the direct call/jmp targets (outside the
function) in the original's bytes and the REL32 call/jmp relocations in ours, resolved to addresses the
way relocs.py does (annotation, `// 0x` decl comment, libcmt). Reports per target:
  MISSING  the original calls it, ours doesn't   (ours inlines it -> noinline; or a lost call = behaviour bug)
  EXTRA    ours calls it, the original doesn't   (the original inlines it -> __forceinline / write it inline;
           or a wrong callee)
  COUNT    both call it, a different number of times
  UNRESOLVED  ours calls a name with no known address
Targets defined in the same source file are marked `[unit]` (an inlining decision you control there).
"""
import collections, os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match
import relocs as R

ROOT = match.ROOT
REL32 = 0x14
# CRT helpers relocs.py's libcmt list doesn't name (addresses: matched call sites, tools/exe/build.py)
CRT = {"__CIsqrt": 0x853d40, "__ftol2_sse": 0x853e30, "__ftol2": 0x853e30, "__CIsin": 0x854480,
       "__CIcos": 0x854350, "__CIasin": 0x8545b0, "__CIatan": 0x854700, "__CIacos": 0x854db0, "__CIlog10": 0x855090,
       "__CItan": 0x857060, "_ceil": 0x857830, "_floor": 0x853c10, "_memcpy": 0x855f40, "_modf": 0x856ed0, "_atoi": 0x854fa2, "__CIlog": 0x858970, "_printf": 0x853aab, "_fopen": 0x856e69, "_atof": 0x858119, "??_V@YAXPAX@Z": 0x8533b5, "__CIatan2": 0x8547ea, "__CIpow": 0x854b20,
       "??3@YAXPAX@Z": 0x8534bd, "??2@YAPAXI@Z": 0x8535ae, "_sscanf": 0x854a49, "__stricmp": 0x8559f4,
       "_memmove": 0x856580, "??_U@YAPAXI@Z": 0x852ef2}
SIZES = {}
for _l in open(os.path.join(ROOT, "build", "functions.tsv")):
    _a, _s, _ = _l.split("\t")
    SIZES[int(_a, 16)] = int(_s)


def _ends_with_ret(raw, addr):
    """True when the last real instruction in the declared range is a return.

    Ghidra's size can include the return and the padding after it; extending past that
    reads the next function or a jump table (CollectParameters 0x468fa0, the
    RemoveAll<CPed*> thunk at 0x54ecb0).
    """
    lines = list(match.disasm(raw, addr))
    for line in reversed(lines):
        if "\t" not in line:
            continue
        body = line.rsplit("\t", 1)[-1].strip()
        if body == "nop" or body.startswith("nop ") or body.startswith("int3"):
            continue
        return body == "ret" or body.startswith("ret ")
    return False


def _jump_table_after(raw, addr, size):
    """True when the bytes after the declared function size are a switch table.

    ``raw`` is the bytes immediately after ``addr + size``. A switch table is two or
    more consecutive 4-byte targets inside [addr, addr+size). Reading it as code
    invents calls: CollectParameters 0x468fa0 has its table at 0x469128 with entries
    such as 0x468fe8, which a linear decoder reads as ``call 0x146d7c0``. Skip
    nop/int3 padding before testing.
    """
    i = 0
    while i < len(raw) and raw[i] in (0x90, 0xCC):
        i += 1
    hits = 0
    while i + 4 <= len(raw):
        v = struct.unpack_from("<I", raw, i)[0]
        if not addr <= v < addr + size:
            break
        hits += 1
        i += 4
    return hits >= 2


def orig_targets(exe, addr, n):
    """Direct call/jmp targets outside [addr, addr+n) in the original's bytes."""
    out = collections.Counter()
    for l in match.disasm(bytes(match.exe_bytes(exe.data, addr, n)), addr):
        m = re.search(r"\b(call|jmp)\s+0x([0-9a-f]+)$", l)
        if m:
            t = int(m.group(2), 16)
            if t == addr or not addr <= t < addr + n:  # self-recursion counts
                out[t] += 1
    return out


def main():
    args = sys.argv[1:]
    show_all = "--all" in args
    args = [a for a in args if a != "--all"]
    only = int(args[0], 16) if args else None
    exe = R.Exe(match.EXE)
    found = sorted(match.annotations())
    if only is not None:
        srcs = {s for a, s, *_ in found if a == only}
        found = [x for x in found if x[1] in srcs]
    units, defined_in = {}, {}
    for addr, src, *_ in found:
        defined_in[addr] = src
        if src not in units:
            units[src] = R.Unit(src)
    ck = R.Checker(exe)
    rows = []
    for addr, src, target, prefix in found:
        u = units[src]
        if not u.parsed:
            continue
        got = match.extract(addr, u.parsed, target, prefix, exe.data)
        if isinstance(got, str):
            continue
        mine, theirs, _, fnsym = got
        ck.known[fnsym["name"]] = addr
        rows.append((addr, src, u, fnsym, mine, theirs))
    starts = match._starts()
    out = open(os.path.join(ROOT, "build", "calldiff.tsv"), "w")
    out.write("addr\tpct\tsrc\tfunction\tkind\ttarget\tours\torig\tnote\n")
    totals = collections.Counter()
    for addr, src, u, fnsym, mine, theirs in rows:
        if only is not None and addr != only:
            continue
        if mine == theirs:
            continue
        pct = 100 * sum(a == b for a, b in zip(mine, theirs)) / len(mine)
        size = SIZES.get(addr, len(theirs))  # the original's own size, not ours
        nxt = min((s for s in starts if addr < s < addr + size), default=None)
        if nxt:
            size = nxt - addr  # Ghidra sometimes merges the next function: stop at the next known start
        else:
            # Ghidra's size is sometimes short (0x46a3a0 by 6 bytes, 0x768e40 by 26): run on to the next known start
            # when the bytes after the size are code, not the int3 padding, and trim the padding at the end.
            after = min((s for s in starts if s >= addr + size), default=None)
            if after and after - (addr + size) < 0x100:
                tail = bytes(match.exe_bytes(exe.data, addr + size, after - (addr + size)))
                if (tail and tail[0] != 0xCC
                        and not _ends_with_ret(bytes(match.exe_bytes(exe.data, addr, size)), addr)
                        and not _jump_table_after(tail, addr, size)):
                    size = after - addr
                    while size > 1 and bytes(match.exe_bytes(exe.data, addr + size - 1, 1)) == b"\xcc":
                        size -= 1
        orig = orig_targets(exe, addr, size)
        ours, unresolved = collections.Counter(), collections.Counter()
        sec = u.parsed[0][fnsym["sec"] - 1]
        start = fnsym["value"]
        for va, si, t in sec["rels"]:
            if t != REL32 or not start <= va < start + len(mine) or va == 0:
                continue
            if sec["data"][va - 1] not in (0xE8, 0xE9):
                continue
            name = u.syms[si]["name"]
            # A direct self-call is real recursion: orig_targets counts it (t == addr),
            # so do not skip relocations that name the current function.
            addrs = {CRT[name]} if name in CRT else ck.known_addr(name)[0]
            if addrs:
                # overloads share a name key: prefer the address the original calls here
                hit = [a for a in addrs if a in orig]
                ours[min(hit or addrs)] += 1
            else:
                unresolved[name] += 1
        diffs = []
        for t in sorted(set(orig) | set(ours)):
            o, m = orig.get(t, 0), ours.get(t, 0)
            if o == m:
                continue
            kind = "MISSING" if m == 0 else "EXTRA" if o == 0 else "COUNT"
            note = "[unit]" if defined_in.get(t) == src else ""
            diffs.append((kind, f"{t:#x}", m, o, note))
        for name, c in unresolved.items():
            diffs.append(("UNRESOLVED", name, c, 0, ""))
        if not diffs and not show_all:
            continue
        print(f"{addr:#x}  {pct:5.1f}%  {fnsym['name']}  ({os.path.relpath(src, ROOT)})")
        for kind, t, m, o, note in diffs:
            totals[kind] += 1
            print(f"    {kind:10} {t}  ours {m}, original {o} {note}")
            out.write(f"{addr:#x}\t{pct:.1f}\t{os.path.relpath(src, ROOT)}\t{fnsym['name']}\t{kind}\t{t}\t{m}\t{o}\t{note}\n")
    print("\n" + ", ".join(f"{k} {v}" for k, v in totals.most_common()) + "  (written build/calldiff.tsv)")


if __name__ == "__main__":
    main()
