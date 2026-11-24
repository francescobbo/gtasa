#!/usr/bin/env python3
"""Low-hanging-fruit candidates: small game-code functions, classified by disassembly.
Usage: python3 -I tools/lowhang/cands.py [maxsize] > build/lowhang/candidates.tsv"""
import os, re, struct, subprocess, sys
ROOT = os.path.expanduser("~/Projects/gta-sa-decomp")
sys.path.insert(0, os.path.join(ROOT, "tools"))
from match import pe_sections, EXE, annotations

MAX = int(sys.argv[1]) if len(sys.argv) > 1 else 80
LO, HI = 0x401000, 0x77d704
data = open(EXE, "rb").read()
secs = pe_sections(data)
base = 0x400000

def off(va):
    for _, sva, size, raw in secs:
        if sva <= va < sva + size:
            return raw + va - sva

def cstr(va):
    o = off(va)
    if o is None: return None
    e = data.find(b"\0", o, o + 200)
    s = data[o:e]
    if len(s) >= 3 and all(32 <= c < 127 or c in (9, 10, 13) for c in s):
        return s.decode()

# imports: IAT va -> dll!name
pe = struct.unpack_from("<I", data, 0x3C)[0]
opt = pe + 24
imp_rva = struct.unpack_from("<I", data, opt + 96 + 8)[0]
iat = {}
d = base + imp_rva
while True:
    oft, _, _, name, ft = struct.unpack_from("<IIIII", data, off(d))
    if not name: break
    dll = data[off(base + name):data.index(b"\0", off(base + name))].decode()
    t = oft or ft; i = 0
    while True:
        v = struct.unpack_from("<I", data, off(base + t) + 4 * i)[0]
        if not v: break
        nm = f"#{v & 0xffff}" if v & 0x80000000 else data[off(base + v) + 2:data.index(b"\0", off(base + v) + 2)].decode()
        iat[base + ft + 4 * i] = nm
        i += 1
    d += 20

funcs = []
for l in open(os.path.join(ROOT, "build/functions.tsv")):
    a, s, n = l.rstrip("\n").split("\t")
    funcs.append((int(a, 16), int(s), n))
starts = {a for a, _, _ in funcs}
annotated = {a for a, *_ in annotations()}

# classes: vfunc owners / inherited, vtable writers
own, inh, writer = {}, {}, {}
for l in open(os.path.join(ROOT, "build/classes.tsv")).readlines()[1:]:
    c, vt, o, bases, ctors, vf = (l.rstrip("\n").split("\t") + [""] * 6)[:6]
    for x in filter(None, ctors.split(",")):
        writer.setdefault(int(x, 16), []).append(c)
    for i, x in enumerate(filter(None, vf.split(","))):
        if x.startswith("*"): inh.setdefault(int(x[1:], 16), []).append(f"{c}[{i}]")
        else: own.setdefault(int(x, 16), []).append(f"{c}[{i}]")

vtables = {int(l.split("\t")[1], 16) for l in open(os.path.join(ROOT, "build/classes.tsv")).readlines()[1:]}
units = []
for l in open(os.path.join(ROOT, "units.txt")):
    if l.startswith("#") or not l.strip(): continue
    p = l.split()
    units.append((int(p[0], 16), int(p[1], 16), p[3], p[4], p[5] if len(p) > 5 and not p[5].startswith("#") else ""))
def unit_of(a):
    for s, e, k, n, c in units:
        if s <= a < e: return s, k, n, c
    return None

def disasm(a, n):
    out = subprocess.run(["objdump", "-d", "-M", "intel", "--no-show-raw-insn", f"--start-address={a:#x}",
                          f"--stop-address={a + n:#x}", EXE], capture_output=True, text=True).stdout
    return [re.sub(r"^\s*[0-9a-f]+:\s*", "", x).strip() for x in out.splitlines() if re.match(r"\s+[0-9a-f]+:\t", x)]

sel = [(a, s, n) for a, s, n in funcs if 0x403e00 <= a < HI and s <= MAX and a not in annotated]
# one objdump for whole text is too slow per-function; batch via a single run over the range and split
out = subprocess.run(["objdump", "-d", "-M", "intel", "--no-show-raw-insn", f"--start-address={LO:#x}",
                      f"--stop-address={HI:#x}", EXE], capture_output=True, text=True).stdout
ins = {}
for x in out.splitlines():
    m = re.match(r"\s+([0-9a-f]+):\t(.*)", x)
    if m: ins[int(m.group(1), 16)] = m.group(2).strip()
addrs = sorted(ins)
import bisect

print("addr\tsize\tkind\tscore\tunit\tunitkind\tevidence\tcalls\tasm")
rows = []
for a, s, n in sel:
    i = bisect.bisect_left(addrs, a)
    body = []
    while i < len(addrs) and addrs[i] < a + s:
        body.append(re.sub(r"\s+", " ", ins[addrs[i]])); i += 1
    calls, imps, strs = [], [], []
    for x in body:
        m = re.match(r"call\s+DWORD PTR ds:0x([0-9a-f]+)", x)
        if m:
            imps.append(iat.get(int(m.group(1), 16), "ind:" + m.group(1))); continue
        m = re.match(r"call\s+([0-9a-f]+)", x)
        if m:
            t = int(m.group(1), 16)
            calls.append(t); continue
        if x.startswith("call"):
            calls.append(-1)
        for h in re.findall(r"0x([0-9a-f]{6,8})", x):
            v = int(h, 16)
            if 0x8a0000 <= v < 0x95c000:
                st = cstr(v)
                if st and v not in vtables and "\t" not in st and "\n" not in st and len(st) >= 4 and sum(ch.isalpha() for ch in st) >= 3: strs.append(st[:40])
    first = body[0] if body else ""
    if first.startswith("jmp") and len(body) <= 2:
        kind = "thunk"
    elif imps and not calls:
        kind = "api"
    elif not calls and not imps:
        kind = "leaf"
    elif all(c in annotated for c in calls):
        kind = "calls-matched"
    else:
        kind = "calls"
    ev = []
    if a in own: ev.append("vslot:" + ",".join(own[a][:3]))
    if a in inh: ev.append("vinh:" + ",".join(inh[a][:3]) + (f"+{len(inh[a]) - 3}" if len(inh[a]) > 3 else ""))
    if a in writer: ev.append("vtw:" + ",".join(writer[a][:3]))
    if imps: ev.append("api:" + ",".join(imps))
    if strs: ev.append("str:" + "|".join(strs))
    u = unit_of(a)
    if u and u[1] == "class": ev.append("unitclass:" + u[3][:60])
    score = {"leaf": 30, "api": 30, "calls-matched": 20, "calls": 0, "thunk": -50}[kind]
    score += 20 * bool(own.get(a) or writer.get(a)) + 15 * bool(imps) + 10 * bool(strs) + 5 * bool(inh.get(a))
    score += 5 * bool(u and u[1] == "class") - s // 8
    rows.append((-score, a, f"{a:06x}\t{s}\t{kind}\t{score}\t{u[2] if u else '-'}@{u[0]:06x}\t{u[1] if u else '-'}\t"
                 f"{';'.join(ev)}\t{','.join(f'{c:x}' for c in calls)}\t{' ; '.join(body)[:300]}"))
for _, _, r in sorted(rows):
    print(r)
