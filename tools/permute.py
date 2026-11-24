#!/usr/bin/env python3
"""Random source permuter for one annotated function.

Usage: permute.py <addr> [--workers N] [--minutes M] [--seed S]

Takes the function annotated `// 0x<addr>` in src/, applies random source rewrites
(reorder statements/declarations, swap operands, flip comparisons, move declarations,
rewrite compound assignments, ...), compiles each variant with the project compiler and
scores it against the original: score = number of differing instructions (0 = MATCH).
Rewrites need not preserve meaning – a byte-identical result is equivalent by definition.

Never edits src/. Best variants are written to build/perm/<addr>/best_<score>.cpp.
Keep a persistent wineserver for speed: `WINEPREFIX=$PWD/prefix wineserver -p`.
"""
import difflib, os, random, re, sys, time
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match as M

ROOT = M.ROOT
EXE = open(M.EXE, "rb").read()


def original_bytes(addr):
    """The original function's bytes: Ghidra's size from build/functions.tsv, trailing int3 padding trimmed."""
    for l in open(os.path.join(ROOT, "build", "functions.tsv")):
        a, size, _ = l.split("\t")
        if int(a, 16) == addr:
            return bytes(M.exe_bytes(EXE, addr, int(size))).rstrip(b"\xcc")
    sys.exit(f"{addr:#x} not in build/functions.tsv")


# ---------------------------------------------------------------- source handling

def locate(addr):
    """Return (src, target, prefix, head, sig, body, tail) for the annotated function."""
    hit = [x for x in M.annotations() if x[0] == addr]
    if not hit:
        sys.exit(f"no annotation for {addr:#x}")
    _, src, target, prefix = hit[0]
    lines = open(src).read().split("\n")
    a = next(i for i, l in enumerate(lines) if M.ANNOT.match(l) and int(M.ANNOT.match(l).group(1), 16) == addr)
    s = next(i for i in range(a + 1, len(lines)) if lines[i].strip() and not lines[i].strip().startswith("//"))
    e = next(i for i in range(s + 1, len(lines)) if lines[i] == "}")
    return src, target, prefix, lines[:s + 1], lines[s + 1:e], lines[e:]


CTRL = re.compile(r"^\s*(if|else|while|for|do|return|break|continue|switch|case|default)\b|[{}]")
DECL = re.compile(r"^(\s*)(?!(?:return|delete|goto|else|case|throw)\b)([A-Za-z_][\w:]*\s*\*?)\s+(\w+)\s*(=\s*[^;]+)?;\s*$")
SIMPLE = re.compile(r"^\s*[^\s].*;\s*$")


def simple(l):
    return bool(SIMPLE.match(l)) and not CTRL.search(l)


def indent(l):
    return len(l) - len(l.lstrip())


# ---------------------------------------------------------------- mutations

def m_swap_adjacent(b):
    idx = [i for i in range(len(b) - 1) if simple(b[i]) and simple(b[i + 1]) and indent(b[i]) == indent(b[i + 1])]
    if not idx:
        return None
    i = random.choice(idx)
    b[i], b[i + 1] = b[i + 1], b[i]
    return b


def m_move_decl(b):
    """Move a top-level declaration to just before its first use (or back to the top)."""
    decls = [i for i, l in enumerate(b) if DECL.match(l) and indent(l) == 4]
    if not decls:
        return None
    i = random.choice(decls)
    name = DECL.match(b[i]).group(3)
    uses = [j for j in range(len(b)) if j != i and re.search(rf"\b{name}\b", b[j])]
    if not uses:
        return None
    line = b.pop(i)
    j = uses[0] - (1 if uses[0] > i else 0)
    if random.random() < 0.5:
        b.insert(j, " " * indent(b[j]) + line.strip())
    else:
        b.insert(random.randint(0, j), line)
    return b


COMM = re.compile(r"([\w.\->\[\]()]+)\s*(==|!=|\+|\*|&|\|)\s*([\w.\->\[\]]+)")
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
REL = re.compile(r"([\w.\->\[\]]+)\s*(<=|>=|<|>)\s*([\w.\->\[\]]+)")


