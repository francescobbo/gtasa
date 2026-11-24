"""Remove annotated functions (annotation + definition, and its declaration in the file's class block) from
unit files and log them in skipped.tsv. usage: python3 -I tools/lowhang/drop.py <reason> <addr>..."""
import re, sys
sys.path.insert(0, "tools")
from match import annotations
reason, addrs = sys.argv[1], {int(a, 16) for a in sys.argv[2:]}
where = {a: src for a, src, *_ in annotations() if a in addrs}
for a, src in where.items():
    ls = open(src).read().split("\n")
    i = next(i for i, l in enumerate(ls) if re.match(rf"\s*//\s*0x{a:x}\b", l))
    j = i + 1
    if not re.search(r"target:", ls[i]):
        depth = 0
        while j < len(ls):
            depth += ls[j].count("{") - ls[j].count("}")
            j += 1
            if depth == 0 and ("}" in ls[j - 1] or ls[j - 1].rstrip().endswith(";")): break
    while j < len(ls) and ls[j] == "" and (i == 0 or ls[i - 1] == ""): j += 1
    defline = " ".join(ls[i + 1:j])
    del ls[i:j]
    m = re.search(r"(\w+)::(~?\w+)\(", defline)
    if m:  # its declaration inside `class X ... };`
        c, f = m.groups()
        s = next((k for k, l in enumerate(ls) if re.match(rf"class {c}\b[^;]*$", l)), None)
        if s is not None:
            e = next(k for k in range(s, len(ls)) if ls[k] == "};")
            for k in range(s, e):
                if re.search(rf"[\s*&]{re.escape(f)}\(", ls[k]) and not ls[k].strip().startswith("//"): del ls[k]; break
    open(src, "w").write("\n".join(ls))
    open("build/lowhang/skipped.tsv", "a").write(f"{a:x}\t-\t-\t{reason}\n")
    print(f"dropped {a:x} from {src}")
