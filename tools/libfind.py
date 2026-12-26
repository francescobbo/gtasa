"""Find each function of the given COFF .objs in the exe: exact bytes, relocated dwords as wildcards.
Usage: python3 -I libfind.py exe lo hi a.obj ...   (lo/hi: hex VA range to search)"""
import re, struct, sys

exe = open(sys.argv[1], "rb").read()
lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
pe = struct.unpack_from("<I", exe, 0x3C)[0]
nsec, osz = struct.unpack_from("<H", exe, pe + 6)[0], struct.unpack_from("<H", exe, pe + 20)[0]
for i in range(nsec):
    _, vs, rva, rs, raw = struct.unpack_from("<8sIIII", exe, pe + 24 + osz + i * 40)
    if rva <= lo - 0x400000 < rva + rs:
        base, text = 0x400000 + rva, exe[raw:raw + rs]
seg = text[lo - base:hi - base]

found = missing = 0
for path in sys.argv[4:]:
    o = open(path, "rb").read()
    n, symoff, nsym = struct.unpack_from("<H", o, 2)[0], *struct.unpack_from("<II", o, 8)
    strtab = symoff + nsym * 18
    secs = [struct.unpack_from("<8sIIIIIIHHI", o, 20 + i * 40) for i in range(n)]
    i = 0
    while i < nsym:
        name, val, sec, typ, cls, aux = struct.unpack_from("<8sIhHBB", o, symoff + i * 18)
        name = o[strtab + struct.unpack_from("<I", name, 4)[0]:].split(b"\0")[0] if name[:4] == b"\0\0\0\0" else name.rstrip(b"\0")
        i += 1 + aux
        if typ != 0x20 or sec <= 0 or cls not in (2, 3) or val != 0 or name.startswith(b"."):
            continue  # one function per COMDAT section (/Gy)
        s = secs[sec - 1]
        size, rawp, relp, nrel = s[3], s[4], s[5], s[7]
        body = bytearray(o[rawp:rawp + size])
        wild = set()
        for r in range(nrel):
            va = struct.unpack_from("<I", o, relp + r * 10)[0]
            wild.update(range(va, va + 4))
        pat = b"".join(b"." if k in wild else re.escape(body[k:k + 1]) for k in range(size))
        hits = [m.start() for m in re.finditer(pat, seg, re.S)]
        nm = path.split("/")[-1][:-4] + ":" + name.decode()
        if hits:
            found += 1
            print(f"{lo + hits[0]:#x}  {nm}  {size}b" + (f"  ({len(hits)} hits)" if len(hits) > 1 else ""))
        else:
            missing += 1
            print(f"   -      {nm}  {size}b  NOT FOUND")
print(f"\n{found} found, {missing} not found", file=sys.stderr)
