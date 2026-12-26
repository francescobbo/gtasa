#!/usr/bin/env python3
"""Give the declarations in source files a home in a header (lint rule no-decl-in-source).

usage: python3 -I tools/declhome.py [--apply] [--jobs N] FILE|DIR...
       python3 -I tools/declhome.py --move [--create] [--apply] [--skip LIST] [--drop LIST] [--fwd JSON] FILE|DIR...

Mode 1 (default): a function prototype or `extern` variable at file scope of a .cpp that a header the
unit includes already declares (the same entity: libclang's USR, so an overload or another class's member never
counts) is deleted. Report by default; --apply edits the files.

Skipped, with the reason in the report:
- the local declaration says more than the header's: an attribute (`__declspec(noinline)`, `__forceinline`), default
  arguments, or a calling convention the header's lacks: deleting it would change the code or the calls;
- it shares a line with other code, or spans lines with something else;
- it carries the only `// 0x<addr>` comment of that name (relocs.py and tools/exe/build.py read the address from a
  declaration comment): the header's declaration has none;
- the header declares it only after the local one (no use between them may lose it).

Mode 2 (--move): the declarations mode 1 leaves (no included header declares them) get a home:
- a header the unit does not include declares the same entity with the same type: the unit includes that header
  (the defining unit's own header first, then one with an address comment);
- no header declares it, and the defining unit (src/.../X.cpp) has its header X.h next to it: the declaration (with
  its comment; one per entity, the copy with an address comment first) goes at the end of X.h, every unit that
  declared it includes X.h.
  The defining unit's header is X.h next to it, else the one header of that name anywhere (include/X.h, or
  src/<other>/X.h); with --create (mode 3) a missing one is made next to X.cpp (`#pragma once` and the block), and
  X.cpp includes it, unless the name is a toolchain header's (case ignored: Wine's file names ignore case).
Skipped: a type other than the definition's (a view: the declaration was matched against it), extern "C" or
namespace declarations, header basenames that are not unique, names or units in --drop LIST, and files in --skip LIST (one path per line: files
another session has open; a header there gets nothing). --fwd JSON ({header: ["struct RwFrame", '#include "RwTypes.h"', ...]}) puts forward declarations above
a header's new block, and includes below the header's own; the key must be the definition's (build/declhome/types.json): MSVC mangles class and struct
apart. Every unit is indexed first (all of src/, a few minutes).
Check every changed file with ./match --file and tools/relocs.py --file before and after; clang may accept a
header addition MSVC rejects.
"""
import collections
import glob
import json
import multiprocessing
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
for sp in sorted(glob.glob("/opt/homebrew/opt/llvm/lib/python3*/site-packages"), reverse=True):
    sys.path.insert(0, sp)
    break
import clang.cindex as ci  # noqa: E402

ci.Config.set_library_file("/opt/homebrew/opt/llvm/lib/libclang.dylib")
DB = os.path.join(ROOT, "build/clang/compile_commands.json")
K = ci.CursorKind
ADDR = re.compile(r"//.*\b0x[0-9a-fA-F]{6,8}\b")
SAYS_MORE = re.compile(r"__declspec|__forceinline|__inline\b|\binline\b|=")
CONV = re.compile(r"__(?:cdecl|stdcall|fastcall|thiscall)\b")


def args_for(path):
    db = {os.path.relpath(e["file"], ROOT) if os.path.isabs(e["file"]) else e["file"]: e for e in json.load(open(DB))}
    e = db.get(path)
    if not e:
        return None
    a = list(e["arguments"])
    if "-c" in a:
        i = a.index("-c")
        del a[i:i + 2]
    return a[1:]  # without the compiler


def top_decls(cur):
    """file-scope declarations, inside namespaces and extern "C" too"""
    for c in cur.get_children():
        if c.kind in (K.NAMESPACE, K.LINKAGE_SPEC, K.UNEXPOSED_DECL):
            yield from top_decls(c)
        else:
            yield c


def line_text(lines, c):
    return "\n".join(lines[c.extent.start.line - 1:c.extent.end.line])


