#!/usr/bin/env python3
"""Make clang/clangd understand our MSVC sources: build/clang/compile_commands.json + a header shim.

The shim (build/clang/shim) holds symlinks so that Windows-style includes resolve on Linux:
every include name used anywhere (`windows.h`, `codeanalysis\\sourceannotations.h`, `DriverSpecs.h`)
points at the real file of any case. Used by tools/rename.py; also lets an editor's clangd read the tree.

Usage: tools/clangdb.py [--check]   (--check: clang -fsyntax-only every unit, list the ones that fail)
"""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "build", "clang")
SHIM = os.path.join(OUT, "shim")
SYS = [os.path.join(ROOT, "msvc", "include"), os.path.join(ROOT, "msvc", "winsdk", "Include")]


def sources():
    """Game units only: third_party is built by another compiler and never renamed."""
    out = []
    for d, _, fs in os.walk(os.path.join(ROOT, "src")):
        out += [os.path.join(d, f) for f in fs if f.endswith(".cpp")]
    return sorted(out)


def match_include_dirs():
    dirs = {r for r, _, fs in os.walk(os.path.join(ROOT, "src")) if any(f.endswith(".h") for f in fs)}
    return [os.path.join(ROOT, "include")] + sorted(dirs)


def flags():
    return ["clang++", "--target=i686-pc-windows-msvc", "-fms-compatibility", "-fms-compatibility-version=16.00",
            "-fms-extensions", "-Wno-everything", "-nostdlibinc", "-ferror-limit=0",
            *[f"-isystem{d}" for d in SYS], f"-isystem{SHIM}", *["-I" + d for d in match_include_dirs()]]


def build_shim():
    files = {}  # lowercase relative path -> real path
    for base in SYS:
        for d, _, fs in os.walk(base):
            for f in fs:
                p = os.path.join(d, f)
                files.setdefault(os.path.relpath(p, base).lower(), p)
    names = set()
    inc = re.compile(rb'#\s*include\s*[<"]([^>"]+)[>"]')
    for base in SYS + [os.path.join(ROOT, "src"), os.path.join(ROOT, "include")]:
        for d, _, fs in os.walk(base):
            for f in fs:
                try:
                    names.update(m.decode("latin-1") for m in inc.findall(open(os.path.join(d, f), "rb").read()))
                except OSError:
                    pass
    os.makedirs(SHIM, exist_ok=True)
    for n in names:
        real = files.get(n.replace("\\", "/").lower())
        if not real:
            continue
        for name in {n, n.replace("\\", "/")}:  # clang may ask for a `\` include verbatim or normalised
            link = os.path.join(SHIM, name)
            os.makedirs(os.path.dirname(link), exist_ok=True)
            if not os.path.lexists(link):
                os.symlink(real, link)


def write_db():
    build_shim()
    db = [{"directory": ROOT, "file": s, "arguments": flags() + ["-c", s]} for s in sources()]
    json.dump(db, open(os.path.join(OUT, "compile_commands.json"), "w"), indent=1)
    return db


def parse(e, ranges=False):
    """(file, returncode, `path:line:col: error:` lines, headers' included); ranges: `path:l:c:{l:c-l:c}: error:`"""
    extra = ["-fdiagnostics-print-source-range-info"] if ranges else []
    r = subprocess.run(e["arguments"][:-2] + ["-fsyntax-only", *extra, e["file"]], capture_output=True, text=True)
    return e["file"], r.returncode, [l for l in r.stderr.splitlines() if "error:" in l]


def failing(db, ranges=False):
    """[(file, error lines)] of the units that don't parse"""
    return [(f, errs) for f, rc, errs in ThreadPoolExecutor(os.cpu_count()).map(lambda e: parse(e, ranges), db) if rc]


def check(db):
    bad = [x for x in ThreadPoolExecutor(os.cpu_count()).map(parse, db) if x[1]]
    for f, _, errs in bad:
        print(os.path.relpath(f, ROOT), *errs[:3], sep="\n  ")
    print(f"{len(db) - len(bad)}/{len(db)} units parse with clang")
    return not bad


if __name__ == "__main__":
    db = write_db()
    if "--check" in sys.argv:
        sys.exit(0 if check(db) else 1)
