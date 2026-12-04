#!/usr/bin/env python3
"""Give method-only placeholder classes the fields their methods access (fieldify's `beyond-size` rows, sizeof 1).

    python3 -I tools/synth_fields.py --plan  [CLASS ...]    layouts, nothing written
    python3 -I tools/synth_fields.py --apply [CLASS ...]    insert the fields, compile-check, restore a class that breaks

A placeholder (`struct CUnk_xxxx { void Func_x(); ... };`, sizeof 1) whose methods read `*(T*)((char*)this + K)` is really
some other class (or a bucket of several) that nobody has identified. Until someone does, its accesses should still go
through named fields, so that they mean the same on every layout. This gives the class exactly the slots its methods use:

    struct CUnk_xxxx {
        methods...
        // layout from the accesses of its methods only: the class is not identified, its size is unknown
        char pad_0[0x10];
        int field_10;       // +0x10
        float field_14;     // +0x14
        ...
    };

Types are the accessed types (int/float/short/char/pointers); one slot read with several types keeps the most frequent one
(the others go through fieldify's `(*(T*)&p->field)` form); an access that overlaps a slot without sharing its start is not
a field and stays raw (listed). No size check, no names: names need evidence. After --apply run
`python3 -I tools/fieldify.py --apply <files>` to rewrite the raw reads, then the gate.
"""
import collections, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TSV = os.path.join(ROOT, "build", "fieldify", "sites.tsv")
SIMPLE = {"char": 1, "unsigned char": 1, "signed char": 1, "bool": 1, "short": 2, "unsigned short": 2, "int": 4,
          "unsigned int": 4, "unsigned": 4, "long": 4, "unsigned long": 4, "float": 4, "double": 8}


def accesses():
    """{class: [(offset, size, ctype)]} for beyond-size rows of a sizeof-1 class."""
    by = collections.defaultdict(list)
    for l in open(TSV):
        f = l.rstrip("\n").split("\t")
        if len(f) >= 10 and f[1] == "beyond-size" and f[9] == "1" and f[6]:
            by[f[2]].append((int(f[3], 16), int(f[7]), f[6], f[0]))
    return by


def slot_type(ctype, size):
    """A declarable member type for an access of this ctype, or None (a class copied by value etc.)."""
    c = re.sub(r"\s+", " ", ctype).strip()
    if c in SIMPLE:
        return c
    if c.endswith("*") and size in (4, 8):
        return c if re.fullmatch(r"[A-Za-z_][\w ]*\*+", c.replace("const ", "")) else "void*"
    return None


def layout(acc):
    """-> ([(offset, size, type)], skipped [(offset, size, ctype)])"""
    cnt = collections.defaultdict(collections.Counter)
    for off, size, ct, _ in acc:
        t = slot_type(ct, size)
        if t:
            cnt[(off, size)][t] += 1
    slots, skipped = [], []
    end = -1
    for (off, size) in sorted(cnt, key=lambda k: (k[0], -k[1])):
        if off < end:
            if slots and slots[-1][0] == off:      # same start, smaller access: read through the slot (fieldify's retype form)
                continue
            skipped.append((off, size))
            continue
        t = cnt[(off, size)].most_common(1)[0][0]
        slots.append((off, size, t))
        end = off + size
    return slots, skipped


def class_span(path, name):
    lines = open(path, encoding="latin-1").read().split("\n")
    pat = re.compile(rf"^\s*(struct|class)\s+{re.escape(name)}\b\s*(:[^;{{]*)?\{{")
    for i, l in enumerate(lines):
        if pat.match(l):
            depth = 0
            for j in range(i, len(lines)):
                depth += lines[j].count("{") - lines[j].count("}")
                if depth == 0:
                    return lines, i, j
    return None


def find_files(name):
    pat = rf"^\s*(struct|class)\s+{re.escape(name)}\b\s*(:[^;{{]*)?\{{"
    return subprocess.run(["grep", "-rlE", pat, "include", "src"], cwd=ROOT, capture_output=True, text=True).stdout.split()


def emit(slots):
    out = ["    // layout from the accesses of its methods only: the class is not identified, its size is unknown"]
    pos = 0
    for off, size, t in slots:
        if off > pos:
            out.append(f"    char pad_{pos:x}[{hex(off - pos)}];")
        decl = f"{t}{'' if t.endswith('*') else ' '}field_{off:x};"
        out.append(f"    {decl}{' ' * max(1, 22 - len(decl))}// +0x{off:x}")
        pos = off + size
    return out


