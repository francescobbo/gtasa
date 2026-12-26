#!/usr/bin/env python3
"""Globals: from data lifted out of the original exe to data our source declares.

  tools/globals.py                      report: the address-annotated globals without a definition, by section and kind
  tools/globals.py literals [--apply]   .rdata float / double constants -> literals in the code. The compiler made
                                        that storage for a literal of the original source (`x * 0.5f`); an
                                        `extern float g_8a1d68` is not source. Uses are replaced by the value read
                                        from the exe, declarations nothing uses any more are removed.
                                        `--strings`: also .rdata text (`extern char g_8ae6f8[]` -> "splash1").
                                        `--only FILE...` limits the files edited; `--skip-lines FILE:LO-HI,...`
                                        keeps the uses in those line ranges (functions that lose their match).

  tools/globals.py defs [--apply]       definitions for the plain globals of .bss and .data (integers, floats, pointers,
                                        arrays of them, char buffers): `extern float g; // 0x..` becomes
                                        `float g = 1.5f; // 0x..` in the unit that uses it most, with the initial
                                        value read from the exe. Not done (reported): class objects, arrays without
                                        a size, pointers with a non-null initial value, tables over 64 elements.

  tools/globals.py sizes [--apply]      `extern T g[];` gets its element count where the original shows the end of the
                                        array (the next address the exe refers to is the next global of ours).
  tools/globals.py overlaps [--apply]   a global inside an array of the same element type becomes `array[k]`
                                        (`--skip ADDR,...`: arrays to leave: where a matched function shows that
                                        the original had separate objects, the array is the wrong side).
  tools/globals.py peek ADDR [BYTES]    what the original holds there: text, dwords, floats, addresses and their names.
  tools/globals.py revert-objects       after a build: class objects whose definition made a dynamic initializer go
                                        back to `extern`, marked `keep extern`.

The exe: ~/Projects/gta-sa/gta-sa.exe (GTA_EXE=...).
"""
import collections
import glob
import math
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
EXE = os.environ.get("GTA_EXE", os.path.expanduser("~/Projects/gta-sa/gta-sa.exe"))
GLOBAL_DECL = re.compile(r"^\s*(?:extern\s+)?(?:static\s+)?([\w:<>,\s\*&]+?)\s*\b(\w+)\s*((?:\[[^\]]*\])*)\s*(?:=[^;]*)?;"
                         r"\s*//\s*0x([0-9a-f]{6,8})\b")
# `T name[n] = { // 0xADDR`: a definition whose initializer spans lines (the `;` comes later)
GLOBAL_DEF_OPEN = re.compile(r"^(?:static\s+)?([\w:<>,\s\*&]+?)\s*\b(\w+)\s*((?:\[[^\]]*\])*)\s*=\s*\{\s*//\s*0x([0-9a-f]{6,8})\b")
# File-scope direct initialization with numeric arguments, e.g. Color fog(70, 70, 70, 255).
GLOBAL_CTOR_DEF = re.compile(
    r"^(?:static\s+)?([A-Za-z_][\w:<>]*)\s+(\w+)\(\s*[-+0-9][-+0-9.xXa-fA-Ff, ]*\);"
    r"\s*//\s*0x([0-9a-fA-F]{6,8})\b"
)


class Exe:
    def __init__(self):
        d = self.d = open(EXE, "rb").read()
        pe = struct.unpack_from("<I", d, 0x3c)[0]
        n = struct.unpack_from("<H", d, pe + 6)[0]
        opt = struct.unpack_from("<H", d, pe + 20)[0]
        base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
        self.secs = []
        for i in range(n):
            o = pe + 24 + opt + 40 * i
            vs, va, rs, ro = struct.unpack_from("<IIII", d, o + 8)
            self.secs.append((d[o:o + 8].rstrip(b"\0").decode(), base + va, vs, rs, ro))

    def section(self, a):
        for name, va, vs, rs, ro in self.secs:
            if va <= a < va + max(vs, rs):
                return name if a < va + rs else ".bss"
        return "?"

    def read(self, a, n):
        for name, va, vs, rs, ro in self.secs:
            if va <= a < va + rs:
                return self.d[ro + a - va:ro + a - va + n]
        return None


