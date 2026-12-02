#!/usr/bin/env python3
"""Fold a unit's local view of a class into the shared class, then delete the view.

  tools/mergetype.py LOCAL TARGET            show the plan (and the conflicts that block it)
  tools/mergetype.py LOCAL TARGET --apply    do it; undone again if any unit stops parsing
  --prefer-target: where a method's signature differs, take TARGET's (then --verify decides)
  --prefer-local: ... take LOCAL's into TARGET (e.g. a typed pointer where TARGET says void*)
  --trust: LOCAL may add to TARGET without a shared method address (say why in the commit)
  --file=PATH: LOCAL is written in several units: fold in the copy in this one
  --unit-only: only LOCAL's unit must parse afterwards (when other units already fail to parse)

LOCAL is a class/struct written in one src/ file (a partial copy: the fields and methods its unit
uses); TARGET is the class in include/. Methods match by address, fields by offset (clang's record
layouts). Plan:
  * a LOCAL method at an address TARGET declares: renamed (clangd) to TARGET's name;
    one TARGET lacks: its declaration moves into TARGET;
  * a LOCAL field at an offset where TARGET has a field of the same kind/width: renamed to it;
    where TARGET has padding: added to TARGET (the padding split around it);
  * then the view's body is deleted, the unit says TARGET and includes TARGET's header.
Blocks (reported, nothing done): LOCAL with bases or virtuals, inline bodies, a field that clashes
with TARGET's (other kind/width, straddling), a method that is virtual in TARGET (the call would
become a virtual call), types in a moved declaration that the header can't see.
Afterwards: tools/rename.py --verify, relocs.py, declcheck.py.
"""
import os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangdb, layouts  # noqa: E402
from rename import ROOT, Clangd, rename_member, files  # noqa: E402

BUILTIN = {"void", "char", "short", "int", "long", "float", "double", "bool", "unsigned", "signed", "const",
           "volatile", "struct", "class", "union", "enum", "__int64", "__cdecl", "__stdcall", "__thiscall",
           "static", "size_t"}


class Blocked(Exception):
    pass


def body(path, name):
    """(first line, last line, text lines) of `class/struct name { ... };` in path."""
    lines = open(path, encoding="latin-1").read().split("\n")
    for i, l in enumerate(lines):
        m = layouts.HEAD.match(l.split("//")[0])
        if m and m.group(1) == name:
            depth, started = 0, False
            for j in range(i, len(lines)):
                code = lines[j].split("//")[0]
                depth += code.count("{") - code.count("}")
                started = started or "{" in code
                if started and depth <= 0:
                    return i, j, lines
    raise Blocked(f"{name}: no body in {os.path.relpath(path, ROOT)}")


_dumps = {}  # (tu, mtime) -> parsed layouts: one clang run per unit while it doesn't change


def layout_of(name, tu):
    key = (tu, os.path.getmtime(tu))
    if key not in _dumps:
        e = {"file": tu, "arguments": clangdb.flags() + ["-c", tu]}
        _dumps[key] = layouts.parse_dump(layouts.dump(e)[1], keep_pads=True)
    lay = _dumps[key]
    if name not in lay:  # never laid out: no code touches its fields (only pointers, calls): no fields to merge
        return 0, []
    return lay[name]


def target_layout(name, header):
    tmp = os.path.join(ROOT, "build", "layouts", f"tu_{name}.cpp")
    os.makedirs(os.path.dirname(tmp), exist_ok=True)
    open(tmp, "w").write(f'#include "{os.path.relpath(header, os.path.join(ROOT, "include"))}"\n'
                         f"static int s_size = sizeof({name});\n")
    e = {"file": tmp, "arguments": clangdb.flags() + ["-c", tmp]}
    lay = layouts.parse_dump(layouts.dump(e)[1], keep_pads=True)
    return lay[name]


