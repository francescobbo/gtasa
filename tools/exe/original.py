"""The original executable (sections, relocations, imports, library ranges) and a COFF object writer:
shared by tools/exe/build.py and tools/extract_libs.py."""
import os, re, struct, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import match, relocs  # noqa: E402

LIB_DIR = os.path.join(ROOT, "build", "libs")  # tools/extract_libs.py writes its objects here
REL32, DIR32 = 20, 6
CRT = (0x85325f, 0x883308)
CODE = [(0x401000, 0x89e175), (0x89f000, 0x89f451)]  # .text, _rwcseg

# Statically linked third-party libraries we have no source or .lib for: the original's machine code
# is carried over as-is (one section each, see docs/exe-build.md "Library code").
LIBCODE = [(0x77d704, 0x7986b0, "RenderWare 3.6 world/plugins/toolkits (no frame pointers, no imports)"),
           (0x7986b0, 0x799830, "RenderWare 3.6 world, last part"),
           # 0x799830-0x7f8dd8: D3DX = d3dx9.lib of the DirectX 9.0 SDK (ORIG_LIBS), linked, not copied
           (0x7f8dd8, 0x804610, "RenderWare 3.6 plugins + toolkits: hanim, skin, uvanim, rtanim, rtbmp, rtpng"),
           # 0x804610-0x81fdd0: libpng 1.0.12 + zlib 1.1.3, built from third_party/ (cl6)
           (0x81fdd0, 0x84bd20, "RenderWare 3.6 toolkits, core, D3D9 driver, baresamp, ssematml, cpuext, pipeline nodes, osintf, matfx"),
           # 0x84bd20-0x84c8a2: import thunks + the DirectInput data-format tables of dinput8.lib (DirectX 9.0 SDK)
           (0x84c8a2, 0x852ef2, "QuickTime glue (qtmlClient)"),
           (0x8801f0, 0x882780, "RenderWare 3.6 driver/d3d9/d3d9dxttex.c (linked after the CRT objects)")]
def is_code(a):
    return any(lo <= a < hi for lo, hi in CODE)


def in_lib(a):
    return any(lo <= a < hi for lo, hi, _ in LIBCODE)


def lib_rel32(lo, hi):
    """(field address, target) of call/jmp/jcc rel32 in [lo, hi) whose target lies outside it
    (linear objdump sweep; cached)."""
    os.makedirs(LIB_DIR, exist_ok=True)
    cache = os.path.join(LIB_DIR, f"rel32_{lo:x}_{hi:x}.txt")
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
