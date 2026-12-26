"""Extract from the original executable what has no source here:

    python3 -I tools/extract_libs.py      reads GTA_EXE

build/libs/renderware.obj, quicktime.obj   the statically linked libraries, for tools/exe/build.py
build/libs/gta.res                         the icon and the other resources
third_party/hasp/core.bin                  the dongle library's encrypted block, for ./match only

One run is enough: tools/exe/build.py repeats it when library_names.txt changes. Each object holds the library's
machine code and its own .rdata/.data/.bss. Its symbols have the names that tools/library_names.txt gives them.
"""
import bisect, collections, os, struct, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "exe"))
from original import Coff, DIR32, LIBCODE, LIB_DIR, Orig, REL32, ROOT, is_code, lib_rel32  # noqa: E402

# Data blocks [start, end). Every address in them that code or data points at belongs to the library; the
# neighbours on both sides belong to the game, D3DX or the CRT.
LIBS = {
    "renderware": dict(
        code=[r[:2] for r in LIBCODE if r[2].startswith("RenderWare")],
        data=[(0x8c0914, 0x8c0ed0), (0x8cea8c, 0x8ceec8), (0x8d0210, 0x8d161c),  # .rdata
              (0x94db9c, 0x94ede0), (0x956618, 0x95673c), (0x959b3c, 0x95a348), (0x95bac8, 0x95bad0),  # .data
              (0xd1dfbc, 0xd207c0), (0xd22b94, 0xd26704), (0xd27580, 0xd28540)]),  # .bss
    "quicktime": dict(
        code=[r[:2] for r in LIBCODE if r[2].startswith("QuickTime")],
        data=[(0x95a348, 0x95a460), (0xd26704, 0xd2670c)]),
}
# Game objects that RenderWare's raster code uses (Rockstar replaced that part of the driver): start, size
GAME_DATA = [(0x8a6218, 88), (0xbc5ef0, 512), (0xbc60f0, 4)]
HASP_CORE = (0xd2a9cf, 0xd3aa82)  # third_party/hasp/hasp.asm includes it
ALIGN = 64  # a block keeps its offset modulo this
TEXT, RDATA, DATA, BSS = 0x60700020, 0x40700040, 0xC0700040, 0xC0700080


def load_names():
    """address -> its symbol names"""
    names = collections.defaultdict(list)
    for line in open(os.path.join(ROOT, "tools", "library_names.txt")):
        if line.strip() and not line.startswith("#"):
            address, name = line.split()
            names[int(address, 16)].append(name)
    return names


def extract(orig, name, code, data, names):
    raw_end = orig.sections[".data"][0] + orig.sections[".data"][2]
    data_start = orig.sections[".data"][0]
    coff, blocks = Coff(), []  # blocks: (start, end, section number, address of the section's first byte)
    contents = {}
    for lo, hi in sorted(code + data):
        base = lo & -ALIGN
        if lo >= raw_end:
            number = coff.section(".bss", None, BSS, size=hi - base)
        else:
            body = bytearray(lo - base) + bytearray(orig.read(lo, hi - lo))
            flags = TEXT if (lo, hi) in code else RDATA if lo < data_start else DATA
            number = coff.section({TEXT: ".text", RDATA: ".rdata", DATA: ".data"}[flags], body, flags)
            contents[number] = body
        blocks.append((lo, hi, number, base))
    starts = [b[0] for b in blocks]
    nameless = {}
    pool = {}  # floating-point constants that the linker shared with other objects: our own copy

    def home(a):
        i = bisect.bisect_right(starts, a) - 1
        return blocks[i] if i >= 0 and a < blocks[i][1] else None

    def refer(site, target, kind):
        """Relocation of the field at `site` to the original address `target`."""
        _, _, number, base = home(site)
        there, addend = home(target), 0
        if there:
            to, addend = ("sec", there[2]), target - there[3]
        else:
            symbol = next((lo for lo, size in GAME_DATA if lo <= target < lo + size), target)
            if symbol in names:
                to, addend = names[symbol][0], target - symbol
            elif target in orig.iat or is_code(target):
                nameless.setdefault(target, site)
                return
            else:
                if not orig.sections[".rdata"][0] <= target < data_start:
                    sys.exit(f"{name}: {site:#x} uses {target:#x}, outside its data blocks")
                if target not in pool:
                    pool[target] = coff.section(".rdata", bytearray(orig.read(target, 8)), 0x40400040)
                to = ("sec", pool[target])
        struct.pack_into("<I", contents[number], site - base, addend)
        coff.reloc(number, site - base, to, kind)

    sites = set(orig.sites)
    for site in orig.sites:
        if home(site):
            refer(site, orig.u32(site), DIR32)
    for lo, hi in code:
        for field, target in lib_rel32(lo, hi):
            # a relocated field next to it: objdump decoded a jump table; a target outside code: other data
            if is_code(target) and not any(x in sites for x in range(field - 3, field + 4)):
                refer(field, target, REL32)
    if nameless:
        sys.exit(f"{name} uses addresses that tools/library_names.txt does not name:\n"
                 + "\n".join(f"  {a:#x} (at {site:#x})" for a, site in sorted(nameless.items())))
    for a in sorted(names):
        if block := home(a):
            for symbol in names[a]:
                coff.define(symbol, block[2], a - block[3], func=block[:2] in code)
    os.makedirs(LIB_DIR, exist_ok=True)
    path = os.path.join(LIB_DIR, name + ".obj")
    coff.write(path)
    size = sum(hi - lo for lo, hi in code)
    print(f"{os.path.relpath(path)}: {size} bytes of code, {sum(hi - lo for lo, hi in data)} of data, "
          f"{len(pool)} shared constants, {sum(1 for s in coff.syms if s[4] == 2 and s[2] == 0)} symbols from outside")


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


def main():
    orig = Orig()
    names = load_names()
    for name, lib in LIBS.items():
        extract(orig, name, lib["code"], lib["data"], names)
    write_res(orig, os.path.join(LIB_DIR, "gta.res"))
    path = os.path.join(ROOT, "third_party", "hasp", "core.bin")
    with open(path, "wb") as f:
        f.write(orig.read(HASP_CORE[0], HASP_CORE[1] - HASP_CORE[0]))
    print(f"{os.path.relpath(path)}: {HASP_CORE[1] - HASP_CORE[0]} bytes")


if __name__ == "__main__":
    main()
