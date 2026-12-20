#!/usr/bin/env python3
"""Check relocation targets of matched functions against gta-sa.exe (read-only).

Usage: relocs.py [<addr>] [--file <src>] [-v]
  <addr>  check one function (it must match), -v also lists verified relocations
  --file  check every matched function of one source file
  With either, only that unit is compiled (fast): callees and globals in other units are then
  resolved from their `// 0x` declaration comments only, so a few more may read UNKNOWN than in a full run.

match.py masks relocated bytes, so a function calling the wrong callee or touching the
wrong global still MATCHes. For every relocation inside a matched function this resolves
the original's target (REL32: next insn + rel; DIR32: the value; minus our addend) and
checks it against what our symbol must be:
  own label      (jump tables)        = function start + label offset
  __imp_X        import               = IAT slot (or jmp [IAT] thunk) of the same name
  known address  annotation / `// 0x` decl comment / build/libcmt_hits.txt
  ??_7 vtable    build/classes.tsv
  defined in our obj (strings, __real@, EH data/funclets, statics, inline fns)
                 = same bytes at the target, relocs inside checked recursively
  else UNKNOWN; names seen at two addresses are MISMATCH, two names at one address ALIAS.
  Exception: a `__real@` / `__xmm@` constant at several addresses is fine: every object file of the
  original has its own copy of 0.5f, and each use was already compared byte for byte. Likewise the EH
  symbols of a function annotated at two addresses (the original has two identical copies of it, each
  with its own tables, e.g. CTaskAllocatorAttack's dtor 0x6c9c70 / 0x6caab0).
Objects: the ones `./match` built (build/match/) when still fresh, else compiled in parallel into
build/relocs/ (RELOCS_FRESH=1: always compile). Exit 1 on any MISMATCH.
"""
import collections, os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match  # noqa: E402

ROOT, REL32, DIR32 = match.ROOT, 20, 6
OBJDIR = os.path.join(ROOT, "build", "relocs")
os.makedirs(OBJDIR, exist_ok=True)


def obj_symbols(data):
    """Raw-index symbol table (relocations index it, aux records included)."""
    symptr, nsym = struct.unpack_from("<II", data, 8)
    strtab, syms, i = symptr + nsym * 18, {}, 0
    while i < nsym:
        off = symptr + i * 18
        raw = data[off:off + 8]
        if raw[:4] == b"\0\0\0\0":
            s = strtab + struct.unpack_from("<I", raw, 4)[0]
            name = data[s:data.index(b"\0", s)].decode()
        else:
            name = raw.rstrip(b"\0").decode(errors="replace")
        value, sec, typ, cls, naux = struct.unpack_from("<IhHBB", data, off + 8)
        syms[i] = dict(name=name, value=value, sec=sec, func=(typ >> 4) == 2, cls=cls)
        i += 1 + naux
    return syms


def sec_flags(data):
    nsec = struct.unpack_from("<H", data, 2)[0]
    return [struct.unpack_from("<I", data, 20 + i * 40 + 36)[0] for i in range(nsec)]


class Exe:
    def __init__(self, path):
        self.data = open(path, "rb").read()
        self.secs = match.pe_sections(self.data)
        self.base = self.secs[0][1] - 0x1000  # shortcut: assumes first section at RVA 0x1000
        self.iat = self._imports()

    def read(self, addr, n):
        for _, va, size, raw in self.secs:
            if va <= addr < va + size:
                return self.data[raw + addr - va:raw + addr - va + n]
        return None

    def u32(self, addr):
        b = self.read(addr, 4)
        return struct.unpack("<I", b)[0] if b and len(b) == 4 else None

    def cstr(self, addr):
        b = self.read(addr, 256) or b""
        return b.split(b"\0")[0].decode(errors="replace")

    def _imports(self):
        d = self.data
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        rva = struct.unpack_from("<I", d, pe + 24 + 104)[0]  # data directory 1
        out, b = {}, self.base
        while rva:
            ilt, _, _, name, iat = struct.unpack("<IIIII", self.read(b + rva, 20))
            if not iat:
                break
            dll, k = self.cstr(b + name).lower(), 0
            while True:
                e = self.u32(b + (ilt or iat) + 4 * k)
                if not e:
                    break
                fn = f"#{e & 0xffff}" if e & 0x80000000 else self.cstr(b + e + 2)
                out[b + iat + 4 * k] = (dll, fn)
                k += 1
            rva += 20
        return out

    def import_at(self, addr):
        """(dll, name) if addr is an IAT slot or a `jmp [slot]` thunk."""
        if addr in self.iat:
            return self.iat[addr]
        b = self.read(addr, 6)
        if b and b[:2] == b"\xff\x25":
            return self.iat.get(struct.unpack("<I", b[2:])[0])
        return None


