#!/usr/bin/env python3
"""Byte-compare reconstructed functions against gta-sa.exe.

Usage: match.py [<addr>|<dir>] [--file <src>] [--flags "/O2 /Oy- /Gy"]
  <addr>   match one function (prints a diff on mismatch)
  <dir>    match every annotated function under a directory, recursively, grouped by file
  --file   match every annotated function of one source file
  no arg   match every annotated function in src/ and third_party/ and print a summary

A function is annotated by a comment on the line above its definition:
    // 0x4b2380
    void CThing::SetBit5(bool v) { ... }
The mangled name is derived from the definition; for overloads or operators
give it explicitly: `// 0x4b2380 target: ?SetBit5@CThing@@QAEX_N@Z`.
Bytes covered by relocations (calls, global addresses) are masked.
"""
import glob
import threading
import difflib, os, re, struct, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.expanduser(os.environ.get("GTA_EXE", "~/Projects/gta-sa/gta-sa.exe"))
# The tools parse GNU objdump output. On macOS `objdump` is LLVM's (other format, no `-b binary`): put
# Homebrew's keg-only binutils first on PATH for this process and every tool that imports this module.
for _d in ("/opt/homebrew/opt/binutils/bin", "/usr/local/opt/binutils/bin"):
    if sys.platform == "darwin" and os.path.exists(os.path.join(_d, "objdump")):
        os.environ["PATH"] = _d + os.pathsep + os.environ.get("PATH", "")
        break
DEFAULT_FLAGS = "/nologo /c /O2 /Oy- /Gy /EHsc /GS-"
SRC_DIRS = [os.path.join(ROOT, "src"), os.path.join(ROOT, "third_party")]
# extra flags per third_party library (see its GTA.md)
THIRD_PARTY_FLAGS = {"jpeg-6b": "/J"}
# libraries built by another compiler: (wrapper, full flags) replace ./cl and the game's flags
_VC6 = ("cl6", "/nologo /c /O2 /Ob2")  # MSVC 6.0 SP5 + Processor Pack, see third_party/zlib-1.1.3/GTA.md
_MASM615 = ("ml6", "/nologo /c /coff /Cp")  # /Cp: the section names are lower case in the exe  # MASM 6.15.8803 (Processor Pack), see third_party/rw-asm/GTA.md
THIRD_PARTY_CC = {"zlib-1.1.3": _VC6, "libpng-1.0.12": _VC6, "rw-asm": _MASM615, "hasp": _MASM615}
# C that reached the original as an assembly listing: cl /Fa, then the assembler (which picks short jumps and
# its own operand encodings; the compiler's own .obj differs). Folder -> {file name or "*": (compiler, flags,
# include dir of listing.inc)}; see third_party/hasp/GTA.md
THIRD_PARTY_LISTING = {"hasp": {"*": ("cl2", "/nologo /c /Od /w", "msvc-2.0/include"),  # Visual C++ 2.0: MD5, the empty callback
                                "cipher.c": ("cl6", "/nologo /c /O2 /w", "msvc-2.0/include")}}  # VC5/VC6 /O2: the cipher and codec
SRC_EXTS = (".cpp", ".c", ".asm")


def win(path):
    return "Z:" + path.replace("/", "\\")


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


def pe_sections(data):
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    optsz = struct.unpack_from("<H", data, pe + 20)[0]
    base = struct.unpack_from("<I", data, pe + 24 + 28)[0]
    out, off = [], pe + 24 + optsz
    for i in range(nsec):
        name = data[off:off + 8].rstrip(b"\0").decode(errors="replace")
        vsize, va, rsize, raw = struct.unpack_from("<IIII", data, off + 8)
        out.append((name, base + va, max(vsize, rsize), raw))
        off += 40
    return out


def section_ends(data):
    """Virtual end of every section: the file pads up to the raw size with zeros, which is not code."""
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    off = pe + 24 + struct.unpack_from("<H", data, pe + 20)[0]
    base = struct.unpack_from("<I", data, pe + 24 + 28)[0]
    return {base + sum(struct.unpack_from("<II", data, off + 40 * i + 8)) for i in range(nsec)}


