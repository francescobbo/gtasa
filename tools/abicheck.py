#!/usr/bin/env python3
"""ABI check of our non-matching functions against the original's bytes.

Usage: abicheck.py [--out FILE] [--selftest]      (default out: build/parallel/abicheck.txt)

A behavioural function links by address, so a caller compiled by Rockstar meets our code. Three
things must agree with the original even when the bytes don't (MATCHes are skipped):
  FATAL ret     the set of return forms (`ret` / `ret N`): another N = other argument count or
                calling convention; the caller's stack (and saved registers) end up off by N-N'
  WARN  frame   our locals (sub esp,N / push ecx / __chkstk) are smaller than the original's
  WARN  buffer  our largest ebp-addressed local buffer is smaller than the original's (best effort:
                a buffer is a `lea`/indexed [ebp-X], sized up to the next ebp offset referenced)
  WARN  this    the original reads ecx at entry but ours is not thiscall/fastcall, or vice versa
Return forms and the ecx read come from a recursive descent (objdump decode, jump tables not
followed, so switch-only rets are missed on both sides). Functions whose rets are all tail jumps
are not compared.

Objects: build/exe/obj (read only) where fresh, else compiled into build/abicheck/obj.
Output grouped by file (owner from build/claims.txt via the units.txt row), files and functions in
order of first hit in build/trace/coverage.tsv. Exit 1 if any FATAL.
"""
import bisect, collections, os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "exe"))
sys.path.insert(0, HERE)
import build, match, vtcheck  # noqa: E402

ROOT = match.ROOT
LINE = re.compile(r"^\s*([0-9a-f]+):\t([0-9a-f ]+)\t(.*)$")
EBP_NEG = re.compile(r"\[ebp(?:\+(\w+)\*\d)?-0x([0-9a-f]+)\]")
ECX = re.compile(r"\b(ecx|cx|cl|ch)\b")
WRITE_ONLY = {"mov", "lea", "movzx", "movsx", "pop", "movd"}


def decode(blob, vma):
    """{addr: (len, mnemonic, operands)} by objdump linear sweep."""
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(blob); f.flush()
        out = subprocess.run(["objdump", "-D", "-b", "binary", "-m", "i386", "-M", "intel", "--insn-width=16",
                              f"--adjust-vma={vma:#x}", f.name], capture_output=True, text=True).stdout
    ins = {}
    for l in out.splitlines():
        m = LINE.match(l)
        if m:
            parts = m.group(3).split(None, 1)
            mn = parts[0] if parts else ""
            ops = parts[1] if len(parts) > 1 else ""
            if mn in ("rep", "repz", "repnz", "lock") and ops:  # prefix: keep it, the mnemonic follows
                mn, ops = (ops.split(None, 1) + [""])[:2]
                ops = "ecx," + ops if mn.startswith(("movs", "stos", "cmps", "scas")) else ops
            ins[int(m.group(1), 16)] = (len(m.group(2).split()), mn, ops.split("<")[0].strip())
    return ins


def target(ops):
    m = re.fullmatch(r"0x([0-9a-f]+)", ops)
    return int(m.group(1), 16) if m else None


def reads_ecx(mn, ops):
    # shortcut: push ecx never counts: MSVC pushes it to reserve a local or a float-argument slot anywhere,
    # so passing `this` on by `push ecx` goes unseen
    if not ECX.search(ops) or mn == "push" and ops == "ecx":
        return False
    dst, _, src = ops.partition(",")
    if mn in ("xor", "sub", "sbb") and src.strip() == dst.strip() or mn == "lea" and re.fullmatch(r"ecx,\[ecx(\+0x0)?\]", ops):
        return False  # zeroing idiom / alignment nop
    if ECX.search(src) or ("[" in dst and ECX.search(dst)):
        return True
    if mn in WRITE_ONLY:
        return False
    return True  # dst ecx read-modify-write (add, cmp, test, push, inc, ...)