def methods(lines, a, b):
    """{addr: (name, line, text, virtual)} declared in a class body."""
    out = {}
    if a == b:  # one line: `struct X { R F(...); R G(...); }; // 0x.. 0x..`, paired in order
        code, _, com = lines[a].partition("//")
        fs = re.findall(r"([~\w]+)\s*\(", code.split("{", 1)[1])
        ads = [int(x, 16) for x in re.findall(r"0x([0-9a-f]{6,8})", com)]
        if len(fs) != len(ads):
            raise Blocked(f"line {a + 1}: {len(fs)} methods, {len(ads)} addresses")
        decls = [d.strip() + ";" for d in code.split("{", 1)[1].rsplit("}", 1)[0].split(";") if "(" in d]
        for f, ad, d in zip(fs, ads, decls):
            out[ad] = (f, a, f"{d} // {ad:#x}", "virtual" in d)
        return out
    cls = layouts.HEAD.match(lines[a].split("//")[0]).group(1)
    defined = {}  # name -> address of an out-of-line definition `// 0x..` / `R Cls::name(...) {`
    for j, l in enumerate(lines[:-1]):
        if (an := re.match(r"\s*//\s*0x([0-9a-f]{6,8})\s*$", l)) and \
                (d := re.search(r"\b%s::([~\w]+)\s*\(" % re.escape(cls), lines[j + 1])):
            defined.setdefault(d.group(1), set()).add(int(an.group(1), 16))
    for i in range(a + 1, b + 1):
        code, _, com = lines[i].partition("//")
        m = re.search(r"([~\w]+)\s*\(", code)
        ad = re.match(r"\s*0x([0-9a-f]{6,8})\b", com)
        if m and ";" in code and not ad and len(defined.get(m.group(1), ())) == 1:
            addr = next(iter(defined[m.group(1)]))  # declared bare, defined below with its address
            out[addr] = (m.group(1), i, lines[i].rstrip() + f" // {addr:#x}", "virtual" in code)
        elif m and ad and ";" in code:
            out[int(ad.group(1), 16)] = (m.group(1), i, lines[i], "virtual" in code)
    return out


def reachable(header, defs):
    """Names of the classes/structs/typedefs defined in header and the project headers it includes."""
    seen, todo = set(), [header]
    while todo:
        h = todo.pop()
        if h in seen or not os.path.exists(h):
            continue
        seen.add(h)
        for inc in re.findall(r'^\s*#\s*include\s*"([^"]+)"', open(h, encoding="latin-1").read(), re.M):
            todo += [os.path.join(os.path.dirname(h), inc), os.path.join(ROOT, "include", inc)]
    names = {n for n, ps in defs.items() if ps & seen}
    for h in seen:
        names |= set(re.findall(r"typedef\s[^;]*?(\w+)\s*;", open(h, encoding="latin-1").read()))
        names |= set(re.findall(r"^\s*(?:class|struct|union|enum)\s+(\w+)\s*;", open(h, encoding="latin-1").read(), re.M))
    return names


TYPEWORDS = {"int", "char", "short", "long", "float", "double", "bool", "unsigned", "signed", "void", "const"}


def signature(decl):
    """`R F(T1 a, T2* b)` -> `R(T1,T2*)`: return and parameter types, no names."""
    d = decl.split("//")[0].replace("virtual", "")
    m = re.match(r"\s*(.*?)\s*[~\w]+\s*\((.*)\)\s*(const)?", d)
    if not m:
        return re.sub(r"\s+", "", d)
    params = []
    for p in m.group(2).split(","):
        p = re.sub(r"=.*", "", p).strip()
        n = re.match(r"(.*?[\w\*&\s])\s*\b([A-Za-z_]\w*)\s*$", p)
        if n and n.group(1).strip() and n.group(2) not in TYPEWORDS and not n.group(1).strip().endswith("::"):
            p = n.group(1)
        params.append(re.sub(r"\s+", "", p))
    return re.sub(r"\s+", "", m.group(1)) + "(" + ",".join(x for x in params if x != "void") + ")" + (m.group(3) or "")


def width(t):
    k = layouts.kind(t)
    return (k, int(k[-1])) if k else (None, None)


def visible(text, shared):
    return {w for w in re.findall(r"\b[A-Za-z_]\w*", text) if w not in BUILTIN and w[0].isupper()} - shared


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if len(args) != 2:
        sys.exit(__doc__)
    f = next((a.split("=", 1)[1] for a in sys.argv[1:] if a.startswith("--file=")), None)
    try:
        merge(args[0], args[1], set(sys.argv[1:]), file=f and os.path.abspath(f),
              check="unit" if "--unit-only" in sys.argv else "all")
    except Blocked as e:
        sys.exit(1 if str(e) == "blocked" else f"{e}")