def m_swap_operands(b):
    cands = [(i, m) for i, l in enumerate(b) for m in COMM.finditer(l) if "#" not in l and "->" not in m.group(2)]
    if not cands:
        return None
    i, m = random.choice(cands)
    l = b[i]
    b[i] = l[:m.start()] + f"{m.group(3)} {m.group(2)} {m.group(1)}" + l[m.end():]
    return b


def m_flip_relation(b):
    cands = [(i, m) for i, l in enumerate(b) for m in REL.finditer(l)
             if not re.search(r"<\w+>", l) and "->" not in m.group(0)[len(m.group(1)):len(m.group(1)) + 3]]
    if not cands:
        return None
    i, m = random.choice(cands)
    l = b[i]
    b[i] = l[:m.start()] + f"{m.group(3)} {FLIP[m.group(2)]} {m.group(1)}" + l[m.end():]
    return b


def m_compound(b):
    """a op= b  <->  a = a op b"""
    cands = [i for i, l in enumerate(b) if re.search(r"[\w\]]\s*[-+*&|]=\s*", l) or re.search(r"(\w+) = \1 [-+*&|] ", l)]
    if not cands:
        return None
    i = random.choice(cands)
    l = b[i]
    m = re.search(r"([\w.\->\[\]]+)\s*([-+*&|])=\s*(.+);", l)
    if m:
        b[i] = l[:m.start()] + f"{m.group(1)} = {m.group(1)} {m.group(2)} {m.group(3)};" + l[m.end():]
        return b
    m = re.search(r"(\w+) = \1 ([-+*&|]) (.+);", l)
    if m:
        b[i] = l[:m.start()] + f"{m.group(1)} {m.group(2)}= {m.group(3)};" + l[m.end():]
        return b
    return None


def m_temp(b):
    """Hoist a member read (m_xxx) used in a simple statement into a local just before it."""
    cands = [(i, m) for i, l in enumerate(b) for m in re.finditer(r"\bm_\w+\b(?!\s*[-+*&|]?=[^=])", l)
             if simple(l) or l.strip().startswith("if")]  # reads only, not assignment targets
    if not cands:
        return None
    i, m = random.choice(cands)
    name = f"t{random.randint(0, 999)}"
    b.insert(i, " " * indent(b[i]) + f"unsigned {name} = {m.group(0)};")
    b[i + 1] = b[i + 1][:m.start()] + name + b[i + 1][m.end():]
    return b


def m_swap_any_decls(b):
    decls = [i for i, l in enumerate(b) if DECL.match(l)]
    if len(decls) < 2:
        return None
    i, j = random.sample(decls, 2)
    if indent(b[i]) != indent(b[j]):
        return None
    b[i], b[j] = b[j], b[i]
    return b


def m_ternary_temp(b):
    """x < y ? x : y  ->  local min variable (or back)."""
    cands = [(i, m) for i, l in enumerate(b) for m in re.finditer(r"(\w+) < (\w+) \? \1 : \2", l)]
    if not cands:
        return None
    i, m = random.choice(cands)
    name = f"n{random.randint(0, 999)}"
    b.insert(i, " " * indent(b[i]) + f"unsigned {name} = {m.group(0)};")
    b[i + 1] = b[i + 1][:m.start()] + name + b[i + 1][m.end():]
    return b


MUTATIONS = [m_swap_adjacent, m_move_decl, m_swap_operands, m_flip_relation, m_compound, m_temp,
             m_swap_any_decls, m_ternary_temp]
WEIGHTS = [4, 3, 3, 2, 1, 1, 2, 1]


def mutate(body, n=None):
    b = list(body)
    for _ in range(n or random.choice([1, 1, 1, 2, 2, 3])):
        for _ in range(10):
            r = random.choices(MUTATIONS, WEIGHTS)[0](list(b))
            if r is not None:
                b = r
                break
    return b


# ---------------------------------------------------------------- scoring

