"""Write unmatched copies (build/dupes.tsv) by transplanting their matched twin's source: the twin's
definition with every relocated reference whose target differs at the copy re-pointed to a
placeholder declared at the copy's target (`// 0x` decl comment), and the function renamed.
verify_and_merge keeps only what MATCHes and passes the relocation check.

Usage: python3 -I tools/lowhang/transplant.py [--dry] [--only free,cunk] [--lo hex --hi hex]
Handles: free functions, and members of placeholder classes (CUnk_/SUnk_), whose class block is
copied into the copy's file under a new placeholder name. Not yet: members of named classes,
string literals, vtables, member callees (reported as `unsupported: ...`).
"""
import collections, csv, os, re, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, ".."))
os.environ.setdefault("HARVEST_ME", "copies")
import lowhang, match, relocs

EXE = match.exe_bytes  # (data, addr, n)
DATA = open(match.EXE, "rb").read()
GAME = (0x401000, 0x77d704)


def u32(a):
    return struct.unpack("<I", match.exe_bytes(DATA, a, 4))[0]


def target(a, off, typ):
    if typ == relocs.REL32:
        return (a + off + 4 + struct.unpack("<i", match.exe_bytes(DATA, a + off, 4))[0]) & 0xFFFFFFFF
    return u32(a + off)


_units = {}


def twin_info(addr, src, tgt, prefix):
    """(definition text, [(off, type, symbol)]) of a matched annotated function."""
    if src not in _units:
        _units[src] = relocs.Unit(src)
    u = _units[src]
    got = match.extract(addr, u.parsed, tgt, prefix, DATA)
    if isinstance(got, str):
        return None
    mine, _, _, fn = got
    sec = u.parsed[0][fn["sec"] - 1]
    rels = [(va - fn["value"], t, u.syms[si]["name"]) for va, si, t in sorted(sec["rels"])
            if fn["value"] <= va < fn["value"] + len(mine)]
    L = open(src).read().split("\n")
    i = next(i for i, l in enumerate(L) if re.match(rf"//\s*0x{addr:x}\b", l))
    j, depth, seen = i + 1, 0, False
    while j < len(L):
        depth += L[j].count("{") - L[j].count("}")
        seen = seen or "{" in L[j]
        j += 1
        if seen and depth == 0:
            break
    return "\n".join(L[i + 1:j]), rels, L


def ident(sym):
    """Source identifier of a free function / global symbol, or None if scoped/unsupported."""
    k = relocs.name_key(sym)
    if not k or k[0]:
        return None
    return k[1] if re.fullmatch(r"[A-Za-z_]\w*", k[1]) else None


def decl_line(lines, name, addr):
    pat = re.compile(rf"\b{re.escape(name)}\b.*//\s*0x0*{addr:x}\b")
    for l in lines:
        if pat.search(l) and not l.lstrip().startswith("//"):
            return l
    for f in INCLUDE_LINES:
        if pat.search(f):
            return f
    return None


INCLUDE_LINES = [l for d, _, fs in os.walk(os.path.join(match.ROOT, "include")) for f in fs
                 for l in open(os.path.join(d, f), errors="replace").read().split("\n")]


def newname(old, oldaddr, addr):
    h = f"{oldaddr:x}"
    return old.replace(h, f"{addr:x}") if h in old else f"{old}_{addr:x}"


