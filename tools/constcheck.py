#!/usr/bin/env python3
"""Float constants of NON-matching functions vs the original's.

relocs.py checks only matched functions, so a Ghidra draft constant (3.689349e+19f for a misread
qword, 0.0f for a constant Ghidra could not read, -1.0842022e-19f) in a draft survives every gate.
For each function `./match` did not report as MATCH, this lists the __real@ constants our object
uses whose value (rounded to float) the original function never reads from memory with an x87
instruction (0.0 / 1.0 included: MSVC loads them with fldz/fld1, a memory 0.0 or 1.0 means a compare).

  python3 -I tools/constcheck.py [MATCH_OUTPUT]     (default: runs ./match)
Output: build/constcheck.tsv (addr, file, our value, original's values) and a summary; the
draft-shaped values (|v| > 1e15, 0 < |v| < 1e-15, 0.0 where the original never loads 0) first.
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

def original_consts(rd, addr, size):
    out = subprocess.run(["objdump", "-d", "-M", "intel", "--start-address=%#x" % addr,
                          "--stop-address=%#x" % (addr + size), EXE], capture_output=True, text=True).stdout
    vals = set()
    for m in X87.finditer(out):
        k = 4 if m.group(1) == "dword" else 8
        b = rd(int(m.group(2), 16), k)
        if b:
            vals.add(f32(struct.unpack("<f" if k == 4 else "<d", b)[0]))
    return vals

def our_consts(obj):
    """{function symbol: [values]} from the __real@ relocations of each function in one object."""
    out = subprocess.run(["llvm-objdump", "-d", "-r", obj], capture_output=True, text=True).stdout
    res, cur = collections.defaultdict(list), None
    for l in out.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.*)>:$", l)
        if m:
            cur = m.group(1)
            continue
        m = re.search(r"DIR32\s+__real@([0-9a-f]+)$", l)
        if m and cur:
            h = m.group(1)
            res[cur].append(f32(struct.unpack(">d" if len(h) == 16 else ">f", bytes.fromhex(h))[0]))
    return res

def main():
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
        orig = original_consts(rd, addr, sizes[addr])
        for v in sorted(set(ours)):
            if v not in orig:
                draft = abs(v) > 1e15 or (0 < abs(v) < 1e-15) or v == 0.0
                found.append((not draft, addr, rel, v, sorted(orig)))
    found.sort()
    with open(os.path.join(ROOT, "build", "constcheck.tsv"), "w") as f:
        for nd, addr, rel, v, orig in found:
            f.write("%#x\t%s\t%s\t%r\t%s\n" % (addr, rel, "value" if nd else "DRAFT", v, " ".join("%g" % o for o in orig)))
    nd = sum(1 for x in found if not x[0])
    print("%d constant(s) not in the original, %d draft-shaped, in %d function(s); build/constcheck.tsv"
          % (len(found), nd, len({x[1] for x in found})))
    for x in found[:40]:
        if x[0]:
            break
        print("%#x  %-40s  %r" % (x[1], x[2], x[3]))
    return 1 if nd else 0

if __name__ == "__main__":
    sys.exit(main())
