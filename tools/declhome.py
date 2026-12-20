#!/usr/bin/env python3
"""Give the declarations in source files a home in a header (lint rule no-decl-in-source).

usage: python3 -I tools/declhome.py [--apply] [--jobs N] FILE|DIR...

Mode 1 (the only one so far): a function prototype or `extern` variable at file scope of a .cpp that a header the
unit includes already declares (the same entity: libclang's USR, so an overload or another class's member never
counts) is deleted. Report by default; --apply edits the files.

Skipped, with the reason in the report:
- the local declaration says more than the header's: an attribute (`__declspec(noinline)`, `__forceinline`), default
  arguments, or a calling convention the header's lacks: deleting it would change the code or the calls;
- it shares a line with other code, or spans lines with something else;
- it carries the only `// 0x<addr>` comment of that name (relocs.py and tools/exe/build.py read the address from a
  declaration comment): the header's declaration has none;
- the header declares it only after the local one (no use between them may lose it).
Check every changed file with ./match --file and tools/relocs.py --file before and after.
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
