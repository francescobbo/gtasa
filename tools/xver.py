#!/usr/bin/env python3
"""Map GTA SA 1.0 US functions to Steam 3.0 ones, and attach gta-reversed's names.

Inputs: build/xver/sigs-{10us,steam}.tsv (Ghidra ExportSigs.java), build/classes.tsv,
../gta-reversed (GTA_REVERSED=...), both exes.
Seeds: vtable slots of classes both sides know (gta-reversed RH_ScopedVirtualClass vs our RTTI),
functions with the same unique string set, then call-list alignment to a fixpoint.
Output: build/xver/map.tsv  steam \t 10us \t how \t callers agreeing \t gta-reversed name \t file:line
"""
import collections, difflib, os, re, sys

sys.path.insert(0, os.path.dirname(__file__))
from relocs import Exe  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GR = os.environ.get("GTA_REVERSED", os.path.join(ROOT, "..", "gta-reversed"))
OUT = os.path.join(ROOT, "build", "xver")
EXE_S = os.environ.get("GTA_EXE", os.path.expanduser("~/Projects/gta-sa/gta-sa.exe"))
EXE_O = os.path.expanduser("~/Projects/gta-sa/gta_sa-1.0us.exe")

A = r"(0x[0-9A-Fa-f]+)"
RX = [  # (regex, kind) ; group 'n' = member name, 'a' = address
    (re.compile(r"RH_Scoped(?:VirtualClass|Class|NamedClass)\(\s*(?P<c>[\w:]+)(?:\s*,\s*" + A + r")?"), "class"),
    (re.compile(r"RH_ScopedNamespace\(\s*(?P<c>\w+)"), "class"),
    (re.compile(r'RH_ScopedNamespaceName\(\s*"(?P<c>\w+)"'), "class"),
    (re.compile(r"RH_ScopedCategoryGlobal\("), "global"),
    (re.compile(r"RH_Scoped(?:VMT)?Install\(\s*(?P<n>[\w:~]+)\s*,\s*(?P<a>0x[0-9A-Fa-f]+)"), "m"),
    (re.compile(r'RH_Scoped(?:VMT|Virtual)?OverloadedInstall\(\s*(?P<n>[\w:~]+)\s*,\s*"(?P<s>[^"]*)"\s*,\s*(?P<a>0x[0-9A-Fa-f]+)'), "m"),
    (re.compile(r"RH_ScopedVirtualInstall\(\s*(?P<n>\w+)\s*,\s*(?P<a>0x[0-9A-Fa-f]+)"), "m"),
    (re.compile(r'RH_ScopedConstructorInstall\(\s*(?P<a>0x[0-9A-Fa-f]+)\s*,\s*"(?P<s>[^"]*)"'), "ctor"),
    (re.compile(r"RH_Scoped(?:VMT)?DestructorInstall\(\s*(?P<a>0x[0-9A-Fa-f]+)"), "dtor"),
    (re.compile(r"RH_ScopedGlobalInstall\(\s*(?P<n>[\w:]+)\s*,\s*(?P<a>0x[0-9A-Fa-f]+)"), "g"),
    (re.compile(r'RH_ScopedGlobalOverloadedInstall\(\s*(?P<n>[\w:]+)\s*,\s*"(?P<s>[^"]*)"\s*,\s*(?P<a>0x[0-9A-Fa-f]+)'), "g"),
    (re.compile(r'RH_ScopedNamedGlobalInstall\(\s*(?P<n>[\w:]+)\s*,\s*"[^"]*"\s*,\s*(?P<a>0x[0-9A-Fa-f]+)'), "g"),
]


