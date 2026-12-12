#!/usr/bin/env python3
"""Float constants of NON-matching functions vs the original's (set tests, no alignment needed).

relocs.py checks constants only in matched functions, and ./match masks the relocated bytes, so a
wrong literal in a draft survives every gate. For each function `./match` did not report as MATCH
this compares the __real@ constants our object uses with the constants the original function loads
from memory with x87 instructions. Two independent tests, both over the whole function:

  value      our value (rounded to float) is not among the original's loads at all: a wrong constant
             (a Ghidra 3.689349e+19f / 0.0f / 1.4013e-45f, or 0.12 where the original reads 0.1).
  PRECISION  our 8-byte constant is a true double (not exactly a widened float) that the original
             never loads as a double, though it loads the same float value: a float literal spelled
             without `f` (0.1 / 0.12 for 0.1f / 0.12f; see docs/matching-patterns.md).

Because they compare sets, they need no instruction alignment and cannot be moved by layout drift.
They cannot say which site is wrong, or catch a swap between two values the original also uses
(use score.py --relocs for that).

  python3 -I tools/constcheck.py [MATCH_OUTPUT]     (default: runs ./match)
Output: build/constcheck.tsv (addr, file, kind, our value, original's values); exit 1 on any finding.
"""
import os, re, struct, subprocess, sys, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.environ.get("GTA_EXE", os.path.expanduser("~/Projects/gta-sa/gta-sa.exe"))

def pe_reader(path):
    d = open(path, "rb").read()
    pe = struct.unpack_from("<I", d, 0x3c)[0]
    n = struct.unpack_from("<H", d, pe + 6)[0]
    opt = struct.unpack_from("<H", d, pe + 20)[0]
    base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
    secs = []
    for i in range(n):
        o = pe + 24 + opt + i * 40
        vs, va, rs, raw = struct.unpack_from("<IIII", d, o + 8)
        secs.append((base + va, rs, raw))
    def rd(a, k):
        for va, rs, raw in secs:
            if va <= a and a + k <= va + rs:
                return d[raw + a - va: raw + a - va + k]
        return None
    return rd

def f32(v):
    try:
        return struct.unpack("<f", struct.pack("<f", v))[0]
    except OverflowError:
        return v

X87 = re.compile(r"\bf(?:i?ld|add|sub|subr|mul|div|divr|com|comp)\s+(dword|qword) ptr \[0x([0-9a-f]+)\]")

# Labels that sit inside a function and must not take over the constant attribution: MSVC emits
# `$LN<n>` block labels and the EH helpers (`__ehhandler$...`, `__unwindfunclet$...$n`) after the
# function's own label; a constant past them still belongs to that function. (Not skipping these
# made e.g. ?PreRender@CAutomobile lose the (double)0.12f that follows its $LN17 label.)
INNER_LABEL = re.compile(r"^(?:\$|__ehhandler\$|__unwindfunclet\$|__real@|__xmm@|\?\?_C@|\.)")

def original_consts(rd, addr, size):
    """(float-rounded values of every x87 dword/qword load, exact values of the qword loads)."""
    out = subprocess.run(["objdump", "-d", "-M", "intel", "--start-address=%#x" % addr,
                          "--stop-address=%#x" % (addr + size), EXE], capture_output=True, text=True).stdout
    vals, qwords = set(), set()
    for m in X87.finditer(out):
        k = 4 if m.group(1) == "dword" else 8
        b = rd(int(m.group(2), 16), k)
        if b:
            v = struct.unpack("<f" if k == 4 else "<d", b)[0]
            vals.add(f32(v))
            if k == 8:
                qwords.add(v)
    return vals, qwords