def transplant(c, t, tsrc, ttgt, tprefix, rowstart):
    info = twin_info(t, tsrc, ttgt, tprefix)
    if not info:
        return None, "twin not extractable"
    defn, rels, lines = info
    if ttgt:
        return None, "unsupported: twin is a target: annotation"
    head = defn.split("{")[0]
    m = re.search(r"([\w:~]+)\s*\(", head)
    if not m:
        return None, "unsupported: no function name"
    qual = m.group(1)
    cls = qual.split("::")[0] if "::" in qual else None
    named = None  # (X, Y, header) when the copy is the same method of another named class Y
    if cls and not re.match(r"[CS]Unk_", cls):
        named = named_target(c, cls, qual.split("::")[-1])
        if isinstance(named, str):
            return None, named
    renames, externs, members = {}, [], []
    blk = class_block(lines, cls) if cls else None
    for off, typ, sym in rels:
        a0, a1 = target(t, off, typ), target(c, off, typ)
        if a0 == a1:
            continue
        if named and f"{cls}@" in sym:  # the class itself (vtable, own members): follows the X -> Y rename
            continue
        k = relocs.name_key(sym)
        if cls and blk and k and k[0] == (cls,):  # another member of the same placeholder class
            mname = k[1]
            if mname in renames:
                continue
            d = next((x for x in blk[1] if re.search(rf"\b{re.escape(mname)}\s*\(", x)), None)
            if not d:
                return None, f"no member decl {mname}"
            nn = newname(mname, a0, a1)
            renames[mname] = (nn, a1)
            members.append(re.sub(rf"\b{re.escape(mname)}\s*\(", f"{nn}(", d.split("//")[0]).rstrip() + f" // 0x{a1:x}")
            continue
        name = ident(sym)
        if not name:
            return None, f"unsupported: {sym} differs"
        if name in renames:
            if renames[name][1] != a1:
                return None, f"inconsistent {name}"
            continue
        d = decl_line(lines, name, a0)
        if not d:
            return None, f"no decl for {name}"
        nn = newname(name, a0, a1)
        renames[name] = (nn, a1)
        externs.append(re.sub(rf"\b{re.escape(name)}\b", nn, d.split("//")[0]).rstrip() + f" // 0x{a1:x}")
    body = defn
    for name, (nn, _) in renames.items():
        body = re.sub(rf"\b{re.escape(name)}\b", nn, body)
    fname = qual.split("::")[-1]
    newf = newname(fname, t, c)
    item = {"addr": c, "externs": externs}
    if named:
        X, Y, hdr = named
        body = re.sub(rf"\b{re.escape(X)}\b", Y, body)
        item["defn"] = f"// 0x{c:x}\n{body}"
        if hdr:
            item["includes"] = [hdr]
        return item, None
    if cls:
        ncls = f"{cls}_{c:x}" if not cls.endswith(f"_{rowstart:x}") else cls
        ncls = f"CUnk_{rowstart:x}_t{t:x}"
        body = re.sub(rf"\b{re.escape(cls)}\b", ncls, body)
        body = body.replace(f"{ncls}::{fname}(", f"{ncls}::{newf}(", 1)
        # class block of the twin's placeholder class: fields (and the member decl, renamed)
        if blk is None:
            return None, f"no class block {cls}"
        fields, decl = blk
        sig = next((d for d in decl if re.search(rf"\b{re.escape(fname)}\s*\(", d)), None)
        if not sig:
            return None, f"no member decl {fname}"
        sig = re.sub(rf"\b{re.escape(cls)}\b", ncls, sig)
        item.update(cls=ncls, decl=re.sub(rf"\b{re.escape(fname)}\s*\(", f"{newf}(", sig).split("//")[0].rstrip(),
                    fields=fields, classinfo=(None, f"placeholder: layout of {cls} (copy of 0x{t:x})"))
        if members:
            item["more"] = {ncls: [re.sub(rf"\b{re.escape(cls)}\b", ncls, m) for m in members]}
    else:
        body = body.replace(f"{fname}(", f"{newf}(", 1)
    item["defn"] = f"// 0x{c:x}\n{body}"
    return item, None


SLOT, WRITERS = {}, collections.defaultdict(set)
for _l in open(os.path.join(match.ROOT, "build", "classes.tsv")).readlines()[1:]:
    _c = _l.rstrip("\n").split("\t")
    for _x in (_c[5].split(",") if len(_c) > 5 else []):
        if _x and not _x.startswith("*"):
            SLOT.setdefault(int(_x, 16), set()).add(_c[0])
    for _x in _c[4].split(","):
        if _x:
            WRITERS[int(_x, 16)].add(_c[0])
SOURCES = {os.path.relpath(os.path.join(d, f), match.ROOT): None for top in ("include", "src")
           for d, _, fs in os.walk(os.path.join(match.ROOT, top)) for f in fs if f.endswith((".h", ".cpp"))}


def src_text(f):
    if SOURCES[f] is None:
        SOURCES[f] = open(os.path.join(match.ROOT, f), errors="replace").read()
    return SOURCES[f]