def analyse(path):
    args = args_for(path)
    if args is None:
        return path, [], [("-", "no compile command")]
    idx = ci.Index.create()
    try:
        tu = idx.parse(os.path.join(ROOT, path), args=args)
    except ci.TranslationUnitLoadError as e:
        return path, [], [("-", "parse failed: %s" % e)]
    if any(d.severity >= ci.Diagnostic.Error for d in tu.diagnostics):
        return path, [], [("-", "does not parse")]
    main = os.path.realpath(os.path.join(ROOT, path))
    lines = open(main, encoding="latin-1").read().split("\n")
    by_usr = collections.defaultdict(list)
    local = []
    for c in top_decls(tu.cursor):
        if c.kind not in (K.FUNCTION_DECL, K.VAR_DECL) or not c.location.file:
            continue
        usr = c.get_usr()
        if not usr:
            continue
        f = os.path.realpath(c.location.file.name)
        by_usr[usr].append((f, c.location.line, c))
        if f != main or c.is_definition():
            continue
        if c.kind == K.VAR_DECL and c.storage_class != ci.StorageClass.EXTERN:
            continue
        if c.kind == K.FUNCTION_DECL and c.storage_class == ci.StorageClass.STATIC:
            continue
        local.append(c)
    occupied = collections.Counter()
    for c in top_decls(tu.cursor):
        if c.location.file and os.path.realpath(c.location.file.name) == main:
            for ln in range(c.extent.start.line, c.extent.end.line + 1):
                occupied[ln] += 1
    dels, skips = [], []
    for c in local:
        a, b = c.extent.start.line, c.extent.end.line
        homes = [(f, ln, h) for f, ln, h in by_usr[c.get_usr()] if f != main and f.endswith((".h", ".hpp", ".inc"))]
        if not homes:
            continue
        name = c.spelling
        text = line_text(lines, c)
        code = re.sub(r"//.*", "", text)
        if any(occupied[ln] > 1 for ln in range(a, b + 1)):
            skips.append((a, "%s: shares a line with other code" % name))
            continue
        decl_part = code[code.find(name):] if name in code else code
        head = code[:code.find(name)] if name in code else ""
        if SAYS_MORE.search(head) or "=" in decl_part:
            skips.append((a, "%s: says more than the header (attribute, inline or default argument)" % name))
            continue
        hdr_lines = {}
        conv_ok, addr_ok = False, False
        for f, ln, h in homes:
            if f not in hdr_lines:
                hdr_lines[f] = open(f, encoding="latin-1").read().split("\n")
            ht = "\n".join(hdr_lines[f][h.extent.start.line - 1:h.extent.end.line])
            lc, hc = CONV.findall(code), CONV.findall(re.sub(r"//.*", "", ht))
            conv_ok = conv_ok or lc == hc or not lc
            addr_ok = addr_ok or bool(ADDR.search(ht))
        if not conv_ok:
            skips.append((a, "%s: calling convention differs from the header's" % name))
            continue
        if ADDR.search(text) and not addr_ok:
            skips.append((a, "%s: holds the address comment the header lacks" % name))
            continue
        if not re.match(r"^\s*$", lines[a - 1][:c.extent.start.column - 1]) or \
                not re.match(r"^\s*(//.*)?$", lines[b - 1][c.extent.end.column:].lstrip(";")):
            skips.append((a, "%s: shares a line with other code" % name))
            continue
        home = min(homes, key=lambda x: x[0])
        dels.append((a, b, name, os.path.relpath(home[0], ROOT)))
    return path, dels, skips


