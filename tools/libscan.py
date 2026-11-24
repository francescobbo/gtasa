#!/usr/bin/env python3
"""Find functions from a COFF .lib (e.g. libcmt.lib) inside gta-sa.exe.

Usage: libscan.py <lib> [--min 16]
For every function in every member, masks relocated bytes and searches the
exe's .text. Prints one line per unique hit: addr, size, kind (asm/c/cpp), name.
"""
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from match import coff, pe_sections, EXE

KIND = {0x9e: "asm", 0xaa: "c", 0xab: "cpp"}  # VS2010 prodids (Masm1000/Utc1600_C/CPP)


def members(lib):
    d = open(lib, "rb").read()
    assert d[:8] == b"!<arch>\n"
    off = 8
    while off + 60 <= len(d):
        name = d[off:off + 16].decode(errors="replace").strip()
        size = int(d[off + 48:off + 58])
        body = d[off + 60:off + 60 + size]
        if name not in ("/", "//") and body[:2] == b"\x4c\x01":  # i386 COFF objects only
            yield body
        off += 60 + size + (size & 1)


def main():
    lib = sys.argv[1]
    minlen = int(sys.argv[sys.argv.index("--min") + 1]) if "--min" in sys.argv else 16
    exe = open(EXE, "rb").read()
    name, va, size, raw = next(s for s in pe_sections(exe) if s[0] == ".text")
    text = exe[raw:raw + size]
    hits, seen = [], set()
    for obj in members(lib):
        secs, syms = coff(obj)
        comp = next((s["value"] for s in syms if s["name"] == "@comp.id"), 0)
        kind = KIND.get(comp >> 16, f"id{comp >> 16}")
        for s in syms:
            if s["sec"] <= 0 or s["cls"] != 2 or not secs[s["sec"] - 1]["name"].startswith(".text"):
                continue
            sec = secs[s["sec"] - 1]
            ends = sorted(x["value"] for x in syms if x["sec"] == s["sec"] and x["value"] > s["value"])
            blob = sec["data"][s["value"]:ends[0] if ends else len(sec["data"])]
            if len(blob) < minlen:
                continue
            mask = set()
            for r, _, _ in sec["rels"]:
                mask.update(range(r - s["value"], r - s["value"] + 4))
            pat = b"".join(b"." if i in mask else re.escape(blob[i:i + 1]) for i in range(len(blob)))
            found = [m.start() for m in re.finditer(pat, text, re.S)]
            if len(found) == 1 and found[0] not in seen:
                seen.add(found[0])
                hits.append((va + found[0], len(blob), kind, s["name"]))
    for h in sorted(hits):
        print(f"{h[0]:#x} {h[1]:6} {h[2]:4} {h[3]}")


if __name__ == "__main__":
    main()