ORIG = {}
BRANCH = re.compile(r"^(j\w+|call|loop\w*)\s+0x[0-9a-f]+$")


def normalize(lines):
    """Instruction text without raw bytes; branch/call targets and absolute addresses blanked,
    so a size change early in the function doesn't make every later branch differ."""
    out = []
    for l in lines:
        ins = l.split("\t")[-1].strip()
        if BRANCH.match(ins):
            ins = ins.split()[0] + " T"
        ins = re.sub(r"0x[0-9a-f]{6,}", "A", ins)
        if ins.startswith("lea    esp,[esp+0x0]") or ins == "nop":
            continue  # alignment padding
        out.append(ins)
    return out


def score_source(job):
    """Compile a full unit text, return (score, body) – lower is better, 0 = MATCH."""
    addr, text, target, prefix, wid, body, unit_name = job
    if addr not in ORIG:
        ORIG[addr] = original_bytes(addr)
    d = os.path.join(ROOT, "build", "perm", f"{addr:x}", f"w{wid}")
    os.makedirs(d, exist_ok=True)
    src = os.path.join(d, unit_name)
    open(src, "w").write(text)
    obj = os.path.join(d, "out.obj")
    parsed, _ = M.compile_unit(src, M.DEFAULT_FLAGS, obj=obj)
    if parsed is None:
        return 10 ** 6, body
    got = M.extract(addr, parsed, target, prefix, EXE)
    if isinstance(got, str):
        return 10 ** 6, body
    mine, _, _, _ = got
    theirs = ORIG[addr]  # full original, so a shorter/longer variant can't look like a match
    if bytes(mine) == theirs:
        return 0, body
    a = normalize(M.disasm(theirs, addr))
    b = normalize(M.disasm(bytes(mine), addr))
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    diff = sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in sm.get_opcodes() if op != "equal")
    return max(diff, 1), body


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    addr = int(args[0], 16)
    opt = lambda k, d: type(d)(args[args.index(k) + 1]) if k in args else d
    workers, minutes, seed = opt("--workers", os.cpu_count() or 4), opt("--minutes", 10.0), opt("--seed", 0)
    random.seed(seed or None)
    src, target, prefix, head, body, tail = locate(addr)
    unit = os.path.basename(src)  # variants compile from build/; units include only from include/ (/I)

    def text_for(b):
        return "\n".join(head + b + tail)

    out = os.path.join(ROOT, "build", "perm", f"{addr:x}")
    os.makedirs(out, exist_ok=True)
    with ProcessPoolExecutor(workers) as pool:
        base, _ = pool.submit(score_source, (addr, text_for(body), target, prefix, 0, body, unit)).result()
        print(f"{addr:#x} start score {base} ({workers} workers, {minutes} min)", flush=True)
        if base >= 10 ** 6:
            sys.exit("baseline does not compile")
        beam = [(base, body)]
        best = base
        seen = {"\n".join(body)}
        t0, evals = time.time(), 0
        while time.time() - t0 < minutes * 60 and best > 0:
            jobs = []
            for w in range(workers):
                parent = random.choice(beam)[1] if random.random() < 0.8 else beam[0][1]
                child = mutate(parent)
                key = "\n".join(child)
                if key in seen:
                    continue
                seen.add(key)
                jobs.append((addr, text_for(child), target, prefix, w, child, unit))
            for sc, b in pool.map(score_source, jobs):
                evals += 1
                if sc <= beam[-1][0] or len(beam) < 8:
                    beam.append((sc, b))
                    beam.sort(key=lambda x: x[0])
                    del beam[8:]
                if sc < best:
                    best = sc
                    path = os.path.join(out, f"best_{sc}.cpp")
                    open(path, "w").write("\n".join(b) + "\n")
                    print(f"  {time.time() - t0:6.0f}s  {evals:6} evals  score {sc}  -> {path}", flush=True)
                    if sc == 0:
                        break
        rate = evals / max(time.time() - t0, 1)
        print(f"done: best {best}, {evals} evals, {rate:.1f}/s", flush=True)


if __name__ == "__main__":
    main()