def sources():
    return sorted(glob.glob(os.path.join(ROOT, "src/**/*.cpp"), recursive=True) + glob.glob(os.path.join(ROOT, "src/**/*.h"), recursive=True)
                  + glob.glob(os.path.join(ROOT, "include/**/*.h"), recursive=True))


def decls():
    """{addr: [(file, line index, name, is_extern, type, array suffix)]}"""
    by = {}
    inc = sorted(glob.glob(os.path.join(ROOT, "src/**/*.inc"), recursive=True))  # data tables: definitions live there too
    for f in sources() + inc:
        for i, l in enumerate(open(f, errors="replace").read().split("\n")):
            if "0x" not in l:
                continue
            ctor = GLOBAL_CTOR_DEF.match(l)
            if ctor:
                typ, name, addr = ctor.groups()
                by.setdefault(int(addr, 16), []).append((f, i, name, False, typ, ""))
                continue
            if "(" in l.split("//")[0].split("=")[0]:
                continue
            m = GLOBAL_DECL.match(l) or GLOBAL_DEF_OPEN.match(l)
            if not m or not m.group(1).strip() or m.group(1).split()[0] in ("return", "typedef", "goto", "case", "using", "delete"):
                continue
            ext = bool(re.match(r"\s*extern\b", l)) and "=" not in l.split("//")[0]  # `extern const T x = {...};` defines x
            if not ext and l[:1] in " \t":
                continue
            typ = re.sub(r"\s+", " ", m.group(1)).replace("extern ", "").replace("\"C\" ", "").strip()
            by.setdefault(int(m.group(4), 16), []).append((f, i, m.group(2), ext, typ, m.group(3)))
    return by


def kind(typ, arr):
    t = typ.replace("const ", "").replace("volatile ", "").strip()
    k = ("float" if t == "float" else "double" if t == "double" else "char[]" if t == "char" and arr else
         "scalar" if t in ("int", "unsigned int", "unsigned", "short", "unsigned short", "char", "unsigned char", "bool",
                           "signed char", "DWORD", "WORD", "BYTE") else "pointer" if t.endswith("*") else "object")
    return k + ("[]" if arr and k != "char[]" else "")


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def spell(v, is_float):
    """Shortest literal with the same bits."""
    if v == 0:
        return ("-" if math.copysign(1, v) < 0 else "") + ("0.0f" if is_float else "0.0")
    for p in range(1, 18):
        s = "%.*g" % (p, v)
        if (f32(float(s)) if is_float else float(s)) == v:
            break
    if "e" in s:
        mant, exp = s.split("e")
        e = int(exp)
        if -5 <= e <= 9:
            s = ("%.*f" % (max(0, len(mant.replace("-", "").replace(".", "")) - 1 - e), float(s)))
        else:
            if "." not in mant:
                mant += ".0"
            s = "%se%d" % (mant, e)
    if "." not in s and "e" not in s:
        s += ".0"
    assert (f32(float(s)) if is_float else float(s)) == v, (s, v)
    return s + ("f" if is_float else "")


def cstr(z):
    """bytes -> C string literal, or None when it is not plain text."""
    if not all(32 <= c < 127 or c in (9, 10, 13) for c in z):
        return None
    return '"' + z.decode().replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\t", "\\t").replace("\r", "\\r") + '"'


def strip_code(l):
    """The line without its // comment and with string contents blanked (same length)."""
    out, i, q = [], 0, None
    while i < len(l):
        c = l[i]
        if q:
            if c == "\\" and i + 1 < len(l):
                out.append("  ")
                i += 2
                continue
            out.append(c if c == q else " ")
            if c == q:
                q = None
        elif c in "\"'":
            q = c
            out.append(c)
        elif l.startswith("//", i):
            out.append(" " * (len(l) - i))
            break
        else:
            out.append(c)
        i += 1
    return "".join(out)


