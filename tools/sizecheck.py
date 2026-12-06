#!/usr/bin/env python3
"""Find classes/structs that are smaller than the original's methods need and are used by value.

Usage: sizecheck.py [--out FILE] [--selftest] [--cached]   (--cached: sizes from the last run's probes)      (default out: build/parallel/sizecheck.txt)

A placeholder struct with an addressed method (`struct CRGBA_46d { void Set(...); // 0x72f340 };`)
links to the original method, which writes the original object's fields. Used by value (a local,
temporary, member, array element, by-value parameter, `new X`), a struct smaller than those
fields gets its neighbours overwritten: on the stack that's the caller's saved EBP.

Per struct:
  ours     sizeof, from a probe that #includes the defining file (src/) or header (include/)
           and emits `sizeof` constants (compiled into build/sizecheck/, nothing else written)
  needed   the highest `this`-relative byte any of its addressed methods touches in the original
           (ecx at entry, followed through register copies; W = some access is a write)
  by value a use of the name that isn't a pointer/reference/scope (first hit file:line listed)
TOO SMALL (exit 1) = by value and ours < needed (writes). `reads` = only reads go past ours.
`member` = the use is a member (`// +0x..`): fine if a pad after it covers the rest and the encloser
is pointer-only; `new` = heap (CTask/CEvent pool news ignore the size). Only the first use is classified.
Methods: annotated definitions (`// 0x…` above `X::f`) and `// 0x…` comments on member
declarations inside the struct body. Not covered: `new`/pool sizes and caller stack slots.
"""
import bisect, collections, glob, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "exe"))
sys.path.insert(0, HERE)
import abicheck, build, match  # noqa: E402

ROOT = match.ROOT
PROBES = os.path.join(ROOT, "build", "sizecheck")
HEAD = re.compile(r"^\s*(?:template\s*<[^>]*>\s*)?(struct|class|union)\s+(?:__declspec\(\w+\)\s+)?(\w+)\s*(?::[^;{]*)?\{")
ADDR_COMMENT = re.compile(r"//\s*0x([0-9a-fA-F]{6})\b")
WIDTH = {"BYTE": 1, "WORD": 2, "DWORD": 4, "QWORD": 8, "TBYTE": 10, "XMMWORD": 16}
MEM = re.compile(r"(?:(\w+) PTR )?(?:ds:)?\[(\w+)(?:\+(0x[0-9a-f]+))?\]")


def strip_comments(text):
    """Blank // and /* */ comments and string literals (keep line structure)."""
    text = re.sub(r'//[^\n]*|/\*.*?\*/|"(?:[^"\\\n]|\\.)*"',
                  lambda m: re.sub(r"[^\n]", " ", m.group(0)) if m.group(0)[0] != '"' else '""', text, flags=re.S)
    return text


def structs(path, text):
    """[(qualified name, line no, body span, [member-decl addresses])] for every struct defined in text."""
    lines = text.splitlines()
    code = strip_comments(text).splitlines()
    out, stack, depth = [], [], 0  # stack: (name, depth at open, line)
    for i, l in enumerate(code):
        m = HEAD.match(l)
        if m and "template" not in l:
            stack.append([m.group(2), depth + l[:l.index("{")].count("{") - l[:l.index("{")].count("}"), i, []])
        if stack and "(" in lines[i] and not re.search(r"\bstatic\b", l):
            a = ADDR_COMMENT.search(lines[i])
            if a and (not HEAD.match(l) or "(" in l[l.index("{"):]):  # one-line `struct X { void f(); }; // 0x…`
                stack[-1][3].append(int(a.group(1), 16))
        for ch in l:
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
                if stack and depth == stack[-1][1]:
                    name, _, start, addrs = stack.pop()
                    q = "::".join([s[0] for s in stack] + [name])
                    out.append((q, start + 1, addrs))
    return out