def undecorate_c(name):
    """'_CreateFileA@28' / '@f@8' / '_memset' -> plain C name; C++ names unchanged."""
    if name.startswith("?"):
        return name
    return re.sub(r"@\d+$", "", name[1:] if name[:1] in "_@" else name)


# MSVC operator codes -> source spelling; both sides key them as `operator_<code>`, plus `_<Class>` when
# they return a class by value (tells `CMatrix operator*` from `CVector operator*`)
OPERATORS = {"X": "*=", "Y": "+=", "Z": "-=", "8": "==", "9": "!=", "4": "=", "D": "*", "H": "+", "G": "-", "K": "/"}
OPERATOR_RE = re.compile(r"(?:\b(\w+)\s+)?\boperator\s*(%s)\s*\(" % "|".join(re.escape(o) for o in OPERATORS.values()))


def name_key(sym):
    """Mangled/decorated symbol -> (scopes outer->inner, name) for matching decl comments."""
    m = re.match(r"\?\?([01])(\w+)@((?:\w+@)*)@", sym)
    if m:
        scopes = tuple(reversed(m.group(3).rstrip("@").split("@"))) if m.group(3) else ()
        return scopes + (m.group(2),), ("~" if m.group(1) == "1" else "") + m.group(2)
    m = re.match(r"\?\?(2|3|_U|_V)((?:\w+@)*)@", sym)  # member operator new / delete (/ [] : `new_arr`, see _scan)
    if m:
        op = {"2": "new", "3": "delete", "_U": "new_arr", "_V": "delete_arr"}[m.group(1)]
        return tuple(reversed(m.group(2).rstrip("@").split("@"))) if m.group(2) else (), op
    m = re.match(r"\?\?([%s])((?:\w+@)*)@" % "".join(OPERATORS), sym)
    if m:
        r = re.match(r"\?\?.(?:\w+@)*@[A-Z]{2,3}\?A[UV](\w+)@@", sym)
        return (tuple(reversed(m.group(2).rstrip("@").split("@"))) if m.group(2) else (),
                "operator_" + m.group(1) + ("_" + r.group(1) if r else ""))
    m = re.match(r"\?(\w+)@((?:\w+@)*)@", sym)
    if m:
        return (tuple(reversed(m.group(2).rstrip("@").split("@"))) if m.group(2) else ()), m.group(1)
    if not sym.startswith("?"):
        return (), undecorate_c(sym)
    return None


DECL = re.compile(r"^(.*?)//\s*0x([0-9a-fA-F]{6,8})\b")

LOCAL_STATIC = re.compile(r"\?(\w+)@\?(?:\d|[A-P]+@)\?\?")  # ?name@?1??Func@Class@@QAEMH@Z@4MA: a function-local static (scope 1-9 a digit, larger ones in letters: ?CL@??)
_FILE_DECLS = {}