def exe_bytes(data, addr, n):
    for name, va, size, raw in pe_sections(data):
        if va <= addr < va + size:
            o = raw + addr - va
            return data[o:o + n]
    sys.exit(f"address {addr:#x} not in any section")


def coff(data):
    """Minimal COFF .obj parser: sections, function symbols, relocations."""
    nsec = struct.unpack_from("<H", data, 2)[0]
    symptr, nsym = struct.unpack_from("<II", data, 8)
    secs = []
    for i in range(nsec):
        off = 20 + i * 40
        name = data[off:off + 8].rstrip(b"\0").decode(errors="replace")
        size, raw, relptr = struct.unpack_from("<III", data, off + 16)
        nrel = struct.unpack_from("<H", data, off + 32)[0]
        rels = [struct.unpack_from("<IIH", data, relptr + j * 10) for j in range(nrel)]
        secs.append(dict(name=name, data=data[raw:raw + size], rels=rels))
    strtab = symptr + nsym * 18
    syms, i = [], 0
    while i < nsym:
        off = symptr + i * 18
        raw = data[off:off + 8]
        if raw[:4] == b"\0\0\0\0":
            s = strtab + struct.unpack_from("<I", raw, 4)[0]
            name = data[s:data.index(b"\0", s)].decode()
        else:
            name = raw.rstrip(b"\0").decode(errors="replace")
        value, secno, typ, cls, naux = struct.unpack_from("<IhHBB", data, off + 8)
        syms.append(dict(name=name, value=value, sec=secno, func=(typ >> 4) == 2, cls=cls))
        i += 1 + naux
    return secs, syms


def disasm(blob, vma):
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(blob); f.flush()
        out = run(["objdump", "-D", "-b", "binary", "-m", "i386", "-M", "intel",
                   f"--adjust-vma={vma:#x}", f.name]).stdout
    return [re.sub(r"^\s*[0-9a-f]+:\s*", "", l).rstrip()
            for l in out.splitlines() if re.match(r"\s+[0-9a-f]+:\t", l)]


ANNOT = re.compile(r"^\s*//\s*0x([0-9a-fA-F]+)\s*(?:target:\s*(\S+))?\s*$")  # address alone, optional target
ANNOT_ASM = re.compile(r"^\s*;\s*0x([0-9a-fA-F]+)\s+target:\s*(\S+)\s*$")  # .asm: `; 0x89f000 target: _name`


def annotations():
    """Yield (addr, src, mangled-or-None, prefix-or-None) for every annotated function."""
    for dirpath, _, files in (w for d in SRC_DIRS for w in os.walk(d)):
        for f in sorted(files):
            if not f.endswith(SRC_EXTS):
                continue
            src = os.path.join(dirpath, f)
            lines = open(src).read().splitlines()
            if f.endswith(".asm"):
                for l in lines:
                    m = ANNOT_ASM.match(l)
                    if m:
                        yield int(m.group(1), 16), src, m.group(2), None
                continue
            for i, l in enumerate(lines):
                m = ANNOT.match(l)
                if not m:
                    continue
                nxt = next((x for x in lines[i + 1:] if x.strip() and not x.strip().startswith("//")), "")
                yield int(m.group(1), 16), src, m.group(2), mangled_prefix(nxt)


def mangled_prefix(line):
    """'bool CFoo::Bar(int)' -> '?Bar@CFoo@@'; ctor/dtor -> '??0CFoo@@' / '??1CFoo@@'."""
    m = re.search(r"([\w:~]+)\s*\(", line)
    if not m:
        return None
    parts = m.group(1).split("::")
    fn, scopes = parts[-1], parts[:-1]
    tail = "".join(x + "@" for x in reversed(scopes)) + "@"
    if scopes and fn == scopes[-1]:
        return "??0" + "".join(x + "@" for x in reversed(scopes)) + "@"
    if scopes and fn == "~" + scopes[-1]:
        return "??1" + "".join(x + "@" for x in reversed(scopes)) + "@"
    return "?" + fn + "@" + tail


_compiled = {}


_INC = None


def include_dirs():
    """include/ and every folder under src/ that holds a header (a class's .h sits next to its .cpp)."""
    global _INC
    if _INC is None:
        dirs = {r for r, _, fs in os.walk(os.path.join(ROOT, "src")) if any(f.endswith(".h") for f in fs)}
        _INC = [os.path.join(ROOT, "include")] + sorted(dirs)
    return _INC



