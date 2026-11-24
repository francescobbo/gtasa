#!/usr/bin/env python3
"""Build a class map from MSVC RTTI in gta-sa.exe.

Usage: classmap.py > build/classes.tsv
Needs build/functions.tsv (from tools/ghidra/ExportFunctions.java).

For each vtable with an RTTI Complete Object Locator, prints:
  class  vtable  offset  bases  ctors  vfuncs
- offset: subobject offset (non-zero = secondary vtable of multiple inheritance)
- bases:  base classes from the Class Hierarchy Descriptor, nearest first
- ctors:  functions that write this vtable address (ctors/dtors, inlined copies too)
- vfuncs: vtable slots; an `*` prefix marks slots identical to the base class's
          slot (inherited, not this class's own code)
"""
import bisect, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from match import pe_sections, EXE

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


class Image:
    def __init__(self, data):
        self.d = data
        self.secs = pe_sections(data)
        self.text = next(s for s in self.secs if s[0] == ".text")

    def off(self, va):
        for _, sva, size, raw in self.secs:
            if sva <= va < sva + size:
                return raw + va - sva
        return None

    def u32(self, va):
        o = self.off(va)
        return None if o is None or o + 4 > len(self.d) else struct.unpack_from("<I", self.d, o)[0]

    def cstr(self, va):
        o = self.off(va)
        return self.d[o:self.d.index(b"\0", o)].decode(errors="replace")

    def in_text(self, va):
        _, sva, size, _ = self.text
        return va is not None and sva <= va < sva + size

    def va_of(self, off):
        for _, sva, size, raw in self.secs:
            if raw <= off < raw + size:
                return sva + off - raw
        return None


def demangle_td(name):
    # ".?AVCEventInWater@@" -> "CEventInWater"; nested "Inner@Outer@@" -> "Outer::Inner"
    m = re.match(r"\.\?A[VUT](.*)@@$", name)
    return "::".join(reversed(m.group(1).split("@"))) if m else name


def main():
    img = Image(open(EXE, "rb").read())
    d = img.d
    funcs = []
    for line in open(os.path.join(ROOT, "build", "functions.tsv")):
        a, size, _ = line.split("\t")
        funcs.append((int(a, 16), int(size)))
    funcs.sort()
    starts = [f[0] for f in funcs]

    def func_at(va):
        i = bisect.bisect_right(starts, va) - 1
        return starts[i] if i >= 0 and va < funcs[i][0] + funcs[i][1] else None

    # every aligned dword in the file -> list of VAs holding it (for reverse lookups)
    refs = {}
    for _, sva, size, raw in img.secs:
        if img.in_text(sva):
            continue
        for o in range(raw, min(raw + size, len(d)) - 3, 4):  # bss tail has no file bytes
            refs.setdefault(struct.unpack_from("<I", d, o)[0], []).append(sva + o - raw)

    # type descriptors: name ".?AV...@@" at td+8
    tds = {}
    for m in re.finditer(rb"\.\?A[VUT][\w@?$<>,]+@@\0", d):
        va = img.va_of(m.start())
        if va:
            tds[va - 8] = demangle_td(m.group()[:-1].decode())

    def bases_of(chd):
        n, arr = img.u32(chd + 8), img.u32(chd + 12)
        out = []
        for i in range(1, n or 0):  # entry 0 is the class itself
            bcd = img.u32(arr + 4 * i)
            out.append(tds.get(img.u32(bcd), "?"))
        return out

    # text: where is each vtable address used as an immediate (ctor/dtor writes)
    _, tva, tsize, traw = img.text
    text = d[traw:traw + tsize]

    rows = []
    for td, cls in tds.items():
        for col in refs.get(td, []):
            col -= 12
            if img.u32(col) != 0:  # COL signature (x86) must be 0
                continue
            off = img.u32(col + 4)
            bases = bases_of(img.u32(col + 16))
            for p in refs.get(col, []):
                vt = p + 4
                slots = []
                while True:
                    f = img.u32(vt + 4 * len(slots))
                    if not img.in_text(f):
                        break
                    slots.append(f)
                    # next dword is another vtable's COL pointer -> this vtable ends here
                    nxt = img.u32(vt + 4 * len(slots))
                    if nxt is not None and img.u32(nxt) == 0 and img.u32(nxt + 12) in tds:
                        break
                imm = struct.pack("<I", vt)
                ctors = sorted({func_at(tva + m.start()) for m in re.finditer(re.escape(imm), text)} - {None})
                rows.append(dict(cls=cls, vt=vt, off=off, bases=bases, ctors=ctors, slots=slots))

    by_vt = {(r["cls"], r["off"]): r for r in rows}
    print("class\tvtable\toffset\tbases\tctors\tvfuncs")
    for r in sorted(rows, key=lambda r: r["vt"]):
        base = by_vt.get((r["bases"][0], r["off"])) if r["bases"] else None
        bslots = base["slots"] if base else []
        slots = ["%s%x" % ("*" if i < len(bslots) and bslots[i] == f else "", f) for i, f in enumerate(r["slots"])]
        print("\t".join([r["cls"], "%x" % r["vt"], "%x" % r["off"], ",".join(r["bases"]),
                         ",".join("%x" % c for c in r["ctors"]), ",".join(slots)]))


if __name__ == "__main__":
    main()
