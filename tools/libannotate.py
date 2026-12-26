"""Annotate a reproduced library's C sources with `// 0xADDR target: _sym` from byte matches.

Usage: python3 -I tools/libannotate.py <lo> <hi> <objdir> <obj>... [--src dir]... [--dry]
  objs in link order (as in the exe); each function takes the first exact match (relocations masked)
  at or after the end of the previous one, so identical small functions land in link order.
  --src: directories holding the .c files (default: the objects' basenames are looked up there).
Writes the annotation above each definition (above its return-type line when that is separate).
"""
import os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match

args = [a for a in sys.argv[1:] if a != "--dry"]
dry = "--dry" in sys.argv
srcdirs = [args[i + 1] for i, a in enumerate(args) if a == "--src"]
args = [a for i, a in enumerate(args) if a != "--src" and (i == 0 or args[i - 1] != "--src")]
lo, hi, objdir, objs = int(args[0], 16), int(args[1], 16), args[2], args[3:]
exe = open(match.EXE, "rb").read()
seg = match.exe_bytes(exe, lo, hi - lo)


def functions(path):
    """(symbol, regex) per function, in symbol-table order."""
    o = open(path, "rb").read()
    n = struct.unpack_from("<H", o, 2)[0]
    symoff, nsym = struct.unpack_from("<II", o, 8)
    st = symoff + nsym * 18
    secs = [struct.unpack_from("<8sIIIIIIHHI", o, 20 + i * 40) for i in range(n)]
    i = 0
    while i < nsym:
        nm, val, sec, typ, cls, aux = struct.unpack_from("<8sIhHBB", o, symoff + i * 18)
        nm = o[st + struct.unpack_from("<I", nm, 4)[0]:].split(b"\0")[0] if nm[:4] == b"\0" * 4 else nm.rstrip(b"\0")
        i += 1 + aux
        if typ == 0x20 and sec > 0 and cls in (2, 3) and val == 0:
            s = secs[sec - 1]
            body = o[s[4]:s[4] + s[3]]
            wild = {struct.unpack_from("<I", o, s[5] + r * 10)[0] + k for r in range(s[7]) for k in range(4)}
            yield nm.decode(), re.compile(b"".join(b"." if k in wild else re.escape(body[k:k + 1]) for k in range(len(body))), re.S)


def find_def(lines, name):
    """Index of the line to annotate: the definition's first line (return type line if separate)."""
    for j, l in enumerate(lines):
        if re.match(rf"^[^\s#/][^;]*?(?<![\w]){re.escape(name)}\s*\(", l) or re.match(rf"^{re.escape(name)}\s*\(", l):
            if l.rstrip().endswith(";") or "OF((" in l:
                continue  # prototype
            # a definition: '{' before the next ';' at column 0 (K&R parameter lines end with ';')
            k = j
            while k < len(lines) and not lines[k].lstrip().startswith("{") and not re.search(r"\)\s*\{", lines[k]):
                if k > j + 30:
                    break
                k += 1
            if k < len(lines) and (lines[k].lstrip().startswith("{") or re.search(r"\)\s*\{", lines[k])):
                p = lines[j - 1] if j else ""
                if p.strip() and not re.search(r"[;}{]\s*$|\*/\s*$|^\s*#|^\s*//", p):
                    return j - 1
                return j
    return None


hits, end, missing = [], 0, []
for obj in objs:
    for sym, pat in functions(os.path.join(objdir, obj + ".obj")):
        m = pat.search(seg, end)
        if m:
            hits.append((obj, sym, lo + m.start()))
            end = m.end()
        else:
            missing.append((obj, sym))
print(f"{len(hits)} matched, {len(missing)} not found: " + ", ".join(f"{o}:{s}" for o, s in missing))

by_file = {}
for obj, sym, a in hits:
    by_file.setdefault(obj, []).append((sym, a))
bad = []
for obj, fs in by_file.items():
    path = next(os.path.join(d, obj + ".c") for d in srcdirs if os.path.exists(os.path.join(d, obj + ".c")))
    lines = open(path).read().split("\n")
    lines = [l for l in lines if not re.match(r"^// 0x[0-9a-f]+ target: ", l)]  # re-runs replace
    for sym, a in fs:
        j = find_def(lines, sym[1:] if sym.startswith("_") else sym)
        if j is None:
            bad.append(f"{obj}:{sym}")
            continue
        lines.insert(j, f"// {a:#x} target: {sym}")
    if not dry:
        open(path, "w").write("\n".join(lines))
print("no definition found for: " + ", ".join(bad) if bad else "all annotated")