def compile_unit(src, flags, obj=None):
    """Compile src; returns (parsed COFF or None, messages). Cached unless obj is given."""
    if obj is None and src in _compiled:
        return _compiled[src]
    cache = obj is None
    build = os.path.join(ROOT, "build", "match")
    os.makedirs(build, exist_ok=True)
    if obj is None:  # whole relative path: units share basenames, and Wine's file names ignore case
        rel = os.path.relpath(src, ROOT).replace(os.sep, "_").lower()
        obj = os.path.join(build, os.path.splitext(rel)[0] + ".obj")
    if os.path.exists(obj):
        os.remove(obj)
    cc, inc = "cl", ["/I" + win(d) for d in include_dirs()]
    rel = os.path.relpath(src, os.path.join(ROOT, "third_party")).split(os.sep)
    if rel[0] in THIRD_PARTY_FLAGS:
        flags += " " + THIRD_PARTY_FLAGS[rel[0]]
    if rel[0] in THIRD_PARTY_CC:  # its own compiler, flags and headers (no game include/)
        cc, flags = THIRD_PARTY_CC[rel[0]]
        inc = []
    if src.endswith(".asm"):  # MASM has no INCBIN: every X.bin next to the source can be included as X.bin.inc
        bins = sorted(f for f in os.listdir(os.path.dirname(src)) if f.endswith(".bin"))
        if bins:
            incdir = os.path.join(build, "bininc", *rel[:-1])
            os.makedirs(incdir, exist_ok=True)
            for f in bins:
                out, binp = os.path.join(incdir, f + ".inc"), os.path.join(os.path.dirname(src), f)
                if not os.path.exists(out) or os.path.getmtime(out) < os.path.getmtime(binp):
                    data = open(binp, "rb").read()
                    tmp = f"{out}.{os.getpid()}.{threading.get_ident()}"
                    with open(tmp, "w") as fh:
                        fh.write(f"; generated from {f} by tools/match.py\n")
                        fh.writelines("        db      " + ", ".join(f"0{x:02X}h" for x in data[k:k + 16]) + "\n" for k in range(0, len(data), 16))
                    os.replace(tmp, out)
            flags += " /I" + win(incdir)
    if rel[0] in THIRD_PARTY_LISTING and src.endswith(".c"):
        rules = THIRD_PARTY_LISTING[rel[0]]
        lcc, lflags, linc = rules.get(os.path.basename(src), rules["*"])
        lst = os.path.splitext(obj)[0] + ".lst.asm"
        r = run([os.path.join(ROOT, lcc), *lflags.split(), "/Fa" + win(lst), "/Fo" + win(os.path.splitext(obj)[0] + ".cl.obj"), win(src)])
        if os.path.exists(lst):
            r2 = run([os.path.join(ROOT, cc), *flags.split(), "/I" + win(os.path.join(ROOT, linc)), "/Fo" + win(obj), win(lst)])
            r.stdout, r.stderr = r.stdout + r2.stdout, r.stderr + r2.stderr
    else:
        r = run([os.path.join(ROOT, cc), *flags.split(), *inc, "/Fo" + win(obj), win(src)])
    msgs = [l for l in (r.stdout + r.stderr).splitlines()
            if l.strip() and not re.match(r"(MESA|pci id| Assembling: )", l) and l.strip() != os.path.basename(src) and l.strip().lower() != win(src).lower()]
    ok = os.path.exists(obj) and os.path.getsize(obj) > 0
    res = (coff(open(obj, "rb").read()) if ok else None, msgs)
    if cache:
        _compiled[src] = res
    return res


