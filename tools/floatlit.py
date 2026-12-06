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


# name -> (value as the compiler folds it, is it float)
PI32 = f32(math.pi)
ANGLES_F = {"PI": PI32, "TWO_PI": f32(PI32 * 2), "HALF_PI": f32(PI32 / 2), "QUARTER_PI": f32(PI32 / 4)}
ANGLES_D = {"M_PI": math.pi, "(M_PI * 2)": math.pi * 2, "(M_PI / 2)": math.pi / 2, "(M_PI / 4)": math.pi / 4}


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
            table = ANGLES_F if suf else ANGLES_D
            got = f32(v) if suf else v
            for name, val in table.items():
                if got == val:
                    new = name
                    stats["angle"] += 1
                    break
        if new is None:
            s = shortest(text, suf)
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
    shown = 0
    for d in ("src", "include"):
        for r, _, fs in os.walk(os.path.join(ROOT, d)):
            for f in fs:
                if not f.endswith((".cpp", ".h")) or f == "Maths.h":
                    continue
                p = os.path.join(r, f)
                s = open(p, encoding="latin-1").read()
                lines = s.split("\n")
                out = [fix_line(l, stats, angles) for l in lines]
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
    print(stats, "(applied)" if apply_ else "(report only)")


if __name__ == "__main__":
    main()