def literals(args):
    apply = "--apply" in args
    only = None
    if "--only" in args:
        only = {os.path.abspath(a) for a in args[args.index("--only") + 1:] if not a.startswith("--")}
    skip = collections.defaultdict(list)
    if "--skip-lines" in args:
        for part in open(args[args.index("--skip-lines") + 1]).read().split():
            f, r = part.rsplit(":", 1)
            lo, hi = r.split("-")
            skip[os.path.abspath(f)].append((int(lo), int(hi)))
    strings = "--strings" in args
    exe = Exe()
    by = decls()
    value = {}  # name -> literal
    odd = []
    for a, ds in by.items():
        if exe.section(a) != ".rdata":
            continue
        kinds = {kind(t, arr) for _, _, _, _, t, arr in ds}
        if any("keep extern" in _lines(f)[i] or "kept as a named constant" in _lines(f)[i] for f, i, _, _, _, _ in ds):
            continue
        if strings and kinds == {"char[]"} and all(e for _, _, _, e, _, _ in ds):
            raw = exe.read(a, 1024) or b""
            lit = cstr(raw.split(b"\0")[0]) if b"\0" in raw else None
            if lit and len(lit) > 2:
                for _, _, name, _, _, _ in ds:
                    value[name] = lit
            continue
        if kinds - {"float", "double"} or len(kinds) != 1 or not all(e for _, _, _, e, _, _ in ds):
            continue
        is_float = kinds == {"float"}
        raw = exe.read(a, 4 if is_float else 8)
        v = struct.unpack("<f" if is_float else "<d", raw)[0]
        if not math.isfinite(v) or (v != 0 and not 1e-12 < abs(v) < 1e15):
            odd.append((a, ds[0][2], v))
            continue
        for _, _, name, _, _, _ in ds:
            value[name] = spell(v, is_float)
    names = re.compile(r"(?<![\w.>])(" + "|".join(sorted(map(re.escape, value), key=len, reverse=True)) + r")\b") if value else None
    decl_lines = collections.defaultdict(dict)
    for a, ds in by.items():
        for f, i, name, _, _, _ in ds:
            if name in value:
                decl_lines[f][i] = name
    nrep, nfiles, kept = 0, 0, collections.Counter()
    edits = {}
    for f in sources():
        text = open(f, errors="replace").read()
        if not names or not names.search(text):
            continue
        lines = text.split("\n")
        changed = False
        for i, l in enumerate(lines):
            if i in decl_lines.get(f, {}):
                continue
            code = strip_code(l)
            if not names.search(code):
                continue
            if re.match(r"\s*extern\b[^;(]*;", code):  # a declaration without an address comment
                m = names.search(code)
                decl_lines[f][i] = m.group(1)
                continue
            if only is not None and f not in only or any(lo <= i + 1 <= hi for lo, hi in skip.get(f, ())):
                for m in names.finditer(code):
                    kept[m.group(1)] += 1
                continue
            out, last = [], 0
            for m in names.finditer(code):
                before = code[:m.start()].rstrip()
                after = code[m.end():].lstrip()
                if before.endswith("&") and not before.endswith("&&") or after.startswith(("=", "[", "++", "--")) and not after.startswith("==") \
                        or before.endswith(("sizeof(", "sizeof")) or value[m.group(1)].startswith('"') and after.startswith(("+", "-")):
                    kept[m.group(1)] += 1  # address taken, written or indexed: not a literal
                    continue
                lit = value[m.group(1)]
                if lit.startswith("-") and before[-1:] in ("-", "+"):
                    lit = "(" + lit + ")"
                out.append(l[last:m.start()] + lit)
                last = m.end()
                nrep += 1
            if out:
                lines[i] = "".join(out) + l[last:]
                changed = True
        if changed:
            edits[f] = lines
            nfiles += 1
    # declarations nothing uses any more
    used = collections.Counter()
    for f in sources():
        lines = edits.get(f) or open(f, errors="replace").read().split("\n")
        for i, l in enumerate(lines):
            if i in decl_lines.get(f, {}):
                continue
            for m in names.finditer(strip_code(l)) if names else ():
                used[(f, m.group(1))] += 1
                used[m.group(1)] += 1
    ndecl = 0
    for f, dl in decl_lines.items():
        lines = edits.get(f) or open(f, errors="replace").read().split("\n")
        drop = [i for i, name in dl.items() if not (used[name] if f.endswith(".h") else used[(f, name)])]
        if drop:
            edits[f] = [l for i, l in enumerate(lines) if i not in set(drop)]
            ndecl += len(drop)
    print("%d constants (%d names), %d uses -> literals in %d files, %d declarations removed, %d uses kept"
          % (len({v for v in value}), len(value), nrep, nfiles, ndecl, sum(kept.values())))
    for a, name, v in odd[:20]:
        print("  not a plain constant: 0x%x %s = %r" % (a, name, v))
    if apply:
        for f, lines in edits.items():
            tmp = f + ".tmp"
            open(tmp, "w", errors="replace").write("\n".join(lines))
            os.replace(tmp, f)
        print("applied")

