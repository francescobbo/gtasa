#!/usr/bin/env python3
"""Move the file-scope declarations of a source file that stand below its first function (lint rule decls-top)
up to just above that function, keeping their order and the comment lines attached to them.

usage: python3 -I tools/declstop.py [--apply] FILE|DIR...

Report by default (what moves, what is skipped and why); --apply writes the files. A statement is skipped when:
- the file has a namespace or `extern "C" {` block (moving out of it changes meaning);
- it shares a line with other code;
- a preprocessor line is next to it (`#pragma pack`, `#if` pairs);
- an address annotation (`// 0x...`) stands right above it (it would belong to the next function); the
  `target: ??__E<name>@`/`??__F<name>@` annotations of the global's own initializer move with it.
The moved statements keep their relative order, and stay below every statement already at the top, so the
order of all file-scope definitions (and of their dynamic initializers) is unchanged.
Check every changed file with ./match --file before and after: a moved declaration becomes visible to the
functions it passes, which can change overload resolution or break a compile.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lint  # noqa: E402

ANNOT = re.compile(r"^\s*//\s*0x[0-9a-fA-F]+\b")
OWN_INIT = re.compile(r"^\s*//\s*0x[0-9a-fA-F]+\s+target:\s*\?\?__[EF](\w+)@")
COMMENT = re.compile(r"^\s*(//|/\*|\*)")
OPENER = re.compile(r'^\s*(?:namespace\b[^;]*\{|namespace\s*$|extern\s+"C(?:\+\+)?"\s*\{?\s*$)', re.M)


def plan(lines):
    """(moves, skips, insert_at). moves: [(lo, hi)] line index ranges (inclusive, with attached comments);
    skips: [(line, reason)]."""
    st = lint.file_statements(lines)
    funcs = [s for s in st if s[3] == "func"]
    if not funcs:
        return [], [], None
    first = funcs[0][0]
    late = [s for s in st if s[3] not in ("func", "inst") and s[0] > first]
    if not late:
        return [], [], None
    if OPENER.search("\n".join(lines)):
        return [], [(late[0][0], "file has a namespace / extern \"C\" block")], None
    owner = {}
    for idx, (a, b, t, k) in enumerate(st):
        for i in range(a, b + 1):
            owner.setdefault(i, set()).add(idx)

    def attached(a):
        """first line of the comment block directly above line a (no blank line, no annotation)"""
        lo = a
        while lo - 1 >= 0 and COMMENT.match(lines[lo - 1]) and not ANNOT.match(lines[lo - 1]):
            lo -= 1
        return lo

    def neighbour(i, step):
        while 0 <= i < len(lines):
            s = lines[i].strip()
            if s and not COMMENT.match(lines[i]):
                return s
            i += step
        return ""

    moves, skips = [], []
    for a, b, t, k in late:
        idx = st.index((a, b, t, k))
        if any(owner[i] != {idx} for i in range(a, b + 1)):
            skips.append((a, "shares a line with other code"))
            continue
        lo = a
        while lo > 0 and OWN_INIT.match(lines[lo - 1]) and OWN_INIT.match(lines[lo - 1]).group(1) in t:
            lo -= 1  # the annotation of this global's own dynamic initializer / atexit dtor
        if lo > 0 and ANNOT.match(lines[lo - 1]):
            skips.append((a, "an address annotation stands right above it"))
            continue
        lo = attached(lo)
        if neighbour(lo - 1, -1).startswith("#") or neighbour(b + 1, 1).startswith("#"):
            skips.append((a, "next to a preprocessor line"))
            continue
        if any(ANNOT.match(lines[i]) and not OWN_INIT.match(lines[i]) for i in range(lo, b + 1)):
            skips.append((a, "holds an address annotation (a parse error: it would carry a function)"))
            continue
        moves.append((lo, b))
    # insert above the first function's own comment/annotation block
    ins = first
    while ins - 1 >= 0 and COMMENT.match(lines[ins - 1]):
        ins -= 1
    return moves, skips, ins


def rewrite(lines, moves, ins):
    gone = set()
    block = []
    for lo, hi in moves:
        block.extend(lines[lo:hi + 1])
        gone.update(range(lo, hi + 1))
    out = []
    for i, l in enumerate(lines):
        if i == ins:
            out.extend(block)
            out.append("")
        if i in gone:
            continue
        # collapse the blank lines a removal leaves behind
        if not l.strip() and out and not out[-1].strip() and (i - 1 in gone or i + 1 in gone):
            continue
        out.append(l)
    return out


def files(args):
    for a in args:
        if os.path.isdir(a):
            for d, _, fs in os.walk(a):
                for f in sorted(fs):
                    if f.endswith((".cpp", ".c")):
                        yield os.path.join(d, f)
        else:
            yield a


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    apply = "--apply" in sys.argv
    if not args:
        sys.exit(__doc__)
    tm = ts = 0
    for p in files(args):
        raw = open(p, "rb").read().decode("latin-1")
        nl = "\r\n" if "\r\n" in raw else "\n"
        lines = raw.split(nl)
        moves, skips, ins = plan(lines)
        for line, why in skips:
            print("%s:%d: skip: %s" % (p, line + 1, why))
        if not moves:
            continue
        tm += len(moves)
        ts += len(skips)
        print("%s: %d moved, %d skipped" % (p, len(moves), len(skips)))
        if apply:
            open(p, "wb").write(nl.join(rewrite(lines, moves, ins)).encode("latin-1"))
    print("%d moved, %d skipped%s" % (tm, ts, "" if apply else " (report only: --apply to write)"))


if __name__ == "__main__":
    main()
