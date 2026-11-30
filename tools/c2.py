#!/usr/bin/env python3
"""c2scope (MSVC back-end tracer, ported to our c2.dll 16.00) for one function by address, or a scan.

Usage: c2.py <addr> slots [--search] [ARGS]     stack-slot colouring vs the original (writes snap.json)
       c2.py <addr> want [--want W ...] [ARGS]  slotwant: --diag by default, else levers for the wants
       c2.py <addr> what EDIT ...                what-if on the last `slots` snapshot (no compile)
       c2.py <addr> regmap [ARGS]                per-variable registers / x87 st(i) vs the original
       c2.py <addr> regs [ARGS]                  register allocator trace (writes rsnap.json)
       c2.py <addr> slotscore FILE... [-e RE]     per variant file (compiled with the slots trace, in parallel): colours,
                                                 T, elements at the original's offset; -e: rows of the per-element
                                                 ours/original offset table whose name matches RE
       c2.py scan [--min PCT] [--limit N] [--from MATCH_OUT]   non-matching functions >= PCT % (default 90) whose aligned
                                                 code differs only in stack offsets or only in registers

The source file, mangled name and flags come from the function's annotation, as in ./match; the original is
read from the exe. c2scope lives in ~/Projects/c2scope (override: C2SCOPE=...), see its docs/c2/port-1600.md.
Outputs go to build/c2/<addr>/; the scan writes build/c2/scan.tsv.
"""
import os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match as M  # noqa: E402
import stackmap as SM  # noqa: E402

C2 = os.path.expanduser(os.environ.get("C2SCOPE", "~/Projects/c2scope"))
EXE = os.path.expanduser(os.environ.get("GTA_EXE", "~/Projects/gta-sa/gta-sa.exe"))
FLAGS = (M.DEFAULT_FLAGS + " /I" + os.path.join(M.ROOT, "include")).split()
OUT = os.path.join(M.ROOT, "build", "c2")


def resolve(addr):
    """(src, mangled name) of the annotated function at addr."""
    src, target, prefix = SM.find(addr)
    parsed, msgs = M.compile_unit(src, M.DEFAULT_FLAGS)
    if parsed is None:
        sys.exit("\n".join(msgs))
    got = M.extract(addr, parsed, target, prefix, open(EXE, "rb").read())
    if isinstance(got, str):
        sys.exit(got)
    return src, got[3]["name"]


def c2run(tool, *args, capture=False):
    cmd = ["uv", "run", "python", f"tools/{tool}", "--c2", "16.00", *args]
    if capture:
        return subprocess.run(cmd, cwd=C2, capture_output=True, text=True)
    return subprocess.call(cmd, cwd=C2)


def orig_s(addr, d):
    """The original's disassembly in c2scope's orig.s format (regmap compares against it)."""
    p = os.path.join(d, "orig.s")
    if not os.path.exists(p):
        code = ("import sys; sys.path.insert(0,'tools'); import c2slots; "
                f"open({p!r},'w').write(''.join('%x %s %s\\n'%i for i in c2slots.read_orig(None,{EXE!r},{addr:#x})))")
        subprocess.check_call(["uv", "run", "python", "-c", code], cwd=C2)
    return p


def one(addr, mode, rest):
    d = os.path.join(OUT, f"{addr:x}")
    os.makedirs(d, exist_ok=True)
    img = ["--image", EXE, "--va", f"{addr:x}"]
    if mode == "what":
        return c2run("c2slots.py", "what", os.path.join(d, "snap.json"), *rest)
    src, fn = resolve(addr)
    if mode == "slots":
        return c2run("c2trace.py", "slots", src, "--func", fn, *img, "--export", os.path.join(d, "snap.json"),
                     *rest, "--", *FLAGS)
    if mode == "want":
        want = rest if "--want" in rest else ["--diag", *rest]
        return c2run("slotwant.py", src, "--func", fn, *img, "--keep", os.path.join(d, "slotwant"), *want,
                     "--", *FLAGS)
    if mode == "regmap":
        return c2run("c2trace.py", "regmap", src, "--func", fn, "--asm-vs", orig_s(addr, d), "--asm-func", fn,
                     *rest, "--", *FLAGS)
    if mode == "slotscore":
        return slotscore(addr, fn, rest)
    if mode == "regs":
        return c2run("c2trace.py", "regs", src, "--func", fn, "--export", os.path.join(d, "rsnap.json"), *rest,
                     "--", *FLAGS)
    sys.exit(__doc__)


