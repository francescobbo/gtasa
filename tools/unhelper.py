#!/usr/bin/env python3
"""Expand calls of raw-offset accessor helpers into the raw access, so fieldify.py and the lints see them.

A helper is a file-local function whose whole body is one access at an offset from a pointer:

    static inline short& AtS(void* b, int off) { return *(short*)((char*)b + off); }
    template <class T> static inline T& At(void* base, int off) { return *(T*)((char*)base + off); }

    AtS(veh, 0x22)              ->  *(short*)((char*)veh + 0x22)
    At<CMatrix*>(p, 0x14)->x    ->  (*(CMatrix**)((char*)p + 0x14))->x

Only calls with a literal offset. A helper with no call left is deleted. Then run
`fieldify.py --apply --exact`: accesses whose field is declared get its name.

    tools/unhelper.py [files...]            report
    tools/unhelper.py --apply [files...]
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEF = re.compile(r"^(?P<tpl>template\s*<\s*(?:class|typename)\s+(?P<tp>\w+)\s*>\s*)?"
                 r"(?:(?:static|inline|__forceinline)\s+)*(?P<ret>[\w ]*?[\w\*]\s*\**)\s*&?\s*(?P<name>\w+)\("
                 r"\s*(?:const\s+)?\w+\s*\*\s*(?P<p>\w+)\s*,\s*(?:unsigned\s+)?int\s+(?P<o>\w+)\s*\)\s*\{\s*"
                 r"return\s+\*\(\s*(?P<t>[\w ]+?\**)\s*\*\s*\)\s*\(\s*\(\s*(?:unsigned\s+)?char\s*\*\s*\)\s*(?P=p)\s*\+\s*(?P=o)\s*\)\s*;"
                 r"\s*\}[ \t]*\n", re.M)
LIT = re.compile(r"(0x[0-9a-fA-F]+|\d+)[uU]?")


def close(s, i):
    """Index of the `)` matching the `(` at s[i]."""
    d = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            d += 1
        elif s[j] == ")":
            d -= 1
            if d == 0:
                return j
    return -1


def split_args(s):
    out, d, cur = [], 0, ""
    for ch in s:
        if ch in "(<[" and not (ch == "<" and d == 0 and False):
            d += ch in "(["
        elif ch in ")]":
            d -= 1
        if ch == "," and d == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    out.append(cur)
    return [a.strip() for a in out]


def unparen(a):
    while a.startswith("(") and close(a, 0) == len(a) - 1:
        a = a[1:-1].strip()
    return a


def expand(text):
    n = 0
    for m in list(DEF.finditer(text)):
        name, t, tp = m.group("name"), m.group("t").strip(), m.group("tp")
        call = re.compile(r"(?<![\w:.>])" + re.escape(name) + (r"\s*<(?P<ta>[^<>;(){}]*(?:<[^<>]*>)?[^<>;(){}]*)>" if tp else "") + r"\s*\(")
        pos, last, out, done = 0, 0, [], 0
        while True:
            c = call.search(text, pos)
            if not c:
                break
            op = c.end() - 1
            cl = close(text, op)
            is_def = DEF.match(text, text.rfind("\n", 0, c.start()) + 1) or \
                (tp and text[max(0, c.start() - 60):c.start()].rstrip().endswith(("T&", "inline")))
            args = split_args(text[op + 1:cl]) if cl > 0 else []
            if cl < 0 or len(args) != 2 or not LIT.fullmatch(args[1]) or is_def:
                pos = c.end()
                continue
            ty = (c.group("ta").strip() if tp else t)
            a = unparen(args[0])
            cm = re.match(r"\(\s*(?:unsigned\s+)?(?:char|void)\s*\*\s*\)\s*(.*)$", a, re.S)
            if cm:
                a = unparen(cm.group(1))
            base = a if re.fullmatch(r"[A-Za-z_]\w*(?:(?:->|\.)\w+)*", a) else "(" + a + ")"
            new = "*(%s*)((char*)%s + %s)" % (ty, base, args[1])
            nxt = text[cl + 1:cl + 4].lstrip()
            if nxt[:1] in (".", "[", "(") or nxt[:2] == "->" or nxt[:2] in ("++", "--"):
                new = "(" + new + ")"
            out.append(text[last:c.start()] + new)
            pos = last = cl + 1
            done += 1
        text = "".join(out) + text[last:]
        n += done
    # helpers with no call left
    for m in reversed(list(DEF.finditer(text))):
        name = m.group("name")
        if len(re.findall(r"(?<![\w:.>])" + re.escape(name) + r"\b", text)) == 1:
            text = text[:m.start()] + text[m.end():]
    return text, n


def main():
    a = sys.argv[1:]
    files = [os.path.abspath(x) for x in a if x.endswith((".cpp", ".h"))]
    if not files:
        for d, _, fs in os.walk(os.path.join(ROOT, "src")):
            files += [os.path.join(d, f) for f in fs if f.endswith(".cpp")]
    total = 0
    for f in sorted(files):
        text = open(f, encoding="latin-1").read()
        new, n = expand(text)
        if n:
            total += n
            print(f"{os.path.relpath(f, ROOT)}: {n} call(s)")
            if "--apply" in a:
                open(f, "w", encoding="latin-1").write(new)
    print(f"{total} helper call(s) {'expanded' if '--apply' in a else 'can be expanded'}")


if __name__ == "__main__":
    main()
