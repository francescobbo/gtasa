#!/usr/bin/env python3
"""Compile every src/ unit for macOS (clang, arm64) with the compat headers; report which units fail.

Usage: python3 -I port/macos/check.py [--abi32] [--errors] [FILE...]
  --errors   print the most common error messages (normalised) across all units
  --abi32    the base build instead: clang as 32-bit MSVC (i686-pc-windows-msvc record layout, GTA_PORT
             undefined, MSVC branches incl. inline asm), so every size check runs with the original's
             layout. Uses the declaration-only C library in abi32/. Not a substitute for ./match.
Writes build/macos/check.tsv: unit, status, error count, first error.
"""
import os, re, subprocess, sys, collections
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(ROOT, "build", "macos")


ABI32 = "--abi32" in sys.argv


def src_dirs():
    # headers live next to their unit; every src/ folder that holds one is on the include path (as in MSVC)
    dirs = sorted({d for d, _, fs in os.walk(os.path.join(ROOT, "src")) if any(f.endswith(".h") for f in fs)})
    return [x for d in dirs for x in ("-I", d)]


def flags():
    if ABI32:
        return ["clang++", "--target=i686-pc-windows-msvc", "-std=c++14", "-fms-extensions", "-fms-compatibility",
                "-fms-compatibility-version=16.00", "-fdeclspec", "-nostdlibinc", "-Wno-everything",
                "-Wno-c++11-narrowing", "-Wno-address-of-temporary", "-ferror-limit=0",
                "-include", os.path.join(HERE, "abi32", "force.h"),
                "-I", os.path.join(HERE, "abi32"), "-I", os.path.join(HERE, "compat"), "-I", os.path.join(ROOT, "include"),
                *src_dirs(), "-fsyntax-only"]
    return ["clang++", "--target=arm64-apple-macos13", "-std=gnu++17", "-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=19.40",
            "-fgnuc-version=4.2.1", "-U_MSC_VER", "-U_MSC_FULL_VER", "-U_MSC_BUILD",
            "-fdeclspec", "-Wno-everything", "-Wno-c++11-narrowing", "-Wno-address-of-temporary", "-ferror-limit=0", "-include", os.path.join(HERE, "compat", "msvc.h"),
            "-DRW_NULL", "-I", os.path.join(HERE, "compat"), "-I", os.path.join(ROOT, "include"), *src_dirs(),
            "-I", os.path.join(ROOT, "third_party", "librw"), "-fsyntax-only"]


def sources():
    out = []
    for d, _, fs in os.walk(os.path.join(ROOT, "src")):
        out += [os.path.join(d, f) for f in fs if f.endswith((".cpp", ".c"))]
    return sorted(out)


def one(f):
    r = subprocess.run(flags() + [f], capture_output=True, text=True)
    errs = [l for l in r.stderr.splitlines() if ": error:" in l or ": fatal error:" in l]
    return f, r.returncode, errs


def norm(e):
    m = re.search(r"(?:fatal )?error: (.*)", e)
    s = m.group(1) if m else e
    return re.sub(r"'[^']*'", "'X'", s)


def main():
    args = sys.argv[1:]
    show = "--errors" in args
    files = [a for a in args if not a.startswith("-")] or sources()
    os.makedirs(OUT, exist_ok=True)
    res = list(ThreadPoolExecutor(os.cpu_count()).map(one, files))
    ok = sum(1 for _, rc, _ in res if rc == 0)
    with open(os.path.join(OUT, "check32.tsv" if ABI32 else "check.tsv"), "w") as fh:
        for f, rc, errs in res:
            fh.write(f"{os.path.relpath(f, ROOT)}\t{'ok' if rc == 0 else 'fail'}\t{len(errs)}\t{errs[0] if errs else ''}\n")
    if show:
        c = collections.Counter(norm(e) for _, _, errs in res for e in errs)
        for msg, n in c.most_common(40):
            print(f"{n:6d}  {msg}")
    print(f"{ok}/{len(res)} units compile " + ("as 32-bit MSVC (layout checks on)" if ABI32 else "for macOS arm64"))
    return 0 if ok == len(res) else 1


if __name__ == "__main__":
    sys.exit(main())