def record(path):
    """every file-scope function / variable declaration of a unit and the headers it sees (mode 2's index)"""
    args = args_for(path)
    if args is None:
        return path, None
    try:
        tu = ci.Index.create().parse(os.path.join(ROOT, path), args=args)
    except ci.TranslationUnitLoadError:
        return path, None
    if any(d.severity >= ci.Diagnostic.Error for d in tu.diagnostics):
        return path, None
    main = os.path.realpath(os.path.join(ROOT, path))
    texts = {}
    out = []
    includes = set()
    for inc in tu.get_includes():
        if inc.depth == 1:
            includes.add(os.path.relpath(os.path.realpath(inc.include.name), ROOT))
    occupied = collections.Counter()
    for c in top_decls(tu.cursor):
        if c.location.file and os.path.realpath(c.location.file.name) == main:
            for ln in range(c.extent.start.line, c.extent.end.line + 1):
                occupied[ln] += 1

    types = {}

    def walk(cur, plain):
        for c in cur.get_children():
            if plain and c.kind in (K.STRUCT_DECL, K.CLASS_DECL, K.UNION_DECL) and c.is_definition() and c.spelling:
                types[c.spelling] = {K.STRUCT_DECL: "struct", K.CLASS_DECL: "class", K.UNION_DECL: "union"}[c.kind]
            elif plain and c.kind in (K.CLASS_TEMPLATE, K.TYPEDEF_DECL, K.ENUM_DECL, K.TYPE_ALIAS_DECL) and c.spelling:
                types.setdefault(c.spelling, "other")
            if c.kind == K.NAMESPACE or c.kind == K.LINKAGE_SPEC or c.kind == K.UNEXPOSED_DECL:
                walk(c, False)
                continue
            if c.kind not in (K.FUNCTION_DECL, K.VAR_DECL) or not c.location.file or not c.get_usr():
                continue
            f = os.path.realpath(c.location.file.name)
            rel = os.path.relpath(f, ROOT)
            if rel.startswith(".."):
                continue
            if f not in texts:
                texts[f] = open(f, encoding="latin-1").read().split("\n")
            a, b = c.extent.start.line, c.extent.end.line
            text = "\n".join(texts[f][a - 1:b])
            local = f == main
            r = {"usr": c.get_usr(), "name": c.spelling, "file": rel, "a": a, "b": b,
                 "def": c.is_definition(), "type": c.type.get_canonical().spelling, "plain": plain,
                 "addr": bool(ADDR.search(text)),
                 "extern": c.kind == K.FUNCTION_DECL or c.storage_class == ci.StorageClass.EXTERN,
                 "static": c.storage_class == ci.StorageClass.STATIC}
            if local:
                ok = all(occupied[ln] <= 1 for ln in range(a, b + 1)) and \
                    re.match(r"^\s*$", texts[f][a - 1][:c.extent.start.column - 1]) and \
                    re.match(r"^\s*(//.*)?$", texts[f][b - 1][c.extent.end.column:].lstrip(";"))
                code = re.sub(r"//.*", "", text)
                head = code[:code.find(c.spelling)] if c.spelling in code else ""
                r["alone"] = bool(ok)
                r["more"] = bool(SAYS_MORE.search(head) or "=" in code[code.find(c.spelling):]) and not r["def"]
                r["text"] = text
            out.append(r)
    walk(tu.cursor, True)
    return path, {"decls": out, "includes": sorted(includes), "types": types}


def include_spelling(h, dirs):
    """the include line for header h (repo-relative): include/ relative, or the basename of a src/ header"""
    if h.startswith("include/"):
        return h[len("include/"):]
    base = os.path.basename(h)
    return base if len(dirs.get(base, ())) == 1 else None


def toolchain_headers():
    out = set()
    for base in ("msvc/include", "msvc/winsdk"):
        for d, _, fs in os.walk(os.path.join(ROOT, base)):
            out.update(f.lower() for f in fs if f.lower().endswith(".h"))
    return out