def local_static_address(sym, src, lo, hi):
    """Address of a function-local static from its `static T name; // 0x...` comment in `src`, or None when the
    file has no comment for that name or two different ones (several functions can have a static of one name).
    name_key cannot do this: the mangling has no class scope for the variable and only the file can say which
    comment is meant."""
    m = LOCAL_STATIC.match(sym)
    if not m or not src:
        return None
    if src not in _FILE_DECLS:
        out = collections.defaultdict(set)
        _scan(src, out, lo, hi)
        _FILE_DECLS[src] = out
    addrs = _FILE_DECLS[src].get(((), m.group(1)))
    if addrs and len(addrs) == 1:
        return next(iter(addrs))
    fn = re.match(r"\?\w+@\?(?:\d|[A-P]+@)\?\?(\??\w+)@", sym)  # the enclosing function's name is in the mangling
    return _static_in_function(src, fn.group(1), m.group(1)) if fn else None


def _static_in_function(src, func, name):
    """`static T name ...; // 0x...` inside the body of `func` (a definition: `[Class::]func(...) {`), when exactly one."""
    text = open(src, errors="replace").read()
    found = set()
    for d in re.finditer(r"^[^\n;{}]*\b(?:\w+::)?%s\s*\([^;{]*\{" % re.escape(func), text, re.M):
        depth, i = 1, d.end()
        while i < len(text) and depth:
            depth += (text[i] == "{") - (text[i] == "}")
            i += 1
        for line in text[d.end():i].splitlines():
            if re.search(r"\bstatic\b", line) and re.search(r"\b%s\b" % re.escape(name), line):
                a = DECL.match(line)
                if a:
                    found.add(int(a.group(2), 16))
    return next(iter(found)) if len(found) == 1 else None


def decl_addresses(lo, hi):
    """(scopes, name) -> {addr} from `decl; // 0x...` lines in include/ and src/."""
    out = collections.defaultdict(set)
    for top in ("include", "src"):
        for dirpath, _, files in os.walk(os.path.join(ROOT, top)):
            for f in sorted(files):
                if f.endswith((".h", ".hpp", ".cpp", ".c")):
                    _scan(os.path.join(dirpath, f), out, lo, hi)
    return out