def by_value(name, texts):
    """First (file, line) using name by value, or None."""
    short = name.split("::")[-1]
    pat = re.compile(r"(?<![\w:~])" + short + r"\b(?!\s*(?:[*&]|::|;|\{|<))")
    for path, code, rawtext in texts:
        rawl = rawtext.splitlines()
        for i, l in enumerate(code.splitlines()):
            raw = rawl[i] if i < len(rawl) else l
            for m in pat.finditer(l):
                before = l[:m.start()]
                if re.search(r"\b(struct|class|union|friend|sizeof\s*\(|typedef char)\s*$", before):
                    continue
                if re.match(r"\s*extern\b", l) or re.search(r";\s*//\s*0x[0-9a-fA-F]+", raw) and "(" not in l:
                    continue  # a global at an original address (build.py links it there), not an allocation
                if re.search(r"\bnew\s*\(.*\)\s*$", before):  # placement new into the caller's memory
                    continue
                if re.match(r"\s*\(", l[m.end():]) and re.search(r"(^|[{;:]|\bexplicit)\s*$", before):
                    continue  # constructor declaration
                if re.search(r"\b(struct|class)\s+" + short + r"\s*:", l):  # used as a base
                    continue
                after = l[m.end():]
                if re.match(r"\s*\(", after) and re.search(r"(::|~)\s*$", before):
                    continue
                return path, i + 1
    return None


def needed(exe, addr, starts):
    """(highest this-relative byte touched + 1, any write past it?) of the original method at addr."""
    i = bisect.bisect_right(starts, addr)
    hi = starts[i] if i < len(starts) else addr + 0x400
    ins = abicheck.decode(match.exe_bytes(exe, addr, min(hi - addr, 0x4000)), addr)
    best, wbest = 0, 0
    seen, todo = set(), [(addr, frozenset({"ecx"}))]
    while todo:
        a, regs = todo.pop()
        while addr <= a < hi and (a, regs) not in seen and a in ins and regs:
            seen.add((a, regs))
            n, mn, ops = ins[a]
            dst, _, src = ops.partition(",")
            for k, part in enumerate((dst, src)):
                for m in MEM.finditer(part):
                    if m.group(2) in regs and mn != "lea":
                        end = int(m.group(3) or "0", 16) + WIDTH.get(m.group(1), 4)
                        best = max(best, end)
                        if k == 0 and mn not in ("cmp", "test", "push", "fld", "fild", "call", "jmp"):
                            wbest = max(wbest, end)
            # register tracking: mov r, this-reg adds r; any other write to a register removes it
            r = dst.strip()
            if re.fullmatch(r"e[a-ds][xip]|e[sd]i|ebp", r) and mn not in ("cmp", "test", "push"):
                regs = regs | {r} if mn == "mov" and src.strip() in regs else regs - {r}
            if mn == "call":
                regs = regs & {"esi", "edi", "ebx", "ebp"}
            if mn == "ret" or (mn == "jmp" and abicheck.target(ops) is None):
                break
            if mn.startswith("j"):
                t = abicheck.target(ops)
                if t is not None:
                    todo.append((t, regs))
                if mn == "jmp":
                    break
            a += n
    return best, wbest


def probe_sizes(target_file, names):
    """{name: sizeof} for names visible after #including target_file; names that don't compile are dropped."""
    os.makedirs(PROBES, exist_ok=True)
    base = os.path.relpath(target_file, ROOT).replace("/", "_").rsplit(".", 1)[0]
    src, obj = os.path.join(PROBES, base + ".cpp"), os.path.join(PROBES, base + ".obj")
    names = list(names)
    for _ in range(6):
        if not names:
            return {}
        body = [f'#include "{build.win(target_file)}"', "#line 100000"]
        body += [f'extern "C" const int abisz_{k} = sizeof({n});' for k, n in enumerate(names)]
        open(src, "w").write("\n".join(body) + "\n")
        parsed, msgs = match.compile_unit(src, build.FLAGS, obj=obj)
        if parsed is not None:
            secs, syms = parsed
            out = {}
            for s in syms:
                m = re.fullmatch(r"_?abisz_(\d+)", s["name"])
                if m and s["sec"] > 0:
                    d = secs[s["sec"] - 1]["data"]
                    out[names[int(m.group(1))]] = int.from_bytes(d[s["value"]:s["value"] + 4], "little")
            return out
        bad = {int(m.group(1)) - 100000 for l in msgs for m in [re.search(r"\((\d+)\)\s*:\s*(?:fatal )?error", l)]
               if m and int(m.group(1)) >= 100000 and os.path.basename(src) in l}
        if not bad:
            return {}  # the file itself doesn't compile
        names = [n for k, n in enumerate(names) if k not in bad]
    return {}


