#!/usr/bin/env python3
"""Stack-slot map of one non-matching function: which of our variables sits where the original has what.

Usage: stackmap.py <addr> [--src FILE] [--all]
       stackmap.py <addr> --try FILE [FILE ...]

Compiles the function's unit with /FAs (the listing names every stack slot: `_damping$`, `$T123`
compiler temps, `tv123` spills) and aligns our instructions with the original's. For each original
[ebp-X] slot it prints which named variables of ours the aligned instructions use, at which offset and
source line. `agree` = aligned stack operands at the same offset. --all also lists slots that agree.

--try scores variant copies of the unit (each FILE replaces the function's source file) in parallel:
size, frame, instruction alignment, alignment counting operands (stack offsets ignored), slot agreement.
Objects and listings go to build/stackmap/.
"""
import collections, concurrent.futures, difflib, os, re, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match as M  # noqa: E402

OUT = os.path.join(M.ROOT, "build", "stackmap")
EXE = open(os.path.expanduser(os.environ.get("GTA_EXE", "~/Projects/gta-sa/gta-sa.exe")), "rb").read()
EBP = re.compile(r"\[ebp([+-]0x[0-9a-f]+)\]")


def find(addr):
    for a, src, target, prefix in M.annotations():
        if a == addr:
            return src, target, prefix
    sys.exit(f"{addr:#x}: no annotation")


def disasm(blob):
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(bytes(blob)); f.flush()
        o = subprocess.run(["objdump", "-D", "-b", "binary", "-m", "i386", "-M", "intel", f.name],
                           capture_output=True, text=True).stdout
    out = []
    for l in o.splitlines():
        m = re.match(r"\s+([0-9a-f]+):\t[^\t]*\t(.+)", l)
        if m:
            ins = m.group(2).strip()
            if ins == "nop" or ins.startswith("lea    esp,[esp+0x0]") or ins.startswith("xchg   ax,ax"):
                continue  # alignment padding
            out.append((int(m.group(1), 16), ins))
    return out


def norm(ins, stack=True):
    ins = re.sub(r"^(j\w+|call|loop\w*)\s+0x[0-9a-f]+$", r"\1 T", ins)
    ins = re.sub(r"0x[0-9a-f]{5,}", "A", ins)
    return EBP.sub("[ebp-S]", ins) if not stack else ins


def build(src, target, prefix, tag):
    d = os.path.join(OUT, tag)
    os.makedirs(d, exist_ok=True)
    lst = os.path.join(d, "unit.asm")
    parsed, msgs = M.compile_unit(src, M.DEFAULT_FLAGS + " /FAs /Fa" + M.win(lst), obj=os.path.join(d, "unit.obj"))
    if parsed is None:
        return None, "\n".join(msgs)
    got = M.extract(ADDR, parsed, target, prefix, EXE)
    if isinstance(got, str):
        return None, got
    mine, _, _, fn = got
    return (bytes(mine), fn["name"], lst), None


def listing(lst, name):
    """Instructions of `name` in the /FAs listing: (mnemonic, stack symbol or None, source line)."""
    out, line, inside = [], 0, False
    for l in open(lst, errors="replace"):
        if l.startswith(name + "\tPROC") or l.startswith(name + " PROC"):
            inside = True
            continue
        if inside and (l.startswith(name + "\tENDP") or l.startswith(name + " ENDP")):
            break
        if not inside:
            continue
        m = re.match(r"; (\d+)\s+:", l)
        if m:
            line = int(m.group(1))
            continue
        if not l.startswith("\t") or l.strip().startswith(";"):
            continue
        parts = l.strip().split(None, 1)
        if not parts or parts[0] in ("npad", "ALIGN", "DD", "DB"):
            continue
        sym = re.search(r"([\w$@?]+)\[ebp(?:[+-]\d+)?\]", parts[1] if len(parts) > 1 else "")
        out.append((parts[0].lower(), sym.group(1) if sym else None, line))
    return out


def analyse(src, target, prefix, tag="main"):
    res, err = build(src, target, prefix, tag)
    if err:
        return None, err
    mine, name, lst = res
    orig = disasm(ORIG)
    ours = disasm(mine)
    a_m = [i.split()[0] for _, i in orig]
    b_m = [i.split()[0] for _, i in ours]
    sm = difflib.SequenceMatcher(None, a_m, b_m, autojunk=False)
    full = difflib.SequenceMatcher(None, [norm(i, False) for _, i in orig], [norm(i, False) for _, i in ours],
                                   autojunk=False)
    frame = next((int(m.group(1), 16) for _, i in ours[:12] for m in [re.match(r"sub\s+esp,(0x[0-9a-f]+)", i)] if m), 0)
    return dict(orig=orig, ours=ours, sm=sm, lst=lst, name=name, size=len(mine), frame=frame,
                mnem=sm.ratio() * 100, full=full.ratio() * 100), None