def slotscore(addr, fn, rest):
    import concurrent.futures, tempfile
    pat = None
    if "-e" in rest:
        k = rest.index("-e")
        pat, rest = re.compile(rest[k + 1]), rest[:k] + rest[k + 2:]

    def one(path):
        with tempfile.TemporaryDirectory() as tmp:
            r = c2run("c2trace.py", "slots", os.path.abspath(path), "--func", fn, "--image", EXE, "--va", f"{addr:x}",
                      "--export", os.path.join(tmp, "snap.json"), "--", *FLAGS, capture=True)
        t = r.stdout
        col = re.search(r"(\d+) colours, T=(\d+)", t)
        at = re.search(r"(\d+) of (\d+) elements seen in both are at the original's offset", t)
        rows = []
        if pat and "## ours against" in t:
            for l in t.split("## ours against", 1)[1].splitlines():
                f = l.split()
                if len(f) >= 5 and pat.search(f[0]):
                    rows.append(f"[{f[0]} u{f[2]} {f[3]}->{f[4]}]")
        head = (f"{col.group(1)} colours T={col.group(2)}" if col else "no trace") + \
            (f" | {at.group(1)} of {at.group(2)} at orig" if at else "")
        return f"{head} | {os.path.relpath(path)} {' '.join(rows)}"
    with concurrent.futures.ThreadPoolExecutor(6) as ex:
        for line in ex.map(one, rest):
            print(line)


def classify(orig, ours):
    """Counts of aligned instruction pairs: identical, stack offset only, other operand; plus unaligned."""
    import difflib
    raw = lambda s: re.sub(r"0x[0-9a-f]{5,}", "A", re.sub(r"^(j\w+|call|loop\w*)\s+0x[0-9a-f]+$", r"\1 T", s))
    sm = difflib.SequenceMatcher(None, [i.split()[0] for _, i in orig], [i.split()[0] for _, i in ours],
                                 autojunk=False)
    c = dict(same=0, stack=0, other=0, unaligned=0)
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op != "equal":
            c["unaligned"] += max(i2 - i1, j2 - j1)
            continue
        for k in range(i2 - i1):
            x, y = raw(orig[i1 + k][1]), raw(ours[j1 + k][1])
            if x == y:
                c["same"] += 1
            elif SM.EBP.sub("S", x) == SM.EBP.sub("S", y):
                c["stack"] += 1
            else:
                c["other"] += 1
    return c


def scan(args):
    lo = float(args[args.index("--min") + 1]) if "--min" in args else 90.0
    limit = int(args[args.index("--limit") + 1]) if "--limit" in args else 0
    exe = open(EXE, "rb").read()
    found = {a: (s, t, p) for a, s, t, p in M.annotations()}
    if "--from" in args:  # a saved `./match > FILE` (a full run takes minutes)
        text = open(args[args.index("--from") + 1]).read()
    else:
        text = subprocess.run([os.path.join(M.ROOT, "match")], cwd=M.ROOT, capture_output=True, text=True).stdout
    cands = []
    for l in text.splitlines():
        m = re.match(r"(0x[0-9a-f]+)\s+([\d.]+)%", l)
        if m and lo <= float(m.group(2)) < 100 and int(m.group(1), 16) in found:
            cands.append((int(m.group(1), 16), float(m.group(2))))
    cands = sorted(set(cands), key=lambda x: -x[1])[:limit or None]
    rows = []
    for addr, pct in cands:
        src, target, prefix = found[addr]
        parsed, _ = M.compile_unit(src, M.DEFAULT_FLAGS)  # cached per unit
        got = M.extract(addr, parsed, target, prefix, exe) if parsed else "compile error"
        if isinstance(got, str):
            continue
        mine, theirs = bytes(got[0]), bytes(got[1])
        c = classify(SM.disasm(theirs), SM.disasm(mine))
        kind = ("stack" if c["stack"] and not c["other"] and not c["unaligned"] else
                "regs" if c["other"] and not c["stack"] and not c["unaligned"] else
                "mixed" if not c["unaligned"] else "shape")
        rows.append((addr, pct, kind, c, os.path.relpath(src, M.ROOT), got[3]["name"]))
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, "scan.tsv"), "w") as f:
        f.write("addr\tpct\tkind\tsame\tstack\tother\tunaligned\tsrc\tname\n")
        for addr, pct, kind, c, src, name in rows:
            f.write(f"{addr:#x}\t{pct}\t{kind}\t{c['same']}\t{c['stack']}\t{c['other']}\t{c['unaligned']}\t{src}\t{name}\n")
    from collections import Counter
    print(f"{len(rows)} non-matching functions >= {lo}%:", dict(Counter(k for _, _, k, *_ in rows)))
    for addr, pct, kind, c, src, name in rows:
        if kind in ("stack", "regs"):
            print(f"  {addr:#x} {pct:5.1f}% {kind:5s} stack {c['stack']:3d} other {c['other']:3d}  {src}  {name}")
    print(f"-> {os.path.relpath(os.path.join(OUT, 'scan.tsv'), M.ROOT)}  (then: tools/c2.py <addr> slots --search / regmap)")


def main():
    a = sys.argv[1:]
    if not a:
        sys.exit(__doc__)
    if a[0] == "scan":
        return scan(a[1:])
    if len(a) < 2:
        sys.exit(__doc__)
    sys.exit(one(int(a[0], 16), a[1], a[2:]))


if __name__ == "__main__":
    main()
