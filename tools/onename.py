"""One name per function: address-tagged alias tokens -> the function's real name. -n = plan only.
--skip FILE: tokens (one per line) to leave alone."""
import sys, os, re, collections, subprocess
ROOT = os.getcwd()
sys.path.insert(0, os.path.join(ROOT, "tools"))
import lint
DRY = "-n" in sys.argv
SKIP = set()
if "--skip" in sys.argv:
    SKIP = set(open(sys.argv[sys.argv.index("--skip") + 1]).read().split())
files = [f for f in subprocess.check_output(["git", "ls-files", "src", "include"], text=True).split()
         if f.endswith((".cpp", ".h", ".c"))]
CLS = re.compile(r"^(?:template\s*<[^>]*>\s*)?(?:struct|class|union)\s+(\w+)[^;]*$")
PLACE = re.compile(r"^(Func|BulkCall|DraftCall|BranchBulkCall|Sub|FUN|Thunk|Vfunc|Method|Call|Fn|Unk|Ctor|Dtor|Construct|Destruct|Draft\w*|Bulk\w*|Stub\w*|Static\w*|Global\w*|Helper|Proc|ThreadProc)\d*$", re.I)
def stem(n): return re.sub(r"(_[0-9a-fA-F]{3,8})+$", "", n)
def tagged(n, a): return (a in n.lower()) or bool(re.search(r"_[0-9a-f]{3,8}$", n)) and stem(n) != n
def real(n): return not PLACE.match(n) and not re.search(r"BulkCall|DraftCall|Draft|Bulk|Stub|Thunk|Unk|Typed|Layout|Vfunc|Func\d|Sub\d", n) and len(n) > 3 and not re.search(r"[0-9a-f]{5,}", n.lower()) and not n.startswith("~")
recs = collections.defaultdict(list)   # addr -> [(name, file, line, cls, isdef)]
classes = set()
for f in files:
    lines = open(f, errors="replace").read().split("\n")
    header = f.startswith("include/")
    cur = None
    for i, l in enumerate(lines):
        m = CLS.match(l)
        if m: cur = m.group(1); classes.add(cur)
        elif l.startswith("};") or (l and not l[0].isspace() and not l.startswith(("//", "#", "{", "public", "private", "protected")) and cur and "(" in l and l.rstrip().endswith(("{", ";")) and not l.startswith("}")):
            if l.startswith("};"): cur = None
        m = lint.FN_ANNOT.match(l)
        if m:
            addr = m.group(1).lstrip("0")
            nxt = next((x for x in lines[i + 1:i + 4] if x.strip()), "")
            if "(" in nxt and not nxt.lstrip().startswith("//"):
                name = lint._fn_name(nxt, True)
                if name:
                    q = re.search(r"(\w+)::~?\w+\s*\(", nxt)
                    recs[addr].append((name, f, i + 1, q.group(1) if q else "", True))
            continue
        m = lint.FN_DECL.match(l)
        if m:
            name = lint._fn_name(m.group("code"), header)
            if name:
                c = cur if l[:1].isspace() else ""
                q = re.search(r"(\w+)::~?\w+\s*\(", m.group("code"))
                recs[m.group("addr").lstrip("0")].append((name, f, i + 1, q.group(1) if q else (c or ""), False))
scope = collections.defaultdict(set)   # (file, cls, name) -> addrs ; ("", cls, name) -> addrs
tok_addr = collections.defaultdict(set)
for a, rs in recs.items():
    for n, f, ln, c, d in rs:
        scope[(f, c, n)].add(a); scope[("", c, n)].add(a); tok_addr[n].add(a)
plan, want, why = {}, {}, collections.Counter()
for a, rs in recs.items():
    names = {n for n, *_ in rs}
    if len(names) < 2: continue
    dn = next((n for n, f, ln, c, d in rs if d), None)
    if dn and real(dn) and not tagged(dn, a): new = dn
    else:
        cands = {stem(n) for n in names if real(stem(n))}
        if len(cands) != 1: why["no single real name"] += 1; continue
        new = cands.pop()
    if new in classes or new.startswith("~") or "operator" in new: why["ctor/dtor/operator"] += 1; continue
    for n in names:
        if n == new or not tagged(n, a) or n in SKIP: continue
        if tok_addr[n] != {a}: why["alias token used for 2 addresses"] += 1; continue
        if n.startswith("~") or n in classes: why["ctor/dtor/operator"] += 1; continue
        clash = False
        for n2, f, ln, c, d in rs:
            if n2 != n: continue
            if scope[("", c, new)] - {a}: clash = True
        if clash: why["new name has another address in that scope"] += 1; continue
        want[n] = (new, a, {c for n2, f, ln, c, d in rs if n2 == n})
tgt = collections.defaultdict(set)
for n, (new, a, cs) in want.items():
    for c in cs: tgt[(c, new)].add(a)
EXF = collections.defaultdict(set)   # token -> files where it stays
if "--exclude" in sys.argv:
    for l in open(sys.argv[sys.argv.index("--exclude") + 1]):
        q = l.split()
        if len(q) == 2: EXF[q[1]].add(q[0])
for n, (new, a, cs) in want.items():
    if any(len(tgt[(c, new)]) > 1 for c in cs): why["two addresses want one name"] += 1; continue
    if "*" in EXF[n]: why["excluded"] += 1; continue
    plan[n] = new
os.makedirs("build/rename", exist_ok=True)
open("build/rename/onename.tsv", "w").write("".join("%s\t%s\n" % kv for kv in sorted(plan.items())))
print(len(plan), "tokens;", dict(why))
if DRY: sys.exit()
rx = re.compile(r"(?<![\w])(" + "|".join(sorted(map(re.escape, plan), key=len, reverse=True)) + r")(?![\w])")
nf = nt = 0
log = open("build/rename/onename.log", "w")
tokfiles = collections.defaultdict(set)
for f in files:
    s = open(f, encoding="latin-1", newline="").read()
    for m in rx.finditer(s): tokfiles[m.group(1)].add(f)
open("build/rename/onename.files", "w").write("".join("%s\t%s\n" % (t, " ".join(sorted(v))) for t, v in tokfiles.items()))
norm = lambda l: re.sub(r"\s+", "", l.split("//")[0])
for f in files:
    s = open(f, encoding="latin-1", newline="").read()
    out, k, seen = [], 0, set()
    for i, l in enumerate(s.split("\n")):
        hit = []
        def rep(m):
            t = m.group(1)
            if f in EXF[t]: return t
            hit.append(t); return plan[t]
        l2 = rx.sub(rep, l)
        if hit:
            k += len(hit)
            for t in hit: log.write("%s\t%d\t%s\t%s\n" % (f, len(out) + 1, t, plan[t]))
        md = lint.FN_DECL.match(l2)
        if md and l2[:1].isspace():
            key = (norm(l2), md.group("addr"))
            if key in seen and hit: continue      # the same member declared twice after the rename
            seen.add(key)
        elif l2.startswith("};"): seen = set()
        out.append(l2)
    if k:
        tmp = f + ".tmp~"; open(tmp, "w", encoding="latin-1", newline="").write("\n".join(out)); os.replace(tmp, f); nf += 1; nt += k
print(nt, "tokens in", nf, "files")