SIZES = {"int": (4, "i"), "unsigned int": (4, "I"), "unsigned": (4, "I"), "short": (2, "h"), "unsigned short": (2, "H"),
         "char": (1, "b"), "signed char": (1, "b"), "unsigned char": (1, "B"), "bool": (1, "B"), "float": (4, "f"),
         "double": (8, "d"), "DWORD": (4, "I"), "WORD": (2, "H"), "BYTE": (1, "B")}


def fmt(v, t):
    if t == "bool":
        return "true" if v else "false"
    if t in ("float", "double"):
        return spell(v, t == "float")
    if isinstance(v, int) and (v > 0xffff or v < -0xffff) and t in ("unsigned int", "unsigned", "DWORD", "int"):
        return hex(v) if v >= 0 else str(v)
    return str(v)


_LINES = {}


def _lines(f):
    if f not in _LINES:
        _LINES[f] = open(f, errors="replace").read().split("\n")
    return _LINES[f]


def defs(args):
    apply = "--apply" in args
    exe = Exe()
    sites = reloc_sites(exe)
    by = decls()
    uses = collections.defaultdict(collections.Counter)  # name -> {file: count}
    wanted = {n for ds in by.values() for _, _, n, _, _, _ in ds}
    for f in sources():
        if not f.endswith(".cpp"):
            continue
        for w in re.findall(r"[A-Za-z_]\w*", open(f, errors="replace").read()):
            if w in wanted:
                uses[w][f] += 1
    objects = "--objects" in args
    objlog = []
    plan = collections.defaultdict(list)  # file -> [(decl line index or None, text)]
    why = collections.Counter()
    for a, ds in sorted(by.items()):
        if not all(e for _, _, _, e, _, _ in ds):
            continue
        sec = exe.section(a)
        if sec not in (".bss", ".data"):
            why["section " + sec] += 1
            continue
        types = {(t, arr) for _, _, _, _, t, arr in ds}
        if len(types) != 1:
            why["several types"] += 1
            continue
        typ, arr = ds[0][4], ds[0][5]
        k = kind(typ, arr)
        base = typ.replace("const ", "").replace("volatile ", "").strip()
        if k.startswith("object") and (not objects or sec != ".bss"):
            why["class object"] += 1
            continue
        dims = [d.strip() for d in re.findall(r"\[([^\]]*)\]", arr)]
        if any(not re.fullmatch(r"(0x[0-9a-fA-F]+|\d+)(\s*\*\s*(0x[0-9a-fA-F]+|\d+))*", d) for d in dims):
            why["array without a literal size"] += 1
            continue
        count = 1
        for d in dims:
            for part in d.split("*"):
                count *= int(part.strip(), 0)
        init = ""
        if sec == ".data":
            if k.startswith("pointer"):
                raw = exe.read(a, 4 * count)
                if raw is None or any(raw):
                    strs = []
                    ok = raw is not None and len(raw) == 4 * count and re.fullmatch(r"(const )?char ?\*", typ) is not None
                    for i, v in enumerate(struct.unpack("<%dI" % count, raw) if ok else ()):
                        t = exe.read(v, 512) if v and a + 4 * i in sites else None
                        lit = cstr(t.split(b"\0")[0]) if t and b"\0" in t else None
                        if v and not lit:
                            ok = False
                            break
                        strs.append(lit or "0")
                    if not ok:
                        why["pointer with an initial value"] += 1
                        continue
                    init = " = " + (strs[0] if not dims else "{" + ", ".join(strs) + "}")
            else:
                size, code = SIZES.get(base, (None, None))
                if size is None:
                    why["type " + base] += 1
                    continue
                raw = exe.read(a, size * count)
                if any(x in sites for x in range(a - 3, a + size * count)):
                    why["holds addresses, declared as numbers"] += 1
                    continue
                if raw is None or len(raw) < size * count:
                    why["spans the end of .data"] += 1
                    continue
                vals = struct.unpack("<%d%s" % (count, code), raw)
                if any(isinstance(v, float) and not math.isfinite(v) for v in vals):
                    why["not a finite float"] += 1
                    continue
                if not dims:
                    init = " = " + fmt(vals[0], base) if vals[0] != 0 or base in ("float", "double") and math.copysign(1, vals[0]) < 0 else ""
                    if base in ("float", "double") and vals[0] == 0:
                        init = ""
                elif not any(raw):
                    init = ""
                elif base == "char" and len(dims) == 1 and all(32 <= b < 127 for b in raw.rstrip(b"\0")) and b"\0" in raw:
                    init = ' = "%s"' % raw.rstrip(b"\0").decode().replace("\\", "\\\\").replace('"', '\\"')
                elif count > 20000:
                    why["table over 20000 elements"] += 1
                    continue
                else:
                    last = max(i for i, v in enumerate(vals) if v != 0)
                    init = " = {" + ", ".join(fmt(v, base) for v in vals[:last + 1]) + "}"
        elif k.startswith("pointer") or SIZES.get(base) or k == "char[]" or k.startswith("object"):
            pass
        else:
            why["type " + base] += 1
            continue
        names = {n for _, _, n, _, _, _ in ds}
        if len(names) != 1:
            why["several names"] += 1
            continue
        name = ds[0][2]
        cnt = collections.Counter()
        for n in names:
            cnt.update(uses[n])
        cpp_decl = [(f, i) for f, i, _, _, _, _ in ds if f.endswith(".cpp")]
        if cnt:
            owner = max(cnt, key=lambda f: (cnt[f], f in dict(cpp_decl), f))
        elif cpp_decl:
            owner = cpp_decl[0][0]
        else:
            why["no use in a .cpp"] += 1
            continue
        line = next((i for f, i in cpp_decl if f == owner), None)
        if k.startswith("object"):  # the type must be complete at the definition: only in place of an extern line
            cands = [(f, i) for f, i in cpp_decl if _lines(f)[i].startswith("extern")]
            if cands:
                owner, line = max(cands, key=lambda fi: (cnt[fi[0]], fi[0]))
                objlog.append("%s\t%s\t%s" % (owner, name, _lines(owner)[line]))
            elif cnt and not cpp_decl:  # declared in a header only: defined after the includes of the unit that uses it most
                owner, line = max(cnt, key=lambda f: (cnt[f], f)), None
                objlog.append("%s\t%s\t" % (owner, name))
            else:
                why["class object declared inside a function"] += 1
                continue
        raw_lines = _lines(owner)
        if line is not None and not raw_lines[line].startswith("extern"):
            line = None  # declared inside a function or a block: the definition goes to the top of the file
        if any("keep extern" in _lines(f)[i] for f, i, _, _, _, _ in ds):
            why["marked keep extern"] += 1
            continue
        if any('"C"' in _lines(f)[i] for f, i, _, _, _, _ in ds):
            why['extern "C"'] += 1
            continue
        const = "extern " if re.match(r"const\b", typ) and "*" not in typ else ""
        plan[owner].append((line, "%s%s %s%s%s; // 0x%x" % (const, typ, name, arr, init, a), sec, k))
    done = collections.Counter()
    for f, items in plan.items():
        lines = open(f, errors="replace").read().split("\n")
        new = []
        for line, text, sec, k in items:
            done[(sec, k)] += 1
            if line is not None:
                old = lines[line]
                tail = old.split("//", 1)[1] if "//" in old else ""
                note = re.sub(r"^\s*0x[0-9a-fA-F]+\s*:?\s*", "", tail).strip()
                lines[line] = text + (" " + note if note else "")
            else:
                new.append(text)
        if new:
            at = max((i for i, l in enumerate(lines[:400]) if l.startswith("#include")), default=-1) + 1
            lines[at:at] = new
        if apply:
            tmp = f + ".tmp"
            open(tmp, "w", errors="replace").write("\n".join(lines))
            os.replace(tmp, f)
    if apply and objlog:
        os.makedirs(os.path.join(ROOT, "build", "globals"), exist_ok=True)
        open(os.path.join(ROOT, "build", "globals", "objects.tsv"), "a").write("\n".join(objlog) + "\n")
    print("%d definitions in %d files%s" % (sum(done.values()), len(plan), " (applied)" if apply else ""))
    for (s_, k), n in sorted(done.items(), key=lambda kv: -kv[1]):
        print("%6d  %-6s %s" % (n, s_, k))
    print("not done:")
    for k, n in why.most_common():
        print("%6d  %s" % (n, k))