def _scan(path, out, lo, hi):
    lines = open(path, errors="replace").read().splitlines()
    stack, depth, pending = [], 0, None  # stack of (class, depth at its '{')
    codes = {v: k for k, v in OPERATORS.items()}
    by_value = lambda r: "_" + r if r and r not in ("const", "inline", "static", "extern", "return") else ""
    lines = [OPERATOR_RE.sub(lambda m: "%s operator_%s%s(" % (m.group(1) or "", codes[m.group(2)], by_value(m.group(1))), l)
             for l in lines]
    for i, line in enumerate(lines):
        code = re.sub(r"//.*", "", line)
        m = re.match(r"\s*(?:template\s*<.*>\s*)?(?:class|struct|union|namespace)\s+(\w+)[^;]*$", code)
        if m:
            pending = m.group(1)
        d = DECL.match(re.sub(r"\b(new|delete)\s*\[\]", r"\1_arr", line))
        # one-line `struct X { R F(...); }; // 0x...` with exactly one method: the address is F's
        one = d and re.match(r"\s*(?:class|struct)\s+(\w+)\s*(?::[^{;]*)?\{(?:\s*public:)?([^{}]*)\}\s*;\s*$", code)
        if one and one.group(2).count("(") == 1 and lo <= int(d.group(2), 16) < hi:
            f = re.search(r"([~\w]+)\s*\(", one.group(2))
            if f:
                out[(tuple(c for c, _ in stack) + (one.group(1),), f.group(1))].add(int(d.group(2), 16))
        elif one:  # several methods: pair them in order with the addresses listed in the comment
            fs = re.findall(r"([~\w]+)\s*\(", one.group(2))
            addrs = [int(a, 16) for a in re.findall(r"0x([0-9a-fA-F]{6,8})", line.split("//", 1)[1])]
            if len(fs) == len(addrs):
                for f, a in zip(fs, addrs):
                    if lo <= a < hi:
                        out[(tuple(c for c, _ in stack) + (one.group(1),), f)].add(a)
        if d and d.group(1).strip() and lo <= int(d.group(2), 16) < hi:
            text, j = d.group(1), i  # join continuation lines of a multi-line declaration
            while text.count("(") < text.count(")") and j > 0:
                j -= 1
                text = re.sub(r"//.*", "", lines[j]) + " " + text
            text = re.sub(r"__declspec\s*\([^)]*\)", "", text)  # else `__declspec(` reads as the function name
            if "(" not in text and re.search(r"[\w\]]\s*,\s*\**\s*\w", re.sub(r"\{[^}]*\}|\[[^\]]*\]", "", text)) \
                    and not re.match(r"\s*(?:class|struct|union|enum)\b", text):
                # several declarators (`extern int a, b, c; // 0x.. 0x.. 0x..`): pair them in order with the
                # comment's addresses; on a count mismatch none (the last name used to get the first address)
                body = re.sub(r"\{[^}]*\}|\[[^\]]*\]|=[^,;]*", "", text).rstrip().rstrip(";")
                names = [re.findall(r"(\w+)\s*$", part)[0] for part in body.split(",") if re.findall(r"(\w+)\s*$", part)]
                addrs = [int(a, 16) for a in re.findall(r"0x([0-9a-fA-F]{6,8})", line.split("//", 1)[1])]
                if len(names) == len(addrs):
                    for n_, a in zip(names, addrs):
                        if lo <= a < hi:
                            out[(tuple(c for c, _ in stack), n_)].add(a)
                m = None
            else:
                # `T g[6] = {T(...)}`, `T g = T(...)`: a variable, not a call. Needs a type before the name: `g = F(x); // 0x...` is a statement
                var = re.match(r"\s*(?:(?:extern|static|const|volatile|unsigned|signed|struct|class)\s+)*[\w:<>]+[\s*&]+([\w:]+)\s*(?:\[[^\]]*\]\s*)*=[^=]", text)
                opened = re.search(r"([\w:]+)\s*(?:\[[^\]]*\]\s*)*=\s*\{\s*$", text)  # `T g[N] = { // 0x...`: the initializer follows
                if opened:
                    m = opened
                elif var and "(" in text and text.index("(") > var.start():
                    m = var
                else:
                    m = re.search(r"([~\w:]+)\s*\(", text) or re.search(r"([\w:]+)\s*(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;", text)
            if m and not re.match(r"\s*(?:class|struct|union|enum)\b", text):
                parts = m.group(1).split("::")
                scopes = tuple(c for c, _ in stack) + tuple(parts[:-1])
                out[(scopes, parts[-1])].add(int(d.group(2), 16))
        for ch in code:
            if ch == "{":
                depth += 1
                if pending:
                    stack.append((pending, depth))
                    pending = None
            elif ch == "}":
                if stack and stack[-1][1] == depth:
                    stack.pop()
                depth -= 1
        if code.rstrip().endswith(";"):
            pending = None


def load_vtables():
    vt = collections.defaultdict(set)
    p = os.path.join(ROOT, "build", "classes.tsv")
    for l in open(p).read().splitlines()[1:] if os.path.exists(p) else []:
        f = l.split("\t")
        vt[f[0]].add(int(f[1], 16))
    return vt


def load_libcmt():
    lib = collections.defaultdict(set)
    # libcpmt_hits.txt: the C++ standard library part (0x852efd-0x85324b), same format (libscan.py on libcpmt.lib)
    for name in ("libcmt_hits.txt", "libcpmt_hits.txt"):
        p = os.path.join(ROOT, "build", name)
        for l in open(p) if os.path.exists(p) else []:
            f = l.split()
            if len(f) >= 4 and f[-1] != "copy":  # "copy": the name may be a twin's (same code, other name)
                lib[f[3]].add(int(f[0], 16))
    return lib


def _newest_header():
    """mtime of the newest file under include/ (any header can change any unit)."""
    newest = 0.0
    for d, _, fs in list(os.walk(os.path.join(ROOT, "include"))) + [(d, 0, [f for f in fs if f.endswith(".h")]) for d, _, fs in os.walk(os.path.join(ROOT, "src"))]:
        for f in fs:
            newest = max(newest, os.path.getmtime(os.path.join(d, f)))
    return newest