def analyse(ins, lo, hi):
    """Recursive descent from lo: (ret forms, reads ecx before writing/calling)."""
    rets, ecx_read = set(), False
    seen, todo = set(), [(lo, False)]
    while todo:
        a, clobbered = todo.pop()
        while lo <= a < hi and (a, clobbered) not in seen and a in ins:
            seen.add((a, clobbered))
            n, mn, ops = ins[a]
            if not clobbered and reads_ecx(mn, ops):
                ecx_read = True
            dst = ops.partition(",")[0]
            if mn in ("call", "cpuid") or ECX.fullmatch(dst) and mn not in ("push", "cmp", "test"):
                clobbered = True
            if mn == "ret":
                rets.add(int(ops, 16) if ops else 0)
                break
            if mn.startswith("j"):
                t = target(ops)
                if mn == "jmp":
                    if t is not None:
                        todo.append((t, clobbered))
                    break
                if t is not None:
                    todo.append((t, clobbered))
            if mn in ("int3", "hlt", "ud2"):
                break
            a += n
    return rets, ecx_read


def frame(ins, lo):
    """Bytes of locals below ebp made in the prologue (the EH registration record not counted)."""
    p, size, step = lo, 0, 0
    if ins.get(p, (0, ""))[1:] == ("push", "ebp"):
        p += ins[p][0]
        if ins.get(p, (0, ""))[1:] == ("mov", "ebp,esp"):
            p += ins[p][0]
    pending_eax = None
    while p in ins and step < 12:
        n, mn, ops = ins[p]
        step += 1
        if mn == "push" and ops == "ecx":
            size += 4
        elif mn == "push" and ops.startswith("0x"):  # EH registration (push -1, handler, fs:0): not locals
            pass
        elif mn == "mov" and ops.startswith("eax,fs:"):
            pending_eax = "fs"
        elif mn == "push" and ops == "eax" and pending_eax == "fs":
            pending_eax = None
        elif mn == "mov" and re.fullmatch(r"eax,0x[0-9a-f]+", ops):
            pending_eax = int(ops[4:], 16)
        elif mn == "call" and isinstance(pending_eax, int):  # __chkstk / __alloca_probe
            size += pending_eax; pending_eax = None
        elif mn == "sub" and re.fullmatch(r"esp,0x[0-9a-f]+", ops):
            size += int(ops[4:], 16)
        elif mn == "and" and ops.startswith("esp,"):
            pass
        else:
            break
        p += n
    return size


def largest_buffer(ins, limit):
    """Largest ebp-relative local addressed as a buffer (lea or indexed), sized to the next referenced offset.
    Offsets past the frame (limit) are decoded jump-table data or unrelated, and ignored."""
    offs, bases = set(), set()
    for n, mn, ops in ins.values():
        for m in EBP_NEG.finditer(ops):
            x = int(m.group(2), 16)
            if x > limit:
                continue
            offs.add(x)
            if mn == "lea" or m.group(1):
                bases.add(x)
    above = sorted(offs)
    best = (0, 0)
    for x in bases:
        i = bisect.bisect_left(above, x)
        nxt = above[i - 1] if i else 0
        best = max(best, (x - nxt, x))
    return best  # (size, ebp offset)


def conv(name):
    """Calling-convention letter of a mangled/decorated name: A cdecl, E thiscall, G stdcall, I fastcall."""
    if name.startswith("@"):
        return "I"
    if not name.startswith("?"):
        return "G" if re.search(r"@\d+$", name) else "A"
    i = name.find("@@")
    s = name[i + 2:] if i >= 0 else ""
    if not s:
        return "?"
    if s[0] in "YZ":
        return s[1:2]
    if s[0] in "CDKLST":
        return s[1:2]
    if s[0] in "ABEFIJMNQRUV":
        return s[2:3]
    return "?"