def extract(addr, parsed, target, prefix, exe):
    """Pick the function in a compiled unit and pair it with the original bytes.
    Returns (mine, theirs, masked, fn) with reloc slots copied from the original, or an error string."""
    secs, syms = parsed
    funcs = [s for s in syms if s["func"] and s["sec"] > 0 and s["cls"] in (2, 3)]  # 3 = static functions
    if target:
        funcs = [s for s in funcs if s["name"] == target]
    elif prefix:
        funcs = [s for s in funcs if s["name"].startswith(prefix)]
    if len(funcs) != 1:
        return (f"{addr:#x}  can't pick function ({prefix or target}): found "
                + (", ".join(s["name"] for s in funcs) or "none") + "; add `target:`")
    fn = funcs[0]
    sec = secs[fn["sec"] - 1]
    start = fn["value"]
    # function ends at the next symbol in the same section, or section end
    # not $LN labels (switch tables); MASM types every code label as a function, and a label that a jump
    # table names gets a (static) symbol: there only a PROC (external) ends the function
    masm = any(s["name"] == "@comp.id" and (s["value"] >> 16) in (0x12, 0x2a) for s in syms)  # MASM 6.14 / 6.15 product ids
    ends = sorted(s["value"] for s in syms if s["sec"] == fn["sec"] and s["value"] > start and s["func"] and (s["cls"] == 2 or not masm))
    end = ends[0] if ends else len(sec["data"])
    mine = bytearray(sec["data"][start:end])
    theirs = bytearray(exe_bytes(exe, addr, len(mine)))

    masked = set()
    for va, _, _ in sec["rels"]:
        for k in range(va - start, va - start + 4):
            if 0 <= k < len(mine):
                masked.add(k)
    for k in masked:
        mine[k] = theirs[k]  # reloc slots: take the original's address so diff lines line up
    fn = dict(fn, relstarts={va - start for va, _, _ in sec["rels"]})
    return mine, theirs, masked, fn


_BASERELOCS = None


def base_relocs(data):
    """Absolute addresses of the original's HIGHLOW base relocations (.reloc)."""
    global _BASERELOCS
    if _BASERELOCS is None:
        pe = struct.unpack_from("<I", data, 0x3C)[0]
        base = struct.unpack_from("<I", data, pe + 24 + 28)[0]
        rva, size = struct.unpack_from("<II", data, pe + 24 + 96 + 5 * 8)  # data directory 5
        blob = exe_bytes(data, base + rva, size)
        out, o = set(), 0
        while o + 8 <= len(blob):
            page, bsize = struct.unpack_from("<II", blob, o)
            if bsize < 8:
                break
            for j in range(8, bsize, 2):
                e = struct.unpack_from("<H", blob, o + j)[0]
                if e >> 12 == 3:
                    out.add(base + page + (e & 0xFFF))
            o += bsize
        _BASERELOCS = out
    return _BASERELOCS


_STARTS = None


def _starts():
    """Function starts known to Ghidra (build/functions.tsv) or annotated, for the end-of-function check."""
    global _STARTS
    if _STARTS is None:
        p = os.path.join(ROOT, "build", "functions.tsv")
        _STARTS = {int(l.split("\t")[0], 16) for l in open(p)} if os.path.exists(p) else set()
        _STARTS |= {a for a, *_ in annotations()}  # starts Ghidra missed (e.g. VC6 code, nop-padded)
        # starts of library functions that tools/libscan.py located (Ghidra misses some: the 1-byte atexit
        # destructor 0x89e160 is followed at once by libcmt's ??__Fnomem at 0x89e161)
        for hits in glob.glob(os.path.join(ROOT, "build", "*_hits.txt")):
            _STARTS |= {int(l.split()[0], 16) for l in open(hits) if l.startswith("0x")}
    return _STARTS


def compare(addr, src, target, prefix, flags, exe, verbose):
    """Return (ok, summary line)."""
    parsed, msgs = compile_unit(src, flags)
    if verbose:
        for m in msgs:
            print(m)
    if parsed is None:
        return False, f"{addr:#x}  compile failed ({os.path.basename(src)})"
    got = extract(addr, parsed, target, prefix, exe)
    if isinstance(got, str):
        return False, got
    mine, theirs, masked, fn = got
    same = sum(a == b for a, b in zip(mine, theirs))
    name = f"{fn['name']}  {len(mine)}b"
    if mine == theirs:
        # guard against a too-short function matching a prefix: the original must end here
        nxt = exe_bytes(exe, addr + len(mine), 1)
        if nxt not in (b"\xcc", b"") and (addr + len(mine)) not in _starts() and (addr + len(mine)) not in section_ends(exe):
            return False, f"{addr:#x}  PREFIX  {name}: ours ends but the original continues"
        # an address the original relocates must be a symbol in ours, not a literal (and vice versa for DIR32)
        lit = [k for k in range(len(mine)) if addr + k in base_relocs(exe) and k not in fn["relstarts"]]
        if lit:
            return False, f"{addr:#x}  LITERAL {name}: original relocates +{lit[0]:#x}, ours has a constant there"
        return True, f"{addr:#x}  MATCH   {name}"
    line = f"{addr:#x}  {100 * same / len(mine):5.1f}%  {name}"
    if verbose:
        print(f"{line}, {len(masked)} masked (relocs)\n")
        a, b = disasm(bytes(theirs), addr), disasm(bytes(mine), addr)
        for l in difflib.unified_diff(a, b, "original", "mine", lineterm="", n=3):
            print(l)
    return False, line