def our_consts(obj):
    """{function symbol: [(float-rounded value, exact value, is 8-byte)]} from the __real@ relocations."""
    out = subprocess.run(["llvm-objdump", "-d", "-r", obj], capture_output=True, text=True).stdout
    res, cur = collections.defaultdict(list), None
    for l in out.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.*)>:$", l)
        if m:
            if not INNER_LABEL.match(m.group(1)):
                cur = m.group(1)
            continue
        m = re.search(r"DIR32\s+__real@([0-9a-f]+)$", l)
        if m and cur:
            h = m.group(1)
            v = struct.unpack(">d" if len(h) == 16 else ">f", bytes.fromhex(h))[0]
            res[cur].append((f32(v), v, len(h) == 16))
    return res

def main():
    if len(sys.argv) > 1 and sys.argv[1] in ("-h", "--help"):
        print(__doc__)
        return 0
    if len(sys.argv) > 1:
        text = open(sys.argv[1]).read()
    else:
        text = subprocess.run(["./match"], cwd=ROOT, capture_output=True, text=True).stdout
    rows = {}
    for l in text.splitlines():
        p = l.split()
        if len(p) >= 3 and p[0].startswith("0x") and p[1] != "MATCH" and p[2].startswith("?"):
            rows[int(p[0], 16)] = p[2]
    sizes = {}
    for l in open(os.path.join(ROOT, "build", "functions.tsv")):
        p = l.split("\t")
        sizes[int(p[0], 16)] = int(p[1])
    files = {}
    for dp, _, fs in os.walk(os.path.join(ROOT, "src")):
        for f in fs:
            if f.endswith(".cpp"):
                path = os.path.join(dp, f)
                for m in re.finditer(r"(?m)^// 0x([0-9a-f]+)\b", open(path, errors="replace").read()):
                    files.setdefault(int(m.group(1), 16), path)
    rd = pe_reader(EXE)
    objs, found = {}, []
    for addr, sym in sorted(rows.items()):
        src = files.get(addr)
        if not src or addr not in sizes:
            continue
        rel = os.path.relpath(src, ROOT)
        obj = os.path.join(ROOT, "build", "match", os.path.splitext(rel)[0].replace("/", "_").lower() + ".obj")
        if not os.path.exists(obj):
            continue
        if obj not in objs:
            objs[obj] = our_consts(obj)
        ours = objs[obj].get(sym, [])
        if not ours:
            continue
        orig, orig_q = original_consts(rd, addr, sizes[addr])
        for f, v, isq in sorted(set(ours)):
            if f not in orig:
                draft = abs(f) > 1e15 or (0 < abs(f) < 1e-15) or f == 0.0
                found.append(("DRAFT" if draft else "value", addr, rel, f, sorted(orig)))
            elif isq and f != v and v not in orig_q:
                # A true double the original never loads: the literal must have been a float
                # (0.12 where the original reads (double)0.12f, 0.1 vs (double)0.1f). The float
                # test above cannot see it: both round to the same float.
                found.append(("PRECISION", addr, rel, v, sorted(orig)))
    order = {"DRAFT": 0, "PRECISION": 1, "value": 2}
    found.sort(key=lambda x: (order[x[0]], x[1], x[3]))
    with open(os.path.join(ROOT, "build", "constcheck.tsv"), "w") as fh:
        for kind, addr, rel, v, orig in found:
            fh.write("%#x\t%s\t%s\t%r\t%s\n" % (addr, rel, kind, v, " ".join("%g" % o for o in orig)))
    cnt = collections.Counter(x[0] for x in found)
    print("%d constant(s) not in the original (%d draft-shaped, %d precision-only) in %d function(s); "
          "build/constcheck.tsv" % (len(found), cnt["DRAFT"], cnt["PRECISION"], len({x[1] for x in found})))
    for kind in ("DRAFT", "PRECISION"):
        for x in [x for x in found if x[0] == kind][:20]:
            print("%#x  %-40s  %-9s  %r" % (x[1], x[2], kind, x[3]))
    return 1 if found else 0

if __name__ == "__main__":
    sys.exit(main())
