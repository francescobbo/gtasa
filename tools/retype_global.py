#!/usr/bin/env python3
"""Retype a global that every unit declares as `char*` (or int) to its real type, keeping each use's byte meaning.

    python3 -I tools/retype_global.py NAME_REGEX TYPE HEADER [--apply] [FILE...]

  NAME_REGEX  the global's names (whole words), e.g. 'gRwEngine(Instance)?(_\\w+)?'  (per-unit aliases of one address stay separate names)
  TYPE        the declared pointee type, e.g. RwGlobals  (`extern TYPE* name;`)
  HEADER      the header that defines TYPE, added after the file's first #include when missing

Per file: `extern char* NAME; // 0x..` -> `extern TYPE* NAME; // 0x..`, every other use `NAME` -> `((char*)NAME)` (a `T*` would scale `NAME + K` by
sizeof(T)); a use that is assigned (`NAME = ...`) makes the file skipped. --apply compiles and compares ./match before/after for the file,
restoring it when it breaks or a function gets worse. After it run `python3 -I tools/fieldify.py --apply <files>` to name the reads.
"""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import type_vars as T  # noqa: E402  (snapshot / compile_errors / worse)


def rewrite(text, name_re, typ, header):
    decl = re.compile(rf"^(?P<a>\s*extern\s+)(?:char|int|unsigned|void|[A-Za-z_]\w*)\s*\*?\s*(?P<n>{name_re})\b(?P<t>(?:\s*\[[^\]]*\])?\s*;.*)$", re.M)
    use = re.compile(rf"\b(?P<n>{name_re})\b")
    decls = list(decl.finditer(text))
    if not decls:
        return None, "no declaration"
    out, last, n = [], 0, 0
    declspans = [(m.start(), m.end()) for m in decls]
    for m in decls:
        out.append(text[last:m.start()])
        out.append(f"{m.group('a')}{typ}* {m.group('n')}{m.group('t')}")
        last = m.end()
    out.append(text[last:])
    text2 = "".join(out)
    # uses outside the (rewritten) declaration lines
    decl2 = re.compile(rf"^\s*extern\s+{re.escape(typ)}\*\s*({name_re})\b.*$", re.M)
    spans = [(m.start(), m.end()) for m in decl2.finditer(text2)]
    pieces, last = [], 0
    for m in use.finditer(text2):
        if any(a <= m.start() < b for a, b in spans):
            continue
        tail = text2[m.end():m.end() + 6]
        if re.match(r"\s*=[^=]", tail):
            return None, "assigned"
        end = m.end()
        if text2[end:end + 1] == "[":                       # an array element: wrap NAME[...] as a whole
            depth, k = 0, end
            while k < len(text2):
                depth += text2[k] == "["
                depth -= text2[k] == "]"
                k += 1
                if depth == 0:
                    break
            if text2[k:k + 1] == "[":                       # a second index: not an element pointer
                return None, "multi-dimensional"
            pieces.append(text2[last:m.start()])
            pieces.append(f"((char*){text2[m.start():k]})")
            last = k
            n += 1
            continue
        pieces.append(text2[last:m.start()])
        pieces.append(f"((char*){m.group('n')})")
        last = end
        n += 1
    pieces.append(text2[last:])
    text3 = "".join(pieces)
    if f'"{header}"' not in text3:
        ms = list(re.finditer(r'^#include .*$', text3, re.M))
        fd = [m.start() for m in decl2.finditer(text3)]
        first_decl = min(fd) if fd else len(text3)
        ms = [m for m in ms if m.start() < first_decl]
        pos = ms[-1].end() if ms else 0
        text3 = text3[:pos] + f'\n#include "{header}"' + text3[pos:]
    return (text3, n), None


def main():
    argv = [a for a in sys.argv[1:] if not a.startswith("--")]
    apply = "--apply" in sys.argv
    name_re, typ, header = argv[:3]
    files = [os.path.realpath(a) for a in argv[3:]]
    if not files:
        r = subprocess.run(["grep", "-rlE", rf"\b({name_re})\b", "src", "include"], cwd=ROOT, capture_output=True, text=True)
        files = [os.path.join(ROOT, f) for f in r.stdout.split() if f.endswith(".cpp")]
    done = skipped = uses = 0
    for path in sorted(files):
        original = open(path, encoding="latin-1").read()
        res, why = rewrite(original, name_re, typ, header)
        rel = os.path.relpath(path, ROOT)
        if res is None:
            print(f"{rel}: skipped ({why})")
            skipped += 1
            continue
        new, n = res
        if not apply:
            print(f"{rel}: {n} uses wrapped")
            uses += n
            done += 1
            continue
        before = T.snapshot(path)
        open(path, "w", encoding="latin-1").write(new)
        errors = T.compile_errors(path)
        w = T.worse(before, T.snapshot(path)) if not errors else []
        if errors or w:
            open(path, "w", encoding="latin-1").write(original)
            print(f"{rel}: RESTORED ({'compile errors' if errors else 'worse: ' + ','.join(w[:3])})")
            skipped += 1
        else:
            print(f"{rel}: {n} uses wrapped")
            uses += n
            done += 1
    print(f"{done} files {'changed' if apply else 'planned'}, {skipped} skipped, {uses} uses wrapped")


if __name__ == "__main__":
    main()