def check(addr, osz, mine, theirs_full, name):
    """[(level, kind, text)] for one function."""
    out = []
    oi, mi = decode(theirs_full, addr), decode(mine, addr)
    orets, oecx = analyse(oi, addr, addr + osz)
    mrets, mecx = analyse(mi, addr, addr + len(mine))
    fmt = lambda s: "/".join("ret" if r == 0 else f"ret {r}" for r in sorted(s))
    if orets and mrets and orets != mrets:
        out.append(("FATAL", "ret", f"original {fmt(orets)}, ours {fmt(mrets)}"))
    of, mf = frame(oi, addr), frame(mi, addr)
    if mf < of:
        out.append(("WARN", "frame", f"locals original {of:#x}, ours {mf:#x}"))
    ob, mb = largest_buffer(oi, of + 16), largest_buffer(mi, mf + 16)
    if ob[0] >= 16 and mb[0] < ob[0]:
        out.append(("WARN", "buffer", f"largest local buffer original {ob[0]:#x} at ebp-{ob[1]:#x}, ours {mb[0]:#x}"
                    + (f" at ebp-{mb[1]:#x}" if mb[0] else "")))
    c = conv(name)
    ours_this = c in "EI" and c != "?"
    if c != "?" and oecx and not ours_this:
        out.append(("WARN", "this", f"original reads ecx at entry, ours is {'cdecl' if c == 'A' else 'stdcall' if c == 'G' else c}"))
    elif c != "?" and ours_this and mecx and not oecx:
        out.append(("WARN", "this", "ours is " + ("thiscall" if c == "E" else "fastcall") + " and reads ecx, the original doesn't"))
    return out


def owners():
    """[(lo, hi, owner)] from build/claims.txt."""
    out = []
    for l in open(os.path.join(ROOT, "build", "claims.txt")):
        m = re.match(r"(\S+)\s+0x([0-9a-f]+)-0x([0-9a-f]+)", l)
        if m:
            out.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1)))
    return out


def unit_starts():
    out = []
    for l in open(os.path.join(ROOT, "units.txt")):
        m = re.match(r"([0-9a-f]{8}) ([0-9a-f]{8})", l)
        if m:
            out.append(int(m.group(1), 16))
    return sorted(out)


def first_hits():
    p = os.path.join(ROOT, "build", "trace", "coverage.tsv")
    out = {}
    if os.path.exists(p):
        for l in list(open(p))[1:]:
            f = l.split("\t")
            out.setdefault(int(f[0], 16), int(f[1]))
    return out


def selftest():
    a = 0x400000
    # stdcall 1 arg, 0x10 locals, reads ecx (thiscall) vs ours: cdecl, 8 locals
    orig = bytes.fromhex("558bec83ec10" "8b4108" "8d45f0" "8945fc" "8be55dc20400")
    ours = bytes.fromhex("558bec83ec08" "8b4508" "8be55dc3")
    r = {(lv, k) for lv, k, _ in check(a, len(orig), ours, orig, "?f@@YAXH@Z")}
    assert r == {("FATAL", "ret"), ("WARN", "frame"), ("WARN", "this")}, r
    # identical shape: nothing; push ecx frame idiom is not an ecx read
    same = bytes.fromhex("558bec51" "8b4508" "8be55dc3")
    assert check(a, len(same), same, same, "?f@@YAXH@Z") == []
    # push ecx frame, then `this` read: reads ecx; push ecx as float slot: doesn't
    a1 = bytes.fromhex("558bec51568bf1" "5e8be55dc3")
    assert analyse(decode(a1, a), a, a + len(a1)) == ({0}, True)
    a2 = bytes.fromhex("558bec" "51d91c24" "e800000000" "5dc3")
    assert analyse(decode(a2, a), a, a + len(a2)) == ({0}, False)
    # tail-call-only function: rets not compared
    assert check(a, 5, bytes.fromhex("e9fbffffff"), bytes.fromhex("e9fbffffff"), "?f@@YAXXZ") == []
    # __chkstk frame + buffer: lea [ebp-0x83c] with next ref at ebp-0x3c -> 0x800 buffer
    big = bytes.fromhex("558bec" "b840080000" "e800000000" "8d85c4f7ffff" "8b45c4" "c9c3")
    small = bytes.fromhex("558bec" "81ec40040000" "8d85c4fbffff" "8b45c4" "c9c3")
    r = {(lv, k) for lv, k, _ in check(a, len(big), small, big, "?f@@YAXXZ")}
    assert r == {("WARN", "frame"), ("WARN", "buffer")}, r
    assert not reads_ecx("xor", "ecx,ecx") and not reads_ecx("lea", "ecx,[ecx+0x0]") and not reads_ecx("push", "ecx")
    assert reads_ecx("mov", "eax,DWORD PTR [ecx+0x8]") and not reads_ecx("mov", "ecx,DWORD PTR [ebp+0x8]")
    assert conv("?Bar@CFoo@@QAEXH@Z") == "E" and conv("?Bar@CFoo@@SAXH@Z") == "A" and conv("_f@8") == "G"
    assert conv("?Vf@CFoo@@UAEXXZ") == "E" and conv("@f@4") == "I"
    print("selftest ok")