def revert_objects(args):
    """Put the extern line back for class objects whose definition made a dynamic initializer (`??__E<name>`: the
    class has a constructor; the original's initializer must be written instead), and for every object of the
    files named after --files (units that do not compile any more)."""
    log = [l.split("\t") for l in open(os.path.join(ROOT, "build", "globals", "objects.tsv")).read().split("\n") if l]
    files = {os.path.abspath(a) for a in args[args.index("--files") + 1:]} if "--files" in args else set()
    blob = b"".join(open(o, "rb").read() for o in glob.glob(os.path.join(ROOT, "build", "match", "*.obj")))
    n = 0
    hdr = []
    log = [(r + [""])[:3] for r in log]
    for f, name, old in log:
        if f in files or (b"??__E" + name.encode() + b"@@") in blob or (b"??__F" + name.encode() + b"@@") in blob:
            lines = open(f, errors="replace").read().split("\n")
            for i, l in enumerate(lines):
                if re.match(r"(?!extern)[^;(]*\b%s\b[^;(]*;\s*//\s*0x" % re.escape(name), l):
                    if old and "keep extern" not in old:
                        old += " keep extern: the class has a constructor, its initializer is not written yet"
                    if old:
                        lines[i] = old
                    else:
                        del lines[i]  # declared in a header only: the definition was an added line
                        hdr.append(name)
                    n += 1
                    break
            open(f, "w", errors="replace").write("\n".join(lines))
    print("%d of %d object definitions reverted" % (n, len(log)))
    if hdr:  # mark the header declarations, so that the next run leaves them
        for f in sources():
            lines = open(f, errors="replace").read().split("\n")
            ch = False
            for i, l in enumerate(lines):
                if l.startswith("extern") and "keep extern" not in l and any(re.search(r"\b%s\b[^;(]*;\s*//\s*0x" % re.escape(x), l) for x in hdr):
                    lines[i] = l + " keep extern: the class has a constructor, its initializer is not written yet"
                    ch = True
            if ch:
                open(f, "w", errors="replace").write("\n".join(lines))