def move(argv):
    apply = "--apply" in argv
    create = "--create" in argv
    skip = set()
    if "--skip" in argv:
        skip = set(open(argv[argv.index("--skip") + 1]).read().split())
    targets = [a for i, a in enumerate(argv) if not a.startswith("--") and argv[i - 1] not in ("--skip", "--drop", "--fwd", "--backup")]
    want = sorted(set(os.path.relpath(os.path.join(ROOT, p), ROOT) for p in files(targets)))
    every = sorted(os.path.relpath(os.path.join(d, f), ROOT) for d, _, fs in os.walk(os.path.join(ROOT, "src"))
                   for f in fs if f.endswith(".cpp"))
    with multiprocessing.Pool(os.cpu_count()) as pool:
        index = dict(pool.map(record, every))
    bad = [p for p, v in index.items() if v is None]
    kinds = collections.defaultdict(set)
    for v in index.values():
        for t, k in (v or {}).get("types", {}).items():
            kinds[t].add(k)
    os.makedirs(os.path.join(ROOT, "build/declhome"), exist_ok=True)
    json.dump({t: sorted(k) for t, k in kinds.items()}, open(os.path.join(ROOT, "build/declhome/types.json"), "w"))
    drop = set(open(argv[argv.index("--drop") + 1]).read().split()) if "--drop" in argv else set()
    fwd = json.load(open(argv[argv.index("--fwd") + 1])) if "--fwd" in argv else {}
    hdecl = collections.defaultdict(dict)  # usr -> header -> (type, addr)
    defs = collections.defaultdict(set)  # usr -> (file, type)
    for p, v in index.items():
        for r in v["decls"] if v else ():
            if r["file"].endswith((".h", ".hpp", ".inc")):
                if r["file"].endswith(".h"):
                    hdecl[r["usr"]][r["file"]] = (r["type"], r["addr"])
                if r["def"]:
                    defs[r["usr"]].add((r["file"], r["type"]))
            elif r["def"] and r["file"] == p and not r["static"]:
                defs[r["usr"]].add((p, r["type"]))
    dirs = collections.defaultdict(set)
    for d, _, fs in os.walk(os.path.join(ROOT, "src")):
        for f in fs:
            if f.endswith(".h"):
                dirs[f].add(os.path.relpath(os.path.join(d, f), ROOT))
    byname = collections.defaultdict(set)  # lower-case basename -> headers (include/ top level and src/)
    for f, hs in dirs.items():
        byname[f.lower()] |= hs
    for f in os.listdir(os.path.join(ROOT, "include")):
        if f.endswith(".h"):
            byname[f.lower()].add("include/" + f)
    sdk = toolchain_headers() if create else set()
    made = {}  # new header -> its defining unit

    def home_of(dunit):
        if not dunit or not dunit.endswith(".cpp"):
            return None
        sib = dunit[:-4] + ".h"
        if os.path.exists(os.path.join(ROOT, sib)) or sib in made:
            return sib
        name = os.path.basename(sib)
        same = byname.get(name.lower(), set())
        if len(same) == 1 and os.path.basename(next(iter(same))) == name:
            return next(iter(same))
        if create and not same and name.lower() not in sdk:
            made[sib] = dunit
            dirs[name].add(sib)
            byname[name.lower()].add(sib)
            return sib
        return None
    plan = collections.defaultdict(lambda: {"del": [], "inc": set()})  # unit -> deletions, includes
    adds = collections.defaultdict(dict)  # header -> usr -> text
    why = collections.Counter()
    for p in want:
        v = index.get(p)
        if not v or p in skip:
            continue
        for r in v["decls"]:
            if r["file"] != p or r["def"] or not r["extern"] or r["static"]:
                continue
            usr, name = r["usr"], r["name"]

            def no(reason):
                why[reason] += 1
                print("%s:%d: skip: %s: %s" % (p, r["a"], name, reason))
            if name in drop or p in drop:
                no("dropped (--drop: the header could not take it)")
                continue
            if not r["plain"]:
                no("in a namespace or extern \"C\" block")
                continue
            if not r["alone"]:
                no("shares a line with other code")
                continue
            if r["more"]:
                no("says more than a declaration (attribute, inline or default argument)")
                continue
            d = defs.get(usr, set())
            if len({t for _, t in d}) > 1:
                no("defined twice with different types")
                continue
            dtype = next(iter(d))[1] if d else None
            if dtype and dtype != r["type"]:
                no("a view: %s, the definition is %s" % (r["type"], dtype))
                continue
            dunit = next(iter(d))[0] if d else None
            sib = dunit[:-4] + ".h" if dunit and dunit.endswith(".cpp") else None
            own = home_of(dunit) if not hdecl.get(usr) else None
            hs = {h: x for h, x in hdecl.get(usr, {}).items() if x[0] == r["type"] and h not in skip}
            if hdecl.get(usr) and not hs:
                no("the header declares another type")
                continue
            if hs:
                h = sib if sib in hs else sorted(hs, key=lambda h: (not hs[h][1], h))[0]
                if r["addr"] and not hs[h][1]:
                    no("holds the address comment %s lacks" % h)
                    continue
            elif own and own not in skip:
                h = own
                old = adds[h].get(usr)
                if old is None or (r["addr"] and not ADDR.search(old)):
                    adds[h][usr] = r["text"].strip()
            elif own:
                no("its header %s is in --skip" % own)
                continue
            elif not d:
                no("not defined in src/ (unwritten, or a library's)")
                continue
            else:
                no("the defining unit %s has no header of its own" % dunit)
                continue
            spell = include_spelling(h, dirs)
            if spell is None:
                no("header basename %s is not unique" % os.path.basename(h))
                adds[h].pop(usr, None)
                continue
            plan[p]["del"].append((r["a"], r["b"], name, h))
            if h not in v["includes"]:
                plan[p]["inc"].add(spell)
    nd = sum(len(x["del"]) for x in plan.values())
    for p in sorted(plan):
        for a, b, name, h in plan[p]["del"]:
            print("%s:%d: %s %s (%s)" % (p, a, "move" if any(name in t for t in adds.get(h, {}).values()) else "delete",
                                         name, h))
    made = {h: u for h, u in made.items() if adds.get(h)}
    for h, u in made.items():  # the defining unit includes its new header
        spell = include_spelling(h, dirs)
        if u not in skip and spell and h not in (index.get(u) or {}).get("includes", ()):
            plan[u]["inc"].add(spell)
    for h in sorted(adds):
        print("%s: +%d declarations%s" % (h, len(adds[h]), " (new header)" if h in made else ""))
    if apply and "--backup" in argv:  # DIR: a copy of every file before it is written, `new` lists the made ones
        bk = argv[argv.index("--backup") + 1]
        for f in set(adds) | set(plan):
            if os.path.exists(os.path.join(ROOT, f)):
                os.makedirs(os.path.dirname(os.path.join(bk, f)), exist_ok=True)
                open(os.path.join(bk, f), "wb").write(open(os.path.join(ROOT, f), "rb").read())
        open(os.path.join(bk, "new"), "w").write("".join(h + "\n" for h in made))
    if apply:
        for h, m in adds.items():
            path = os.path.join(ROOT, h)
            raw = open(path, encoding="latin-1").read() if os.path.exists(path) else "#pragma once\n"
            incs = [f for f in fwd.get(h, ()) if f.startswith("#include") and f not in raw]
            if incs:  # the headers of the types the block uses, below the header's own includes
                L = raw.split("\n")
                last = max((i for i, l in enumerate(L) if l.startswith(("#include", "#pragma once"))), default=-1)
                L[last + 1:last + 1] = sorted(incs)
                raw = "\n".join(L)
            block = "\n// declared for the units that call them (tools/declhome.py --move)\n" + \
                "".join("%s;\n" % f for f in sorted(fwd.get(h, ())) if not f.startswith("#")) + \
                "\n".join(sorted(m.values(), key=lambda t: t.split("(")[0].split()[-1:])) + "\n"
            open(os.path.join(ROOT, h), "w", encoding="latin-1").write(raw.rstrip("\n") + "\n" + block)
        for p, x in plan.items():
            path = os.path.join(ROOT, p)
            raw = open(path, "rb").read().decode("latin-1")
            nl = "\r\n" if "\r\n" in raw else "\n"
            L = raw.split(nl)
            for a, b, _, _ in sorted(x["del"], reverse=True):
                del L[a - 1:b]
            if x["inc"]:
                code = next((i for i, l in enumerate(L) if l.strip() and not l.lstrip().startswith(("#", "//"))), len(L))
                last = max((i for i, l in enumerate(L[:code]) if l.startswith("#include")), default=-1)  # the top block
                for spell in sorted(x["inc"], reverse=True):
                    L.insert(last + 1, '#include "%s"' % spell)
            open(path, "wb").write(nl.join(L).encode("latin-1"))
    for r, n in why.most_common():
        print("  skipped %5d  %s" % (n, r if len(r) < 90 else r[:87] + "..."))
    print("%d declarations gone from %d units, %d added to %d headers (%d new), %d skipped; %d units do not parse%s" %
          (nd, len(plan), sum(len(m) for m in adds.values()), len(adds), len(made), sum(why.values()), len(bad),
           "" if apply else " (report only: --apply to write)"))