def main():
    args = sys.argv[1:]
    if "--selftest" in args:
        return selftest()
    out_path = os.path.join(ROOT, "build", "parallel", "abicheck.txt")
    if "--out" in args:
        out_path = args[args.index("--out") + 1]
    exe = open(match.EXE, "rb").read()
    sizes = {int(l.split("\t")[0], 16): int(l.split("\t")[1]) for l in open(os.path.join(ROOT, "build", "functions.tsv"))}
    order = sorted(sizes)
    vtcheck.SCRATCH = os.path.join(ROOT, "build", "abicheck", "obj")
    objs, failed = vtcheck.objects()
    objmap = dict(objs)
    parsed = {}
    hits, starts, own = first_hits(), unit_starts(), owners()
    per_file = collections.defaultdict(list)
    n_checked = n_skip = 0
    for addr, src, tgt, prefix in sorted(match.annotations()):
        if src not in objmap:
            per_file[src].append((hits.get(addr), addr, "INFO", "compile", "unit failed to compile", ""))
            continue
        if src not in parsed:
            parsed[src] = match.coff(open(objmap[src], "rb").read())
        got = match.extract(addr, parsed[src], tgt, prefix, exe)
        if isinstance(got, str):
            continue
        mine, theirs, _, fn = got
        # Ghidra's size can stop short of the last ret: the original runs to the next function start
        i = bisect.bisect_right(order, addr)
        osz = max(sizes.get(addr, 0), len(mine)) if i == len(order) else order[i] - addr
        if mine == theirs and (match.exe_bytes(exe, addr + len(mine), 1) in (b"\xcc", b"") or addr + len(mine) in sizes):
            n_skip += 1
            continue
        n_checked += 1
        for lv, kind, text in check(addr, osz, bytes(mine), match.exe_bytes(exe, addr, osz), fn["name"]):
            per_file[src].append((hits.get(addr), addr, lv, kind, text, fn["name"]))

    def owner(src):
        lo = min((x[1] for x in per_file[src]), default=0)
        i = bisect.bisect_right(starts, lo) - 1
        row = starts[i] if i >= 0 else lo
        return next((o for a, b, o in own if a <= row <= b), "?")

    key = lambda rows: min((r[0] for r in rows if r[0] is not None), default=10 ** 9)
    count = collections.Counter(r[2] for rows in per_file.values() for r in rows)
    lines = [f"# abicheck: {n_checked} non-matching functions checked, {n_skip} MATCH skipped; "
             f"FATAL {count['FATAL']}, WARN {count['WARN']} (see tools/abicheck.py for the classes)"]
    for src in sorted(per_file, key=lambda s: (key(per_file[s]), s)):
        rows = sorted(per_file[src], key=lambda r: (r[0] if r[0] is not None else 10 ** 9, r[1]))
        lines.append(f"\n== {os.path.relpath(src, ROOT)}  owner {owner(src)}")
        for ms, addr, lv, kind, text, name in rows:
            hit = f"{ms} ms" if ms is not None else "not hit"
            lines.append(f"  {lv:5} {kind:6} {addr:#x}  {hit:>9}  {text}  {name}")
    open(out_path, "w").write("\n".join(lines) + "\n")
    print(lines[0])
    print("written", os.path.relpath(out_path, ROOT))
    sys.exit(1 if count["FATAL"] else 0)


if __name__ == "__main__":
    main()