def merge(local, target, flags, cd=None, check="all", defs=None, out=print, file=None):
    """Plan, and with "--apply" in flags do, one merge. Raises Blocked. check: "all" units must parse,
    "local" only the view's own unit (the caller checks the rest later). Returns the files changed."""
    apply = "--apply" in flags
    print = out
    defs = defs or layouts.definitions()
    lf = [p for p in defs.get(local, ()) if "/src/" in p and (file is None or p == file)]
    tf = [p for p in defs.get(target, ()) if "/include/" in p]
    if len(lf) != 1 or len(tf) != 1:
        raise Blocked(f"{local}: defined in {lf}; {target}: defined in {tf} (need one src file and one header)")
    lf, tf = lf[0], tf[0]
    la, lb, llines = body(lf, local)
    ta, tb, tlines = body(tf, target)
    head = " ".join(llines[la:la + 2]).split("{")[0]
    blocks = []
    if ":" in head.split(local, 1)[1]:
        blocks.append("LOCAL has base classes")
    if any("virtual" in l for l in llines[la:lb + 1]):
        blocks.append("LOCAL declares virtuals")
    inner = "\n".join(llines[la:lb + 1]).split("{", 1)[1].rsplit("}", 1)[0]
    if "{" in inner:
        blocks.append("LOCAL has inline bodies or nested types")
    lsize, lfields = layout_of(local, lf)
    tsize, tfields = target_layout(target, tf)
    shared = reachable(tf, defs)  # types the target header itself can see

    all_types = {n for n, ps in defs.items() if any("/include/" in p for p in ps)}
    forward = set()
    retype = []  # (addr, local declaration) that replaces TARGET's (--prefer-local)
    renames, adds, inserts = [], [], []
    trenames = []  # (old, new) on TARGET: its placeholder name gives way to the view's real one  # (old, new) | (decl line) | (pad name, new field text, offset, width)
    lm, tm = methods(llines, la, lb), methods(tlines, ta, tb)
    for addr, (name, _, text, _) in sorted(lm.items()):
        if addr in tm:
            tname, _, ttext, virt = tm[addr]
            sig = signature
            if sig(text) != sig(ttext) and "--prefer-local" in flags:
                print(f"  {name} ({addr:#x}): {target} takes `{text.split('//')[0].strip()}` "
                      f"over `{ttext.split('//')[0].strip()}` (check with rename.py --verify)")
                miss = visible(text.split("//")[0], shared) - {name}
                ptr = {t for t in miss if re.search(r"\b%s\s*[*&]" % t, text.split("//")[0]) and t in all_types}
                forward |= ptr
                if miss - ptr:
                    blocks.append(f"{name} ({addr:#x}): {', '.join(sorted(miss - ptr))} not visible in {target}'s header")
                retype.append((addr, text.split("//")[0].strip().rstrip(";")))
                if tname != name:
                    renames.append((name, tname))
            elif sig(text) != sig(ttext) and "--prefer-target" in flags:
                print(f"  {name} ({addr:#x}): taking {target}'s `{ttext.split('//')[0].strip()}` "
                      f"over `{text.split('//')[0].strip()}` (check with rename.py --verify)")
                if tname != name:
                    renames.append((name, tname))
            elif sig(text) != sig(ttext):
                blocks.append(f"{name} ({addr:#x}): `{text.split('//')[0].strip()}` vs {target}'s "
                              f"`{ttext.split('//')[0].strip()}`: which one does the original's code show?")
            elif virt:
                blocks.append(f"{name} ({addr:#x}) is virtual in {target}: the call would become a virtual call")
            elif tname != name:
                renames.append((name, tname))
        elif name in {v[0] for v in tm.values()}:
            other = next(a for a, v in tm.items() if v[0] == name)
            blocks.append(f"{name} ({addr:#x}): {target} already has a {name} at {other:#x}: two functions, one name "
                          "(the exe build resolves by name); rename one first")
        else:
            miss = visible(text.split("//")[0], shared) - {name}
            ptr = {t for t in miss if re.search(r"\b%s\s*[*&]" % t, text.split("//")[0]) and t in all_types}
            forward |= ptr  # only behind a pointer or reference: a forward declaration does
            if (miss := miss - ptr):
                blocks.append(f"{name} ({addr:#x}): {', '.join(sorted(miss))} not visible in {os.path.relpath(tf, ROOT)}")
            adds.append(text.strip())
    tf_by_off = {}
    for off, t, n, bit in tfields:
        tf_by_off.setdefault(off, []).append((t, n, bit))
    pads = []  # (off, size, name) of TARGET's padding
    toffs = sorted({f[0] for f in tfields}) + [tsize]
    for off, t, n, bit in tfields:
        if n.startswith("pad"):
            m = re.search(r"\[(\d+)\]", t)
            pads.append((off, int(m.group(1)) if m else 1, n))
    for off, t, n, bit in lfields:
        if n.startswith("pad"):
            continue
        k, w = width(t)
        same = [x for x in tf_by_off.get(off, []) if not x[1].startswith("pad")]
        if same:
            tt, tn, tbit = same[0]
            if bit or tbit:
                if tn != n:
                    blocks.append(f"+{off:#x} {n}: bitfield, merge by hand")
                continue
            tk, tw = width(tt)
            if (k, w) != (tk, tw) and not (k is None and tk is None and re.sub(r"\s", "", t) == re.sub(r"\s", "", tt)):
                blocks.append(f"+{off:#x} {t} {n} vs {target}'s {tt} {tn}")
            elif tn != n:
                renames.append((n, tn))
            continue
        if w is None and "[" in t:  # an array: element width x count (records: unknown, so no)
            ew = width(t.split("[")[0])[1]
            w = ew * eval("*".join(re.findall(r"\[(\d+)\]", t))) if ew else None
        pad = [p for p in pads if w and p[0] <= off and off + w <= p[0] + p[1]]
        if not pad:
            blocks.append(f"+{off:#x} {t} {n}: no room in {target} (overlaps a field, or a record type)")
            continue
        if (miss := visible(t, shared)):
            blocks.append(f"+{off:#x} {t} {n}: {', '.join(sorted(miss))} not visible in the header")
            continue
        sz = w
        decl = re.sub(r"\s*\[(\d+)\]", "", t) + f" {n}" + ("".join(f"[{x}]" for x in re.findall(r"\[(\d+)\]", t)))
        inserts.append((pad[0], decl, off, sz))
    placeholder = re.compile(r"^(Func|Vfunc|field)_?[0-9a-f]*$")
    for o, n in list(renames):
        if placeholder.match(n) and not placeholder.match(o) and n in {v[0] for v in tm.values()} \
                and o not in {v[0] for v in tm.values()}:  # the real name must not be taken by another method
            renames.remove((o, n))
            trenames.append((n, o))
    print(f"{local} ({os.path.relpath(lf, ROOT)}, {lsize:#x}) -> {target} ({os.path.relpath(tf, ROOT)}, {tsize:#x})")
    shared_m = len(set(lm) & set(tm))
    print(f"  evidence: {shared_m} method address(es) shared with {target}")
    if not shared_m and (adds or inserts) and "--trust" not in flags:
        blocks.append(f"nothing ties {local} to {target} (no shared method address) but it would add to it: "
                      "--trust if another fact does")
    for o, n in trenames:
        print(f"  rename {target}::{o} -> {n} (the view's name; {target}'s was a placeholder)")
    for o, n in renames:
        print(f"  rename {local}::{o} -> {n}")
    for d in adds:
        print(f"  add to {target}: {d}")
    for (po, ps, pn), d, off, sz in inserts:
        print(f"  add to {target} at +{off:#x} (in {pn}): {d}")
    for b in blocks:
        print("  BLOCKED:", b)
    if blocks:
        raise Blocked("blocked")
    if not apply:
        return []

    before = {p: open(p, encoding="latin-1").read() for p in files(["src", "include"], (".cpp", ".h"))}
    try:
        if (renames or trenames) and cd is None:
            cd = Clangd()
            cd.wait_index(lf)
        if renames or trenames:
            for o, n in trenames:
                rename_member(cd, target, o, n)
            for o, n in renames:
                rename_member(cd, local, o, n)
        # header: new methods after the last method line, fields in place of the padding they fill
        tlines = open(tf, encoding="latin-1").read().split("\n")
        ta, tb, tlines = body(tf, target)
        last = max([i for i in range(ta, tb) if re.search(r"\w\s*\(.*\)\s*(const)?\s*;", tlines[i].split("//")[0])]
                   or [i for i in range(ta, tb) if re.match(r"\s*public\s*:", tlines[i])] or [ta])
        ind = re.match(r"\s*", tlines[last + 1] if last + 1 < tb else "    ").group(0) or "    "
        new = {last: [tlines[last]] + [ind + d + f"  (from {os.path.basename(lf)})" if "//" in d else ind + d
                                        for d in adds]}
        for (po, ps, pn), group in _group(inserts).items():
            i = next(i for i in range(ta, tb) if re.search(r"\b%s\s*\[" % re.escape(pn), tlines[i]))
            out, cur = [], po
            for d, off, sz in sorted(group, key=lambda g: g[1]):
                if off > cur:
                    out.append(f"{ind}char pad_{cur:x}[{off - cur:#x}];")
                out.append(f"{ind}{d}; // +{off:#x} (from {os.path.basename(lf)})")
                cur = off + sz
            if po + ps > cur:
                out.append(f"{ind}char pad_{cur:x}[{po + ps - cur:#x}];")
            new[i] = out
        for addr, d in retype:  # TARGET's declaration gets the local's types, keeps its name and comment
            i = tm_now = next(i for i in range(ta, tb) if re.search(r"//\s*0x%x\b" % addr, tlines[i]))
            code, _, com = tlines[i].partition("//")
            tname = re.search(r"([~\w]+)\s*\(", code).group(1)
            ind = re.match(r"\s*", code).group(0)
            tlines[i] = ind + re.sub(r"[~\w]+(\s*\()", tname + r"\1", d, 1) + "; //" + com
        tlines = [x for i, l in enumerate(tlines) for x in new.get(i, [l])]
        text = "\n".join(tlines)
        for t in sorted(forward):
            if not re.search(r"^\s*(class|struct)\s+%s\s*;" % t, text, re.M):
                kw = "struct" if re.search(r"^\s*struct\s+%s\b" % t, "".join(open(p, encoding="latin-1").read()
                                           for p in defs[t]), re.M) else "class"
                text = re.sub(r"^(#pragma once\n)", r"\1%s %s;\n" % (kw, t), text, 1, re.M)
        open(tf, "w", encoding="latin-1", newline="").write(text)
        if target_layout(target, tf)[0] != tsize:
            raise RuntimeError(f"{target} would change size: the padding split is wrong")
        # the unit: drop the view, say TARGET, include the header
        la, lb, llines = body(lf, local)
        llines = llines[:la] + llines[lb + 1:]
        text = re.sub(r"(?<![\w$])%s(?![\w$])" % re.escape(local), target, "\n".join(llines))
        inc = os.path.relpath(tf, os.path.join(ROOT, "include"))
        have = re.search(r'#\s*include\s*"%s"' % re.escape(inc), text)
        use = re.search(r"(?<![\w$])%s(?![\w$])" % re.escape(target), text)
        if not have or (use and have.start() > use.start()):  # it must come before the first use
            incs = list(re.finditer(r'^#\s*include\s*["<].*$', text, re.M))
            at = incs[0].end() if incs else 0  # the first: big units include more further down
            text = text[:at] + ("\n" if at else "") + f'#include "{inc}"' + ("" if at else "\n") + text[at:]
        open(lf, "w", encoding="latin-1", newline="").write(text)
        db = clangdb.write_db()
        bad = cast_fixups(db if check == "all" else [e for e in db if e["file"] == lf])
        if bad:
            raise RuntimeError("\n".join(f"{os.path.relpath(f, ROOT)}: {e[:200]}" for f, es in bad[:5] for e in es[:3]))
    except Exception as e:
        for p, s in before.items():
            if open(p, encoding="latin-1").read() != s:
                open(p, "w", encoding="latin-1", newline="").write(s)
        if cd:
            cd.changed(list(before))
        raise Blocked(f"undone: {e}")
    changed = [p for p, s in before.items() if open(p, encoding="latin-1").read() != s]
    if cd:
        cd.changed(changed)
    print("done; " + ("all units parse" if check == "all" else "its unit parses"))
    return changed


