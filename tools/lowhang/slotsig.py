"""Virtual slot signatures of the header classes (include/*.h), for lifting overrides of RTTI classes.
slots(c) -> [(name, rt, [param types]) or None per slot index]; fields(c) -> {off: type} of c and its bases;
basesize(c) -> the class's size as the headers declare it (vptr + fields)."""
import glob, re, sys
sys.path.insert(0, "tools/lowhang")
from lowhang import classes

SIZES = {"bool": 1, "char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2, "double": 8}
_cls = None
def parse():
    global _cls
    if _cls is not None: return _cls
    _cls = {}
    for f in sorted(glob.glob("include/*.h")):
        s = open(f).read()
        for m in re.finditer(r"^class (\w+)(?: : public (\w+))? \{(.*?)^\};", s, re.M | re.S):
            name, base, body = m.groups()
            virt, fl, members = [], {}, []
            for l in body.split("\n"):
                code = re.sub(r"//.*", "", l).strip()
                mf = re.match(r"(.+?)\s*\bfield_([0-9a-f]+)(\[\w*\])?;", code)
                if mf and "(" not in code:
                    fl[int(mf.group(2), 16)] = mf.group(1).strip() + (mf.group(3) or ""); continue
                if re.match(r"virtual\s+~\w+\s*\(", code): members.append((True, "~", "", [])); continue
                md = re.match(r"(virtual\s+)?(?:static\s+)?([\w\s\*]+?)\s*\b(~?\w+)\s*\(([^)]*)\)", code)
                if not md or md.group(3) == name or code.startswith("static"): continue
                isv, rt, nm, params = md.groups()
                types = [re.sub(r"\s*\b\w+$", "", p.strip()) if re.search(r"[\w\*]\s+\w+$", p.strip()) else p.strip()
                         for p in params.split(",") if p.strip() and p.strip() != "void"]
                members.append((bool(isv), nm, rt.replace("virtual", "").strip(), types))
            _cls[name] = dict(base=base, members=members, fields=fl, file=f.split("/")[-1])
    return _cls

def slots(c):
    C = parse()
    if c not in C: return None
    d = C[c]
    tab = list(slots(d["base"])) if d["base"] else []
    for isv, nm, rt, types in d["members"]:
        if nm.startswith("~"):
            if not tab: tab.append(("~", "", []))
            continue
        hit = next((i for i, x in enumerate(tab) if x and x[0] == nm), None)
        if hit is not None: tab[hit] = (nm, rt, types)
        elif isv: tab.append((nm, rt, types))
    return tab

def fields(c):
    C = parse()
    out = {}
    while c in C:
        for o, t in C[c]["fields"].items(): out.setdefault(o, t)
        c = C[c]["base"]
    return out

def basesize(c):
    fl = fields(c)
    end = 4
    for o, t in fl.items():
        n = 4 if t.endswith("*") else SIZES.get(t, 4)
        end = max(end, o + n)
    return (end + 3) & ~3

def header_of(c):
    C = parse()
    return C[c]["file"] if c in C else None

if __name__ == "__main__":
    for c in sys.argv[1:]:
        print(c, basesize(c), fields(c))
        for i, x in enumerate(slots(c) or []): print(" ", i, x)
