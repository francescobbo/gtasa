#!/usr/bin/env python3
"""Compare every copy of a class: where do two layouts of one object disagree?

Units declare the classes they use themselves, each copy holding the fields its code touches.
Copies of one class are found by evidence, not by name alone:
  * a method declared at the same address (`// 0x...` in both class bodies),
  * the declared type of the same global (`T g; // 0x...` in two units),
  * the same name stem (CCamera_569 ~ CCamera), except placeholder stems (CUnk, CClass, ...).
Layouts come from clang (-fdump-record-layouts: real offsets, base classes flattened). A conflict is
two copies giving one byte range different scalar types/widths (int vs short at +0x1c, float vs int),
or a field of one copy straddling a field of another: one of them reads or writes the wrong thing.

  tools/layouts.py            build/layouts/families.txt (every family, its copies, conflicts first)
  tools/layouts.py CCamera    one family (any member's name)
"""
import collections, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangdb  # noqa: E402
from rename import ROOT, files  # noqa: E402

OUT = os.path.join(ROOT, "build", "layouts")
PLACEHOLDER_STEMS = {"CUnk", "CClass", "CStruct", "CStatic", "CStaticE", "CObj", "CData", "CItem", "CEntry", "CNode",
                     "CRec", "CArr", "CBuf", "CState", "CThing", "CInfo"}
WIDTH = {"bool": 1, "char": 1, "signed char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2,
         "int": 4, "unsigned int": 4, "long": 4, "unsigned long": 4, "float": 4, "double": 8,
         "__int64": 8, "long long": 8, "unsigned long long": 8, "unsigned __int64": 8}
HEAD = re.compile(r"^\s*(?:class|struct|union)\s+(?:__declspec\(\w+\)\s+)?(\w+)\s*(?::[^{;]*)?(\{|$)")


def stem(n):
    while (s := re.sub(r"_(?:[0-9a-f]{1,8}|[A-Za-z]\w{0,3}|\d+)$", "", n)) != n and len(s) > 2:
        n = s
    return n


def kind(t):
    """'int4', 'float4', 'ptr4', ... for scalars; None for records/arrays (not compared)."""
    t = re.sub(r"\b(const|volatile|struct|class|enum)\b", "", t).strip()
    if t.endswith("*") or "(*)" in t:
        return "ptr4"
    if "[" in t:
        return None
    t = re.sub(r"\s+", " ", t)
    if t in WIDTH:
        return ("float" if t in ("float", "double") else "int") + str(WIDTH[t])
    return None


def definitions():
    """name -> {file}: where each class/struct body is written."""
    out = collections.defaultdict(set)
    for p in files(["src", "include"], (".cpp", ".h")):
        lines = open(p, encoding="latin-1").read().split("\n")
        for i, l in enumerate(lines):
            if (m := HEAD.match(l.split("//")[0])) and (m.group(2) or "{" in "".join(lines[i + 1:i + 3])):
                out[m.group(1)].add(p)
    return out


def class_bodies():
    """(name, file) -> (method addresses, body line range) from the source text."""
    out = {}
    for p in files(["src", "include"], (".cpp", ".h")):
        lines = open(p, encoding="latin-1").read().split("\n")
        i = 0
        while i < len(lines):
            m = HEAD.match(lines[i].split("//")[0])
            if not m:
                i += 1
                continue
            depth, j, addrs, started = 0, i, set(), False
            while j < len(lines):
                code = lines[j].split("//")[0]
                if started and depth == 1 and "(" in code:
                    addrs |= {int(a, 16) for a in re.findall(r"//.*?\b0x([0-9a-f]{6})\b", lines[j])[:1]}
                depth += code.count("{") - code.count("}")
                started = started or "{" in code
                if started and depth <= 0:
                    break
                j += 1
            if started:
                out[(m.group(1), p)] = addrs
            i = j + 1 if started else i + 1
    return out


def dump(e):
    r = subprocess.run(e["arguments"][:-2] + ["-fsyntax-only", "-Xclang", "-fdump-record-layouts", e["file"]],
                       capture_output=True, text=True)
    return e["file"], r.stdout


def parse_dump(text, keep_pads=False):
    """{record name: (size, [(offset, type, name, bitfield)])}, base classes' fields flattened in."""
    out = {}
    for block in text.split("*** Dumping AST Record Layout")[1:]:
        lines = [l for l in block.split("\n") if "|" in l]
        if not lines:
            continue
        m = re.match(r"\s*0 \| (?:struct|class|union) (\w+)", lines[0])
        sz = re.search(r"sizeof=(\d+)", block)
        if not m or not sz or m.group(1) in out:
            continue
        fields, stack = [], []  # stack of (indent, keep) for nested records
        for l in lines[1:]:
            off, _, rest = l.partition("|")
            if not off.strip() or "sizeof=" in rest:
                continue
            ind = len(rest) - len(rest.lstrip())
            while stack and stack[-1][0] >= ind:
                stack.pop()
            if stack and not stack[-1][1]:
                continue  # inside a member record: compared as one field
            rest = rest.strip()
            base = rest.endswith("(base)") or rest.endswith("(primary base)") or "(virtual base)" in rest
            if re.match(r"(struct|class|union) \w+( \(.*base\))?$", rest) or rest.endswith("(vftable pointer)") \
                    or rest.endswith("(vfptr)"):
                stack.append((ind, base))
                if not base and "(vf" not in rest:
                    pass
                continue
            fm = re.match(r"(.*?)\s*(\w+)$", rest)
            if not fm:
                continue
            o = off.strip().split(":")[0]
            if fm.group(2).startswith(("pad", "_pad", "unk_pad")) and not keep_pads:
                continue
            fields.append((int(o), fm.group(1), fm.group(2), ":" in off))
            if re.match(r"(struct|class|union) \w+$", fm.group(1)):
                stack.append((ind, False))
        out[m.group(1)] = (int(sz.group(1)), fields)
    return out


