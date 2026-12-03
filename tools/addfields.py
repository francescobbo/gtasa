#!/usr/bin/env python3
"""Insert placeholder fields for fieldify's `no-field` sites (build/fieldify/sites.tsv).

    char pad_43c[0x460 - 0x43c];   ->   char pad_43c[0x4];
                                        int field_440;   // +0x440
                                        char pad_444[0x1c];

Only splits an existing `char pad_<hex>[...]` gap inside the class's own body, so the class size (and its
`_size_check`) cannot change. Names are placeholders (`field_<hex>`): names need evidence, none exists yet.
Per offset the type most sites use wins (others are named in the comment); a field that would overlap an
earlier one, or sit unaligned, is not a plain field: unaligned -> `char field_<hex>[size]`, overlap -> skipped
and reported. A pointer to a class the header does not declare becomes `void *`.
`beyond-size` sites (offset past the end of the class: the pointer's type is wrong) are never touched.

Usage:  python3 -I tools/addfields.py [--apply] [--class NAME]...     (default: report only)
Then:   python3 -I tools/fieldify.py --apply   (rewrites the sites that now have a field)
"""
import collections, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TSV = os.path.join(ROOT, "build", "fieldify", "sites.tsv")
BUILTIN = {"char", "short", "int", "long", "float", "double", "unsigned", "signed", "void", "bool", "const"}
PAD = re.compile(r"^(\s*)char pad_([0-9a-f]+)\[([^\]]+)\];(.*)$")


def pad_len(expr):
    m = re.fullmatch(r"\s*(0x[0-9a-f]+|\d+)\s*(?:-\s*(0x[0-9a-f]+|\d+)\s*)?", expr)
    if not m:
        return None
    a = int(m[1], 0)
    return a - int(m[2], 0) if m[2] else a


def ctype_ok(t):
    return all(w in BUILTIN or w == "*" for w in re.findall(r"[A-Za-z_]\w*|\*", t))


def find_class(name, cache={}):
    if name in cache:
        return cache[name]
    pat = rf"^\s*(struct|class)\s+{re.escape(name)}\b\s*(:[^;{{]*)?\{{"
    out = subprocess.run(["grep", "-rlE", pat, "include", "src"], cwd=ROOT, capture_output=True, text=True).stdout.split()
    cache[name] = out[0] if len(out) == 1 else None
    return cache[name]


def class_span(lines, name):
    pat = re.compile(rf"^\s*(struct|class)\s+{re.escape(name)}\b\s*(:[^;{{]*)?\{{")
    for i, l in enumerate(lines):
        if pat.match(l):
            depth = 0
            for j in range(i, len(lines)):
                depth += lines[j].count("{") - lines[j].count("}")
                if depth == 0:
                    return i, j
    return None


def choose(rows):
    """rows: [(offset, ctype, size)] of one class -> [(offset, ctype, size, others)] non-overlapping, ascending."""
    by = collections.defaultdict(collections.Counter)
    for k, t, s in rows:
        by[k][(t, s)] += 1
    picked, end, skipped = [], 0, []
    for k in sorted(by):
        (t, s), _ = by[k].most_common(1)[0]
        others = [f"{t2} x{n}" for (t2, s2), n in by[k].items() if (t2, s2) != (t, s)]
        if k < end:
            skipped.append((k, t, "overlaps the field before"))
            continue
        picked.append((k, t, s, others))
        end = k + s
    return picked, skipped


def bases_of(lines, name):
    for l in lines:
        m = re.match(rf"^\s*(?:struct|class)\s+{re.escape(name)}\b\s*:\s*([^{{]*)\{{", l)
        if m:
            return [re.sub(r"\b(public|protected|private|virtual)\b", "", b).strip() for b in m[1].split(",")][:1]
    return []


def insert(lines, name, k, t, s, others, files=None):
    """-> None, or an error. files: {path: lines} to follow into a base class defined in another file."""
    span = class_span(lines, name)
    if span is None:
        return "class not found"
    r = insert_own(lines, span, k, t, s, others)
    if r is None:
        return None
    for base in bases_of(lines, name):
        bp = find_class(base)
        if bp is None:
            continue
        if files is not None:
            bl = files.setdefault(bp, open(os.path.join(ROOT, bp), encoding="latin-1").read().split("\n"))
            r2 = insert(bl, base, k, t, s, others, files)
            if r2 is None:
                return None
    return r


def insert_own(lines, span, k, t, s, others):
    a, b = span
    for i in range(a, b + 1):
        m = PAD.match(lines[i])
        if not m:
            continue
        start, n = int(m[2], 16), pad_len(m[3])
        if n is None or not (start <= k and k + s <= start + n):
            continue
        ind, tail = m[1], m[4]
        al = s if s in (1, 2, 4, 8) else 4
        if k % al or not ctype_ok(t):
            decl = f"char field_{k:x}[{s}];" if k % al else f"void *field_{k:x};"
        else:
            decl = f"{t} field_{k:x};" if not t.endswith("*") else f"{t}field_{k:x};"
        note = f" // +0x{k:x}" + (f" ({t} here; also {', '.join(others)})" if others or not ctype_ok(t) else "")
        new = []
        if k > start:
            new.append(f"{ind}char pad_{start:x}[{hex(k - start)}];")
        new.append(f"{ind}{decl}{note}")
        if start + n > k + s:
            new.append(f"{ind}char pad_{k + s:x}[{hex(start + n - k - s)}];{tail}")
        lines[i:i + 1] = new
        return None
    return "not inside one of the class's own pad arrays"


def main():
    argv = sys.argv[1:]
    apply = "--apply" in argv
    only = {argv[i + 1] for i, a in enumerate(argv) if a == "--class"}
    rows = collections.defaultdict(list)
    for l in open(TSV):
        f = l.rstrip("\n").split("\t")
        if len(f) >= 8 and f[1] == "no-field" and (not only or f[2] in only):
            rows[f[2]].append((int(f[3], 16), f[6], int(f[7])))
    files = collections.defaultdict(list)
    report = collections.Counter()
    for cls, rs in sorted(rows.items()):
        path = find_class(cls)
        if path is None:
            report["class not in exactly one file"] += len(rs)
            print(f"skip {cls}: defined in none or several files ({len(rs)} sites)")
            continue
        files[path].append(cls)
    texts = {}  # path -> lines, shared so a base class edited for several derived classes keeps all edits
    for path, classes in sorted(files.items()):
        lines = texts.setdefault(path, open(os.path.join(ROOT, path), encoding="latin-1").read().split("\n"))
        for cls in classes:
            picked, skipped = choose(rows[cls])
            for k, t, why in skipped:
                report["overlap"] += 1
                print(f"  {cls}+{k:#x} {t}: {why}")
            # high offsets first: earlier pads keep their text
            for k, t, s, others in sorted(picked, reverse=True):
                err = insert(lines, cls, k, t, s, others, texts)
                if err:
                    report[err] += 1
                    print(f"  {cls}+{k:#x} {t}: {err}")
                else:
                    report["added"] += 1
    if apply:
        for path, lines in texts.items():
            open(os.path.join(ROOT, path), "w", encoding="latin-1").write("\n".join(lines))
    print(", ".join(f"{k} {v}" for k, v in report.items()) + ("" if apply else "   (report only; --apply writes)"))


if __name__ == "__main__":
    main()
