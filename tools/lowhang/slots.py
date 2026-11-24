import sys, re, subprocess, collections
root, = sys.argv[1:2]
rows = [l.rstrip("\n").split("\t") for l in open("build/classes.tsv").readlines()[1:]]
cls = {r[0]: r for r in rows}
fam = [r for r in rows if r[0] == root or root in r[3].split(",")]
asm = {}
for l in open("build/lowhang/candidates.tsv").readlines()[1:]:
    p = l.rstrip("\n").split("\t"); asm[int(p[0],16)] = p[8]
per = collections.defaultdict(collections.Counter)
for r in fam:
    for i, x in enumerate(filter(None, r[5].split(","))):
        if x.startswith("*"): continue
        a = int(x, 16)
        b = asm.get(a, "?big/other")
        # summarise: return reg + ret imm
        rets = set(re.findall(r"ret (0x[0-9a-f]+)", b)) or ({"0"} if "ret" in b else {"?"})
        r_ = "al" if re.search(r"\b(al|setne al|sete al)\b", b) else "fl" if "fld" in b else "eax" if "eax" in b else "-"
        per[i][f"ret{','.join(sorted(rets))}/{r_}"] += 1
for i in sorted(per):
    print(i, dict(per[i].most_common(6)))
