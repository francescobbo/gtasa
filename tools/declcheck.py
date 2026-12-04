#!/usr/bin/env python3
"""Check that every name our code uses for an original address has the same signature.

Usage: declcheck.py [-v]     (-v also lists harmless differences)

The same function is often declared in several files under different names (bring-up
aliases like `GetLevelFromPosition_40f` for 0x585c80); build.py links them to one address,
so neither compiler nor linker compares the signatures. This takes the mangled names from
the exe build's objects (build/exe/obj, compiled if stale, as build.py does), maps each to
its original address exactly as build.py does (annotation, `// 0x` decl comment, vtable,
relocation analysis, name suffix), demangles them with undname.exe and compares every
external name at an address with our definition there (or, without one, with each other).

Classes (DANGEROUS = exit 1; only reported against a definition):
  return     the caller reads more of the return value than the callee sets (char vs int),
             other signedness, int vs float, value vs void
  params     callee reads arguments the caller didn't pass, a narrower/other-kind argument,
             a different stack size where the callee pops
  callconv   different register/stack/pop convention (member vs free function, cdecl vs stdcall)
  data       the same address declared as scalars (or arrays of scalars) of different size/kind
  harmless   only name or pointer/class-type spelling differs, the caller ignores or narrows the result
  undefined  no definition at the address and the declarations differ among themselves (reported, not fatal)
Special case: a `__fastcall` declaration of a thiscall callee whose 2nd argument (edx) is a dummy: the idiom
for calling a member by address with no class; edx is dropped and the rest must line up.
"""
import collections, os, re, subprocess, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "exe"))
import build, match, relocs  # noqa: E402

ROOT = match.ROOT
CC = ("__cdecl", "__thiscall", "__stdcall", "__fastcall")
SCALAR = {"bool": ("int", 1, False), "char": ("int", 1, True), "signed char": ("int", 1, True),
          "unsigned char": ("int", 1, False), "short": ("int", 2, True), "unsigned short": ("int", 2, False),
          "wchar_t": ("int", 2, False), "int": ("int", 4, True), "unsigned int": ("int", 4, False),
          "long": ("int", 4, True), "unsigned long": ("int", 4, False), "__int64": ("int", 8, True),
          "unsigned __int64": ("int", 8, False), "float": ("float", 4, True), "double": ("float", 8, True),
          "long double": ("float", 8, True), "void": ("void", 0, False)}


def undname(names):
    """mangled -> undecorated, one undname.exe run for all names."""
    tmp = os.path.join(ROOT, "build", "declcheck_names.txt")
    open(tmp, "w").write("\n".join(names) + "\n")
    env = dict(os.environ, WINEPREFIX=os.path.join(ROOT, "prefix"), WINEDEBUG="-all")
    out = subprocess.run(["wine", os.path.join(ROOT, "msvc", "bin", "undname.exe"), build.win(tmp)],
                         env=env, capture_output=True, text=True).stdout.splitlines()
    out = [l.rstrip("\r") for l in out]
    assert len(out) == len(names), f"undname: {len(out)} lines for {len(names)} names"
    return dict(zip(names, out))


def split_top(s):
    """'a, b<c, d>, e (*)(f, g)' -> top-level comma-separated parts."""
    parts, depth, cur = [], 0, ""
    for ch in s:
        depth += ch in "<(" and 1 or ch in ">)" and -1 or 0
        if ch == "," and depth == 0:
            parts.append(cur.strip())
            cur = ""
        else:
            cur += ch
    return parts + [cur.strip()] if cur.strip() else parts


# sizes of structs passed or returned by value (MSVC: a struct of 1/2/4/8 bytes comes back in eax/edx:eax, any
# other through a hidden result pointer). Defaults, plus every `X_size_check[sizeof(X) == n` in include/ and src/.
STRUCT_SIZES = {"CVector": 12, "CVector2D": 8, "CRGBA": 4, "CSphere": 16, "CSimpleTransform": 16, "CMatrix": 0x48,
                "CRect": 16}