def named_target(c, X, fname):
    """(X, Y, header) if the copy at c is method fname of class Y, declared out of line in a header and
    not defined anywhere yet; else a reason string."""
    ys = SLOT.get(c) or WRITERS.get(c) or set()
    if len(ys) != 1:
        return "unsupported: class of the copy unknown"
    Y = next(iter(ys))
    if "::" in Y or "<" in Y:
        return "unsupported: scoped class"
    m = fname.replace(X, Y) if fname in (X, "~" + X) else fname
    hdr = None
    for f in SOURCES:
        t = src_text(f)
        b = re.search(rf"^(class|struct) {re.escape(Y)}\b[^;\n]*\{{(.*?)^\}};", t, re.M | re.S)
        if b:
            if not re.search(rf"^\s+(virtual\s+)?[^\n(]*\b{re.escape(m)}\s*\([^)]*\)[^{{;\n]*;", b.group(2), re.M):
                return "unsupported: method not declared out of line"
            if not f.startswith("include/"):
                return "unsupported: class declared in a unit file"
            hdr = f[len("include/"):]
            break
    else:
        return "unsupported: class undeclared"
    if any(f"{Y}::{m}(" in src_text(f) for f in SOURCES if f.startswith("src/")):
        return "unsupported: already defined"
    return X, Y, hdr


def class_block(lines, cls):
    i = next((i for i, l in enumerate(lines) if re.match(rf"(class|struct) {re.escape(cls)}\b[^;]*\{{", l)), None)
    if i is None:
        return None
    fields, decls = {}, []
    for l in lines[i + 1:]:
        if l.startswith("};"):
            break
        f = re.match(r"\s+(.+?)\s+(field_[0-9a-f]+)(\[\w+\])?;\s*//\s*\+0x([0-9a-f]+)", l)
        if f:
            fields[int(f.group(4), 16)] = (f.group(1) + " " + f.group(2) + (f.group(3) or ""), "")
        elif "(" in l:
            decls.append(l)
    # verify_and_merge wants {off: (type, comment)} with the type alone; keep "type name[n]" as is
    return {o: (tn.rsplit(" ", 1)[0] + ("" if "[" not in tn else tn[tn.index("["):]), c) for o, (tn, c) in fields.items()}, decls


def main():
    dry = "--dry" in sys.argv
    lo = int(sys.argv[sys.argv.index("--lo") + 1], 16) if "--lo" in sys.argv else 0
    hi = int(sys.argv[sys.argv.index("--hi") + 1], 16) if "--hi" in sys.argv else 1 << 32
    fresh = float(os.environ.get("HARVEST_FRESH_MIN", 5))
    ann = {a: (f, t, p) for a, f, t, p in match.annotations()}
    rows = lowhang.units()
    todo, why = collections.defaultdict(list), collections.Counter()
    for r in csv.DictReader(open(os.path.join(match.ROOT, "build", "dupes.tsv")), delimiter="\t"):
        c = int(r["addr"], 16)
        if r["status"] != "n" or not r["rep"] or r["class"] or not lo <= c < hi:
            continue
        t = int(r["rep"], 16)
        if t not in ann:
            continue
        path, row = lowhang.rowfile(c, rows=rows)
        try:
            item, err = transplant(c, t, *ann[t], row[0])
        except Exception as e:  # a twin the parser can't read: report, carry on
            item, err = None, f"error: {type(e).__name__}"
        if err:
            why[err.split(":")[0] + (": " + err.split(" ")[1] if err.startswith("unsupported") else "")] += 1
            continue
        todo[(path, row)].append(item)
    print("not transplantable:", dict(why.most_common()))
    total = collections.Counter()
    for (path, row), items in sorted(todo.items()):
        if lowhang.claimed_by_other(path):
            total["claimed"] += len(items); continue
        if os.path.exists(path) and time.time() - os.path.getmtime(path) < fresh * 60:
            total["fresh"] += len(items); continue
        if dry:
            for it in items[:1]:
                print(f"== {path}\n" + "\n".join(it["externs"]) + "\n" + it["defn"])
            total["candidates"] += len(items)
            continue
        res = lowhang.verify_and_merge(path, row, items, write=True, what="transplanted copies")
        for a, v in res.items():
            total["MATCH" if v == "MATCH" else v.split(":")[0].split()[0]] += 1
            if v != "MATCH":
                print(f"  {a:#x} {v[:160]}")
        print(f"{path}: {sum(v == 'MATCH' for v in res.values())}/{len(items)}", flush=True)
    print(dict(total))


if __name__ == "__main__":
    main()