def reloc_sites(exe):
    """The addresses of every relocated dword of the original (places that hold an address)."""
    d = exe.d
    pe = struct.unpack_from("<I", d, 0x3c)[0]
    base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
    rva, size = struct.unpack_from("<II", d, pe + 24 + 96 + 5 * 8)
    o = next(ro + base + rva - va for name, va, vs, rs, ro in exe.secs if va <= base + rva < va + rs)
    end, out = o + size, set()
    while o < end:
        page, bs = struct.unpack_from("<II", d, o)
        if bs == 0:
            break
        for i in range((bs - 8) // 2):
            e = struct.unpack_from("<H", d, o + 8 + 2 * i)[0]
            if e >> 12 == 3:
                out.add(base + page + (e & 0xfff))
        o += bs
    return out


def reloc_targets(exe):
    """Every absolute address the original's code and data refer to (base relocation table)."""
    d = exe.d
    pe = struct.unpack_from("<I", d, 0x3c)[0]
    base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
    rva, size = struct.unpack_from("<II", d, pe + 24 + 96 + 5 * 8)

    def off(a):
        for name, va, vs, rs, ro in exe.secs:
            if va <= a < va + rs:
                return ro + a - va
    out = set()
    o = off(base + rva)
    end = o + size
    while o < end:
        page, bs = struct.unpack_from("<II", d, o)
        if bs == 0:
            break
        for i in range((bs - 8) // 2):
            e = struct.unpack_from("<H", d, o + 8 + 2 * i)[0]
            fo = off(base + page + (e & 0xfff)) if e >> 12 == 3 else None
            if fo:
                out.add(struct.unpack_from("<I", d, fo)[0])
        o += bs
    return sorted(out)


def sizes(args):
    """`extern T g[];` -> `extern T g[N];` where the original itself shows the end: the next address the original
    refers to is also the next global of ours, so nothing the exe uses lies inside (N may include alignment padding)."""
    import bisect
    apply = "--apply" in args
    exe = Exe()
    by = decls()
    T = reloc_targets(exe)
    A = sorted(by)
    n, why, edits = 0, collections.Counter(), collections.defaultdict(dict)
    for a, ds in sorted(by.items()):
        if not any(re.match(r"\[\s*\]", x[5]) for x in ds) or not all(x[3] for x in ds):
            continue
        typ = {x[4].replace("const ", "").strip() for x in ds}
        rest = {re.sub(r"^\[[^\]]*\]", "", x[5]) for x in ds}
        if len(typ) != 1 or len(rest) != 1:
            why["several types"] += 1
            continue
        typ = typ.pop()
        es = 4 if typ.endswith("*") else SIZES.get(typ, (None,))[0]
        if es is None:
            why["element is a class"] += 1
            continue
        for dim in re.findall(r"\[([^\]]*)\]", rest.pop()):
            try:
                es *= int(dim, 0)
            except ValueError:
                es = None
                break
        i, j = bisect.bisect_right(T, a), bisect.bisect_right(A, a)
        if es is None or i >= len(T) or j >= len(A):
            why["no bound"] += 1
            continue
        sized = {re.match(r"\[\s*(\w+)\s*\]", x[5]).group(1) for x in ds if re.match(r"\[\s*\w+\s*\]", x[5])}
        if len(sized) == 1:
            count = sized.pop()
        elif T[i] != A[j]:
            why["the original refers to an address inside (or to an object of ours we do not declare)"] += 1
            continue
        elif (T[i] - a) % es or exe.section(a) != exe.section(T[i] - 1):
            why["gap is not a whole number of elements"] += 1
            continue
        else:
            count = str((T[i] - a) // es)
        for f, li, name, _, _, arr in ds:
            if re.match(r"\[\s*\]", arr):
                edits[f][li] = (name, count)
        n += 1
    for f, m in edits.items():
        lines = open(f, errors="replace").read().split("\n")
        for li, (name, count) in m.items():
            lines[li] = re.sub(r"\b%s\s*\[\s*\]" % re.escape(name), "%s[%s]" % (name, count), lines[li], count=1)
        if apply:
            open(f, "w", errors="replace").write("\n".join(lines))
    print("%d arrays sized in %d files%s" % (n, len(edits), " (applied)" if apply else ""))
    for k, v in why.most_common():
        print("%6d  %s" % (v, k))


def peek(args):
    """What the original holds at an address: section, bytes as dwords / floats / text, which dwords are addresses
    (relocated) and our name for their target, the next address the original refers to and the next global of ours."""
    import bisect
    exe = Exe()
    sites = reloc_sites(exe)
    by = decls()
    A = sorted(by)
    T = reloc_targets(exe)
    a = int(args[0], 16)
    n = int(args[1], 0) if len(args) > 1 else 64
    print("0x%x %s; next address the original refers to: 0x%x; next global of ours: 0x%x"
          % (a, exe.section(a), T[min(bisect.bisect_right(T, a), len(T) - 1)], A[min(bisect.bisect_right(A, a), len(A) - 1)]))
    raw = exe.read(a, n)
    if raw is None:
        print("no bytes in the file (.bss: zero)")
        return
    z = raw.split(b"\0")[0]
    if len(z) >= 2 and all(32 <= c < 127 or c in (9, 10, 13) for c in z):
        print("text: %r" % z.decode())
    for o in range(0, len(raw) - 3, 4):
        v = struct.unpack_from("<I", raw, o)[0]
        f = struct.unpack_from("<f", raw, o)[0]
        note = ""
        if a + o in sites:
            ds = by.get(v)
            t = exe.read(v, 48)
            tz = t.split(b"\0")[0] if t else b""
            note = "  ADDRESS -> %s %s" % (exe.section(v), ds[0][2] if ds else ("%r" % tz.decode() if len(tz) >= 2 and all(32 <= c < 127 for c in tz) else "(no global of ours; code: grep '^// 0x%x' src)" % v))
        print("  +0x%02x  %08x  %-14s %s%s" % (o, v, spell(f, True) if math.isfinite(f) and (f == 0 or 1e-6 < abs(f) < 1e9) else "", " ".join("%02x" % b for b in raw[o:o + 4]), note))


def overlaps(args):
    """A global inside an array of the same element type, on an element boundary, with one name and one type on
    both sides: its uses become `outer[k]`, its declarations go, the outer is declared where it was not visible."""
    apply = "--apply" in args
    skip = {int(x, 16) for x in args[args.index("--skip") + 1].split(",")} if "--skip" in args else set()
    by = decls()

    def info(a):
        ds = by[a]
        typ = {x[4].replace("const ", "").strip() for x in ds}
        arr = {x[5] for x in ds}
        names = {x[2] for x in ds}
        if len(typ) != 1 or len(arr) != 1 or len(names) != 1:
            return None
        typ, arr = typ.pop(), arr.pop()
        es = 4 if typ.endswith("*") else SIZES.get(typ, (None,))[0]
        dims = re.findall(r"\[([^\]]*)\]", arr)
        if es is None or len(dims) > 1 or any(not re.fullmatch(r"0x[0-9a-fA-F]+|\d+", d.strip()) for d in dims):
            return None
        return typ, es, int(dims[0], 0) if dims else 1, bool(dims), names.pop(), arr
    plan = {}  # inner name -> (expression, outer addr)
    cur = None
    for a in sorted(by):
        i = info(a)
        if cur and a < cur[0] + cur[1][1] * cur[1][2]:
            o = cur[1]
            if i and cur[0] not in skip and i[0] == o[0] and o[3] and (a - cur[0]) % o[1] == 0 and a + i[1] * i[2] <= cur[0] + o[1] * o[2] \
                    and not any("keep extern" in _lines(x[0])[x[1]] for x in by[a] + by[cur[0]]):
                k = (a - cur[0]) // o[1]
                plan[i[4]] = ("(%s + %d)" % (o[4], k) if i[3] else "%s[%d]" % (o[4], k), cur[0], a)
            continue
        cur = (a, i) if i else None
    print("%d globals become elements of %d arrays%s" % (len(plan), len({v[1] for v in plan.values()}), " (applied)" if apply else ""))
    if not plan or not apply:
        return
    rx = re.compile(r"(?<![\w.>:])(" + "|".join(sorted(map(re.escape, plan), key=len, reverse=True)) + r")\b")
    drop = collections.defaultdict(set)
    for name, (_, _, a) in plan.items():
        for x in by[a]:
            drop[x[0]].add(x[1])
    for f in sources() + sorted(glob.glob(os.path.join(ROOT, "src/**/*.inc"), recursive=True)):
        lines = open(f, errors="replace").read().split("\n")
        need, ch = set(), False
        for li, l in enumerate(lines):
            if li in drop.get(f, ()):
                continue
            code = strip_code(l)
            if not rx.search(code):
                continue
            out, last = [], 0
            for m in rx.finditer(code):
                out.append(l[last:m.start()] + plan[m.group(1)][0])
                last = m.end()
                need.add(plan[m.group(1)][1])
            lines[li] = "".join(out) + l[last:]
            ch = True
        if f in drop:
            lines = [l for li, l in enumerate(lines) if li not in drop[f]]
            ch = True
        if need and f.endswith(".cpp"):
            text = "\n".join(lines)
            add = []
            for oa in sorted(need):
                x = by[oa][0]
                if not re.search(r"^(?:extern\s+)?[^;(\n]*\b%s\b[^;(\n]*;\s*//\s*0x" % re.escape(x[2]), text, re.M):
                    add.append("extern %s %s%s; // 0x%x" % (x[4], x[2], x[5], oa))
            at = max((i for i, l in enumerate(lines[:400]) if l.startswith("#include")), default=-1) + 1
            lines[at:at] = add
        if ch:
            open(f, "w", errors="replace").write("\n".join(lines))


def report():
    exe = Exe()
    by = decls()
    tab = collections.Counter()
    for a, ds in by.items():
        if all(e for _, _, _, e, _, _ in ds):
            tab[(exe.section(a), kind(ds[0][4], ds[0][5]))] += 1
    print("%d addresses declared, %d without a definition" % (len(by), sum(tab.values())))
    for (s, k), n in sorted(tab.items(), key=lambda kv: (-kv[1], kv[0])):
        print("%6d  %-8s %s" % (n, s, k))


if __name__ == "__main__":
    a = sys.argv[1:]
    if a and a[0] == "literals":
        literals(a[1:])
    elif a and a[0] == "defs":
        defs(a[1:])
    elif a and a[0] == "overlaps":
        overlaps(a[1:])
    elif a and a[0] == "peek":
        peek(a[1:])
    elif a and a[0] == "sizes":
        sizes(a[1:])
    elif a and a[0] == "revert-objects":
        revert_objects(a[1:])
    else:
        report()