def selftest():
    t = "struct A {\n  void Set(int); // 0x72f340\n  struct B { int f(); // 0x401000\n };\n};\nstruct C { int x; };\n"
    s = {n: (ln, a) for n, ln, a in structs("x", t)}
    assert s == {"A::B": (3, [0x401000]), "A": (1, [0x72f340]), "C": (6, [])}, s
    one = {n: a for n, _, a in structs("x", "struct D { D* Set(int); }; // 0x72f340\n")}
    assert one == {"D": [0x72f340]}, one
    assert by_value("E", [("f", "extern E gE; // 0x1\nstruct E { E(int); };\nvoid* p = new (m) E(1);", "extern E gE; // 0x1\nstruct E { E(int); };\nvoid* p = new (m) E(1);")]) is None
    assert by_value("E", [("f", "void* p = new E(1);", "void* p = new E(1);")]) == ("f", 1)
    assert by_value("E", [("f", "E gE;", "E gE; // 0xb6f028")]) is None
    assert by_value("E", [("f", "return new (CTask::operator new(0x20)) E(1);", "")]) is None
    assert [l.rstrip() for l in strip_comments('a("X x;"); // X y;\nb').splitlines()] == ['a("");', 'b']
    texts = [("f", "void g() { A a; A* p; A::B q; sizeof(A); }\n", "void g() { A a; A* p; A::B q; sizeof(A); }\n")]
    assert by_value("A", texts) == ("f", 1)
    assert by_value("C", texts) is None and by_value("A::B", [("f", "A* p; A::B* q;", "A* p; A::B* q;")]) is None
    assert by_value("C", [("f", "C* f(C v);", "C* f(C v);")]) == ("f", 1)
    print("selftest ok")