def compile_errors(path):
    """Number of compiler errors for one source file (the gate's flags; Wine paths are Z:\\...)."""
    win = lambda q: "Z:" + q.replace("/", "\\")
    r = subprocess.run([os.path.join(ROOT, "cl"), "/nologo", "/c", "/EHsc", "/O2", "/Oy-", "/Gy", "/GS-",
                        "/I", win(os.path.join(ROOT, "include")), "/FoZ:\\tmp\\synth.obj", win(path)],
                       capture_output=True, text=True)
    return sum(1 for l in (r.stdout + r.stderr).splitlines() if "error" in l)


def insert_class(path, cls, slots):
    sp = class_span(path, cls)
    if sp is None:
        return False
    lines, i, j = sp
    last = lines[j]
    k = last.rfind("}")
    if last[:k].strip() and (j == i or not last[:k].strip() == ""):
        # the closing brace shares its line with the class body (a one-line class `struct X { void F(); };`): split it, so
        # the fields land INSIDE the braces
        lines[j:j + 1] = [last[:k].rstrip()] + emit(slots) + [last[k:]]
    else:
        lines[j:j] = emit(slots)
    open(path, "w", encoding="latin-1").write("\n".join(lines))
    return True


def main():
    argv = sys.argv[1:]
    apply = "--apply" in argv
    want = {a for a in argv if not a.startswith("-")}
    acc = accesses()
    report, plan = [], collections.defaultdict(list)   # owning path -> [(cls, slots, accesses)]
    skipped_classes = 0
    for cls, a in sorted(acc.items(), key=lambda kv: -len(kv[1])):
        if want and cls not in want:
            continue
        files = find_files(cls)
        if not files:
            report.append(f"skip {cls} ({len(a)} sites): no definition")
            skipped_classes += 1
            continue
        slots, skipped = layout(a)
        if not slots:
            report.append(f"skip {cls} ({len(a)} sites): no declarable slot")
            skipped_classes += 1
            continue
        # a placeholder defined in several files (a header and per-unit copies): the same fields go into every definition
        spans = [(f, class_span(os.path.join(ROOT, f), cls)) for f in files]
        if any(sp is None for _, sp in spans) or any(re.search(r"\bvirtual\b", "\n".join(sp[0][sp[1]:sp[2] + 1])) for _, sp in spans):
            report.append(f"skip {cls}: a definition has virtual methods or cannot be parsed")
            skipped_classes += 1
            continue
        report.append(f"{cls}: {len(slots)} slots, {len(skipped)} overlapping accesses left raw ({len(a)} sites) in {', '.join(files)}")
        for f in files:
            plan[os.path.join(ROOT, f)].append((cls, slots, a))
    done = 0
    for path, items in plan.items():
        if not apply:
            done += len(items)
            continue
        original = open(path, encoding="latin-1").read()
        users = sorted({os.path.join(ROOT, loc.rsplit(":", 1)[0]) for _, _, a in items for *_, loc in a} | ({path} if path.endswith(".cpp") else set()))
        for cls, slots, a in items:
            insert_class(path, cls, slots)
        if not any(compile_errors(u) for u in users):
            done += len(items)
            print(f"{os.path.relpath(path, ROOT)}: {len(items)} classes", flush=True)
            continue
        open(path, "w", encoding="latin-1").write(original)       # the group breaks: one class at a time
        for cls, slots, a in items:
            before = open(path, encoding="latin-1").read()
            insert_class(path, cls, slots)
            ulist = sorted({os.path.join(ROOT, loc.rsplit(":", 1)[0]) for *_, loc in a} | ({path} if path.endswith(".cpp") else set()))
            if any(compile_errors(u) for u in ulist):
                open(path, "w", encoding="latin-1").write(before)
                report.append(f"  RESTORED {cls}: does not compile with the fields ({os.path.relpath(path, ROOT)})")
                skipped_classes += 1
            else:
                done += 1
        print(f"{os.path.relpath(path, ROOT)}: one class at a time", flush=True)
    print("\n".join(report))
    print(f"{done} classes {'changed' if apply else 'planned'}, {skipped_classes} skipped")
    return 0


if __name__ == "__main__":
    sys.exit(main())
