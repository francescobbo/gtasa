# Non-matching functions whose ORIGINAL size <= 256 bytes -> docs/small-nonmatching.tsv
#   python3 -I tools/smallnonmatch.py MATCH_OUTPUT [--max N] [--addrs FILE] [-o OUT]
# --max: size limit (default 256; 0 = none); --addrs: only these addresses (a JSON list of ints, or one hex
# address per line); -o: output file. MATCH_OUTPUT is the output of `./match` (all).
import json, os, re, subprocess, sys
args = sys.argv[1:]
def opt(name, default):
    return args[args.index(name) + 1] if name in args else default
MAX = int(opt("--max", "256")) or 1 << 30
OUT = opt("-o", "docs/small-nonmatching.tsv")
ONLY = None
if "--addrs" in args:
    t = open(opt("--addrs", "")).read()
    ONLY = set(json.loads(t)) if t.lstrip().startswith("[") else {int(x, 16) for x in t.split()}
sys.path.insert(0, "tools"); import match as M
exe = open(os.path.expanduser(os.environ.get("GTA_EXE", "~/Projects/gta-sa/gta-sa.exe")), "rb").read()
starts = sorted(M._starts() | M.section_ends(exe))
import bisect
def orig_size(a):
    nxt = starts[bisect.bisect_right(starts, a)]
    b = M.exe_bytes(exe, a, nxt - a)
    return len(b.rstrip(b"\xcc").rstrip(b"\x90")) or len(b)
src = {}
for a, s, *_ in M.annotations(): src.setdefault(a, os.path.relpath(s))
rows = []
for l in open(args[0]):
    m = re.match(r"(0x[0-9a-f]+)\s+(?:(PREFIX|LITERAL)\s+|([\d.]+)%\s+)(\S+)", l)
    if not m:
        m2 = re.match(r"(0x[0-9a-f]+)\s+(can't pick|compile failed)\D*?\(([^)]*)\)", l)
        if m2 and (ONLY is None or int(m2[1], 16) in ONLY) and orig_size(int(m2[1], 16)) <= MAX:
            rows.append([m2[1], orig_size(int(m2[1], 16)), "NOPICK" if m2[2] == "can't pick" else "NOCOMPILE", m2[3], src.get(int(m2[1], 16), "")])
        continue
    a = int(m[1], 16)
    if ONLY is not None and a not in ONLY:
        continue
    n = orig_size(a)
    if n <= MAX: rows.append([m[1], n, m[2] or m[3] + "%", m[4], src.get(a, "")])
names = {r[3] for r in rows}
out = subprocess.run(["/opt/homebrew/opt/llvm/bin/llvm-undname"], input="\n".join(r[3] for r in rows) + "\n",
                     capture_output=True, text=True).stdout.splitlines()
out = [x for x in out if x.strip()]
dem, cur = {}, None
for x in out:
    if x in names: cur = x
    elif cur: dem[cur] = x; cur = None
for r in rows:
    d = dem.get(r[3], "")
    q = re.search(r"([\w:~<>]+)\(", d)
    if q: r[3] = q[1]
# android: Class::Method defined in ../gtasa-android-matching
amap = {}
g = subprocess.run(["grep", "-rnoE", r"^[^/ \t].*\b[A-Za-z_]\w*::~?\w+\(", "../gtasa-android-matching/src",
                    "--include=*.cpp"], capture_output=True, text=True).stdout
for l in g.splitlines():
    f, ln, txt = l.split(":", 2)
    k = re.search(r"([A-Za-z_]\w*::~?\w+)\($", txt)
    if k: amap.setdefault(k[1], f"{os.path.relpath(f, '../gtasa-android-matching/src/Code')}:{ln}")
rows.sort(key=lambda r: (r[1], int(r[0], 16)))
with open(OUT, "w") as o:
    o.write("addr\tsize\tscore\tfunction\tsource\tandroid\n")
    for r in rows: o.write("\t".join(map(str, r + [amap.get(r[3], "") if "::" in r[3] else ""])) + "\n")
print(len(rows))