class Unit:
    """One compiled unit. Reuses the object `./match` left in build/match/ when it is newer than the source
    and every header (same flags, same compiler: a second compile gives the same object); else compiles into
    build/relocs/. RELOCS_FRESH=1 always compiles."""
    newest_header = None

    def __init__(self, src):
        self.src = src
        if Unit.newest_header is None:
            Unit.newest_header = _newest_header()
        rel = os.path.relpath(src, ROOT).replace(os.sep, "_").lower()
        obj = os.path.join(ROOT, "build", "match", os.path.splitext(rel)[0] + ".obj")
        self.reused = (not os.environ.get("RELOCS_FRESH") and os.path.exists(obj) and os.path.getsize(obj) > 0
                       and os.path.getmtime(obj) > max(os.path.getmtime(src), Unit.newest_header))
        if self.reused:
            self.parsed, self.msgs = match.coff(open(obj, "rb").read()), []
        else:
            obj = os.path.join(OBJDIR, os.path.relpath(src, os.path.join(ROOT, "src")).replace("/", "_"))
            obj = os.path.splitext(obj)[0] + ".obj"
            self.parsed, self.msgs = match.compile_unit(src, match.DEFAULT_FLAGS, obj=obj)
        if self.parsed:
            data = open(obj, "rb").read()
            self.syms, self.flags = obj_symbols(data), sec_flags(data)