CAST = re.compile(r"^(/[^:]+):\d+:\d+:\{(\d+):(\d+)-(\d+):(\d+)\}.*?: error: cannot initialize a (?:variable|parameter)"
                  r" of type '([^']*\*)' with an [lr]value of type '([^']*\*)'")


def cast_fixups(db, rounds=6):
    """Where a typed pointer now meets code holding another pointer type (`char* pad = ped->GetPad()`),
    cast it: `(char *)(ped->GetPad())`. Pointer casts emit nothing; the parentheses keep precedence.
    Returns what still fails."""
    for _ in range(rounds):
        bad = clangdb.failing(db, ranges=True)
        fixes = {}
        for _, lines in bad:
            for l in lines:
                if (m := CAST.match(l)) and m.group(2) == m.group(4):
                    fixes.setdefault(m.group(1), set()).add((int(m.group(2)), int(m.group(3)), int(m.group(5)), m.group(6)))
        if not fixes:
            return bad
        for p, fs in fixes.items():
            lines = open(p, encoding="latin-1").read().split("\n")
            for ln, c0, c1, t in sorted(fs, key=lambda f: (f[0], -f[1])):  # right to left within a line
                l = lines[ln - 1]  # clang columns: 1-based bytes, the range end one past the expression
                end = c1 - 1
                lines[ln - 1] = l[:c0 - 1] + f"({t})(" + l[c0 - 1:end] + ")" + l[end:]
            open(p, "w", encoding="latin-1", newline="").write("\n".join(lines))
    return clangdb.failing(db)


def _group(inserts):
    g = {}
    for pad, d, off, sz in inserts:
        g.setdefault(pad, []).append((d, off, sz))
    return g


if __name__ == "__main__":
    main()
