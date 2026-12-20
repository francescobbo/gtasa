#!/usr/bin/env python3
"""Build our own gta-sa-decomp.exe: our compiled units + stubs for everything else + the
original's data as a relocatable object. See docs/exe-build.md.

Usage: build.py [-v]     (incremental: only stale units are recompiled)
Outputs in build/exe/: obj/*.obj, data.obj, stubs.obj, runtime.obj, gta.res, *.lib,
gta-sa-decomp.exe/.map, symbols.tsv (stub records for ./next), build.log (warnings).
"""
import bisect
import collections, glob, json, os, re, shutil, struct, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import match, relocs  # noqa: E402
from build_path import executable_build_dir  # noqa: E402
from object_selection import select_comdats, order_initializers, verify_linked_layout, LNK_REMOVE  # noqa: E402

ROOT = match.ROOT
B = executable_build_dir(ROOT)
OBJ = os.path.join(B, "obj")
LINK = os.path.join(ROOT, "tools", "exe", "link")
EXE_NAME = "gta-sa-decomp.exe"
REL32, DIR32 = 20, 6
CRT = (0x85325f, 0x883308)
CODE = [(0x401000, 0x89e175), (0x89f000, 0x89f451)]  # .text, _rwcseg
# SDK import libs we link. Not Xinput.lib (that is xinput9_1_0; the game imports xinput1_3).
SDK_LIBS = ["kernel32", "user32", "gdi32", "advapi32", "ole32", "oleaut32", "shell32", "winmm",
            "dsound", "dinput8", "d3d9", "ws2_32", "uuid", "version"]
# DLLs without an SDK import lib: import libs are generated from the names our code needs.
GEN_DLLS = {"vorbisfile.dll", "eax.dll", "xinput1_3.dll", "ddraw.dll"}  # ddraw: SDK 7.1 has no ddraw.lib
FLAGS = match.DEFAULT_FLAGS
WARN = []


def warn(s):
    WARN.append(s)


def win(p):
    return match.win(p)


def is_code(a):
    return any(lo <= a < hi for lo, hi in CODE)


# Statically linked third-party libraries we have no source or .lib for: the original's machine code
# is carried over as-is (one section each, see docs/exe-build.md "Library code").
LIBCODE = [(0x77d704, 0x7986b0, "RenderWare 3.6 world/plugins/toolkits (no frame pointers, no imports)"),
           (0x7986b0, 0x799830, "RenderWare 3.6 world, last part"),
           # 0x799830-0x7f8dd8: D3DX = d3dx9.lib of the DirectX 9.0 SDK (ORIG_LIBS), linked, not copied
           (0x7f8dd8, 0x804610, "RenderWare 3.6 plugins + toolkits: hanim, skin, uvanim, rtanim, rtbmp, rtpng"),
           # 0x804610-0x81fdd0: libpng 1.0.12 + zlib 1.1.3, built from third_party/ (cl6)
           (0x81fdd0, 0x84bd20, "RenderWare 3.6 toolkits, core, D3D9 driver, baresamp, ssematml, cpuext, pipeline nodes, osintf, matfx"),
           # 0x84bd20-0x84c8a2: import thunks + the DirectInput data-format tables of dinput8.lib (DirectX 9.0 SDK)
           (0x84c8a2, 0x852efd, "QuickTime glue (qtmlClient)"),
           (0x8801f0, 0x882780, "RenderWare 3.6 driver/d3d9/d3d9dxttex.c (linked after the CRT objects)")]
# Original static libraries we have: linked, and addresses inside them resolve to the library's symbols
# through build/<name>_hits.txt (tools/libscan.py <lib>). docs/setup.md says where each .lib comes from.
ORIG_LIBS = ["d3dx9"]
# third_party folders that are the source of code an ORIG_LIBS library already brings (none now): ./match
# would build them, the exe does not.
NOT_LINKED = ()
# 0x89f000-0x89f451 (_rwcseg, RenderWare hand-written assembly) and its data (_rwdseg) are assembled from
# third_party/rw-asm with MASM 6.15.8803 (./ml6): the objects define both sections themselves.


# CRT functions libscan.py left out (short wrappers with several identical candidates), called from
# library code. Identified by masked bytes + the call target (tools: crtid in the bring-up notes):
# fread -> _fread_s; operator delete -> _free; floor/ceil -> __floor_default/__ceil_default;
# _CI* by the x87 fallback (fsqrt+fpatan = asin, + fxch = acos; fptan = tan; two args = pow) or the
# name in the descriptor table (sinh/cosh/tanh/fmod); atol -> _strtol; atoi = jmp atol;
# _vsnprintf -> __vsnprintf_l; atof -> __atof_l; strtod -> __strtod_l; memmove (memcpy is identical).
CRT_MANUAL = {0x8573b4: "_fread", 0x8534bd: "??3@YAXPAX@Z", 0x8533b5: "??_V@YAXPAX@Z", 0x855f40: "_memcpy", 0x853c10: "_floor", 0x857830: "_ceil",
              0x8545b0: "__CIasin", 0x854480: "__CIsin", 0x854350: "__CIcos", 0x855090: "__CIlog10", 0x852ef2: "??_U@YAPAXI@Z", 0x854db0: "__CIacos", 0x854b20: "__CIpow", 0x857060: "__CItan",
              0x856580: "_memmove", 0x858119: "_atof", 0x85b33b: "__vsnprintf", 0x85bb54: "_strtod",
              0x854f73: "_atol", 0x854fa2: "_atoi", 0x85b6f8: "__CIsinh", 0x85b702: "__CIcosh",
              0x85b709: "__CItanh", 0x85b71a: "__CIfmod", 0x85be70: "_strlen",
              0x8547ea: "__CIatan2",  # mov edx,0x8d7b90 (descriptor "atan2"); jmp the shared _CI dispatcher
              0x854700: "__CIatan"}  # the x87 fallback is fld1; fpatan (0x854758)

# Run milestones (test only): the first call of each function logs its label (runtime.c, int3 patch).
MARKS = {0x56b890: "FIRST_FRAME",  # first in-game world render (0x54ecc0, fade not full)
         0x637290: "FIRST_PRESENT@FIRST_FRAME#2",  # second frame-end call after FIRST_FRAME
         0x5cac20: "FIRST_CUTSCENE_CLEANUP",
         0x708a20: "FIRST_TRAIN_CONTROL"}

# Temporary shims (not decompilation; never in src/): address -> (callee-popped arg bytes, return
# kind 'v' void / 'i' eax = value / 'f' fldz, value, reason). Each logs "SHIM <addr>" on its first call.
# SHIMS entries that apply even though src defines the function (force_shims patches our code).
FORCED_SHIMS = set()
SHIMS = {
}


def in_lib(a):
    return any(lo <= a < hi for lo, hi, _ in LIBCODE)


_orig_secs = None
def in_orig_lib(a):
    """Inside a section that libscan located in an ORIG_LIBS library: linked from that .lib, so no stub."""
    global _orig_secs
    if _orig_secs is None:
        _orig_secs = []
        for l in ORIG_LIBS:
            p = os.path.join(ROOT, "build", l + "_sections.txt")
            _orig_secs += [(int(f[0], 16), int(f[0], 16) + int(f[1])) for f in (x.split() for x in open(p))] if os.path.exists(p) else []
        _orig_secs.sort()
    i = bisect.bisect_right(_orig_secs, (a, 1 << 40))
    return i > 0 and _orig_secs[i - 1][1] > a