_sizes_loaded = []


def struct_size(name):
    """byte size of a struct type name, or None; per-file copies (CVector_54b, CRGBA_72f340) take the base's."""
    if not _sizes_loaded:
        _sizes_loaded.append(1)
        pat = re.compile(r"_size_check\[sizeof\((\w+)\)\s*==\s*(0x[0-9a-fA-F]+|\d+)")
        for top in ("include", "src"):
            for dp, _, fs in os.walk(os.path.join(ROOT, top)):
                for f in fs:
                    if f.endswith((".h", ".hpp", ".cpp", ".c")):
                        for m in pat.finditer(open(os.path.join(dp, f), errors="replace").read()):
                            STRUCT_SIZES.setdefault(m.group(1), int(m.group(2), 0))
    for n in (name, re.sub(r"_[0-9a-fA-F]+$", "", name)):
        if n in STRUCT_SIZES:
            return STRUCT_SIZES[n]
    return None


def hidden_return(t):
    """a by-value struct return passed back through a hidden result pointer (true for unknown sizes too)."""
    a = tinfo(t)
    return a[0] == "struct" and a[1] not in (1, 2, 4, 8)


def tinfo(t):
    """type text -> (kind, size, signed, name): kind int/float/void/ptr/struct (size None: unknown)."""
    t = re.sub(r"\b(const|volatile|__ptr64)\b", "", t).strip()
    t = re.sub(r"\s+", " ", t)
    if t.endswith(("*", "&")) or "(" in t:
        return ("ptr", 4, False, t)
    if t.startswith("enum "):
        return ("int", 4, True, t)
    if t in SCALAR:
        return SCALAR[t] + (t,)
    name = re.sub(r"^(class|struct|union) ", "", t)
    return ("struct", struct_size(name), False, name)


def pointee(t):
    """'float *' -> tinfo('float') (arrays mangle as pointers), else None."""
    t = re.sub(r"\b(const|volatile)\b", "", t).strip()
    return tinfo(t[:-1]) if t.endswith("*") and t.count("*") == 1 and "(" not in t else None


def parse(text):
    """undname text -> dict(func, cc, member_this, ret, params, cv) or data dict(type)."""
    m = re.search(r"\b(%s)\b" % "|".join(CC), text)
    if not m or text[m.start() - 1] == "(":  # data: '[public: static ]type name', 'void (__cdecl* name)(void)'
        t = re.sub(r"^(public|private|protected): (static )?", "", text)
        t = "void (*)()" if m else t.rsplit(" ", 1)[0] if " " in t else t
        return dict(func=False, type=t)
    head, tail = text[:m.start()], text[m.end():]
    member = re.match(r"\s*(public|private|protected):", head) is not None
    static = re.search(r"\bstatic\b", head) is not None
    ret = re.sub(r"^\s*(public|private|protected):\s*", "", head)
    ret = re.sub(r"\b(static|virtual)\b", "", ret).strip()
    if not ret:  # ctor (returns this in eax) or dtor
        ret = "void" if "::~" in tail else "void *"
    # params: the last top-level (...) group in the tail
    depth, end = 0, len(tail.rstrip()) - 1
    while end >= 0 and tail[end] != ")":
        end -= 1
    i = end
    while i >= 0:
        depth += tail[i] == ")" and 1 or tail[i] == "(" and -1 or 0
        if depth == 0:
            break
        i -= 1
    params = split_top(tail[i + 1:end])
    if params in (["void"], []):
        params = []
    return dict(func=True, cc=m.group(1), this=member and not static,
                ret=ret, params=params, varargs="..." in params, name=tail[:i].strip(), cv=tail[end + 1:].strip())


