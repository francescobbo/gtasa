"""Which unit or library an original address belongs to.

Our units come from the `// 0x...` annotations in src/ and third_party/; library ranges are listed here
(evidence: docs/binary-facts.md, "Address space" and "RenderWare").
"""
import bisect, collections, os

import match

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# (start, end, kind, name): lib = static library, crt = libcmt, eh = compiler-generated funclets
LIBRARIES = [
    (0x77d704, 0x799830, "lib", "RenderWare world"),
    (0x799830, 0x7f8dd8, "lib", "d3dx9"),
    (0x7f8dd8, 0x804610, "lib", "RenderWare plugins + toolkits"),
    (0x81fdd0, 0x84bd20, "lib", "RenderWare toolkits, core, D3D9 driver"),
    (0x84bd20, 0x84c8a2, "lib", "import thunks + dinput8"),
    (0x84c8a2, 0x852efd, "lib", "QuickTime glue"),
    (0x852efd, 0x85324b, "lib", "libcpmt"),
    (0x85324b, 0x8801f0, "crt", "libcmt"),
    (0x8801f0, 0x882780, "lib", "RenderWare d3d9dxttex.c"),
    (0x882780, 0x883308, "crt", "libcmt"),
    (0x883308, 0x89df32, "eh", "EH funclets"),
]


def library(address):
    """(start, end, kind, name) of the library range holding the address, else None."""
    return next((r for r in LIBRARIES if r[0] <= address < r[1]), None)


def rows():
    """[(start, end, kind, name)] in address order: runs of annotated functions of one source file
    (kind "unit", each up to the next run) and the library ranges."""
    marks = sorted({(a, os.path.relpath(src, ROOT)) for a, src, _, _ in match.annotations() if not library(a)}
                   | {(r[0], r) for r in LIBRARIES}, key=lambda m: m[0])
    out = []
    for address, what in marks:
        if isinstance(what, tuple):
            out.append(list(what))
        elif not out or out[-1][3] != what:
            if out and out[-1][2] == "unit":
                out[-1][1] = address
            out.append([address, None, "unit", what])
    for row, following in zip(out, out[1:]):
        if row[2] == "unit":
            row[1] = following[0]
    if out and out[-1][1] is None:
        out[-1][1] = max(a for a, _ in marks) + 1
    return [tuple(r) for r in out]


def finder():
    """address -> its row, or None."""
    table = rows()
    starts = [r[0] for r in table]

    def find(address):
        i = bisect.bisect_right(starts, address) - 1
        return table[i] if i >= 0 and address < table[i][1] else None
    return find


def rtti_clusters(gap=0x3000):
    """[(start, last function, class names)]: a class's own virtual functions and ctors are defined in its
    .cpp, and the linker keeps an object's functions together. Per class the main cluster (strays are usually
    inline functions emitted elsewhere); overlapping clusters are merged. Needs build/classes.tsv."""
    owners, writes = collections.defaultdict(set), collections.defaultdict(set)
    lines = open(os.path.join(ROOT, "build", "classes.tsv")).read().splitlines()[1:]
    for cls, _, _, _, ctors, slots in (l.split("\t") for l in lines):
        for s in filter(None, slots.split(",")):
            if not s.startswith("*"):
                owners[int(s, 16)].add(cls)
        for c in filter(None, ctors.split(",")):
            writes[int(c, 16)].add(cls)
    for a, classes in writes.items():
        if len(classes) == 1 and a not in owners:
            owners[a] = classes
    members = collections.defaultdict(list)
    for a in sorted(owners):
        if len(owners[a]) == 1 and a < 0x77d704:
            members[next(iter(owners[a]))].append(a)
    spans = []
    for cls, addresses in members.items():
        clusters = [[addresses[0]]]
        for a in addresses[1:]:
            if a - clusters[-1][-1] > gap:
                clusters.append([])
            clusters[-1].append(a)
        main = max(clusters, key=len)
        spans.append((main[0], main[-1], cls))
    merged = []
    for start, end, cls in sorted(spans):
        if merged and start <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], end)
            merged[-1][2].append(cls)
        else:
            merged.append([start, end, [cls]])
    return [(s, e, sorted(c, key=lambda k: -len(members[k]))) for s, e, c in merged]
