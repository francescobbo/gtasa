#!/usr/bin/env python3
"""Build our own gta-sa-decomp.exe: our compiled units + stubs for everything else + the
original's data as a relocatable object. See docs/exe-build.md.

Usage: build.py [-v]     (incremental: only stale units are recompiled)
Outputs in build/exe/: obj/*.obj, data.obj, stubs.obj, runtime.obj, gta.res, *.lib,
gta-sa-decomp.exe/.map, symbols.tsv (stub records for ./next), build.log (warnings).
"""
import collections, glob, os, re, struct, subprocess, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import match, relocs  # noqa: E402

ROOT = match.ROOT
B = os.path.join(ROOT, "build", "exe")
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
GEN_DLLS = {"vorbisfile.dll", "eax.dll", "xinput1_3.dll"}
FLAGS = match.DEFAULT_FLAGS
WARN = []


def warn(s):
    WARN.append(s)


def win(p):
    return match.win(p)


def is_code(a):
    return any(lo <= a < hi for lo, hi in CODE)


# ---------------------------------------------------------------- compile


def compile_units(verbose):
    os.makedirs(OBJ, exist_ok=True)
    srcs = sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.c*"), recursive=True))
    srcs = [s for s in srcs if s.endswith((".c", ".cpp"))]
    hdr = max([os.path.getmtime(h) for h in glob.glob(os.path.join(ROOT, "include", "**", "*"), recursive=True)] + [0])
    objs, failed = [], []
    for src in srcs:
        obj = os.path.join(OBJ, os.path.splitext(os.path.relpath(src, os.path.join(ROOT, "src")).replace("/", "_"))[0] + ".obj")
        if not os.path.exists(obj) or os.path.getmtime(obj) < max(os.path.getmtime(src), hdr):
            print("  cl", os.path.relpath(src, ROOT), flush=True)
            parsed, msgs = match.compile_unit(src, FLAGS, obj=obj)
            if parsed is None:
                failed.append((src, msgs))
                if os.path.exists(obj):
                    os.remove(obj)
                continue
        objs.append((src, obj))
    return objs, failed


def obj_info(path):
    data = open(path, "rb").read()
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
    for d in (os.path.join(ROOT, "msvc", "lib"), os.path.join(ROOT, "msvc", "winsdk", "Lib")):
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


def our_functions(objs, info):
    """original address -> our external symbol, for annotated functions."""
    out, by_name = {}, {}
    for addr, src, target, prefix in match.annotations():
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
    for addr, src, target, prefix in match.annotations():
        obj = dict(objs).get(src)
        if not obj:
            continue
        data, secs, syms = info[obj]
        parsed = match.coff(data)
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


