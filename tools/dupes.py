"""Unmatched game functions whose bytes equal another function's, relocated slots masked.

Usage: ./match | python3 -I tools/dupes.py > build/dupes.tsv
Columns: addr size status group rep rep_src class
  status  w (annotated, not matching) / n (not started)
  group   id of the identical-bytes group (sorted by size of the group's unmatched part)
  rep     a MATCHing member of the group (empty: none matches yet), rep_src its file
  class   RTTI class whose vtable slot 0 (scalar deleting dtor) is addr, if any
Masking: the original's base relocations, and the rel32 of every e8/e9 opcode byte (rough: an
e8/e9 inside another instruction is masked too, which can merge a few unrelated functions).
"""
import collections, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match

GAME_END = 0x77d704
exe = open(match.EXE, "rb").read()
rel = match.base_relocs(exe)
size = {int(a, 16): int(n) for a, n, _ in (l.split("\t") for l in open(os.path.join(match.ROOT, "build", "functions.tsv")))}

status = {}
for l in sys.stdin:
    m = re.match(r"(0x[0-9a-f]+)\s+(\S+)", l)
    if m:
        status[int(m[1], 16)] = "m" if m[2] == "MATCH" else "w"
assert status, "no ./match output on stdin"
src = {a: (f, t) for a, f, t, _ in match.annotations()}

slot0 = {}
for l in open(os.path.join(match.ROOT, "build", "classes.tsv")).readlines()[1:]:
    c = l.rstrip("\n").split("\t")
    if len(c) > 5 and c[5]:
        slot0.setdefault(int(c[5].split(",")[0].lstrip("*"), 16), c[0])


def norm(a):
    b = bytearray(match.exe_bytes(exe, a, size[a]))
    for k in range(len(b)):
        if a + k in rel:
            b[k:k + 4] = b"\0\0\0\0"
    for k in range(len(b) - 4):
        if b[k] in (0xE8, 0xE9):
            b[k + 1:k + 5] = b"\0\0\0\0"
    return bytes(b)


groups = collections.defaultdict(list)
for a, n in size.items():
    if a < GAME_END and n >= 8:
        groups[norm(a)].append(a)

out = []
for g in groups.values():
    todo = [a for a in g if status.get(a) != "m"]
    if len(g) < 2 or not todo:
        continue
    rep = next((a for a in sorted(g) if status.get(a) == "m"), None)
    out.append((todo, rep))
out.sort(key=lambda x: (-len(x[0]), x[0][0]))
print("addr\tsize\tstatus\tgroup\trep\trep_src\tclass")
for gid, (todo, rep) in enumerate(out):
    rs = os.path.relpath(src[rep][0], match.ROOT) if rep in src else ""
    for a in sorted(todo):
        print(f"{a:#x}\t{size[a]}\t{status.get(a, 'n')}\t{gid}\t{f'{rep:#x}' if rep else ''}\t{rs}\t{slot0.get(a, '')}")