def main():
    args = sys.argv[1:]
    if "--selftest" in args:
        return selftest()
    out_path = args[args.index("--out") + 1] if "--out" in args else os.path.join(ROOT, "build", "parallel", "sizecheck.txt")
    exe = open(match.EXE, "rb").read()
    starts = sorted(int(l.split("\t")[0], 16) for l in open(os.path.join(ROOT, "build", "functions.tsv")))
    files = sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.c*"), recursive=True)
                   + glob.glob(os.path.join(ROOT, "include", "**", "*.h"), recursive=True)
                   + glob.glob(os.path.join(ROOT, "src", "**", "*.h"), recursive=True))
    texts = {f: open(f, errors="replace").read() for f in files}
    code = [(f, strip_comments(t), t) for f, t in texts.items()]

    defs = collections.defaultdict(list)  # short name -> [(qualified, file, line, addrs)]
    for f in files:
        for q, ln, addrs in structs(f, texts[f]):
            defs[q.split("::")[-1]].append([q, f, ln, set(addrs)])
    # annotated definitions X::f -> the X visible in that file (defined there, else in include/)
    for addr, src, tgt, prefix in match.annotations():
        m = re.match(r"\?\?[0-9_][0-9A-Z]?(\w+)@@|\?\w+@(\w+)@@", tgt or prefix or "")
        if not m:
            continue
        cls = m.group(1) or m.group(2)
        cand = [d for d in defs.get(cls, []) if d[1] == src] or [d for d in defs.get(cls, []) if d[1].endswith(".h")]
        if cand:
            cand[0][3].add(addr)

    unit_starts, own = abicheck.unit_starts(), abicheck.owners()
    file_lo = {}
    for addr, src, *_ in match.annotations():
        file_lo[src] = min(addr, file_lo.get(src, addr))
    file_owner = {}
    for f, lo in file_lo.items():
        row = unit_starts[bisect.bisect_right(unit_starts, lo) - 1]
        file_owner[f] = next((o for a, b, o in own if a <= row <= b), "?")
    hits = abicheck.first_hits()
    want = collections.defaultdict(list)  # defining file -> qualified names to size
    rows = []
    for short, ds in defs.items():
        for q, f, ln, addrs in ds:
            if not addrs:
                continue
            need = max((needed(exe, a, starts) for a in sorted(addrs)), default=(0, 0))
            if need[0] == 0:
                continue
            want[f].append(q)
            rows.append([q, f, ln, sorted(addrs), need, None])
    probe_for = {}
    for f in want:
        if f.endswith(".h"):  # probe a header through the first src file that includes it (its include path)
            hn = os.path.basename(f)
            inc = next((s for s in files if "/src/" in s and re.search(r'#include\s+"[^"]*\b' + re.escape(hn) + '"', texts[s])), None)
            probe_for[f] = inc or f
        else:
            probe_for[f] = f
    sizes = {}
    cache = os.path.join(PROBES, "sizes.json")
    if "--cached" in args and os.path.exists(cache):  # reuse the last run's probes (debugging the report)
        sizes = {tuple(k.split("|")): v for k, v in json.load(open(cache)).items()}
        want = {}
    for f, names in want.items():
        print("  probe", os.path.relpath(f, ROOT), file=sys.stderr, flush=True)
        got = probe_sizes(probe_for[f], sorted(set(names)))
        for n, v in got.items():
            sizes[(f, n)] = v
    if want:
        json.dump({"|".join(k): v for k, v in sizes.items()}, open(cache, "w"))
    out = []
    for q, f, ln, addrs, (need, wneed), _ in rows:
        ours = sizes.get((f, q))
        if ours is None or ours >= need:
            continue
        # a src/ struct is visible in its own file; a header's everywhere but in files defining their own
        own_def = {d[1] for d in defs[q.split("::")[-1]] if "/src/" in d[1]}
        scope = [c for c in code if c[0] == f] if "/src/" in f else [c for c in code if c[0] not in own_def]
        bv = by_value(q, scope)
        ms = min((hits[a] for a in addrs if a in hits), default=None)
        kind = "TOO SMALL" if bv and wneed > ours else "reads" if bv else "ptr-only"
        if kind == "TOO SMALL":  # the first by-value use decides how bad: a member's room is the encloser's
            use = texts[bv[0]].splitlines()[bv[1] - 1]
            kind = "member" if re.search(r"//\s*\+0x", use) else "new" if re.search(r"\bnew\s+" + q.split("::")[-1] + r"\b", use) else kind
        owner = file_owner.get(f, "shared header" if f.endswith(".h") else "?")
        out.append((ms if ms is not None else 10 ** 9, kind, q, f, ln, ours, need, wneed, addrs, bv, owner))
    order = ["TOO SMALL", "member", "new", "reads", "ptr-only"]
    out.sort(key=lambda r: (order.index(r[1]), r[0]))
    c = collections.Counter(r[1] for r in out)
    lines = [f"# sizecheck: {len(rows)} structs with addressed methods, {len(sizes)} sized; "
             f"TOO SMALL {c['TOO SMALL']}, member {c['member']}, new {c['new']}, reads-only {c['reads']}, pointer-only {c['ptr-only']}"]
    for ms, kind, q, f, ln, ours, need, wneed, addrs, bv, owner in out:
        hit = f"{ms} ms" if ms < 10 ** 9 else "not hit"
        use = f"{os.path.relpath(bv[0], ROOT)}:{bv[1]}" if bv else "-"
        lines.append(f"{kind:9}  {hit:>9}  {q}  {os.path.relpath(f, ROOT)}:{ln}  ours {ours:#x}, original needs {need:#x}"
                     f" (writes to {wneed:#x})  methods {','.join(hex(a) for a in addrs[:4])}  by value {use}  owner {owner}")
    open(out_path, "w").write("\n".join(lines) + "\n")
    print(lines[0])
    print("written", os.path.relpath(out_path, ROOT))
    sys.exit(1 if c["TOO SMALL"] else 0)


if __name__ == "__main__":
    main()