class Checker:
    def __init__(self, exe):
        self.exe = exe
        lo, hi = exe.secs[0][1], exe.secs[-1][1] + exe.secs[-1][2]
        self.decl = decl_addresses(lo, hi)
        self.vt, self.lib = load_vtables(), load_libcmt()
        self.known = {}            # mangled -> annotated address
        self.seen = collections.defaultdict(lambda: collections.defaultdict(list))  # name -> addr -> uses
        self.cats = collections.Counter()
        self.twice = set()         # functions annotated at two addresses (identical copies in the original)
        self.unknown_names = set()  # external names nothing could verify

    def known_addr(self, name, src=None):
        """(set of addresses, source) for a symbol name, or (None, None). A name annotated in `src`
        itself wins: file-local (static) functions of the same name exist in several units."""
        if (src, name) in self.known:
            return {self.known[(src, name)]}, "annotation"
        if name in self.known:
            return {self.known[name]}, "annotation"
        k = name_key(name)
        if k and k in self.decl:
            return self.decl[k], "decl comment"
        if name in self.lib:
            return self.lib[name], "libcmt"
        return None, None

    def check(self, unit, secno, off, typ, symidx, field_addr, fn, where, depth=0, visited=None):
        """Check one relocation; yields (status, text). field_addr = the original's 4 bytes."""
        visited = visited if visited is not None else set()
        sec = unit.parsed[0][secno - 1]
        sym = unit.syms[symidx]
        name = sym["name"]
        addend = struct.unpack_from("<i", sec["data"], off)[0]
        field = self.exe.u32(field_addr)
        if typ == REL32:
            orig = (field_addr + 4 + field) & 0xffffffff
        elif typ == DIR32:
            orig = field
        else:
            yield "UNKNOWN", f"{where} reloc type {typ} to {name}"
            return
        target = (orig - addend) & 0xffffffff
        kind = "REL32" if typ == REL32 else "DIR32"
        desc = f"{where} {kind} {name}{addend:+#x}" if addend else f"{where} {kind} {name}"

        def ok(cat, extra=""):
            self.cats[cat] += 1
            return "OK", f"{desc} -> {orig:#x} [{cat}{extra}]"

        def bad(why):
            return "MISMATCH", f"{desc}: {why}"

        if sym["sec"] == fn["sec"]:  # own labels (jump tables) and the function's own section
            want = fn["addr"] + sym["value"] + addend - fn["value"]
            own = self.known.get((unit.src, name), self.known.get(name))
            if own is not None:  # an annotated routine of the same object: its own address (an assembly unit
                want = own + addend  # need not be contiguous: third_party/hasp has C between its routines)
            yield ok("own label") if orig == want else bad(f"ours {want:#x}, original {orig:#x}")
            return
        if name.startswith("__imp_"):
            imp = self.exe.import_at(orig)
            want = undecorate_c(name[6:])
            if imp and imp[1].startswith("#"):
                # Ordinal imports have no PE name. Require the exact annotated IAT slot.
                slots, _ = self.known_addr(name[6:], unit.src)
                if typ == DIR32 and not addend and slots == {orig} and orig in self.exe.iat:
                    yield ok("import", f" {imp[0]}!{imp[1]}")
                    return
            if imp and imp[1] == want:
                yield ok("import", f" {imp[0]}!{imp[1]}")
            else:
                yield bad(f"import {want}, original {orig:#x} is " + (f"{imp[0]}!{imp[1]}" if imp else "not an import"))
            return
        if sym["cls"] != 3 or sym["value"] or not name.startswith("."):  # named symbol, not section+addend
            # static (file-local) symbols of the same name in two units are different things
            self.seen[f"{name} [{os.path.basename(unit.src)}]" if sym["cls"] == 3 and sym["sec"] > 0 and not name.startswith(".") else name][target].append(f"{fn['addr']:#x}{where}")
        addrs, src = self.known_addr(name, unit.src)
        if not addrs and not (name.startswith("__") and "$" in name) and not re.match(r"\?[^@?]+@\?(?:\d|[A-P]+@)\?\?", name):  # (not a function-local static `?x@?1??Func_6a9c80@@...`: the suffix is its function's) placeholder names carry their address: gField_d18b1c, sub_4b3370 (compiler-made EH symbols embed their parent's name)
            m = re.search(r"_([0-9a-f]{6,8})(?:@|$)", name_key(name)[1] if name_key(name) else name)
            if m and self.exe.read(int(m.group(1), 16), 1) is not None:
                addrs, src = {int(m.group(1), 16)}, "name suffix"
        if addrs:
            yield ok(src) if target in addrs else bad(
                f"ours {' / '.join(hex(a) for a in sorted(addrs))} ({src}), original {target:#x}")
            return
        if name.startswith("??_7"):
            cls = name[4:].split("@")[0]
            if cls in self.vt:
                yield ok("vtable") if target in self.vt[cls] else bad(
                    f"vtable of {cls} is {' / '.join(hex(a) for a in sorted(self.vt[cls]))}, original {target:#x}")
                return
        if sym["sec"] > 0:  # defined in our obj: compare its bytes (relocs masked, checked recursively)
            yield from self.local(unit, sym, addend, target, desc, fn, depth, visited)
            return
        imp = self.exe.import_at(target)
        if imp and imp[1] == undecorate_c(name):
            yield ok("import thunk", f" {imp[0]}!{imp[1]}")
            return
        self.unknown_names.add(name)
        yield "UNKNOWN", f"{desc} -> {target:#x}" + (f" (import {imp[0]}!{imp[1]})" if imp else "")

    def local(self, unit, sym, addend, target, desc, fn, depth, visited):
        secno, name = sym["sec"], sym["name"]
        sec = unit.parsed[0][secno - 1]
        start = sym["value"] + (addend if name.startswith(".") and sym["cls"] == 3 else 0)
        orig_start = target + (start - sym["value"])
        if (secno, start, orig_start) in visited:
            return
        visited.add((secno, start, orig_start))
        if unit.flags[secno - 1] & 0x80:  # uninitialized data: nothing to compare
            self.cats["bss (unverified)"] += 1
            yield "UNKNOWN", f"{desc} -> {target:#x} (uninitialized data, address unchecked)"
            return
        later = [s["value"] for s in unit.syms.values() if s["sec"] == secno and s["value"] > start and s["cls"] != 6]
        end = min(later + [len(sec["data"])])
        mine = bytearray(sec["data"][start:end])
        if not sym["func"] and not name.startswith(("??_", "__")):  # data up to the next symbol includes our alignment padding, which differs from the original's: ignore trailing zeros
            while len(mine) > 1 and mine[-1] == 0:
                mine.pop()
        theirs = self.exe.read(orig_start, len(mine))
        rels = [(va, si, t) for va, si, t in sec["rels"] if start <= va < end]
        masked = {k for va, _, _ in rels for k in range(va - start, va - start + 4)}
        same = theirs is not None and len(theirs) == len(mine) and all(
            k in masked or mine[k] == theirs[k] for k in range(len(mine)))
        cat = ("string" if name.startswith("??_C@") else "constant" if name.startswith(("__real@", "__xmm@"))
               else "vtable" if name.startswith("??_7") else "EH" if "$" in name else
               "local code" if sym["func"] else "local data")
        # MSVC can retain trailing, unused EH states after optimization. A matching
        # function with N emitted states cannot enter those extra original states.
        # Accept only no-action tails; still recursively verify every state we emit.
        eh_tail = False
        if not same and name.startswith("__ehfuncinfo$") and len(mine) == 36 and theirs and len(theirs) == 36:
            magic, count = struct.unpack_from("<II", mine)
            orig_magic, orig_count, orig_table = struct.unpack_from("<III", theirs)
            if magic == orig_magic == 0x19930522 and 0 < count < orig_count <= 4096:
                tail = self.exe.read(orig_table + count * 8, (orig_count - count) * 8)
                eh_tail = tail == b"\xff\xff\xff\xff\0\0\0\0" * (orig_count - count) and all(
                    k in masked or 4 <= k < 8 or mine[k] == theirs[k] for k in range(len(mine)))
                same = eh_tail
        if not same:
            if sym["func"] and "$" not in name:  # an inline/static function we may simply not match yet
                yield "UNKNOWN", f"{desc} -> {target:#x} (local function, bytes differ)"
            else:
                yield "MISMATCH", (f"{desc}: {cat}, bytes at original {orig_start:#x} differ: "
                                   f"ours {bytes(mine[:16]).hex()}, original {(theirs or b'')[:16].hex()}")
            return
        if eh_tail:
            cat = "EH (unused no-action tail)"
        self.cats[cat] += 1
        yield "OK", f"{desc} -> {target:#x} [{cat}, {len(mine)}b]"
        if depth < 6:
            for va, si, t in rels:
                yield from self.check(unit, secno, va, t, si, orig_start + va - start, fn,
                                      f"{desc.split()[0]}>{name}+{va - start:#x}", depth + 1, visited)