def our_syms(r):
    """Our instruction index -> (mnemonic, stack symbol or None, source line) from the /FAs listing."""
    lst = listing(r["lst"], r["name"])
    ours, orig = r["ours"], r["orig"]
    # our disassembly <-> listing (same code, so near-identical mnemonic sequences)
    lm = difflib.SequenceMatcher(None, [i.split()[0] for _, i in ours], [m for m, _, _ in lst], autojunk=False)
    sym = {}
    for op, i1, i2, j1, j2 in lm.get_opcodes():
        if op == "equal":
            for k in range(i2 - i1):
                sym[i1 + k] = lst[j1 + k]
    return sym


def slot_pairs(r):
    """(orig offset, our offset, our symbol, line) for every aligned instruction pair using one stack slot."""
    sym, orig, ours = our_syms(r), r["orig"], r["ours"]
    out = []
    for op, i1, i2, j1, j2 in r["sm"].get_opcodes():
        if op != "equal":
            continue
        for k in range(i2 - i1):
            x = EBP.findall(orig[i1 + k][1]); y = EBP.findall(ours[j1 + k][1])
            if len(x) == 1 and len(y) == 1:
                s = sym.get(j1 + k, (None, None, 0))
                out.append((int(x[0], 16), int(y[0], 16), s[1] or "?", s[2]))
    return out


def report(r, show_all):
    pairs = slot_pairs(r)
    agree = sum(o == m for o, m, _, _ in pairs)
    print(f"size {r['size']} (orig {len(ORIG)})  frame {r['frame']:#x}  mnem {r['mnem']:.2f}%  full {r['full']:.2f}%  "
          f"slots agree {agree}/{len(pairs)} = {100 * agree / max(len(pairs), 1):.1f}%")
    by = collections.defaultdict(list)
    for o, m, s, ln in pairs:
        by[o].append((m, s, ln))
    print(f"\n{'orig':>7}  {'agree':>7}  ours (offset name@line x uses)")
    for o in sorted(by):
        uses = by[o]
        ok = sum(m == o for m, _, _ in uses)
        if ok == len(uses) and not show_all:
            continue
        c = collections.Counter((m, s) for m, s, _ in uses)
        lines = collections.defaultdict(set)
        for m, s, ln in uses:
            lines[(m, s)].add(ln)
        desc = ", ".join(f"{m:+#x} {s}@{min(lines[k])}x{n}" for k, n in c.most_common(4) for m, s in [k])
        print(f"{o:+#7x}  {ok:>3}/{len(uses):<3}  {desc}")


def orig_bytes(addr, args=(), exe=None):
    """Use --end or Ghidra's extent, extending a cut epilogue to padding.
    For a hand-annotated start that Ghidra missed, stop at padding or the next known start."""
    if exe is None:
        exe = open(EXE, "rb").read() if isinstance(EXE, str) else EXE
    if "--end" in args:
        return bytes(M.exe_bytes(exe, addr, int(args[args.index("--end") + 1], 16) - addr))
    size = next((int(l.split("\t")[1]) for l in open(os.path.join(M.ROOT, "build", "functions.tsv"))
                 if l.startswith(f"{addr:08x}\t")), None)
    if size is None:
        starts = M._starts()
        if addr not in starts:
            sys.exit(f"{addr:#x} has no known function start")
        section_end = next(va + length for _, va, length, _ in M.pe_sections(exe) if va <= addr < va + length)
        end = min((a for a in starts if addr < a < section_end), default=section_end)
        blob = bytes(M.exe_bytes(exe, addr, end - addr))
        padding = next((o for o, i in disasm(blob) if i.startswith("int3")), len(blob))
        return blob[:padding]
    blob = bytes(M.exe_bytes(exe, addr, size + 256))
    ins = disasm(blob)
    last = [i for o, i in ins if o < size][-1]
    if not re.match(r"(ret|jmp|int3)", last):  # cut mid-code: run on to the int3 padding or the next start
        nxt = min((a - addr for a in M._starts() if a > addr), default=len(blob))
        end = next((o for o, i in ins if o >= size and (i.startswith("int3") or o >= nxt)), None)
        if end is not None and end - size <= 16:  # longer = probably a neighbour Ghidra missed: keep its size
            return blob[:end]
    return blob[:size]


def main():
    global ADDR, ORIG
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    ADDR = int(args[0], 16)
    src, target, prefix = find(ADDR)
    ORIG = orig_bytes(ADDR, args)
    if "--src" in args:
        src = os.path.abspath(args[args.index("--src") + 1])
    if "--try" in args:
        files = args[args.index("--try") + 1:]

        def one(f):
            r, err = analyse(os.path.abspath(f), target, prefix, tag=re.sub(r"\W", "_", os.path.abspath(f))[-60:])
            if err:
                return f"{f}: {err.splitlines()[0] if err else '?'}"
            p = slot_pairs(r)
            ag = 100 * sum(o == m for o, m, _, _ in p) / max(len(p), 1)
            return f"{r['size']:6d} {r['frame']:#6x} {r['mnem']:6.2f} {r['full']:6.2f} {ag:6.1f}  {f}"
        print(f"{'size':>6} {'frame':>6} {'mnem':>6} {'full':>6} {'slots':>6}  file")
        with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
            for line in ex.map(one, files):
                print(line)
        return
    r, err = analyse(src, target, prefix)
    if err:
        sys.exit(err)
    report(r, "--all" in args)


if __name__ == "__main__":
    main()