def abi(f):
    """([(location, tinfo)] per argument slot, bytes the callee pops) of a parsed function. A by-value struct of
    known size takes one 'blob' slot per dword (so CVector == three floats); a struct returned through a hidden
    pointer gets that pointer as the first stack argument (after this)."""
    args = [("ptr", 4, False, "this")] if f["this"] else []
    if hidden_return(f["ret"]):
        args.append(("ptr", 4, False, tinfo(f["ret"])[3] + " * (hidden result)"))
    for p in f["params"]:
        if p == "...":
            continue
        a = tinfo(p)
        if a[0] == "struct" and a[1]:
            args += [("blob", 4, False, f"{a[3]}[{k}]") for k in range((a[1] + 3) // 4)]
        else:
            args.append(a)
    regs, stack, out = 0, 0, []
    for k, a in enumerate(args):
        if f["cc"] == "__thiscall" and k == 0 and f["this"]:
            out.append(("ecx", a))
        elif f["cc"] == "__fastcall" and regs < 2 and a[0] in ("int", "ptr") and a[1] and a[1] <= 4:
            out.append((("ecx", "edx")[regs], a))
            regs += 1
        else:
            out.append((f"[esp+{stack + 4:#x}]", a))
            stack += 4 if a[1] is None else (a[1] + 3) & ~3
    return out, stack if f["cc"] != "__cdecl" and not f["varargs"] else 0


def compare_ret(d, x):
    """problems with the caller reading x's return type from a callee returning d's."""
    a, b = tinfo(d), tinfo(x)
    if b[0] == "void" or a[3] == b[3]:
        return None, None
    if hidden_return(d) or hidden_return(x):  # eax holds the result pointer either way
        a, b = [("ptr", 4, False, t[3]) if hidden_return(t[3]) else t for t in (a, b)]
        if a[0] == b[0] == "ptr":
            return "harmless", f"return {d} vs {x} (result pointer)"
    if a[0] == "void":
        return "return", f"definition returns nothing, caller reads {x}"
    if a[0] == "struct" or b[0] == "struct":
        return ("return", f"{d} vs {x}") if a[0] != b[0] else ("harmless", f"return {d} vs {x}")
    if (a[0] == "float") != (b[0] == "float"):
        return "return", f"{d} vs {x} (st0 vs eax)"
    if b[1] > a[1]:
        return "return", f"callee sets {a[1]} byte(s) ({d}), caller reads {b[1]} ({x})"
    if b[1] == a[1] and a[2] != b[2] and a[0] == b[0] == "int" and a[1] < 4 and "bool" not in (d, x):
        return "return", f"signedness {d} vs {x}"
    return "harmless", f"return {d} vs {x}"


def compare(d, x):
    """[(class, text)] differences of declaration x against definition (or reference) d."""
    out = []
    (ad, pd), (ax, px) = abi(d), abi(x)
    if x["cc"] == "__fastcall" and d["cc"] == "__thiscall" and d["this"] and len(ax) > 1 and ax[1][0] == "edx":
        ax = ax[:1] + ax[2:]  # `__fastcall F(void *this, int /*edx, unused*/, ...)`: the thiscall-by-address idiom
    if pd != px:
        out.append(("callconv", f"callee pops {pd} bytes, caller expects {px} ({d['cc']} vs {x['cc']})"))
    for k, ((ld, a), (lx, b)) in enumerate(zip(ad, ax)):
        if ld != lx:
            out.append(("callconv", f"argument {k + 1} ({a[3]}): callee reads {ld}, caller puts it in {lx}"))
    if not out and (d["cc"] != x["cc"] or d["this"] != x["this"]):
        out.append(("harmless", f"{d['cc']} vs {x['cc']}, compatible"))
    c = compare_ret(d["ret"], x["ret"])
    if c[0]:
        out.append(c)
    if len(ax) < len(ad) and not d["varargs"]:
        out.append(("params", f"callee takes {len(ad)} argument(s), caller passes {len(ax)}"))
    elif len(ax) > len(ad) and not d["varargs"]:
        out.append(("harmless", f"caller passes {len(ax)} argument(s), callee takes {len(ad)}"))
    for k, ((_, a), (_, b)) in enumerate(zip(ad, ax)):
        if a[3] == b[3]:
            continue
        if "blob" in (a[0], b[0]) and a[1] == b[1] == 4 or a[0] == b[0] == "ptr":
            out.append(("harmless", f"argument {k + 1}: callee {a[3]}, caller {b[3]}"))
            continue
        if (a[0] == "float") != (b[0] == "float") or (a[0] == "struct") != (b[0] == "struct") or \
                a[1] and b[1] and b[1] < a[1]:
            out.append(("params", f"argument {k + 1}: callee {a[3]}, caller {b[3]}"))
        else:
            out.append(("harmless", f"argument {k + 1}: callee {a[3]}, caller {b[3]}"))
    if not out and d["name"] != x["name"]:
        out.append(("harmless", "name only"))
    return out


def compare_data(d, x):
    a, b = tinfo(d), tinfo(x)
    pa, pb = pointee(d), pointee(x)
    if a[3] == b[3]:
        return []
    if a[0] in ("int", "float") and b[0] in ("int", "float") and (a[0], a[1]) != (b[0], b[1]):
        return [("data", f"{d} vs {x}")]
    if pa and pb and pa[0] in ("int", "float") and pb[0] in ("int", "float") and (pa[0], pa[1]) != (pb[0], pb[1]) \
            and 1 not in (pa[1], pb[1]):  # a char array is a byte view of the address
        return [("data", f"{d} vs {x} (element size/kind)")]
    return [("harmless", f"type {d} vs {x}")]


def locations():
    """address -> [(file, line, text)] for every `// 0x<addr>` line (annotations and decl comments)."""
    out = collections.defaultdict(list)
    files = [os.path.join(dp, f) for top in ("src", "include") for dp, _, fs in os.walk(os.path.join(ROOT, top)) for f in fs]
    files += build.pending_sources() + build.glob.glob(os.path.join(build.PENDING, "**", "*.h"), recursive=True)
    for p in sorted(files):
        if not p.endswith((".h", ".hpp", ".c", ".cpp")):
            continue
        lines = open(p, errors="replace").read().splitlines()
        for i, l in enumerate(lines):
            for m in re.finditer(r"//\s*0x([0-9a-fA-F]{6,8})\b", l):
                annot = not l[:m.start()].strip()  # `// 0x...` alone: the definition follows
                text = next((x.strip() for x in lines[i + 1:i + 3] if x.strip()), "") if annot else l[:m.start()]
                out[int(m.group(1), 16)].append((os.path.relpath(p, ROOT), i + 1, text, annot))
    return out


def where(name, addr, locs, srcs, skip=None, definition=False):
    """file:line of name's declaration (definition: its annotation): its `// 0x` line, one in a using
    source first, else its first mention."""
    k = relocs.name_key(name)
    plain = k[1] if k else name
    hits = [(annot != definition, os.path.join(ROOT, f) not in srcs, f"{f}:{n}") for f, n, text, annot in locs.get(addr, [])
            if re.search(r"\b%s\b" % re.escape(plain.lstrip("~")), text) and f"{f}:{n}" != skip]
    if hits:
        return min(hits)[2]
    for s in sorted(srcs):  # no comment: first mention in a using source
        for i, l in enumerate(open(s, errors="replace")):
            if re.search(r"\b%s\b" % re.escape(plain.lstrip("~")), l):
                return f"{os.path.relpath(s, ROOT)}:{i + 1}"
    return "?"


def matched_ranges(objs, info, orig):
    """{(obj, section, start, end)}, {address} of annotated functions that match byte-for-byte."""
    out, addrs, obj_of, parsed = set(), set(), dict(objs), {}
    for addr, src, target, prefix in build.annotations():
        obj = obj_of.get(src)
        if obj:
            if obj not in parsed:  # once per object, not once per function
                parsed[obj] = match.coff(info[obj][0])
            got = match.extract(addr, parsed[obj], target, prefix, orig.data)
            if not isinstance(got, str) and got[0] == got[1]:
                out.add((obj, got[3]["sec"], got[3]["value"], got[3]["value"] + len(got[0])))
                addrs.add(addr)
    return out, addrs


def line_at(loc):
    f, _, n = loc.rpartition(":")
    try:
        return open(os.path.join(ROOT, f), errors="replace").read().splitlines()[int(n) - 1]
    except (OSError, ValueError, IndexError):
        return ""


def selftest():
    f = lambda t: parse(t)  # noqa: E731
    char_def, int_decl = f("char __cdecl f(float *)"), f("int __cdecl g(float *)")
    assert compare(char_def, int_decl)[0][0] == "return"        # the 0x585c80 crash
    assert compare(int_decl, char_def) == [("harmless", "return int vs char")]
    member, free = f("public: void __thiscall C::f(int)"), f("void __cdecl f(int)")
    assert {c for c, _ in compare(member, free)} >= {"callconv", "params"}
    assert compare(f("void __cdecl f(void)"), f("public: void __thiscall C::f(void)"))[0][0] == "harmless"
    assert compare(f("void __cdecl f(short)"), f("void __cdecl f(char)"))[0][0] == "params"
    assert compare(f("public: __thiscall C::C(void)"), f("public: void * __thiscall D::f(void)")) == [("harmless", "name only")]
    assert compare_data("short", "unsigned int")[0][0] == "data" and compare_data("int *", "char *")[0][0] == "harmless"
    assert not f("void (__cdecl* g)(void)")["func"]
    # by-value structs: CVector is 12 bytes on the stack (three floats), and a by-value struct return through the
    # hidden result pointer equals an explicit leading out pointer (0x553ca0)
    byval = f("public: struct CVector __thiscall C::f(struct CVector)")
    outptr = f("public: struct CVector * __thiscall C::f(struct CVector *,struct CVector)")
    assert abi(byval)[1] == abi(outptr)[1] == 16
    assert all(c == "harmless" for c, _ in compare(outptr, byval)) and all(c == "harmless" for c, _ in compare(byval, outptr))
    floats = f("public: void __thiscall C::g(float,float,float)")
    assert all(c == "harmless" for c, _ in compare(floats, f("public: void __thiscall C::g(struct CVector_54b)")))
    assert "params" in {c for c, _ in compare(floats, f("public: void __thiscall C::g(struct CVector2D)"))}
    small = f("struct CRGBA __cdecl h(void)")  # 4 bytes: in eax, no hidden pointer
    assert abi(small)[0] == [] and compare(small, f("int __cdecl h(void)"))[0][0] != "callconv"


def main():
    selftest()
    verbose = "-v" in sys.argv
    objs, failed = build.compile_units(False)
    if failed:
        sys.exit("compile failed: " + ", ".join(os.path.relpath(s, ROOT) for s, _ in failed))
    orig = build.Orig()
    info = {obj: build.obj_info(obj) for _, obj in objs}
    src_of = {obj: src for src, obj in objs}
    ours, ours_by_name = build.our_functions(objs, info)
    address_of = build.resolver(objs, info, orig)

    defined, used, called = {}, collections.defaultdict(set), set()  # name -> obj(s); names called
    sites = collections.defaultdict(list)  # name -> [(obj, section, offset)] of its relocations
    ok, ok_addrs = matched_ranges(objs, info, orig)
    by_sec = collections.defaultdict(list)
    for o, sec, lo, hi in ok:
        by_sec[o, sec].append((lo, hi))

    def users(name):
        """how many of the name's relocation sites lie inside byte-identical functions."""
        m = sum(any(lo <= va < hi for lo, hi in by_sec[o, sec]) for o, sec, va in sites[name])
        return f"uses: {m} in matching functions, {len(sites[name]) - m} elsewhere"
    for obj, (data, secs, syms) in info.items():
        for s in syms.values():
            if s["cls"] == 2 and s["sec"] > 0:
                defined.setdefault(s["name"], obj)
        for sec in secs:
            for va, si, typ in sec["rels"]:
                s = syms[si]
                if s["cls"] == 2 and s["sec"] == 0:
                    used[s["name"]].add(obj)
                    if typ == build.REL32:
                        called.add(s["name"])
                    sites[s["name"]].append((obj, secs.index(sec) + 1, va))
    by_addr = collections.defaultdict(dict)  # addr -> name -> (role, objs)
    for a, name in ours.items():
        by_addr[a][name] = ("def", {defined.get(name)} - {None})
    for name, obj in defined.items():  # our data with an address
        if name in ours_by_name or not re.match(r"\?[^@]+@.*@@[23]", name):  # C++ data only
            continue
        a, _ = address_of(name)
        if a is not None:
            by_addr[a].setdefault(name, ("def", {obj}))
    for name, objs_ in used.items():
        if name in defined or name.startswith("__imp_"):
            continue
        a, _ = address_of(name)
        if a is not None:
            by_addr[a].setdefault(name, ("decl", objs_))
    by_addr = {a: v for a, v in by_addr.items() if len(v) > 1}

    names = sorted({n for v in by_addr.values() for n in v if n.startswith("?")})
    text = undname(names) if names else {}
    locs = locations()
    counts, bad = collections.Counter(), 0
    for a in sorted(by_addr):
        ent = by_addr[a]
        typed = {n: parse(text[n]) for n in ent if n in text}
        untyped = sorted(set(ent) - set(typed))
        defs = [n for n in typed if ent[n][0] == "def"]
        ref = defs[0] if defs else (sorted(typed)[0] if typed else None)
        if ref is None:
            continue
        rows = []
        srcs = lambda n: {src_of[o] for o in ent[n][1] if o in src_of}  # noqa: E731
        for n in sorted(typed):
            if n == ref:
                continue
            d, x = typed[ref], typed[n]
            if d["func"] != x["func"]:
                found = [("callconv" if d["func"] else "data", "function vs data")]
            else:
                found = compare(d, x) if d["func"] else compare_data(d["type"], x["type"])
            if any("declcheck-ok" in line_at(where(m, a, locs, srcs(m), definition=ent[m][0] == "def")) for m in (ref, n)):
                found = [("harmless", t + " (declcheck-ok)") for c, t in found]
            elif d["func"] and x["func"] and n not in called:  # only its address is taken (callbacks): no call through this signature
                found = [("harmless", t + (" (address only)" if c != "harmless" else "")) for c, t in found]
            elif not defs and d["func"]:
                found = [("undefined" if c != "harmless" else c, t) for c, t in found]
            for c, t in found:
                counts[c] += 1
            if found and (verbose or any(c != "harmless" for c, _ in found)):
                rows.append((n, found))
        if rows:
            role = "definition" if defs else "reference (no definition)"
            at = where(ref, a, locs, srcs(ref), definition=bool(defs))
            st = (" (matches)" if a in ok_addrs else " (does not match)") if defs else f" ({users(ref)})"
            print(f"{a:#x}  {role}: {text[ref]}  [{at}]{st}")
            for n, found in rows:
                print(f"    {text[n]}  [{where(n, a, locs, srcs(n), skip=at)}] ({users(n)})")
                for c, t in found:
                    if c != "harmless" or verbose:
                        print(f"        {c.upper() if c not in ('harmless', 'undefined') else c}: {t}")
        if untyped and verbose:
            print(f"{a:#x}  untyped (C) names: {', '.join(untyped)}")
        bad += sum(1 for _, found in rows for c, _ in found if c in ("return", "params", "callconv", "data"))
    print(f"\n{len(by_addr)} addresses with several names; differences: "
          + ", ".join(f"{k} {v}" for k, v in sorted(counts.items())))
    print(f"{bad} dangerous")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
