#!/usr/bin/env python3
"""Float literals: the shortest spelling that is the same value, and named angle constants.

  tools/floatlit.py            report (counts, samples)
  tools/floatlit.py --apply    rewrite src/ and include/

1. `0.000100000047362626482727f` -> `0.0001f`: a literal with more digits than its type holds is replaced by the
   shortest decimal that converts to the same float (suffix f) or double (no suffix). Same bits, by construction.
2. Angles: a literal whose bits are those of a multiple of pi becomes the macro from include/Maths.h
   (`PI`, `TWO_PI`, `HALF_PI`, ...), which is written so that it folds to the same bits.
"""
import math
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIT = re.compile(r"(?<![\w.])(\d+\.\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)([fF]?)(?![\w.])")


def f32(x):
    try:
        return struct.unpack("<f", struct.pack("<f", x))[0]
    except OverflowError:
        return None


def clean(s):
    """Python's shortest repr -> a C literal (always with a '.' or exponent)."""
    if "e" in s or "E" in s:
        m, e = re.split("[eE]", s)
        if "." not in m:
            m += ".0"
        return m + "e" + str(int(e))
    return s if "." in s else s + ".0"


def shortest(text, suffix):
    v = float(text)
    if suffix:
        t = f32(v)
        if t is None or math.isinf(t):
            return None
        for n in range(1, 10):
            c = "%.*g" % (n, t)
            if f32(float(c)) == t:
                return clean(repr(float(c)))
        return None
    return clean(repr(v))


# value -> the expression that MSVC folds to the same bits (checked with a test compile; `PI * 5.0f / 12.0f` and
# `/ 18.0f` fold to another value and stay literals)
PI32 = f32(math.pi)
FLT_MAX = f32(3.402823466e+38)
ANGLES_F = {PI32: "PI", f32(PI32 * 2): "TWO_PI", f32(PI32 / 2): "HALF_PI", f32(PI32 / 4): "QUARTER_PI",
            f32(180 / PI32): "(180.0f / PI)"}
for _n, _d in [(1, 6), (1, 360), (1, 12), (1, 180), (3, 4), (2, 5), (1, 9), (1, 18), (2, 9), (2, 180), (1, 32), (1, 10),
               (7, 12), (6, 180), (1, 3), (3, 2), (1, 8), (3, 360), (7, 6)]:
    ANGLES_F.setdefault(f32(PI32 * _n / _d), "(PI / %d.0f)" % _d if _n == 1 else "(PI * %d.0f / %d.0f)" % (_n, _d))
ANGLES_D = {math.pi: "M_PI", math.pi * 2: "(M_PI * 2)", math.pi / 2: "(M_PI / 2)", math.pi / 4: "(M_PI / 4)",
            math.pi / 8: "(M_PI / 8)"}
DOUBLE_CAST = set()  # files where an unsuffixed literal with a float value must stay a double expression


def mask(line):
    """Blank strings, chars and comments so that only code is searched (same length)."""
    out, i, n = [], 0, len(line)
    while i < n:
        c = line[i]
        if c == "/" and line[i:i + 2] == "//":
            out.append(" " * (n - i))
            break
        if c in "\"'":
            j = i + 1
            while j < n and line[j] != c:
                j += 2 if line[j] == "\\" else 1
            out.append(" " * (min(j, n - 1) - i + 1))
            i = j + 1
            continue
        out.append(c)
        i += 1
    return "".join(out)


def fix_line(line, stats, angles):
    if line.lstrip().startswith("#"):
        return line
    m = mask(line)
    if "/*" in m or "*/" in m:
        return line
    res, last = [], 0
    for x in LIT.finditer(m):
        text, suf = x.group(1), x.group(2)
        try:
            v = float(text)
        except ValueError:
            continue
        new = None
        if angles:
            if suf:
                new = ANGLES_F.get(f32(v))
            elif v in ANGLES_D:
                new = ANGLES_D[v]
            elif v in ANGLES_F:  # a double with the float's value: what `floatvar * PI` compiles to
                new = ANGLES_F[v]
                if stats.get("file") in DOUBLE_CAST:
                    new = "(double)" + new
            if new:
                stats["angle"] += 1
        if new is None:
            s = None if suf and f32(v) == FLT_MAX else shortest(text, suf)
            if s and len(s) + 2 < len(text) and len(re.sub(r"[^\d]", "", text.split("e")[0].split("E")[0]).lstrip("0")) > (9 if suf else 17):
                new = s + suf
                stats["short"] += 1
        if new:
            res.append(line[last:x.start()] + new)
            last = x.end()
    return "".join(res) + line[last:] if res else line


def main():
    apply_, angles = "--apply" in sys.argv, "--angles" in sys.argv
    stats = {"short": 0, "angle": 0}
    for a in sys.argv[1:]:
        if a.startswith("--double-cast="):
            DOUBLE_CAST.update(open(a.split("=", 1)[1]).read().split())
    shown = 0
    for d in ("src", "include"):
        for r, _, fs in os.walk(os.path.join(ROOT, d)):
            for f in fs:
                if not f.endswith((".cpp", ".h")) or f == "Maths.h":
                    continue
                p = os.path.join(r, f)
                s = open(p, encoding="latin-1").read()
                lines = s.split("\n")
                stats["file"] = os.path.relpath(p, ROOT)
                before = stats["angle"]
                out = [fix_line(l, stats, angles) for l in lines]
                if stats["angle"] != before and '#include "Maths.h"' not in s:
                    inc = [i for i, l in enumerate(out) if l.startswith("#include")]
                    at = inc[0] + 1 if inc else (1 if out and out[0].startswith("#pragma once") else 0)
                    out.insert(at, '#include "Maths.h"')
                if out != lines:
                    if shown < 12:
                        for a, b in zip(lines, out):
                            if a != b and shown < 12:
                                print("-", a.strip()[:120])
                                print("+", b.strip()[:120])
                                shown += 1
                                break
                    if apply_:
                        open(p, "w", encoding="latin-1", newline="").write("\n".join(out))
    stats.pop("file", None)
    print(stats, "(applied)" if apply_ else "(report only)")


if __name__ == "__main__":
    main()