def reversed_names():
    """{10us addr: (name, file:line)} and {class: 10us vtable}."""
    names, vtables = {}, {}
    for dp, _, fs in os.walk(os.path.join(GR, "source")):
        for f in fs:
            if not f.endswith(".cpp"):
                continue
            path = os.path.join(dp, f)
            cls = None
            for ln, line in enumerate(open(path, errors="replace"), 1):
                if "#define" in line or line.lstrip().startswith("//"):
                    continue
                for rx, kind in RX:
                    m = rx.search(line)
                    if not m:
                        continue
                    d = m.groupdict()
                    if kind == "class":
                        cls = d["c"]
                        if m.lastindex and m.lastindex >= 2 and m.group(2):
                            vtables[cls] = int(m.group(2), 16)
                        break
                    if kind == "global":
                        cls = None
                        break
                    a = int(d["a"], 16)
                    if kind == "ctor":
                        n = f"{cls}::{cls.split('::')[-1]}"
                    elif kind == "dtor":
                        n = f"{cls}::~{cls.split('::')[-1]}"
                    elif kind == "g" or not cls or "::" in d["n"]:
                        n = d["n"].lstrip(":")
                    else:
                        n = f"{cls}::{d['n']}"
                    if d.get("s"):
                        n += f" [{d['s']}]"
                    names.setdefault(a, (n, f"{os.path.relpath(path, GR)}:{ln}"))
                    break
    return names, vtables


HDR = re.compile(r"\b(~?\w+)\s*\([^;{}]*\)[^;{}/]*(?:;|\{[^}]*\})?\s*//\s*(0x[0-9A-Fa-f]{6})\b")


def header_names(names):
    """Unhooked functions that gta-reversed's headers note with an address comment: `Name(...); // 0x4E3B50`."""
    for dp, _, fs in os.walk(os.path.join(GR, "source")):
        for f in fs:
            if not f.endswith(".h"):
                continue
            path = os.path.join(dp, f)
            cls = None
            for ln, line in enumerate(open(path, errors="replace"), 1):
                mc = re.match(r"\s*(?:class|struct)\s+(?:NOTSA_EXPORT_VTABLE\s+)?(\w+)\b[^;]*$", line)
                if mc:
                    cls = mc.group(1)
                m = HDR.search(line)
                if m and not line.lstrip().startswith("//"):
                    a = int(m.group(2), 16)
                    n = f"{cls}::{m.group(1)}" if cls else m.group(1)
                    names.setdefault(a, (n, f"{os.path.relpath(path, GR)}:{ln}"))


def fill_gaps(m, maxratio=2.0):
    """Pair unmatched functions between consecutive pairs when both sides have the same count in between."""
    S, O = sorted(m.S), sorted(m.O)
    pairs = sorted((s, o) for s, o in m.s2o.items())
    n = 0
    import bisect
    for (s1, o1), (s2, o2) in zip(pairs, pairs[1:]):
        if not (o1 < o2) or s2 - s1 > 0x4000:
            continue
        gs = [x for x in S[bisect.bisect_right(S, s1):bisect.bisect_left(S, s2)] if x not in m.s2o]
        go = [x for x in O[bisect.bisect_right(O, o1):bisect.bisect_left(O, o2)] if x not in m.o2s]
        if gs and len(gs) == len(go):
            for a, b in zip(gs, go):
                sa, sb = m.S[a]["size"], m.O[b]["size"]
                if max(sa, sb) / max(1, min(sa, sb)) <= maxratio:
                    n += m.add(a, b, "gap")
    return n


def load_sigs(path):
    fns = {}
    for line in open(path, errors="replace"):
        p = line.rstrip("\n").split("\t")
        if len(p) < 6:
            continue
        a = int(p[0], 16)
        fns[a] = dict(size=int(p[1]), h=p[2],
                      calls=[int(x, 16) if ":" not in x else -1 for x in p[3].split(",") if x],
                      strs=tuple(s for s in p[4].split("\x1f") if s),
                      imms=tuple(x for x in p[5].split(",") if x))
    return fns


class Map:
    def __init__(self, S, O):
        self.S, self.O = S, O
        self.s2o, self.o2s, self.how = {}, {}, {}
        self.conflicts = collections.Counter()

    def add(self, s, o, how):
        if s not in self.S or o not in self.O:
            return False
        if self.s2o.get(s) == o:
            return False
        if s in self.s2o or o in self.o2s:
            self.conflicts[how] += 1
            return False
        self.s2o[s], self.o2s[o], self.how[s] = o, s, how
        return True


def vtable_slots(exe, va, text_hi):
    out = []
    while True:
        p = exe.u32(va + 4 * len(out))
        if p is None or not (0x401000 <= p < text_hi):
            return out
        out.append(p)