def main():
    argv = sys.argv[1:]
    only_file = None
    if "--file" in argv:
        i = argv.index("--file")
        only_file = os.path.abspath(argv[i + 1])
        del argv[i:i + 2]
    args = [a for a in argv if a != "-v"]
    verbose = "-v" in sys.argv
    exe = Exe(match.EXE)
    found = sorted(match.annotations())
    if only_file:
        found = [x for x in found if os.path.abspath(x[1]) == only_file]
        if not found:
            sys.exit(f"{only_file}: no annotated functions")
    elif args:  # one function: compile only its unit
        a = int(args[0], 16)
        found = [x for x in found if x[1] in {y[1] for y in found if y[0] == a}]
        if not found:
            sys.exit(f"{a:#x}: no annotated function")
    # every unit, in parallel (a compile is mostly Wine process start; MATCH_JOBS=1 = serial)
    srcs = sorted({x[1] for x in found})
    jobs = int(os.environ.get("MATCH_JOBS", os.cpu_count() or 1))
    if jobs > 1:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(jobs) as pool:
            units = dict(zip(srcs, pool.map(Unit, srcs)))
    else:
        units = {s: Unit(s) for s in srcs}
    print(f"{sum(u.reused for u in units.values())} of {len(units)} objects reused from build/match", file=sys.stderr)
    ck = Checker(exe)
    picked = []  # (addr, unit, fn) of matching functions
    for addr, src, target, prefix in found:
        u = units[src]
        if not u.parsed:
            continue
        got = match.extract(addr, u.parsed, target, prefix, exe.data)
        if isinstance(got, str):
            continue
        mine, theirs, _, fnsym = got
        if ck.known.get(fnsym["name"], addr) != addr:
            ck.twice.add(fnsym["name"])
        ck.known[fnsym["name"]] = addr
        ck.known[(src, fnsym["name"])] = addr
        nxt = exe.read(addr + len(mine), 1)
        if mine == theirs and (nxt in (b"\xcc", b"") or addr + len(mine) in match._starts() or addr + len(mine) in match.section_ends(exe.data)):
            fn = next(dict(s, idx=i) for i, s in u.syms.items() if s["name"] == fnsym["name"] and s["sec"] == fnsym["sec"])
            picked.append((addr, u, dict(fn, addr=addr, end=fnsym["value"] + len(mine))))
    if args:
        a = int(args[0], 16)
        picked = [p for p in picked if p[0] == a]
        if not picked:
            sys.exit(f"{a:#x}: no matching annotated function")

    totals = collections.Counter()
    for addr, u, fn in picked:
        sec = u.parsed[0][fn["sec"] - 1]
        res = []
        for va, si, t in sorted(sec["rels"]):
            if fn["value"] <= va < fn["end"]:
                res += ck.check(u, fn["sec"], va, t, si, addr + va - fn["value"], fn, f"+{va - fn['value']:#x}")
        c = collections.Counter(s for s, _ in res)
        totals.update(c)
        status = "MISMATCH" if c["MISMATCH"] else "UNKNOWN" if c["UNKNOWN"] else "OK"
        print(f"{addr:#x}  {status:8}  {fn['name']}  ({os.path.relpath(u.src, ROOT)})  "
              f"ok {c['OK']}, mismatch {c['MISMATCH']}, unknown {c['UNKNOWN']}")
        for s, text in res:
            if s != "OK" or verbose:
                print(f"    {s:8} {text}")

    # consistency of names without a known address
    print("\nconsistency:")
    conflicts = 0
    by_addr = collections.defaultdict(set)
    for name, addrs in sorted(ck.seen.items()):
        for a in addrs:
            by_addr[a].add(name)
        eh_of = re.match(r"__\w+\$(.+?)(?:\$\d+)?(?: \[.*\])?$", name)  # EH symbol of function X: `__ehhandler$X`
        if len(addrs) > 1 and not name.startswith(("__real@", "__xmm@")) \
                and not (eh_of and eh_of.group(1) in ck.twice):  # constants: each copy was byte-checked
            conflicts += 1
            print(f"    MISMATCH {name} used at several original addresses: "
                  + ", ".join(f"{a:#x} ({', '.join(w[:3])}{', ...' if len(w) > 3 else ''})" for a, w in sorted(addrs.items())))
            if os.environ.get("RELOCS_SITES"):  # every use site: <function address>+<offset>
                for a, w in sorted(addrs.items()):
                    print(f"        {a:#x}: " + " ".join(w))
    for a, names in sorted(by_addr.items()):
        if len(names) > 1:
            print(f"    ALIAS    {a:#x} has several names (ok if the linker folded identical code/data): "
                  + ", ".join(sorted(names)))
    totals["MISMATCH"] += conflicts

    print("\nsuggested addresses (externs without one):")
    for name, addrs in sorted(ck.seen.items()):
        if len(addrs) == 1 and name in ck.unknown_names:
            k = name_key(name)
            label = "::".join(k[0] + (k[1],)) if k else name
            print(f"    {next(iter(addrs)):#010x}  {label}  ({name})")

    print(f"\n{len(picked)} matched functions: {totals['OK']} relocations verified, "
          f"{totals['MISMATCH']} mismatch, {totals['UNKNOWN']} unknown")
    print("verified by: " + ", ".join(f"{k} {v}" for k, v in ck.cats.most_common()))
    sys.exit(1 if totals["MISMATCH"] else 0)


if __name__ == "__main__":
    main()