def main():
    args = sys.argv[1:]
    flags = DEFAULT_FLAGS
    if "--flags" in args:
        i = args.index("--flags")
        flags = "/nologo /c " + args[i + 1]
        del args[i:i + 2]
    exe = open(EXE, "rb").read()
    found = sorted(annotations(), key=lambda x: (x[0], x[1]))  # (stable while other files are mid-edit)
    seen = {}
    for a, src, *_ in found:
        if a in seen:
            sys.exit(f"{a:#x} annotated twice: {seen[a]} and {src}")
        seen[a] = src
    if args and args[0] == "--file":  # every function of one source file (one compile)
        path = os.path.abspath(args[1])
        n_ok = n = 0
        for x in found:
            if os.path.abspath(x[1]) == path:
                ok, line = compare(*x, flags, exe, verbose=False)
                n_ok += ok; n += 1
                print(line)
        print(f"\n{n_ok}/{n} functions match")
        sys.exit(0 if n_ok == n else 1)
    if args and os.path.isdir(args[0]):  # every function under a directory tree, grouped by file
        root = os.path.abspath(args[0]).rstrip(os.sep) + os.sep
        by_file = {}
        for x in found:
            p = os.path.abspath(x[1])
            if p.startswith(root):
                by_file.setdefault(p, []).append(x)
        files = sorted(by_file)
        jobs = int(os.environ.get("MATCH_JOBS", os.cpu_count() or 1))
        if jobs > 1:  # compile each unit once, in parallel
            from concurrent.futures import ThreadPoolExecutor
            with ThreadPoolExecutor(jobs) as pool:
                list(pool.map(lambda s: compile_unit(s, flags), files))
        n_ok = n = 0
        for p in files:
            print(f"\n== {os.path.relpath(p)} ==")
            f_ok = 0
            for x in by_file[p]:
                ok, line = compare(*x, flags, exe, verbose=False)
                f_ok += ok; n_ok += ok; n += 1
                print(line)
            print(f"{f_ok}/{len(by_file[p])} functions match")
        print(f"\n{n_ok}/{n} functions match")
        sys.exit(0 if n_ok == n else 1)
    if args:
        addr = int(args[0], 16)
        hit = [x for x in found if x[0] == addr]
        if not hit:
            sys.exit(f"no `// {addr:#x}` annotation in src/")
        ok, line = compare(*hit[0], flags, exe, verbose=True)
        if not ok and "%" in line and flags == DEFAULT_FLAGS and hit[0][1].endswith(".cpp"):
            print(f"Classify this diff and suggest c2scope commands: python3 -I tools/c2.py {addr:x}")
        print(line)
        sys.exit(0 if ok else 1)
    # Compile every unit first, in parallel (a compile is mostly Wine process start; MATCH_JOBS=1 = serial).
    jobs = int(os.environ.get("MATCH_JOBS", os.cpu_count() or 1))
    if jobs > 1:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(jobs) as pool:
            list(pool.map(lambda s: compile_unit(s, flags), sorted({x[1] for x in found})))
    n_ok = 0
    for x in found:
        ok, line = compare(*x, flags, exe, verbose=False)
        n_ok += ok
        print(line)
    print(f"\n{n_ok}/{len(found)} functions match")
    sys.exit(0 if n_ok == len(found) else 1)


if __name__ == "__main__":
    main()