def main():
    verbose = "-v" in sys.argv
    os.makedirs(B, exist_ok=True)
    print("compile", flush=True)
    objs, failed = compile_units(verbose)
    for src, msgs in failed:
        warn(f"EXCLUDED {os.path.relpath(src, ROOT)}: compile failed: " + " | ".join(msgs[-3:]))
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
    defined, undefined, rel32_used = set(), collections.defaultdict(set), set()
    for obj, (data, secs, syms) in info.items():
        for s in syms.values():
            if s["cls"] == 2 and s["sec"] > 0:
                defined.add(s["name"])
        for sec in secs:
            for va, si, typ in sec["rels"]:
                s = syms[si]
                if s["cls"] == 2 and s["sec"] == 0:
                    undefined[s["name"]].add(obj)
                    if typ == REL32:
                        rel32_used.add(s["name"])
    for name in list(undefined):
        if name in defined:
            del undefined[name]

    libs = {}
    for l in ["libcmt", "oldnames"] + SDK_LIBS:
        p = find_lib(l)
        if p:
            libs[l] = lib_symbols(p)
        else:
            warn(f"no import lib {l}.lib")
    libsyms = set().union(*libs.values())

    ours, ours_by_name = our_functions(objs, info)
    seen = reloc_targets(objs, info, orig)
    lo, hi = orig.sections[".text"][0], orig.sections[".reloc"][0]
    decl = relocs.decl_addresses(lo, hi)
    vtables = relocs.load_vtables()
    libcmt_hits = relocs.load_libcmt()

    def address_of(name):
        k = relocs.name_key(name)
        if k and len(decl.get(k, ())) == 1:
            return next(iter(decl[k])), "decl comment"
        if name.startswith("??_7"):
            v = vtables.get(name[4:].split("@")[0])
            if v and len(v) == 1:
                return next(iter(v)), "vtable"
        if len(seen.get(name, ())) == 1:
            return next(iter(seen[name])), "reloc analysis"
        m = re.search(r"_([0-9a-f]{6,8})(?:@|$)", k[1] if k else name)
        if m and orig.in_image(int(m.group(1), 16)):
            return int(m.group(1), 16), "name suffix"
        return None, None

    # imports our code needs that no SDK lib has -> generated import libs
    orig_imports = {}
    for slot, (dll, fn) in orig.iat.items():
        orig_imports[fn] = dll
    gen = collections.defaultdict(list)
    code_alias = collections.defaultdict(set)   # addr -> names (stubs)
    data_labels = {}                            # name -> addr
    nameonly_code, nameonly_data = set(), set()
    how = collections.Counter()
    for name in sorted(undefined):
        if name in libsyms:
            how["library"] += 1
            continue
        if name.startswith("__imp_"):
            plain = relocs.undecorate_c(name[6:])
            dll = orig_imports.get(plain)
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
        if imp:
            if imp[0] in GEN_DLLS:
                gen[imp[0]].append((name, imp[1]))
                how["generated import lib"] += 1
            else:
                warn(f"UNRESOLVED import {name} (original thunk {a:#x} -> {imp[0]}!{imp[1]})")
            continue
        how[src] += 1
        if is_code(a):
            code_alias[a].add(name)
        else:
            data_labels[name] = a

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
    t = orig.sections["_TEXT_HA"]
    w = orig.sections["_rwdseg"]
    layout = [(".rdata", r[0], r[0] + r[1], 0x40D00040),          # align 4096: page offsets as in the original
              (".data", d[0], d[0] + d[2], 0xC0D00040),
              (".bss", d[0] + d[2], d[0] + d[1], 0xC0D00080),
              ("_TEXT_HA", t[0], t[0] + t[1], 0xC0D00040),
              ("_rwdseg", w[0], w[0] + w[1], 0xC0D00040)]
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
        for n, s, e in blobs:
            if s <= a < e or (a == e and n != blobs[-1][0]):
                return n, s
        return None, None

    stub_addrs = set()
    crt_name = {a: k for k, v in libcmt_hits.items() for a in v if len(v) == 1 and k in libs["libcmt"]}
    for name, a in data_labels.items():
        n, s = where(a)
        if n is None:
            warn(f"label {name} {a:#x} outside the data blob")
            nameonly_data.add(name)
            continue
        co.define(name, n, a - s)

    nrel = collections.Counter()
    for site in orig.sites:
        n, s = where(site)
        if n is None or excluded(site) or n not in raw:
            continue
        buf = raw[n][0]
        tgt = struct.unpack_from("<I", buf, site - s)[0]
        off = site - s
        if is_code(tgt):
            if tgt in ours:
                sym = ours[tgt]; nrel["code -> ours"] += 1
            elif tgt in crt_name:
                sym = crt_name[tgt]; nrel["code -> libcmt"] += 1
            else:
                sym = f"Func_{tgt:x}"; stub_addrs.add(tgt); nrel["code -> stub"] += 1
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

    # original C++ initializers -> .CRT$XCU (ours are emitted by the compiler already)
    inits = []
    for a in range(0x8a03b0, 0x8a0ad0, 4):
        f = orig.u32(a)
        if f and not CRT[0] <= f < CRT[1] and f not in ours:
            inits.append(f)
    xcu = co.section(".CRT$XCU", bytes(4 * len(inits)), 0x40300040)
    for i, f in enumerate(inits):
        co.reloc(xcu, 4 * i, f"Init_{f:x}", DIR32)
    co.write(os.path.join(B, "data.obj"))

    # ------------------------------------------------ stubs
    print("stubs", flush=True)
    funcs = {}
    for l in open(os.path.join(ROOT, "build", "functions.tsv")):
        f = l.split("\t")
        funcs[int(f[0], 16)] = int(f[1])
    all_stub = {a for a in funcs if not CRT[0] <= a < CRT[1] and a not in ours} | stub_addrs | set(code_alias)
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
        if init:  # push rec; call skip; add esp,4; ret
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
    inits_t = []
    for f in sorted(set(inits)):
        inits_t.append((f, stub({f"Init_{f:x}"}, f, init=True)))
    for off, roff in patches:
        struct.pack_into("<I", text, off, roff)
    so.secs[tsec - 1].update(data=bytes(text), size=len(text))
    so.secs[rsec - 1].update(data=bytes(recs), size=len(recs))
    # fix section aux sizes
    so.syms[0] = so.syms[0][:5] + (struct.pack("<IHHIHB3x", len(text), 0, 0, 0, 0, 0),)
    so.syms[1] = so.syms[1][:5] + (struct.pack("<IHHIHB3x", len(recs), 0, 0, 0, 0, 0),)
    for a, off, names in table:
        if a:
            so.define(f"Func_{a:x}", tsec, off, func=True)
        for nm in names:
            so.define(nm, tsec, off, func=True)
    for f, off in inits_t:
        so.define(f"Init_{f:x}", tsec, off, func=True)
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
        # shortcut: a stdcall name imported by name keeps its @N decoration; use `entry=name` syntax once one appears
        for nm, fn in sorted(set(names)):  # import by ordinal where the original does (#2), else by name
            lines.append(f"  {nm[1:]} @{fn[1:]} NONAME" if fn.startswith("#") else f"  {nm[1:]}")
        open(os.path.join(B, base + ".def"), "w").write("\n".join(lines) + "\n")
        r = subprocess.run([LINK, "/lib", "/nologo", "/machine:x86", "/def:" + win(os.path.join(B, base + ".def")),
                            "/out:" + win(os.path.join(B, base + ".lib"))], capture_output=True, text=True)
        if r.returncode:
            warn(f"lib {dll}: {r.stdout.strip()}")
        genlibs.append(os.path.join(B, base + ".lib"))
    write_res(orig, os.path.join(B, "gta.res"))

    with open(os.path.join(B, "symbols.tsv"), "w") as f:
        for a, off, names in table:
            f.write(f"{a:x}\t{funcs.get(a, '')}\t{','.join(sorted(names))}\n")
    with open(os.path.join(B, "ours.tsv"), "w") as f:
        f.write("".join(f"{a:x}\t{n}\n" for a, n in sorted(ours.items())))
    stats = dict(ours=len(ours), units=len(objs), stubs=len(table), named_stubs=sum(1 for t in table if t[2]),
                 init_stubs=len(inits_t), data_relocs=sum(nrel.values()), **{f"rel {k}": v for k, v in nrel.items()},
                 **{f"sym {k}": v for k, v in how.items()}, placeholders=len(nameonly_data))

    print("link", flush=True)
    out = os.path.join(B, EXE_NAME)
    cmd = [LINK, "/nologo", "/OUT:" + win(out), "/MAP:" + win(os.path.splitext(out)[0] + ".map"),
           "/SUBSYSTEM:WINDOWS", "/DYNAMICBASE:NO", "/FIXED:NO", "/SAFESEH:NO", "/INCREMENTAL:NO",
           "/MANIFEST:NO",  # no /DEBUG: link.exe fails on mspdb100.dll under Wine (LNK1101)
           "/OPT:NOREF", "/OPT:NOICF"]
    cmd += [win(o) for _, o in objs] + [win(rt_obj), win(os.path.join(B, "data.obj")),
                                         win(os.path.join(B, "stubs.obj")), win(os.path.join(B, "gta.res"))]
    cmd += [l + ".lib" for l in SDK_LIBS if l in libs] + [win(l) for l in genlibs]
    r = subprocess.run(cmd, capture_output=True, text=True)
    msgs = [l for l in (r.stdout + r.stderr).splitlines() if l.strip()]
    for l in msgs:
        warn("link: " + l)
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
    if r.returncode or not os.path.exists(out):
        sys.exit("link failed")
    print("ok", out)


if __name__ == "__main__":
    main()