def seed_vtables(m, vt_o):
    es, eo = Exe(EXE_S), Exe(EXE_O)
    n = 0
    for line in open(os.path.join(ROOT, "build", "classes.tsv")):
        p = line.rstrip("\n").split("\t")
        if p[0] not in vt_o or p[2] != "0":
            continue
        ss = [int(x.lstrip("*"), 16) for x in p[5].split(",") if x]
        so = vtable_slots(eo, vt_o[p[0]], 0x857000)
        so = so[:len(ss)]  # 1.0 has no RTTI gaps: the next vtable follows directly
        if len(ss) != len(so):
            print(f"vtable {p[0]}: {len(ss)} steam slots vs {len(so)} 1.0 slots, skipped", file=sys.stderr)
            continue
        for s, o in zip(ss, so):
            n += m.add(s, o, "vtable")
    return n


def seed_unique(m, key, how, minlen=1):
    def idx(F):
        d = collections.defaultdict(list)
        for a, f in F.items():
            k = key(f)
            if k and len(k) >= minlen:
                d[k].append(a)
        return {k: v[0] for k, v in d.items() if len(v) == 1}
    i_s, i_o = idx(m.S), idx(m.O)
    return sum(m.add(a, i_o[k], how) for k, a in i_s.items() if k in i_o)


def votes(m):
    """How many matched callers' call lists line the pair up (support for 'call' pairs)."""
    v = collections.Counter()
    for s, o in m.s2o.items():
        cs, co = m.S[s]["calls"], m.O[o]["calls"]
        if len(cs) == len(co):
            for a, b in zip(cs, co):
                if m.s2o.get(a) == b:
                    v[a] += 1
    return v


def propagate(m):
    """Align each matched pair's call lists; pair unmatched callees in equal-length gaps."""
    total = 0
    while True:
        n = 0
        for s, o in list(m.s2o.items()):
            cs, co = m.S[s]["calls"], m.O[o]["calls"]
            ts = [("k", m.s2o[c]) if c in m.s2o else ("u", m.S.get(c, {}).get("h")) for c in cs]
            to = [("k", c) if c in m.o2s else ("u", m.O.get(c, {}).get("h")) for c in co]
            # anchor on known callees only; treat unknowns as wildcards inside gaps
            ks = [t if t[0] == "k" else ("?",) for t in ts]
            ko = [t if t[0] == "k" else ("?",) for t in to]
            for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, ks, ko, autojunk=False).get_opcodes():
                if tag in ("equal", "replace") and i2 - i1 == j2 - j1:
                    for i, j in zip(range(i1, i2), range(j1, j2)):
                        if ks[i] == ("?",) and ko[j] == ("?",):
                            n += m.add(cs[i], co[j], "call")
        total += n
        if not n:
            return total


def main():
    os.makedirs(OUT, exist_ok=True)
    names, vt_o = reversed_names()
    header_names(names)
    print(f"gta-reversed: {len(names)} named addresses, {len(vt_o)} vtables")
    S = load_sigs(os.path.join(OUT, "sigs-steam.tsv"))
    O = {a: f for a, f in load_sigs(os.path.join(OUT, "sigs-10us.tsv")).items() if a < 0x857000}  # not SecuROM's
    m = Map(S, O)
    print("vtable seeds", seed_vtables(m, vt_o))
    print("string seeds", seed_unique(m, lambda f: frozenset(f["strs"]) or None, "strings"))
    print("imm seeds", seed_unique(m, lambda f: f["imms"] if len(f["imms"]) >= 3 else None, "imms"))
    print("hash seeds", seed_unique(m, lambda f: (f["h"], f["size"]) if f["size"] >= 64 else None, "hash"))
    print("propagated", propagate(m))
    for _ in range(3):
        g = fill_gaps(m)
        p = propagate(m)
        print("gap-filled", g, "propagated", p)
        if not g and not p:
            break
    print("conflicts", dict(m.conflicts))
    v = votes(m)
    named = 0
    with open(os.path.join(OUT, "map.tsv"), "w") as w:
        for s in sorted(m.s2o):
            o = m.s2o[s]
            nm, where = names.get(o, ("", ""))
            named += bool(nm)
            w.write(f"{s:x}\t{o:x}\t{m.how[s]}\t{v[s]}\t{nm}\t{where}\n")
    print(f"mapped {len(m.s2o)}/{len(S)} steam functions, {named}/{len(names)} gta-reversed names placed")


if __name__ == "__main__":
    main()
