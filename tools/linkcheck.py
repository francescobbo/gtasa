"""Names our code uses that none of our units defines, as a link without the original exe sees them (the 64-bit
port links src/ alone: each of these is an undefined symbol there).

Reads build/exe/unresolved.tsv, which python3 -I tools/exe/build.py writes (run it first). Kinds:
  code         a game function (0x401000-0x77d704) we call but do not define under this name and signature:
               not written yet, or declared under another name / with another signature than its definition
  data         a game global we use but do not define under this name and type
  code-noaddr  a function name with no address at all (no `// 0x` anywhere)
  data-noaddr  the same for data
  crt-code     a CRT function under a name the CRT does not have (a placeholder or a wrong prototype)
  lib-code     RenderWare / D3DX / QuickTime code: the port supplies it (counted, never a failure)
RenderWare data declared in include/rw_api.h under its SDK name is the library's: not listed.

Usage: python3 -I tools/linkcheck.py [--kind KIND] [--update-baseline]
       python3 -I tools/linkcheck.py --file src/X.cpp...   after ./match --file X: the names X's fresh object
           (build/match/) uses that no object defines (build/exe/obj + build/match) and no library resolves
Exit 1 if a kind has more names than tools/linkcheck-baseline.txt allows."""
import collections, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TSV = os.path.join(ROOT, "build/exe/unresolved.tsv")
BASE = os.path.join(ROOT, "tools/linkcheck-baseline.txt")
KINDS = ["code", "data", "code-noaddr", "data-noaddr", "crt-code"]


def ident(name):
    """The identifier of a mangled or C name: ?Foo@CBar@@... -> CBar::Foo, _foo -> foo."""
    if name.startswith("?"):
        m = re.match(r"\?([^@]+)@((?:[^@]+@)*)@", name)
        if m:
            scope = [x for x in m.group(2).split("@") if x]
            return "::".join(reversed(scope)) + ("::" if scope else "") + m.group(1)
        return name
    return re.sub(r"@\d+$", "", name[1:] if name.startswith("_") else name)


def nm(path):
    """(defined, undefined) external names of a COFF object."""
    import subprocess
    out = subprocess.run(["llvm-nm", path], capture_output=True, text=True).stdout
    d, u = set(), set()
    for l in out.splitlines():
        p = l.split()
        if len(p) == 2 and p[0] == "U":
            u.add(p[1])
        elif len(p) == 3 and p[1] in "TDBRCV" and not p[2].startswith("$"):
            d.add(p[2])
    return d, u


def check_files(files, rows):
    import glob
    objs = {}
    for o in glob.glob(os.path.join(ROOT, "build/exe/obj/*.obj")):
        objs[os.path.basename(o)] = o
    for o in glob.glob(os.path.join(ROOT, "build/match/*.obj")):  # fresher: ./match --file
        objs["match:" + os.path.basename(o)] = o
    defined = set()
    for o in objs.values():
        defined |= nm(o)[0]
    lib = set(open(os.path.join(ROOT, "build/exe/libnames.txt")).read().split())
    lib |= {n for _, n, _ in rows.get("lib-code", [])}
    lib |= {"__fltused", "__chkstk", "__alloca_probe", "___security_cookie"}  # compiler/linker helpers
    bad = 0
    for f in files:
        obj = os.path.join(ROOT, "build/match", "src_" + os.path.splitext(f[4:] if f.startswith("src/") else f)[0].replace("/", "_").lower() + ".obj")
        if not os.path.exists(obj):
            print(f"{f}: no {os.path.relpath(obj, ROOT)}: run ./match --file {f}")
            bad += 1
            continue
        own_d, own_u = nm(obj)
        left = sorted(n for n in own_u - defined - own_d - lib if not n.startswith("__imp_"))
        for n in left:
            print(f"{f}: {ident(n):50} {n}")
        bad += len(left)
    print(f"{bad} unresolved name(s)")
    sys.exit(1 if bad else 0)


def main():
    if not os.path.exists(TSV):
        sys.exit("no build/exe/unresolved.tsv: run python3 -I tools/exe/build.py first")
    sdk = set(re.findall(r"\b(\w+)\s*;\s*//\s*0x", open(os.path.join(ROOT, "include/rw_api.h")).read()))
    rows = collections.defaultdict(list)
    for line in open(TSV):
        kind, addr, name, users = line.rstrip("\n").split("\t")
        if kind == "data" and ident(name) in sdk:
            continue
        rows[kind].append((addr, name, users))
    args = sys.argv[1:]
    if "--file" in args:
        return check_files(args[args.index("--file") + 1:], rows)
    if "--kind" in args:
        k = args[args.index("--kind") + 1]
        for addr, name, users in sorted(rows[k], key=lambda r: (r[0], r[1])):
            print(f"{addr or '-':10} {ident(name):50} {name}  [{users}]")
        return
    base = {}
    if os.path.exists(BASE):
        for l in open(BASE):
            if l.strip() and not l.startswith("#"):
                k, n = l.split()
                base[k] = int(n)
    if "--update-baseline" in args:
        with open(BASE, "w") as f:
            f.write("# tools/linkcheck.py: undefined names per kind (lower only)\n")
            for k in KINDS:
                f.write(f"{k} {len(rows[k])}\n")
        print("baseline written")
        return
    bad = False
    for k in KINDS:
        n, b = len(rows[k]), base.get(k)
        note = "" if b is None else f"  (baseline {b})" + ("  <-- MORE THAN THE BASELINE" if n > b else "  (lower: run --update-baseline)" if n < b else "")
        bad |= b is not None and n > b
        print(f"{k:12} {n:5}{note}")
    print(f"{'lib-code':12} {len(rows['lib-code']):5}  (supplied by the port)")
    sys.exit(1 if bad else 0)


main()