def main():
    want = sys.argv[1] if len(sys.argv) > 1 else None
    defs, bodies = definitions(), class_bodies()
    ours = set(defs)
    db = clangdb.write_db()
    layouts = {}  # (name, defining file) -> (size, fields)
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        for cpp, text in ex.map(dump, db):
            for name, lay in parse_dump(text).items():
                if name not in ours:
                    continue
                where = [p for p in defs[name] if p == cpp or p.startswith(os.path.join(ROOT, "include"))]
                key = (name, (where or sorted(defs[name]))[0])
                layouts.setdefault(key, lay)
    # families
    rtti, virtual = set(), set()  # RTTI names are distinct classes; vtable slots are shared by a hierarchy
    for l in open(os.path.join(ROOT, "build", "classes.tsv")).read().split("\n")[1:]:
        f = l.split("\t")
        if len(f) >= 6:
            rtti.add(f[0])
            virtual |= {int(a.lstrip("*"), 16) for a in f[5].split(",") if a.strip("*")}
    parent = {k: k for k in layouts}
    named = {k: (k[0] if k[0] in rtti else None) for k in layouts}  # root -> its RTTI name
    def find(k):
        while parent[k] != k:
            parent[k] = parent[parent[k]]
            k = parent[k]
        return k
    def union(a, b, why):
        a, b = find(a), find(b)
        if a != b and not (named[a] and named[b] and named[a] != named[b]):
            parent[b] = a
            named[a] = named[a] or named[b]
    by = collections.defaultdict(list)
    for k in layouts:
        if stem(k[0]) not in PLACEHOLDER_STEMS:
            by[("stem", stem(k[0]))].append(k)
        for a in bodies.get(k, ()):
            if a not in virtual:
                by[("method", a)].append(k)
    gdecl = re.compile(r"^\s*(?:extern\s+)?(?:class\s+|struct\s+)?(\w+)\s+(\w+)\s*(\[[^\]]*\])?\s*;\s*//\s*0x([0-9a-f]{6,8})\b")
    for p in files(["src", "include"], (".cpp", ".h")):
        for l in open(p, encoding="latin-1"):
            if (m := gdecl.match(l)) and m.group(1) in ours:
                for k in layouts:
                    if k[0] == m.group(1) and (k[1] == p or "/include/" in k[1]):
                        by[("global", m.group(4))].append(k)
    for ks in by.values():
        for k in ks[1:]:
            union(ks[0], k, None)
    fams = collections.defaultdict(list)
    for k in layouts:
        fams[find(k)].append(k)
    # conflicts
    report = []
    for root, ks in fams.items():
        if len(ks) < 2:
            continue
        if want and not any(k[0] == want for k in ks):
            continue
        cells = []  # (offset, width, kind, name, copy)
        for k in ks:
            size, fields = layouts[k]
            offs = sorted({f[0] for f in fields}) + [size]
            for off, t, n, bit in fields:
                kd = kind(t)
                w = int(kd[-1]) if kd else None
                if kd and not bit:
                    cells.append((off, w, kd, n, k))
        conflicts = []
        cells.sort()
        for i, (o, w, kd, n, k) in enumerate(cells):
            for o2, w2, kd2, n2, k2 in cells[i + 1:]:
                if o2 >= o + w:
                    break
                if k2 == k:
                    continue
                if (o2, w2, kd2) != (o, w, kd):
                    conflicts.append((o, f"{kd} {n} [{k[0]} {os.path.relpath(k[1], ROOT)}]",
                                      o2, f"{kd2} {n2} [{k2[0]} {os.path.relpath(k2[1], ROOT)}]"))
        sizes = sorted({layouts[k][0] for k in ks})
        report.append((len(conflicts), ks, sizes, conflicts))
    report.sort(key=lambda r: (-r[0], -len(r[1])))
    os.makedirs(OUT, exist_ok=True)
    lines = []
    for n, ks, sizes, conflicts in report:
        names = sorted({k[0] for k in ks})
        lines.append(f"== {len(ks)} copies, {n} conflicts, sizes {', '.join(hex(s) for s in sizes)}: "
                     f"{', '.join(names[:8])}{' ...' if len(names) > 8 else ''}")
        seen = set()
        for o, a, o2, b in conflicts:
            if (o, o2, a.split()[0], b.split()[0]) in seen:
                continue
            seen.add((o, o2, a.split()[0], b.split()[0]))
            lines.append(f"   +{o:#x} {a}   vs   +{o2:#x} {b}")
    with open(os.path.join(OUT, "families.tsv"), "w") as f:  # family (its first name) <tab> member <tab> file
        for n, ks, sizes, conflicts in report:
            first = sorted(k[0] for k in ks)[0]
            for k in sorted(ks):
                f.write(f"{first}\t{k[0]}\t{os.path.relpath(k[1], ROOT)}\n")
    path = os.path.join(OUT, "families.txt")
    open(path, "w").write("\n".join(lines) + "\n")
    total = sum(r[0] for r in report)
    print(f"{len(layouts)} class layouts, {len(report)} families with 2+ copies, "
          f"{sum(1 for r in report if r[0])} with conflicts ({total} conflicting field pairs) -> "
          f"{os.path.relpath(path, ROOT)}")
    if want:
        print("\n".join(lines[:80]))


if __name__ == "__main__":
    main()