def lib_rel32(lo, hi):
    """(field address, target) of call/jmp/jcc rel32 in [lo, hi) whose target lies outside it
    (linear objdump sweep; cached)."""
    cache = os.path.join(B, f"rel32_{lo:x}_{hi:x}.txt")
    if os.path.exists(cache) and os.path.getmtime(cache) > os.path.getmtime(match.EXE):
        return [tuple(int(x, 16) for x in l.split()) for l in open(cache)]
    out = []
    r = subprocess.run(["objdump", "-d", "--no-show-raw-insn", f"--start-address={lo:#x}", f"--stop-address={hi:#x}",
                        match.EXE], capture_output=True, text=True)
    lines = r.stdout.splitlines()
    insn = re.compile(r"^\s*([0-9a-f]+):\s+(call|jmp|j[a-z]+)\s+0x([0-9a-f]+)\s*$")
    addrs = [int(m.group(1), 16) for l in lines for m in [re.match(r"^\s*([0-9a-f]+):", l)] if m]
    nxt = dict(zip(addrs, addrs[1:] + [hi]))
    for l in lines:
        m = insn.match(l)
        if m:
            a, t = int(m.group(1), 16), int(m.group(3), 16)
            if not lo <= t < hi and nxt[a] - a >= 5:
                out.append((nxt[a] - 4, t))
    with open(cache, "w") as f:
        f.writelines(f"{x:x} {t:x}\n" for x, t in out)
    return out


def undecorate_stdcall(lib):
    """Short import objects for `name@N` get IMPORT_OBJECT_NAME_UNDECORATE, so the DLL is asked for
    `name` (lib /DEF keeps the decoration otherwise)."""
    d = bytearray(open(lib, "rb").read())
    p = 8
    while p + 60 <= len(d):
        size = int(d[p + 48:p + 58])
        m = p + 60
        if d[m:m + 4] == b"\0\0\xff\xff":
            typ = struct.unpack_from("<H", d, m + 18)[0]
            name = bytes(d[m + 20:m + 20 + size - 20]).split(b"\0")[0]
            if (typ >> 2) & 7 in (1, 2) and b"@" in name:  # by name (NAME or NO_PREFIX), decorated
                struct.pack_into("<H", d, m + 18, (typ & ~0x1c) | (3 << 2))
        p = m + size + (size & 1)
    open(lib, "wb").write(d)


# ---------------------------------------------------------------- compile


# Staged functions for files other agents own: build/exe/pending/<unitpath>/<addr>.cpp, same
# annotation format. Built into the exe like src/; ./match ignores them.
PENDING = os.path.join(ROOT, "build", "exe", "pending")


def pending_sources():
    return sorted(glob.glob(os.path.join(PENDING, "**", "*.c*"), recursive=True))


def annotations():
    """match.annotations() plus the pending sources."""
    yield from match.annotations()
    for src in pending_sources():
        lines = open(src).read().splitlines()
        for i, l in enumerate(lines):
            m = match.ANNOT.match(l)
            if m:
                nxt = next((x for x in lines[i + 1:] if x.strip() and not x.strip().startswith("//")), "")
                yield int(m.group(1), 16), src, m.group(2), match.mangled_prefix(nxt)


_lock = None


def unit_dependencies(srcs):
    """{src: [headers it includes]} via `clang -MM` (game units, ~5 s for all); None where clang can't tell,
    so the unit falls back to "any header changed". A unit is rebuilt only when its own inputs changed."""
    import clangdb
    from concurrent.futures import ThreadPoolExecutor
    clangdb.write_db()
    def one(src):
        if not src.endswith(".cpp") or os.sep + "third_party" + os.sep in src:
            return src, None
        r = subprocess.run(clangdb.flags() + ["-MM", "-MG", src], capture_output=True, text=True)
        if r.returncode:
            return src, None
        files = r.stdout.replace("\\\n", " ").split(":", 1)[1].split()
        return src, [os.path.join(ROOT, f) if not os.path.isabs(f) else f for f in files[1:]]
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        return dict(ex.map(one, srcs))


def lock_holder(path):
    """Who holds the flock on path (lslocks), for the waiting message."""
    if not shutil.which("lslocks"):  # Linux only (util-linux); macOS has no equivalent
        return "another build.py / declcheck.py run"
    r = subprocess.run(["lslocks", "-n", "-o", "PID,PATH"], capture_output=True, text=True)
    for line in r.stdout.splitlines():
        f = line.split(None, 1)
        if len(f) == 2 and f[1].strip() == os.path.realpath(path) and f[0] != str(os.getpid()):
            try:
                cmd = open(f"/proc/{f[0]}/cmdline", "rb").read().replace(b"\0", b" ").decode().strip()
            except OSError:
                cmd = "?"
            return f"pid {f[0]} ({cmd[:120]})"
    return "another build.py / declcheck run"