def files(args):
    for a in args:
        if os.path.isdir(a):
            for d, _, fs in os.walk(a):
                for f in sorted(fs):
                    if f.endswith(".cpp"):
                        yield os.path.join(d, f)
        elif a.endswith(".cpp"):
            yield a


def main():
    argv = sys.argv[1:]
    if "--move" in argv:
        return move(argv)
    apply = "--apply" in argv
    jobs = os.cpu_count()
    if "--jobs" in argv:
        jobs = int(argv[argv.index("--jobs") + 1])
    targets = [a for i, a in enumerate(argv) if not a.startswith("--") and (i == 0 or argv[i - 1] != "--jobs")]
    if not targets:
        sys.exit(__doc__)
    paths = sorted(set(os.path.relpath(os.path.join(ROOT, p), ROOT) for p in files(targets)))
    with multiprocessing.Pool(jobs) as pool:
        results = pool.map(analyse, paths)
    nd = ns = 0
    why = collections.Counter()
    for path, dels, skips in results:
        for a, reason in skips:
            print("%s:%s: skip: %s" % (path, a, reason))
            why[reason.split(": ", 1)[-1]] += 1
        ns += len(skips)
        if not dels:
            continue
        nd += len(dels)
        for a, b, name, home in dels:
            print("%s:%d: delete %s (declared in %s)" % (path, a, name, home))
        if apply:
            raw = open(os.path.join(ROOT, path), "rb").read().decode("latin-1")
            nl = "\r\n" if "\r\n" in raw else "\n"
            L = raw.split(nl)
            for a, b, _, _ in sorted(dels, reverse=True):
                del L[a - 1:b]
            open(os.path.join(ROOT, path), "wb").write(nl.join(L).encode("latin-1"))
    for r, n in why.most_common():
        print("  skipped %5d  %s" % (n, r))
    print("%d deleted, %d skipped%s" % (nd, ns, "" if apply else " (report only: --apply to write)"))


if __name__ == "__main__":
    main()
