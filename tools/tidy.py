#!/usr/bin/env python3
"""Run clang-tidy with the project's generated MSVC database (no source fixes)."""
import argparse
import os
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangdb


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("files", nargs="+", help="src/*.cpp units to analyze")
    args = parser.parse_args()
    tidy = shutil.which(os.environ.get("CLANG_TIDY", "clang-tidy"))
    if not tidy:
        parser.error("clang-tidy not found; install LLVM or set CLANG_TIDY to its executable")
    sources = set(clangdb.sources())
    files = [os.path.abspath(f) for f in args.files]
    for path in files:
        if path not in sources:
            parser.error(f"not a game translation unit: {path}")
    clangdb.write_db()
    return subprocess.call([tidy, "-p", clangdb.OUT, *files], cwd=clangdb.ROOT)


if __name__ == "__main__":
    sys.exit(main())