def compile_units(verbose):
    global _lock
    os.makedirs(OBJ, exist_ok=True)
    if _lock is None:  # concurrent build.py / declcheck runs share build/exe/obj: one at a time, held until exit
        import fcntl
        _lock = open(os.path.join(OBJ, ".lock"), "w")
        try:
            fcntl.flock(_lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            print(f"  waiting for the build lock: {lock_holder(_lock.name)}", flush=True)
            fcntl.flock(_lock, fcntl.LOCK_EX)
    # one persistent wineserver for the compiler prefix (not the game's): ~8x faster cl starts
    subprocess.run(["wineserver", "-p600"], env=dict(os.environ, WINEPREFIX=os.path.join(ROOT, "prefix")),
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)  # a capture pipe would be held open by the daemon
    # boot the prefix (services.exe etc.) with no pipes: started by the first cl they would keep its capture pipe open forever
    # (some installs have no `wineboot` link: use `wine wineboot`)
    subprocess.run(["wineboot", "-u"] if shutil.which("wineboot") else ["wine", "wineboot", "-u"],
                   env=dict(os.environ, WINEPREFIX=os.path.join(ROOT, "prefix"), WINEDEBUG="-all"),
                   stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    srcs = sorted(f for d in match.SRC_DIRS for e in ("*.c*", "*.asm") for f in glob.glob(os.path.join(d, "**", e), recursive=True)) + pending_sources()
    srcs = [s for s in srcs if s.endswith((".c", ".cpp", ".asm")) and not any(os.sep + n + os.sep in s for n in NOT_LINKED)]
    hdr = max([os.path.getmtime(h) for h in glob.glob(os.path.join(ROOT, "include", "**", "*"), recursive=True) + glob.glob(os.path.join(ROOT, "src", "**", "*.h"), recursive=True)] + [0])
    deps = unit_dependencies(srcs)  # per unit: the headers it really includes (None: unknown, use `hdr`)
    units, stale, failed = [], [], []
    for src in srcs:
        rel = os.path.relpath(src, PENDING) if src.startswith(PENDING + os.sep) else os.path.relpath(src, os.path.join(ROOT, "src"))
        rel = rel.replace(".." + os.sep, "")  # third_party/...: keep it distinct from src/ names
        prefix = "pending_" if src.startswith(PENDING + os.sep) else ""
        obj = os.path.join(OBJ, prefix + os.path.splitext(rel.replace("/", "_"))[0] + ".obj")
        newest = max([os.path.getmtime(src)] + [os.path.getmtime(h) for h in deps[src] if os.path.exists(h)]) \
            if deps.get(src) is not None else max(os.path.getmtime(src), hdr)
        units.append((src, obj))
        if not os.path.exists(obj) or os.path.getmtime(obj) < newest:
            stale.append((src, obj))
    if stale:
        print(f"  compiling {len(stale)} stale unit(s)", flush=True)
    from concurrent.futures import ThreadPoolExecutor

    def one(u):  # each cl writes its own .obj, so units compile in parallel
        src, obj = u
        parsed, msgs = match.compile_unit(src, FLAGS, obj=obj)
        print("  cl", os.path.relpath(src, ROOT), "" if parsed is not None else "FAILED", flush=True)
        return src, obj, parsed is not None, msgs
    bad = set()
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        for src, obj, ok, msgs in ex.map(one, stale):
            if not ok:
                failed.append((src, msgs))
                bad.add(src)
                if os.path.exists(obj):
                    os.remove(obj)
    objs = [(s, o) for s, o in units if s not in bad]
    return objs, failed


def obj_info(path):
    with open(path, "rb") as f:
        data = f.read()
    secs, _ = match.coff(data)
    syms = relocs.obj_symbols(data)
    return data, secs, syms


# ---------------------------------------------------------------- libraries


def lib_symbols(path):
    """Public symbols of a .lib (first linker member)."""
    d = open(path, "rb").read()
    if d[:8] != b"!<arch>\n":
        return set()
    size = int(d[8 + 48:8 + 58])
    body = d[68:68 + size]
    n = struct.unpack_from(">I", body, 0)[0]
    names = body[4 + 4 * n:].split(b"\0")[:n]
    return {x.decode(errors="replace") for x in names}


def find_lib(name):
    # DirectX 9.0 SDK first: its dinput8.lib has the data-format tables in .text, as the original
    for d in (os.path.join(ROOT, "msvc-dx9sdk", "Lib"), os.path.join(ROOT, "msvc", "lib"), os.path.join(ROOT, "msvc", "winsdk", "Lib")):
        if not os.path.isdir(d):
            continue
        for f in os.listdir(d):
            if f.lower() == name.lower() + ".lib":
                return os.path.join(d, f)
    return None


# ---------------------------------------------------------------- original exe


class Orig(relocs.Exe):
    def __init__(self):
        super().__init__(match.EXE)
        d = self.data
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        self.dirs = [struct.unpack_from("<II", d, pe + 24 + 96 + 8 * i) for i in range(16)]
        self.sections = {}
        n = struct.unpack_from("<H", d, pe + 6)[0]
        off = pe + 24 + struct.unpack_from("<H", d, pe + 20)[0]
        for i in range(n):
            name = d[off:off + 8].rstrip(b"\0").decode()
            vs, va, rs, rp = struct.unpack_from("<IIII", d, off + 8)
            ch = struct.unpack_from("<I", d, off + 36)[0]
            self.sections[name] = (self.base + va, vs, rs, rp, ch)
            off += 40
        self.sites = self._reloc_sites()

    def _reloc_sites(self):
        rva, size = self.dirs[5]
        p, end, out = self.base + rva, self.base + rva + size, []
        while p < end:
            page, bs = struct.unpack("<II", self.read(p, 8))
            for i in range((bs - 8) // 2):
                w = struct.unpack("<H", self.read(p + 8 + 2 * i, 2))[0]
                if w >> 12 == 3:
                    out.append(self.base + page + (w & 0xfff))
            p += bs
        return out

    def import_tables(self):
        """[lo, hi) of the import directory with its ILTs, hint/name entries and DLL names."""
        b, (rva, size) = self.base, self.dirs[1]
        lo, hi = b + rva, b + rva + size
        while True:
            ilt, _, _, name, iat = struct.unpack("<IIIII", self.read(b + rva, 20))
            if not iat:
                break
            hi = max(hi, b + name + len(self.cstr(b + name)) + 1)
            k = 0
            while True:
                e = self.u32(b + ilt + 4 * k)
                hi = max(hi, b + ilt + 4 * k + 4)
                if not e:
                    break
                if not e & 0x80000000:
                    hi = max(hi, b + e + 2 + len(self.cstr(b + e + 2)) + 1)
                k += 1
            rva += 20
        return lo, (hi + 3) & ~3

    def in_image(self, a):
        return any(va <= a < va + max(vs, 1) for va, vs, *_ in self.sections.values())


# ---------------------------------------------------------------- COFF writer


class Coff:
    """Minimal i386 COFF object writer."""

    def __init__(self):
        self.secs = []   # dict(name, data(bytes|None), size, flags, relocs[(off, symname_or_idx, type)])
        self.syms = []   # (name, value, secno, type, cls, aux bytes)
        self.index = {}  # name -> raw symbol index
        self.nraw = 0

    def section(self, name, data, flags, size=None):
        self.secs.append(dict(name=name, data=data, size=len(data) if data is not None else size,
                              flags=flags, relocs=[]))
        n = len(self.secs)
        aux = struct.pack("<IHHIHB3x", self.secs[-1]["size"], 0, 0, 0, 0, 0)
        self._sym(f"$sec{n}", name, 0, n, 0, 3, aux)
        return n

    def _sym(self, key, name, value, sec, typ, cls, aux=b""):
        self.index[key] = self.nraw
        self.syms.append((name, value, sec, typ, cls, aux))
        self.nraw += 1 + len(aux) // 18
        return self.index[key]

    def define(self, name, sec, value, func=False):
        if name not in self.index:
            self._sym(name, name, value, sec, 0x20 if func else 0, 2)

    def extern(self, name, func=False):
        if name not in self.index:
            self._sym(name, name, 0, 0, 0x20 if func else 0, 2)
        return self.index[name]

    def reloc(self, sec, off, sym, typ):
        """sym: an external name or ('sec', n) for the section symbol."""
        idx = self.index[f"$sec{sym[1]}"] if isinstance(sym, tuple) else self.extern(sym)
        self.secs[sec - 1]["relocs"].append((off, idx, typ))

    def write(self, path):
        strtab = bytearray(4)
        hdr_end = 20 + 40 * len(self.secs)
        body, sechdrs, pos = bytearray(), bytearray(), hdr_end
        for s in self.secs:
            raw = 0
            if s["data"] is not None:
                raw = pos + len(body)
                body += s["data"]
                body += b"\0" * (-len(body) % 4)
            rels = sorted(s["relocs"])
            nrel, flags = len(rels), s["flags"]
            relptr = pos + len(body) if rels else 0
            if nrel > 0xffff:
                flags |= 0x01000000  # IMAGE_SCN_LNK_NRELOC_OVFL: real count in the first entry
                body += struct.pack("<IIH", nrel + 1, 0, 0)
                nrel = 0xffff
            for off, idx, typ in rels:
                body += struct.pack("<IIH", off, idx, typ)
            body += b"\0" * (-len(body) % 4)
            name = s["name"].encode()
            if len(name) > 8:
                name = b"/" + str(len(strtab)).encode()
                strtab += s["name"].encode() + b"\0"
            sechdrs += struct.pack("<8sIIIIIIHHI", name.ljust(8, b"\0"), 0, 0, s["size"], raw, relptr, 0,
                                   nrel, 0, flags)
        symtab = bytearray()
        for name, value, sec, typ, cls, aux in self.syms:
            nb = name.encode()
            if len(nb) <= 8:
                field = nb.ljust(8, b"\0")
            else:
                field = struct.pack("<II", 0, len(strtab))
                strtab += nb + b"\0"
            symtab += field + struct.pack("<IhHBB", value, sec, typ, cls, len(aux) // 18) + aux
        struct.pack_into("<I", strtab, 0, len(strtab))
        symptr = hdr_end + len(body)
        head = struct.pack("<HHIIIHH", 0x14C, len(self.secs), 0, symptr, self.nraw, 0, 0)
        with open(path, "wb") as f:
            f.write(head + sechdrs + body + symtab + strtab)


# ---------------------------------------------------------------- resources


def write_res(orig, path):
    """Original .rsrc tree -> .res file (type/name/lang entries)."""
    base = orig.sections[".rsrc"][0]

    def entries(off):
        named, ids = struct.unpack("<HH", orig.read(base + off + 12, 4))
        for i in range(named + ids):
            n, t = struct.unpack("<II", orig.read(base + off + 16 + 8 * i, 8))
            if n & 0x80000000:
                ln = struct.unpack("<H", orig.read(base + (n & 0x7fffffff), 2))[0]
                key = orig.read(base + (n & 0x7fffffff) + 2, 2 * ln).decode("utf-16le")
            else:
                key = n
            yield key, t

    def ident(k):
        if isinstance(k, int):
            return struct.pack("<HH", 0xffff, k)
        return (k + "\0").encode("utf-16le")

    out = bytearray(b"\0\0\0\0\x20\0\0\0\xff\xff\0\0\xff\xff\0\0" + b"\0" * 16)  # empty header entry
    for typ, t1 in entries(0):
        for name, t2 in entries(t1 & 0x7fffffff):
            for lang, t3 in entries(t2 & 0x7fffffff):
                rva, size, cp, _ = struct.unpack("<IIII", orig.read(base + t3, 16))
                data = orig.read(orig.base + rva, size)
                h = ident(typ) + ident(name)
                h += b"\0" * (-len(h) % 4)
                h += struct.pack("<IHHII", 0, 0x1030, lang, 0, 0)
                out += struct.pack("<II", size, 8 + len(h)) + h + data
                out += b"\0" * (-len(out) % 4)
    open(path, "wb").write(out)


# ---------------------------------------------------------------- symbol resolution


def pin_data(objs, info, address_of, orig):
    """Our data definitions with a known original address live at that address: a patched copy of the
    object turns each into an undefined external, which resolves to the label in the data blob like
    any other extern. So every unit (whatever name or type it uses for the address) and every blob
    pointer sees one object in the original layout, and our dynamic initializers fill the original
    storage. COMDAT data (vtables, strings, selectany) keeps its own definition."""
    blob = [(v[0], v[0] + v[1]) for k, v in orig.sections.items() if k in (".rdata", ".data")]
    out, pinned = [], set()
    os.makedirs(os.path.join(B, "pinned"), exist_ok=True)
    for src, obj in objs:
        data, secs, syms = info[obj]
        flags = relocs.sec_flags(data)
        hits = []
        for i, s in syms.items():
            if s["cls"] != 2 or s["sec"] <= 0 or s["func"] or flags[s["sec"] - 1] & 0x1000:
                continue
            a, _ = address_of(s["name"])
            if a is None:  # a function-local static: its `// 0x` comment in this file
                a = relocs.local_static_address(s["name"], src, orig.sections[".text"][0], orig.sections[".reloc"][0])
            if a is not None and not is_code(a) and any(l <= a < h for l, h in blob):
                hits.append(i)
        if not hits:
            out.append((src, obj))
            continue
        buf = bytearray(data)
        symptr = struct.unpack_from("<I", buf, 8)[0]
        for i in hits:
            struct.pack_into("<Ih", buf, symptr + i * 18 + 8, 0, 0)  # value 0, section UNDEF
            name = syms[i]["name"]
            pinned.add(name)
        p = os.path.join(B, "pinned", os.path.basename(obj))
        open(p, "wb").write(buf)
        info[p] = obj_info(p)
        out.append((src, p))
    return out, pinned


def force_shims(objs, info, ours):
    """FORCED_SHIMS whose function we define: a patched copy of the object starts that function with
    the shim's return (`[mov eax,v | fldz] ret n`), so every caller (same object too) gets the no-op.
    Test only, temporary; no SHIM log line for these."""
    out = []
    os.makedirs(os.path.join(B, "forced"), exist_ok=True)
    for src, obj in objs:
        data, secs, syms = info[obj]
        hits = [(a, s) for a in FORCED_SHIMS if a in ours for s in syms.values()
                if s["name"] == ours[a] and s["sec"] > 0]
        if not hits:
            out.append((src, obj))
            continue
        buf = bytearray(data)
        for a, s in hits:
            pop, kind, val = SHIMS[a][:3]
            code = (b"\xb8" + struct.pack("<I", val & 0xffffffff) if kind == "i" else b"\xd9\xee" if kind == "f" else b"")
            code += b"\xc2" + struct.pack("<H", pop) if pop else b"\xc3"
            hdr = 20 + (s["sec"] - 1) * 40
            raw, relptr = struct.unpack_from("<II", buf, hdr + 20)
            nrel = struct.unpack_from("<H", buf, hdr + 32)[0]
            if any(s["value"] <= struct.unpack_from("<I", buf, relptr + j * 10)[0] < s["value"] + len(code)
                   for j in range(nrel)):
                warn(f"FORCED SHIM {a:#x}: a relocation in its first {len(code)} bytes, not forced")
                continue
            buf[raw + s["value"]:raw + s["value"] + len(code)] = code
            print(f"  forced shim {a:#x} over {s['name']}", flush=True)
        p = os.path.join(B, "forced", os.path.basename(obj))
        open(p, "wb").write(buf)
        info[p] = obj_info(p)
        out.append((src, p))
    return out


def func_bytes(data, name):
    """The raw bytes of the section defining `name` (relocated fields as compiled)."""
    for s in relocs.obj_symbols(data).values():
        if s["name"] == name and s["sec"] > 0:
            hdr = 20 + (s["sec"] - 1) * 40
            size, raw = struct.unpack_from("<II", data, hdr + 16)
            return data[raw:raw + size]
    return None


def comdat_selection(data):
    """section number -> COMDAT selection (from the section symbols' aux records)."""
    symptr, nsym = struct.unpack_from("<II", data, 8)
    nsec = struct.unpack_from("<H", data, 2)[0]
    flags = [struct.unpack_from("<I", data, 20 + i * 40 + 36)[0] for i in range(nsec)]
    out, i = {}, 0
    while i < nsym:
        off = symptr + i * 18
        value, sec, typ, cls, naux = struct.unpack_from("<IhHBB", data, off + 8)
        if cls == 3 and value == 0 and naux and 0 < sec <= nsec and flags[sec - 1] & 0x1000 and sec not in out:
            out[sec] = data[off + 18 + 14]
        i += 1 + naux
    return out


def localize_duplicates(objs, info):
    """Functions defined in several objects (LNK2005). The original inlines many ctors/dtors into
    several units (each ??_G or caller has its own copy), so our sources define them again there
    (`inline` copies, `~X() {}` bodies of a `target: ??_G`). The definition whose source annotates
    that symbol (its own address) is the real one; every other copy is made static in a patched
    copy of its object, so that object keeps using its own copy, like the original. Without an
    annotated owner the first object keeps the external one."""
    defs = collections.defaultdict(list)  # name -> [obj]
    strong = set()  # names with a definition that is not a select-any COMDAT: those clash
    for src, obj in objs:
        sel = comdat_selection(info[obj][0])
        for s in info[obj][2].values():
            if s["func"] and s["sec"] > 0 and s["cls"] == 2:
                defs[s["name"]].append(obj)
                if sel.get(s["sec"]) != 2:  # IMAGE_COMDAT_SELECT_ANY
                    strong.add(s["name"])
    dups = {n: o for n, o in defs.items() if len(o) > 1 and n in strong}
    if not dups:
        return objs
    owner = collections.defaultdict(set)
    by_src = dict(objs)
    for addr, src, target, prefix in annotations():
        obj = by_src.get(src)
        if not obj:
            continue
        names = {s["name"] for s in info[obj][2].values() if s["func"] and s["sec"] > 0 and s["cls"] == 2 and
                 (s["name"] == target if target else prefix and s["name"].startswith(prefix))}
        if len(names) == 1 and next(iter(names)) in dups:
            owner[next(iter(names))].add(obj)
    local = collections.defaultdict(set)  # obj -> names made static
    for name, os_ in dups.items():
        keep = owner[name]
        if len(keep) != 1 and len({func_bytes(info[o][0], name) for o in os_}) == 1:
            keep = {os_[0]}  # no annotated owner, identical copies: any one will do
        if len(keep) != 1:
            warn(f"duplicate {name}: {len(keep)} annotated owners in {', '.join(sorted(map(os.path.basename, os_)))}"
                 + ", the first object's copy is used")
            keep = {os_[0]}
        for o in os_:
            if o not in keep:
                local[o].add(name)
    out = []
    os.makedirs(os.path.join(B, "localized"), exist_ok=True)
    for src, obj in objs:
        if obj not in local:
            out.append((src, obj))
            continue
        data, secs, syms = info[obj]
        buf = bytearray(data)
        symptr = struct.unpack_from("<I", buf, 8)[0]
        for i, s in syms.items():
            if s["name"] in local[obj] and s["sec"] > 0 and s["cls"] == 2:
                buf[symptr + i * 18 + 16] = 3  # IMAGE_SYM_CLASS_STATIC
        p = os.path.join(B, "localized", os.path.basename(obj))
        open(p, "wb").write(buf)
        info[p] = obj_info(p)
        out.append((src, p))
    return out


def symbol_usage(objects, info):
    """Live definitions/references after section selection, including pinned externs."""
    defined, undefined, rel32_used = set(), collections.defaultdict(set), set()
    for obj in objects:
        data, secs, syms = info[obj]
        flags = relocs.sec_flags(data)
        for sym in syms.values():
            if sym["cls"] == 2 and sym["sec"] > 0 and not flags[sym["sec"] - 1] & LNK_REMOVE:
                defined.add(sym["name"])
            elif sym["cls"] == 2 and sym["sec"] == 0:
                if sym["value"]:
                    defined.add(sym["name"])  # COFF common definition
                else:
                    # LINK resolves even unreferenced UNDEF records. Pinning
                    # creates these for globals with no code relocation too.
                    undefined[sym["name"]].add(obj)
        for sec, flag in zip(secs, flags):
            if flag & LNK_REMOVE:
                continue
            for _, index, typ in sec["rels"]:
                sym = syms[index]
                if sym["cls"] == 2 and sym["sec"] == 0:
                    undefined[sym["name"]].add(obj)
                    if typ == REL32:
                        rel32_used.add(sym["name"])
    for name in defined:
        undefined.pop(name, None)
    return defined, undefined, rel32_used


def our_functions(objs, info):
    """original address -> our external symbol, for annotated functions."""
    out, by_name = {}, {}
    for addr, src, target, prefix in annotations():
        obj = dict(objs).get(src)
        if not obj:
            continue
        data, secs, syms = info[obj]
        cands = [s for s in syms.values() if s["func"] and s["sec"] > 0 and s["cls"] == 2 and
                 (s["name"] == target if target else prefix and s["name"].startswith(prefix))]
        if len({s["name"] for s in cands}) == 1:
            out[addr] = cands[0]["name"]
            by_name[cands[0]["name"]] = addr
    return out, by_name


def reloc_targets(objs, info, orig):
    """name -> {original addresses} from relocations inside our functions that match byte-for-byte."""
    seen = collections.defaultdict(set)
    obj_of, coffs = dict(objs), {}
    for addr, src, target, prefix in annotations():
        obj = obj_of.get(src)
        if not obj:
            continue
        data, secs, syms = info[obj]
        if obj not in coffs:  # once per object, not once per function
            coffs[obj] = match.coff(data)
        parsed = coffs[obj]
        got = match.extract(addr, parsed, target, prefix, orig.data)
        if isinstance(got, str):
            continue
        mine, theirs, _, fn = got
        if mine != theirs:
            continue
        sec = secs[fn["sec"] - 1]
        for va, si, typ in sec["rels"]:
            if not fn["value"] <= va < fn["value"] + len(mine):
                continue
            s = syms[si]
            if s["sec"] != 0 or s["cls"] != 2:
                continue
            fa = addr + va - fn["value"]
            field = orig.u32(fa)
            addend = struct.unpack_from("<i", sec["data"], va)[0]
            t = (fa + 4 + field) if typ == REL32 else field if typ == DIR32 else None
            if t is not None:
                seen[s["name"]].add((t - addend) & 0xffffffff)
    return seen


def resolver(objs, info, orig):
    """address_of(name) -> (original address, how) or (None, None) for our symbol names."""
    seen = reloc_targets(objs, info, orig)
    lo, hi = orig.sections[".text"][0], orig.sections[".reloc"][0]
    decl = relocs.decl_addresses(lo, hi)
    for f in pending_sources() + glob.glob(os.path.join(PENDING, "**", "*.h"), recursive=True):
        relocs._scan(f, decl, lo, hi)
    vtables = relocs.load_vtables()

    # These constructor overloads share a declaration key. Their reconstructed
    # bodies have distinct raw names and the same thiscall argument layout.
    run_anim_ctors = {
        "??0CTaskSimpleRunAnim@@QAE@HHMD@Z": 0x639f80,
        "??0CTaskSimpleRunAnim@@QAE@HHMFPBDD@Z": 0x639fd0,
    }

    def address_of(name):
        if name in run_anim_ctors:
            return run_anim_ctors[name], "constructor overload"
        k = relocs.name_key(name)
        if k and len(decl.get(k, ())) == 1:
            return next(iter(decl[k])), "decl comment"
        if name.startswith("??_7"):
            v = vtables.get(name[4:].split("@")[0])
            if v and len(v) == 1:
                return next(iter(v)), "vtable"
        if len(seen.get(name, ())) == 1:
            return next(iter(seen[name])), "reloc analysis"
        m = None if re.match(r"\?[^@?]+@\?(?:\d|[A-P]+@)\?\?", name) else re.search(r"_([0-9a-f]{6,8})(?:@|$)", k[1] if k else name)  # a function-local static carries its function's suffix
        if m and orig.in_image(int(m.group(1), 16)):
            return int(m.group(1), 16), "name suffix"
        return None, None
    return address_of


def main():
    verbose = "-v" in sys.argv
    os.makedirs(B, exist_ok=True)
    print("compile", flush=True)
    objs, failed = compile_units(verbose)
    if failed:  # a unit left out would turn its functions into stubs: refuse to link instead
        for src, msgs in failed:
            print(f"COMPILE FAILED {os.path.relpath(src, ROOT)}:", file=sys.stderr)
            for m in msgs[-5:]:
                print("  " + m, file=sys.stderr)
        sys.exit(f"{len(failed)} unit(s) failed to compile")
    rt_obj = os.path.join(B, "runtime.obj")
    rt_src = os.path.join(ROOT, "tools", "exe", "runtime.c")
    if not os.path.exists(rt_obj) or os.path.getmtime(rt_obj) < os.path.getmtime(rt_src):
        parsed, msgs = match.compile_unit(rt_src, "/nologo /c /O1 /Oy- /GS-", obj=rt_obj)
        if parsed is None:
            sys.exit("runtime.c: " + "\n".join(msgs))

    print("analyse", flush=True)
    orig = Orig()
    info = {obj: obj_info(obj) for _, obj in objs}
    info[rt_obj] = obj_info(rt_obj)
    libs = {}
    for l in ["libcmt", "libcpmt", "oldnames"] + ORIG_LIBS + SDK_LIBS:
        p = find_lib(l)
        if p:
            libs[l] = lib_symbols(p)
        else:
            warn(f"no import lib {l}.lib")
    libsyms = set().union(*libs.values())

    ours, ours_by_name = our_functions(objs, info)
    address_of = resolver(objs, info, orig)
    objs, pinned = pin_data(objs, info, address_of, orig)
    objs = force_shims(objs, info, ours)
    annotation_list = list(annotations())
    objs, comdat_report = select_comdats(objs, info, annotation_list, os.path.join(B, "selected"), obj_info, warn)
    objs = localize_duplicates(objs, info)
    native_inits = [orig.u32(a) for a in range(0x8a03b0, 0x8a0ad0, 4)]
    objs, init_exports = order_initializers(objs, info, annotation_list, native_inits,
                                          os.path.join(B, "initializers"), obj_info)
    ours.update(init_exports)
    ours_by_name.update((name, addr) for addr, name in init_exports.items())
    defined, undefined, rel32_used = symbol_usage([o for _, o in objs] + [rt_obj], info)
    with open(os.path.join(B, "comdat-selection.json"), "w") as f:
        json.dump(comdat_report, f, indent=2)
        f.write("\n")
    libcmt_hits = relocs.load_libcmt()

    # imports our code needs that no SDK lib has -> generated import libs
    orig_imports = {}
    for slot, (dll, fn) in orig.iat.items():
        orig_imports[fn] = dll
    gen = collections.defaultdict(list)
    code_alias = collections.defaultdict(set)   # addr -> names (stubs)
    data_labels = {}                            # name -> addr
    iat_alias = {}                              # name -> __imp_ symbol (a data name for an IAT slot)
    nameonly_code, nameonly_data = set(), set()
    how = collections.Counter()
    for name in sorted(undefined):
        if name in libsyms:
            how["library"] += 1
            continue
        if name.startswith("__imp_"):
            plain = relocs.undecorate_c(name[6:])
            dll = orig_imports.get(plain)
            if dll is None:  # dllimport by ordinal, e.g. EAXDirectSoundCreate8
                slot, _ = address_of(name[6:])
                imp = orig.iat.get(slot)
                if imp and imp[1].startswith("#"):
                    dll, plain = imp
            if dll in GEN_DLLS:
                gen[dll].append((name[6:], plain))
                how["generated import lib"] += 1
            else:
                warn(f"UNRESOLVED import {name} (original: {dll})")
            continue
        a, src = address_of(name)
        if a is None:
            if name in rel32_used or re.match(r"\?[^@]+@.*@@[A-Z]{2}[A-Z]", name) and "@@3" not in name and "@@2" not in name:
                nameonly_code.add(name)
                how["code, no address (named stub)"] += 1
            else:
                nameonly_data.add(name)
                how["data, no address (placeholder)"] += 1
            warn(f"NO ADDRESS {name}  (used in {', '.join(os.path.basename(o) for o in sorted(undefined[name]))})")
            continue
        imp = orig.import_at(a)  # resolved to an original `jmp [IAT]` thunk: an import without dllimport
        if imp and a in orig.iat and imp[0] not in GEN_DLLS:
            # the name is the IAT slot itself (asm `call [slot]`): link it to the SDK lib's import pointer
            slot = [x for x in libsyms if x.startswith("__imp_") and relocs.undecorate_c(x[6:]) == imp[1]]
            if len(slot) == 1:
                iat_alias[name] = slot[0]
                how["IAT slot (alias of the import pointer)"] += 1
                continue
        if imp:
            if imp[0] in GEN_DLLS:
                gen[imp[0]].append((name, imp[1]))
                how["generated import lib"] += 1
            else:
                warn(f"UNRESOLVED import {name} (original thunk {a:#x} -> {imp[0]}!{imp[1]})")
            continue
        how[src] += 1
        if in_lib(a):
            data_labels[name] = a
            how["library code (label)"] += 1
        elif is_code(a):
            code_alias[a].add(name)
        else:
            data_labels[name] = a

    # every name our objects use and none defines, by what would have to define it (tools/linkcheck.py: the
    # names a link without the original's code and data (the 64-bit port) cannot resolve)
    with open(os.path.join(B, "libnames.txt"), "w") as f:  # names a library or import resolves (linkcheck --file)
        f.write("".join(n + "\n" for n in sorted(undefined) if n in libsyms or n.startswith("__imp_") or n in iat_alias))
    with open(os.path.join(B, "unresolved.tsv"), "w") as f:
        for name in sorted(undefined):
            if name in libsyms or name in pinned or name.startswith("__imp_") or name in iat_alias:
                continue
            a, _ = address_of(name)
            if a is None:
                kind = "code-noaddr" if name in nameonly_code else "data-noaddr"
            elif orig.import_at(a):
                continue
            elif in_lib(a):
                kind = "lib-code"
            elif CRT[0] <= a < CRT[1]:
                kind = "crt-code"
            elif is_code(a):
                kind = "code"
            else:
                kind = "data"
            users = ",".join(sorted(os.path.basename(o) for o in undefined[name]))
            f.write(f"{kind}\t{'' if a is None else hex(a)}\t{name}\t{users}\n")

    # our data symbols with a known original address: blob relocations to it go to ours
    our_data = {}
    for name in defined:
        if name in ours_by_name:
            continue
        a, _ = address_of(name)
        if a is not None and not is_code(a):
            our_data.setdefault(a, name)

    # ------------------------------------------------ data object
    print("data", flush=True)
    excl = [(orig.base + orig.dirs[12][0], orig.base + orig.dirs[12][0] + orig.dirs[12][1], "IAT"),
            (0x8a03ac, 0x8a0b10, "CRT init/term tables (.CRT$XC*/XI*/XP*/XT*): libcmt has its own, "
                                 "game initializers re-emitted as .CRT$XCU"),
            (*orig.import_tables(), "import directory, ILTs, hint/name table, DLL names")]

    def excluded(a):
        return any(l <= a < h for l, h, _ in excl)

    co = Coff()
    blobs = []  # (secno, start, end)
    r = orig.sections[".rdata"]
    d = orig.sections[".data"]
    layout = [(".rdata", r[0], r[0] + r[1], 0x40D00040),          # align 4096: page offsets as in the original
              (".data", d[0], d[0] + d[2], 0xC0D00040),
              (".bss", d[0] + d[2], d[0] + d[1], 0xC0D00080)]
    # _rwdseg: defined by third_party/rw-asm/x87_3_fpu.asm; _TEXT_HA: by third_party/hasp/hasp.asm
    layout += [(f"LIB{i}", lo, hi, 0x60500020) for i, (lo, hi, _) in enumerate(LIBCODE)]
    raw = {}
    for name, s, e, fl in layout:
        if fl & 0x80:
            n = co.section(name, None, fl, size=e - s)
        else:
            buf = bytearray(orig.read(s, e - s) or b"")
            buf += b"\0" * (e - s - len(buf))
            for l, h, _ in excl:
                for x in range(max(l, s), min(h, e)):
                    buf[x - s] = 0
            raw[n := co.section(name, buf, fl)] = (buf, s)
        blobs.append((n, s, e))

    def where(a):
        for n, s, e in blobs:  # containing section first: an address at the end of .data is .bss's start
            if s <= a < e:
                return n, s
        for n, s, e in blobs:  # one past the end (end-of-array pointers)
            if a == e:
                return n, s
        return None, None

    stub_addrs = set()
    stub_refs = []  # (stub address, kind, referrer) -> build/exe/stub-refs.tsv (tools/exe/stubcheck.py)
    crt_name = {a: k for k, v in libcmt_hits.items() for a in v if len(v) == 1 and (k in libs["libcmt"] or k in libs.get("libcpmt", ()))}
    for l in ORIG_LIBS:  # one global name at an address, defined by that library
        hp = os.path.join(ROOT, "build", l + "_hits.txt")
        byaddr = collections.defaultdict(set)
        for f in (x.split() for x in open(hp)) if os.path.exists(hp) and l in libs else []:
            if len(f) >= 4 and f[3] in libs[l] and f[-1] != "copy":
                byaddr[int(f[0], 16)].add(f[3])
        crt_name.update({a: next(iter(v)) for a, v in byaddr.items() if len(v) == 1})
    crt_name.update(CRT_MANUAL)
    # libcmt_hits matches code with relocations masked, so a narrow/wide pair of thin wrappers
    # (fopen/_wfopen, printf/wprintf, _getcwd/_wgetcwd) has identical bytes and the scan kept one of
    # them arbitrarily. The game and RenderWare are ANSI: prefer the narrow name when it exists.
    for a, k in list(crt_name.items()):
        m = re.match(r"(_+)w(\w+)$", k)  # __wfopen (C _wfopen) -> _fopen; __wgetcwd -> __getcwd
        for narrow in ([m.group(1) + m.group(2), m.group(1)[1:] + m.group(2)] if m else []):
            if narrow in libs["libcmt"]:
                crt_name[a] = narrow
                break
    for name, a in data_labels.items():
        n, s = where(a)
        if n is None:
            warn(f"label {name} {a:#x} outside the data blob")
            nameonly_data.add(name)
            continue
        co.define(name, n, a - s)

    by_plain = {}  # plain C name -> (thunk symbol, __imp_ symbol) from the SDK import libs
    for l in SDK_LIBS:
        for sym in libs.get(l, ()):
            if sym.startswith("__imp_"):
                by_plain.setdefault(relocs.undecorate_c(sym[6:]), (sym[6:], sym))

    def imp_sym(slot, thunk=False):
        imp = orig.import_at(slot)
        e = imp and by_plain.get(imp[1])
        if not e:
            return None
        return e[0] if thunk else e[1]

    nrel = collections.Counter()
    sites = set(orig.sites)
    for lo, hi, _ in LIBCODE:
        n, s = where(lo)
        buf = raw[n][0]
        for field, t in lib_rel32(lo, hi):
            if any(x in sites for x in range(field - 3, field + 4)):
                continue  # objdump decoded a jump table or other relocated data
            if t in ours:
                sym = ours[t]
            elif t in crt_name:
                sym = crt_name[t]
            elif orig.import_at(t):
                sym = imp_sym(t, thunk=True)
                if not sym:
                    warn(f"library rel32 at {field:#x} -> import thunk {t:#x} {orig.import_at(t)}: no import lib symbol")
                    continue
            elif in_lib(t):
                tn, ts = where(t)
                struct.pack_into("<i", buf, field - s, t - ts)
                co.reloc(n, field - s, ("sec", tn), REL32)
                nrel["lib rel32 -> other library"] += 1
                continue
            elif is_code(t) or CRT[0] <= t < CRT[1]:
                sym = f"Func_{t:x}"; stub_addrs.add(t); stub_refs.append((t, "library-code", field))
            else:
                continue  # not a plausible target: a mis-decoded data byte
            struct.pack_into("<I", buf, field - s, 0)
            co.reloc(n, field - s, sym, REL32)
            nrel["lib rel32 -> out"] += 1

    for site in orig.sites:
        n, s = where(site)
        if n is None or excluded(site) or n not in raw:
            continue
        buf = raw[n][0]
        tgt = struct.unpack_from("<I", buf, site - s)[0]
        off = site - s
        if tgt in orig.iat and imp_sym(tgt):  # `call [slot]` in library code -> the import's __imp_ symbol
            struct.pack_into("<I", buf, off, 0)
            co.reloc(n, off, imp_sym(tgt), DIR32)
            nrel["-> import"] += 1
            continue
        if in_lib(tgt):
            tn, ts = where(tgt)
            struct.pack_into("<I", buf, off, tgt - ts)
            co.reloc(n, off, ("sec", tn), DIR32)
            nrel["-> library code"] += 1
            continue
        if is_code(tgt):
            if tgt in ours:
                sym = ours[tgt]; nrel["code -> ours"] += 1
            elif tgt in crt_name:
                sym = crt_name[tgt]; nrel["code -> libcmt"] += 1
            else:
                sym = f"Func_{tgt:x}"; stub_addrs.add(tgt); nrel["code -> stub"] += 1; stub_refs.append((tgt, "data", site))
            struct.pack_into("<I", buf, off, 0)
            co.reloc(n, off, sym, DIR32)
        elif tgt in our_data:
            struct.pack_into("<I", buf, off, 0)
            co.reloc(n, off, our_data[tgt], DIR32)
            nrel["data -> ours"] += 1
        else:
            tn, ts = where(tgt)
            if tn is None:
                nrel["skipped (target outside blob)"] += 1
                if not excluded(tgt) or tgt < 0x8a03ac:
                    warn(f"data reloc at {site:#x} -> {tgt:#x}: target not in data blob, left as is")
                continue
            struct.pack_into("<I", buf, off, tgt - ts)
            co.reloc(n, off, ("sec", tn), DIR32)
            nrel["data -> data"] += 1

    # One game initializer table, in original order. Generated static functions have
    # been exported and their object-local table entries removed above.
    inits, xcu_names = [], []
    init_order = []
    for f in native_inits:
        if not f or CRT[0] <= f < CRT[1]:
            continue
        if f not in ours:
            inits.append(f)
            xcu_names.append(f"Init_{f:x}")
        else:
            xcu_names.append(ours[f])
        init_order.append((f, xcu_names[-1]))
    with open(os.path.join(B, "initializer-order.tsv"), "w") as f:
        f.write("".join(f"{addr:08x}\t{name}\n" for addr, name in init_order))
    xcu = co.section(".CRT$XCU", bytes(4 * len(xcu_names)), 0x40300040)
    for i, nm in enumerate(xcu_names):
        co.reloc(xcu, 4 * i, nm, DIR32)
    co.write(os.path.join(B, "data.obj"))

    # ------------------------------------------------ stubs
    print("stubs", flush=True)
    funcs = {}
    for l in open(os.path.join(ROOT, "build", "functions.tsv")):
        f = l.split("\t")
        funcs[int(f[0], 16)] = int(f[1])
    # names other units use for a function we define under another name: thunks to ours
    thunk_alias = {a: code_alias.pop(a) - {ours[a]} for a in list(code_alias) if a in ours}
    # names declared at a known CRT address (e.g. a class-scoped operator new at 0x8535ae ??2): thunks to libcmt
    crt_alias = {a: code_alias.pop(a) for a in list(code_alias) if a in crt_name}
    for a in SHIMS:
        if a in ours and a not in FORCED_SHIMS:
            warn(f"SHIM {a:#x} is also defined in src ({ours[a]}): the src definition wins")
    for a, names in code_alias.items():  # names our objects use for an address nobody defines
        for nm in names:
            stub_refs.append((a, "our-code", nm + " <- " + ",".join(sorted(os.path.basename(o) for o in undefined.get(nm, ())))))
    all_stub = {a for a in funcs if not CRT[0] <= a < CRT[1] and a not in ours and not in_lib(a) and not in_orig_lib(a)} | stub_addrs | set(code_alias)
    with open(os.path.join(B, "stub-refs.tsv"), "w") as f:  # one row per reference; a stub nobody references has none
        f.write("# addr\tsize\tkind\treferrer\n")
        refd = collections.defaultdict(list)
        for a, kind, who in stub_refs:
            refd[a].append((kind, who))
        for a in sorted(all_stub):
            rows = refd.get(a) or [("none", "")]
            for kind, who in rows:
                f.write(f"{a:x}\t{funcs.get(a, 0)}\t{kind}\t{who if isinstance(who, str) else format(who, 'x')}\n")
    so = Coff()
    text, recs = bytearray(), bytearray()
    tsec = so.section(".text", b"", 0x60500020)
    rsec = so.section(".rdata", b"", 0x40300040)
    table = []

    def stub(names, addr, init=False):
        off = len(text)
        roff = len(recs)
        label = sorted(names)[0] if names else ""
        recs.extend(struct.pack("<I", addr) + label.encode() + b"\0")
        recs.extend(b"\0" * (-len(recs) % 4))
        if addr in SHIMS:  # push rec; call shim; add esp,4; [mov eax,v | fldz]; ret n
            pop, kind, val = SHIMS[addr][:3]
            text.extend(b"\x68\0\0\0\0\xe8\0\0\0\0\x83\xc4\x04")
            so.reloc(tsec, off + 1, ("sec", rsec), DIR32)
            so.reloc(tsec, off + 6, "_gta_shim", REL32)
            if kind == "i":
                text.extend(b"\xb8" + struct.pack("<I", val & 0xffffffff))
            elif kind == "f":
                text.extend(b"\xd9\xee")
            text.extend(b"\xc2" + struct.pack("<H", pop) if pop else b"\xc3")
        elif init:  # push rec; call skip; add esp,4; ret
            text.extend(b"\x68\0\0\0\0\xe8\0\0\0\0\x83\xc4\x04\xc3")
            so.reloc(tsec, off + 1, ("sec", rsec), DIR32)
            so.reloc(tsec, off + 6, "_gta_skip_init", REL32)
        else:     # push rec; jmp missing
            text.extend(b"\x68\0\0\0\0\xe9\0\0\0\0")
            so.reloc(tsec, off + 1, ("sec", rsec), DIR32)
            so.reloc(tsec, off + 6, "_gta_missing", REL32)
        patches.append((off + 1, roff))
        text.extend(b"\xcc" * (-len(text) % 16))
        return off

    patches = []
    for a in sorted(all_stub):
        names = code_alias.get(a, set())
        off = stub(names, a)
        table.append((a, off, names))
    for name in sorted(nameonly_code):
        table.append((0, stub({name}, 0), {name}))
    thunks = []
    for a in sorted(thunk_alias):
        for nm in sorted(thunk_alias[a]):
            off = len(text)
            text.extend(b"\xe9\0\0\0\0")  # jmp ours
            so.reloc(tsec, off + 1, ours[a], REL32)
            text.extend(b"\xcc" * (-len(text) % 16))
            thunks.append((nm, off))
    for a in sorted(crt_alias):
        for nm in sorted(crt_alias[a]):
            off = len(text)
            text.extend(b"\xe9\0\0\0\0")  # jmp libcmt
            so.reloc(tsec, off + 1, crt_name[a], REL32)
            text.extend(b"\xcc" * (-len(text) % 16))
            thunks.append((nm, off))
    inits_t = []
    for f in sorted(set(inits)):
        inits_t.append((f, stub({f"Init_{f:x}"}, f, init=True)))
    # _gta_marks: {function, label} pairs, 0-terminated; runtime.c logs the label at the first call
    recs.extend(b"\0" * (-len(recs) % 4))
    labels = {}
    for a, label in MARKS.items():
        labels[a] = len(recs)
        recs.extend(label.encode() + b"\0")
    recs.extend(b"\0" * (-len(recs) % 4))
    marks_off = len(recs)
    for a in MARKS:
        soff = next((t[1] for t in table if t[0] == a), None)  # a stub: section-relative
        if a not in ours and soff is None:
            continue
        so.reloc(rsec, len(recs), ours[a] if a in ours else ("sec", tsec), DIR32)
        so.reloc(rsec, len(recs) + 4, ("sec", rsec), DIR32)
        recs.extend(struct.pack("<II", 0 if a in ours else soff, labels[a]))
    recs.extend(b"\0" * 8)
    for off, roff in patches:
        struct.pack_into("<I", text, off, roff)
    so.secs[tsec - 1].update(data=bytes(text), size=len(text))
    so.secs[rsec - 1].update(data=bytes(recs), size=len(recs))
    # fix section aux sizes
    so.syms[0] = so.syms[0][:5] + (struct.pack("<IHHIHB3x", len(text), 0, 0, 0, 0, 0),)
    so.syms[1] = so.syms[1][:5] + (struct.pack("<IHHIHB3x", len(recs), 0, 0, 0, 0, 0),)
    for nm, off in thunks:
        so.define(nm, tsec, off, func=True)
    for a, off, names in table:
        if a:
            so.define(f"Func_{a:x}", tsec, off, func=True)
        for nm in names:
            so.define(nm, tsec, off, func=True)
    for f, off in inits_t:
        so.define(f"Init_{f:x}", tsec, off, func=True)
    so.define("_gta_marks", rsec, marks_off)
    if nameonly_data:
        bss = so.section(".bss", None, 0xC0400080, size=0x100 * len(nameonly_data))
        for i, nm in enumerate(sorted(nameonly_data)):
            so.define(nm, bss, 0x100 * i)
    so.write(os.path.join(B, "stubs.obj"))

    # ------------------------------------------------ import libs, resources, link
    genlibs = []
    for dll, names in gen.items():
        base = os.path.splitext(dll)[0]
        lines = [f"LIBRARY {dll}", "EXPORTS"]
        # stdcall names imported by name: undecorate_stdcall() fixes the import name type afterwards
        for nm, fn in sorted(set(names)):  # import by ordinal where the original does (#2), else by name
            lines.append(f"  {nm[1:]} @{fn[1:]} NONAME" if fn.startswith("#") else f"  {nm[1:]}")
        open(os.path.join(B, base + ".def"), "w").write("\n".join(lines) + "\n")
        r = subprocess.run([LINK, "/lib", "/nologo", "/machine:x86", "/def:" + win(os.path.join(B, base + ".def")),
                            "/out:" + win(os.path.join(B, base + ".lib"))], capture_output=True, text=True)
        if r.returncode:
            warn(f"lib {dll}: {r.stdout.strip()}")
        undecorate_stdcall(os.path.join(B, base + ".lib"))
        genlibs.append(os.path.join(B, base + ".lib"))
    write_res(orig, os.path.join(B, "gta.res"))

    with open(os.path.join(B, "symbols.tsv"), "w") as f:
        for a, off, names in table:
            f.write(f"{a:x}\t{funcs.get(a, '')}\t{','.join(sorted(names))}\n")
    with open(os.path.join(B, "ours.tsv"), "w") as f:
        f.write("".join(f"{a:x}\t{n}\n" for a, n in sorted(ours.items())))
    stats = dict(ours=len(ours), units=len(objs), stubs=len(table), named_stubs=sum(1 for t in table if t[2]),
                 init_stubs=len(inits_t), pinned_data=len(pinned), data_relocs=sum(nrel.values()), **{f"rel {k}": v for k, v in nrel.items()},
                 **{f"sym {k}": v for k, v in how.items()}, placeholders=len(nameonly_data))

    print("link", flush=True)
    out = os.path.join(B, EXE_NAME)
    cmd = [LINK, "/nologo", "/OUT:" + win(out), "/MAP:" + win(os.path.splitext(out)[0] + ".map"),
           "/SUBSYSTEM:WINDOWS", "/DYNAMICBASE:NO", "/FIXED:NO", "/SAFESEH:NO", "/INCREMENTAL:NO",
           "/MANIFEST:NO",  # no /DEBUG: link.exe fails on mspdb100.dll under Wine (LNK1101)
           "/OPT:NOREF", "/OPT:NOICF",
           "/NODEFAULTLIB:LIBC"]  # VC6-built third_party objects name VC6's single-threaded CRT; the game uses libcmt
    cmd += [win(o) for _, o in objs] + [win(rt_obj), win(os.path.join(B, "data.obj")),
                                         win(os.path.join(B, "stubs.obj")), win(os.path.join(B, "gta.res"))]
    cmd += [win(find_lib(l)) for l in ORIG_LIBS + SDK_LIBS if l in libs] + [win(l) for l in genlibs]
    cmd += [f"/ALTERNATENAME:{n}={t}" for n, t in sorted(iat_alias.items())]
    # arguments in a response file: the command line passes Windows' 32767-character limit
    rsp = os.path.join(B, "link.rsp")
    with open(rsp, "w") as f:
        f.write("\n".join(f'"{a}"' for a in cmd[1:]) + "\n")
    r = subprocess.run([LINK, "@" + win(rsp)], capture_output=True, text=True)
    msgs = [l for l in (r.stdout + r.stderr).splitlines() if l.strip()]
    # A symbol defined by two units (LNK2005) is a bug in src/: the unit split must leave one definition and
    # an `extern` elsewhere (clang/ld64 on the port refuses duplicates too). Fail instead of relinking with
    # /FORCE:MULTIPLE, so a new duplicate shows up at once.
    errs = [l for l in msgs if " error LNK" in l]
    forced = False
    dups = [l for l in errs if "LNK2005" in l]
    if dups:
        warn(f"link: {len(dups)} duplicate definitions (LNK2005): one definition per symbol, `extern` in the other unit")
        msgs = dups[:20]
    for l in msgs:
        warn("link: " + l)
    if r.returncode and not msgs:  # e.g. link.exe crashing under Wine prints nothing
        warn(f"link: exit code {r.returncode:#x}, no output")
    with open(os.path.join(B, "build.log"), "w") as f:
        f.write("\n".join(f"{k}: {v}" for k, v in stats.items()) + "\n")
        f.write("excluded data:\n" + "".join(f"  {l:#x}-{h:#x} {why}\n" for l, h, why in excl))
        f.write("\n".join(WARN) + "\n")
    for k, v in stats.items():
        print(f"  {k}: {v}")
    shown = [x for x in WARN if verbose or not x.startswith("NO ADDRESS")]
    for x in shown[:40]:
        print("  " + x)
    if len(WARN) > len(shown):
        print(f"  ({len(WARN) - len(shown)} more in build/exe/build.log)")
    if (r.returncode and not forced) or not os.path.exists(out):
        sys.exit("link failed")
    verification = verify_linked_layout(out, os.path.splitext(out)[0] + ".map", comdat_report, init_order)
    with open(os.path.join(B, "layout-verification.json"), "w") as f:
        json.dump(verification, f, indent=2)
        f.write("\n")
    print(f"verified {verification['canonical_comdats']} COMDAT owners and {verification['initializer_entries']} initializer entries")
    print("ok", out)


if __name__ == "__main__":
    main()
