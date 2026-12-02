#!/usr/bin/env python3
"""c2scope (MSVC back-end tracer, ported to our c2.dll 16.00) for one function by address, or a scan.

Usage: c2.py <addr> slots [--src FILE] [--search] [ARGS]     stack-slot colouring vs the original (writes snap.json)
       c2.py <addr> want [--src FILE] [--want W ...]  slotwant: --diag by default, else levers for the wants
       c2.py <addr> what [--snap P] EDIT ...     what-if on the last `slots` snapshot (no compile)
       c2.py <addr> regmap [ARGS]                per-variable registers / x87 st(i) vs the original
       c2.py <addr> regs [--src FILE] [ARGS]     register allocator trace (writes rsnap.json)
       c2.py <addr> reg-blame VAR [--src FILE] [--depth 2]   each live range of VAR that missed ebx/esi/edi: which
                                                 earlier pop took each missing register while interfering with it,
                                                 its defining IL, then the same for that taker (rsnap.json)
       c2.py <addr> lod-why A B [--src FILE] [--all]   why element A is live at a definition of B (c2lod.py:
                                                 the def site, how A became live there, the path)
       c2.py <addr> layout [--src FILE] [--around SYM|LINE|LO-HI] [--blocks]   block placement per pass, block
                                                 weights (informational: no non-PGO layout pass reads them), the
                                                 FgCodeMotion moves/inversions (c2layout.py)
       c2.py <addr> pas-why A [B] [--src FILE]   which points-at sets hold A (and B) and why: the last
                                                 address-taken block's group becomes every throwing call's source (c2pas.py)
       c2.py <addr> use-audit [--src FILE] [--elided | --off OFF[,OFF] | --elem NAME]   every AddStackElement count
                                                 (always +1) against our listing's refs (c2uses.py)
       c2.py <addr> il [--src FILE] [ARGS]       compiler IL at pass entry; --at PASS[,PASS] and --grep RE filter it
       c2.py <addr> colours [--src FILE] [--col C] [--elem RE] [--min-size N]   every frame colour in final order:
                                                 offset, size, uses, sort key, members, the element that opened
                                                 it and, per older colour it could have joined by size, the
                                                 members that blocked it (live at each other's definition);
                                                 --elem: the same question for any element
       c2.py <addr> slotdiff [--src FILE] [--off -0x28,-0x2c]   per colour: the original's refs to its range, ours,
                                                 c2's uses (fpp_elided = uses our listing lost), sort key, opener,
                                                 status (original offset of its members); --off: the instructions
                                                 and members that disagree at those offsets
       c2.py <addr> slotscore FILE... [-e RE]     per variant file (compiled with the slots trace, in parallel): colours,
                                                 T, elements at the original's offset; -e: rows of the per-element
                                                 ours/original offset table whose name matches RE
       c2.py scan [--min PCT] [--limit N] [--from MATCH_OUT]   non-matching functions >= PCT % (default 90) whose aligned
                                                 code differs only in stack offsets or only in registers

The source file, mangled name and flags come from the function's annotation, as in ./match; the original is
read from the exe. c2scope lives in ~/Projects/c2scope (override: C2SCOPE=...), see its docs/c2/port-1600.md.
Outputs go to build/c2/<addr>/; the scan writes build/c2/scan.tsv.
"""
import os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match as M  # noqa: E402
import stackmap as SM  # noqa: E402

C2 = os.path.expanduser(os.environ.get("C2SCOPE", "~/Projects/c2scope"))
EXE = os.path.expanduser(os.environ.get("GTA_EXE", "~/Projects/gta-sa/gta-sa.exe"))
FLAGS = (M.DEFAULT_FLAGS + " /I" + os.path.join(M.ROOT, "include")).split()
OUT = os.path.join(M.ROOT, "build", "c2")


def resolve(addr, variant=None):
    """(src, mangled name) of the annotated function at addr."""
    src, target, prefix = SM.find(addr)
    if variant is not None:
        src = variant
    parsed, msgs = M.compile_unit(src, M.DEFAULT_FLAGS)
    if parsed is None:
        sys.exit("\n".join(msgs))
    got = M.extract(addr, parsed, target, prefix, open(EXE, "rb").read())
    if isinstance(got, str):
        sys.exit(got)
    return src, got[3]["name"]


def c2run(tool, *args, capture=False):
    cmd = ["uv", "run", "python", f"tools/{tool}", "--c2", "16.00", *args]
    if capture:
        return subprocess.run(cmd, cwd=C2, capture_output=True, text=True)
    return subprocess.call(cmd, cwd=C2)


def orig_s(addr, d):
    """The original's disassembly in c2scope's orig.s format (regmap compares against it)."""
    p = os.path.join(d, "orig.s")
    if not os.path.exists(p):
        code = ("import sys; sys.path.insert(0,'tools'); import c2slots; "
                f"open({p!r},'w').write(''.join('%x %s %s\\n'%i for i in c2slots.read_orig(None,{EXE!r},{addr:#x})))")
        subprocess.check_call(["uv", "run", "python", "-c", code], cwd=C2)
    return p


def one(addr, mode, rest):
    d = os.path.join(OUT, f"{addr:x}")
    os.makedirs(d, exist_ok=True)
    img = ["--image", EXE, "--va", f"{addr:x}"]
    if mode == "what":
        snap = os.path.join(d, "snap.json")
        if "--snap" in rest:
            i = rest.index("--snap")
            snap = os.path.abspath(rest[i + 1])
            del rest[i:i + 2]
        return c2run("c2slots.py", "what", snap, *rest)
    variant = None
    if mode in ("slots", "want", "regs", "il", "colours", "slotdiff", "reg-blame", "lod-why", "layout", "use-audit", "pas-why") and "--src" in rest:
        i = rest.index("--src")
        if i + 1 == len(rest) or rest[i + 1].startswith("--"):
            sys.exit("--src requires a source file")
        variant = os.path.abspath(rest[i + 1])
        del rest[i:i + 2]
    src, fn = resolve(addr, variant)
    if mode == "il":
        return c2run("c2trace.py", "il", src, "--func", fn, *rest, "--", *FLAGS)
    if mode == "slots":
        return c2run("c2trace.py", "slots", src, "--func", fn, *img, "--export", os.path.join(d, "snap.json"),
                     *rest, "--", *FLAGS)
    if mode == "want":
        want = rest if "--want" in rest else ["--diag", *rest]
        return c2run("slotwant.py", src, "--func", fn, *img, "--keep", os.path.join(d, "slotwant"), *want,
                     "--", *FLAGS)
    if mode == "regmap":
        return c2run("c2trace.py", "regmap", src, "--func", fn, "--asm-vs", orig_s(addr, d), "--asm-func", fn,
                     *rest, "--", *FLAGS)
    if mode == "colours":
        return colours(addr, src, fn, img, d, rest)
    if mode == "layout":
        return c2run("c2layout.py", src, "--func", fn, *rest, "--asm-vs", orig_s(addr, d), "--", *FLAGS)
    if mode == "pas-why":
        return c2run("c2pas.py", src, "--func", fn, *rest, "--", *FLAGS)
    if mode == "use-audit":
        return c2run("c2uses.py", src, "--func", fn, *rest, "--", *FLAGS)
    if mode == "lod-why":
        return c2run("c2lod.py", src, "--func", fn, *rest, "--", *FLAGS)
    if mode == "reg-blame":
        return reg_blame(src, fn, d, rest, variant is not None)
    if mode == "slotdiff":
        return slotdiff(addr, src, fn, img, d, rest)
    if mode == "slotscore":
        return slotscore(addr, fn, rest)
    if mode == "regs":
        return c2run("c2trace.py", "regs", src, "--func", fn, "--export", os.path.join(d, "rsnap.json"), *rest,
                     "--", *FLAGS)
    sys.exit(__doc__)


def colours(addr, src, fn, img, d, rest):
    """Who opened each stack colour and why its opener could not join an older one (from c2trace's snapshot)."""
    import json
    opt = lambda k, dflt=None: rest[rest.index(k) + 1] if k in rest else dflt
    snap = os.path.join(d, "colours_snap.json")
    r = c2run("c2trace.py", "slots", src, "--func", fn, *img, "--export", snap, "--", *FLAGS, capture=True)
    if r.returncode or not os.path.exists(snap):
        sys.exit(r.stdout[-2000:] + r.stderr[-2000:])
    s = json.load(open(snap))
    el = {int(k): v for k, v in s["elems"].items()}
    cols = s["obs"]["cols"]
    of = {m[0]: c["c"] for c in cols for m in c["members"]}
    size = lambda c: max(el[m[0]]["size"] for m in c["members"])
    uses = lambda c: sum(el[m[0]]["uses"] for m in c["members"])
    name = lambda e: e["name"] or "#%d" % e["idx"]
    minsz = int(opt("--min-size", 1))
    # Tries use creation IDs. The offset events number the same colours in final frame order.
    visits = {v["idx"]: v for v in s["obs"]["run"]}
    visited_at = {e: i for i, e in enumerate(visits)}
    by_creation = {v["res"][1]: of[e] for e, v in visits.items() if v["res"] and e in of}
    if not s["obs"]["undo"]:
        by_creation.update((i, of[e]) for i, e in enumerate(s["params"]) if e in of)
    by_position = {c["c"]: c for c in cols}

    def blockers(e):
        """Size-compatible colours actually tried, with the members present at this visit."""
        out = []
        visit = visits.get(e)
        if visit is None:
            return out
        for kind, made, width in visit["tries"]:
            if width is not None and el[e]["size"] > (width if kind == "p" else 2 * width):
                continue
            if made not in by_creation:
                out.append("    vs creation ID %d: final colour unavailable in trace" % made)
                continue
            c = by_position[by_creation[made]]
            if visit["res"] == [kind, made]:
                reason = "joined"
            else:
                bad = [name(el[m]) for m, _ in c["members"] if visited_at.get(m, -1) < visited_at[e]
                       and (el[e]["never"] or el[m]["never"] or m in (el[e]["lod"] or ()) or e in (el[m]["lod"] or ()))]
                reason = "blocked by " + ", ".join(bad) if bad else "rejected (no recorded live conflict)"
            out.append("    vs c%-2d %5d (%s): %s" % (c["c"], c["base"], name(el[c["members"][0][0]]), reason))
        return out

    if "--elem" in rest:
        pat = re.compile(opt("--elem"))
        for e in sorted(i for i in el if pat.search(name(el[i]))):
            if e not in of:
                continue
            print("%s (size %d, uses %d) in c%d:" % (name(el[e]), el[e]["size"], el[e]["uses"], of[e]))
            print("\n".join(blockers(e)) or "    (no size-compatible colour tried)")
        return
    want = opt("--col")
    print("  c   off size uses   key   n  opener (size, uses)")
    for c in sorted(cols, key=lambda c: -c["base"]):
        if size(c) < minsz or (want is not None and c["c"] != int(want)):
            continue
        op = el[c["members"][0][0]]
        print("%3d %5d %4d %4d %5d %3d  %s (%d, %d)" % (c["c"], c["base"], size(c), uses(c), 1000 * uses(c) // size(c),
                                                     len(c["members"]), name(op), op["size"], op["uses"]))
        if want is not None or "--why" in rest:
            print("\n".join(blockers(op["idx"])) or "    (no size-compatible colour tried)")


def slotdiff(addr, src, fn, img, d, rest):
    """Per stack colour: the original's references to its range, ours, c2's use count (what stackpack sorted by)."""
    import collections, json
    snap = os.path.join(d, "snap.json")
    r = c2run("c2trace.py", "slots", src, "--func", fn, *img, "--export", snap, "--quiet", "--", *FLAGS, capture=True)
    if r.returncode or not os.path.exists(snap):
        sys.exit(r.stdout[-2000:] + r.stderr[-2000:])
    s = json.load(open(snap))
    el, lst = s["elems"], s["listing"]
    SM.ADDR, SM.ORIG = addr, SM.orig_bytes(addr)
    _, target, prefix = SM.find(addr)
    a, err = SM.analyse(src, target, prefix, tag="slotdiff")
    if err:
        sys.exit(err)
    ours_sym = SM.our_syms(a)
    disp = lambda ins: [int(x, 16) for x in SM.EBP.findall(ins)]
    orig_refs = collections.Counter(o for _, ins in a["orig"] for o in disp(ins))
    # every aligned instruction pair: original VA, original stack offsets, our listing name, source line
    pairs = []
    for op, i1, i2, j1, j2 in a["sm"].get_opcodes():
        if op == "equal":
            for k in range(i2 - i1):
                _, nm, line = ours_sym.get(j1 + k, (None, None, 0))
                pairs.append((addr + a["orig"][i1 + k][0], a["orig"][i1 + k][1], disp(a["orig"][i1 + k][1]), nm, line))
    lname = lambda m: (lst.get(str(m)) or {}).get("lname")
    where = collections.defaultdict(collections.Counter)  # our listing name -> original offsets it is aligned with
    for _, _, offs, nm, _ in pairs:
        if nm and len(offs) == 1:
            where[nm][offs[0]] += 1
    name = lambda m: el[str(m)]["name"] or lname(m) or "#%d" % m
    rows = []
    for c in s["obs"]["cols"]:
        ms = [m for m, _ in c["members"]]
        size = max(el[str(m)]["size"] for m in ms)
        uses = sum(el[str(m)]["uses"] for m in ms)
        refs = sum((lst.get(str(m)) or {}).get("lrefs") or 0 for m in ms)
        lo = c["base"]
        orefs = sum(n for o, n in orig_refs.items() if lo <= o < lo + size)
        votes = sum((where[lname(m)] for m in ms if lname(m)), collections.Counter())
        top = votes.most_common(1)
        status = "?" if not top else "same" if lo <= top[0][0] < lo + size else "orig -%#x" % -top[0][0]
        rows.append((lo, size, orefs, refs, uses, uses - refs, 1000 * uses // size, name(ms[0]), status, c, ms))
    print(" off      size orig_refs ours_refs c2_uses fpp_elided   key  opener                   status")
    for lo, size, orefs, refs, uses, fpp, key, op, status, c, ms in sorted(rows, key=lambda r: -r[0]):
        print("-%#-8x %4d %9d %9d %7d %10d %5d  %-24s %s" % (-lo, size, orefs, refs, uses, fpp, key, op, status))
    if "--off" not in rest:
        return
    for want in [int(x, 16) for x in rest[rest.index("--off") + 1].split(",")]:
        row = next((r for r in rows if r[0] <= want < r[0] + r[1]), None)
        print("\n## -%#x: %s" % (-want, "our colour c%d at -%#x, %d members" % (row[9]["c"], -row[0], len(row[10]))
                                  if row else "no colour of ours covers it"))
        ours = {lname(m) for m in row[10]} if row else set()
        print("original instructions at -%#x (%d) whose aligned instruction of ours is not in that colour:" % (-want, orig_refs[want]))
        for va, ins, offs, nm, line in pairs:
            if want in offs and nm not in ours:
                print("  %#x  %-40s ours: %s line %s" % (va, ins, nm or "(no stack symbol)", line))
        if row:
            print("members of our colour aligned with another original offset (#idx name uses line: original offsets):")
            for m in row[10]:
                v = where.get(lname(m), collections.Counter())
                if v and set(v) != {want}:
                    print("  #%-4d %-24s %3d  L%-5s %s" % (m, name(m), el[str(m)]["uses"], (lst.get(str(m)) or {}).get("line"),
                                                       ", ".join("-%#x x%d" % (-o, n) for o, n in v.most_common())))


def reg_blame(src, fn, d, rest, fresh):
    """Why a variable missed ebx/esi/edi: per live range, the earlier pops that took each register while
    interfering with it, then the same question for those takers (--depth), with their defining IL."""
    import json
    if not rest or rest[0].startswith("--"):
        sys.exit("reg-blame needs a variable name")
    var, depth = rest[0], int(rest[rest.index("--depth") + 1]) if "--depth" in rest else 2
    snap = os.path.join(d, "rsnap.json")
    if fresh or not os.path.exists(snap) or os.path.getmtime(snap) < os.path.getmtime(src):
        r = c2run("c2trace.py", "regs", src, "--func", fn, "--export", snap, "--", *FLAGS, capture=True)
        if r.returncode:
            sys.exit(r.stdout[-2000:] + r.stderr[-2000:])
    s = json.load(open(snap))
    reg = {int(k): v for k, v in s["regnames"].items()}
    saved = {4, 7, 8}  # ebx, esi, edi
    pops = [p for p in s["pops"] if p["cls"] == 0]
    il = [l for b in s["il"]["blocks"].values() for l in b]

    def defs(name):
        """IL lines that define `name`, and the source local a temp is copied into."""
        me = name if name.startswith("t") and name[1:].isdigit() else "_" + name
        out = [l for l in il if me + ":" in l.split("|", 1)[1].split("<-", 1)[0]]
        out += [l for l in il if me != "_" + name and " mov " in l and
                re.search(r"\| _\w+:\d+ <- %s:" % me, l)]
        return list(dict.fromkeys(out))[:4]

    def ranges(name):
        """(npass, gr) -> {pop or None, last seen avail, ben} for every live range of `name`."""
        out = {}
        for p in pops:
            for nb in (p.get("choice") or {}).get("nbrs", []):
                if nb["name"] == name:
                    out.setdefault((p["npass"], nb["gr"]), dict(pop=None, avail=nb["avail"], ben=nb["ben"], seen=p["pop"]))
                    if out[(p["npass"], nb["gr"])]["pop"] is None:
                        out[(p["npass"], nb["gr"])].update(avail=nb["avail"], seen=p["pop"])
            if p["name"] == name:
                out[(p["npass"], p["gr"])] = dict(pop=p, avail=(p.get("choice") or {}).get("avail"), ben=p["ben"], seen=p["pop"])
        return out

    def takers(npass, gr, r, before):
        return [p for p in pops if p["npass"] == npass and p["reg"] == reg[r] and p["pop"] < before
                and any(nb["gr"] == gr for nb in (p.get("choice") or {}).get("nbrs", []))]

    done, shown = set(), set()

    def blame(name, npass, gr, info, hop):
        ind = "    " * hop
        p = info["pop"]
        got = p["reg"] if p else "never popped (off the list before its turn)"
        avail = info["avail"]
        miss = sorted(saved - set(avail or ()))
        print(f"{ind}{name} [pass {npass}, gr {gr}] -> {got}; ben {info['ben']}"
              + (f", pop {p['pop']} defOrd {p['defOrd']} prio {p['prio']}" if p else "")
              + (f"; avail {','.join(reg[a] for a in avail)}" if avail is not None else "; avail not recorded")
              + (f"; missing {','.join(reg[r] for r in miss)}" if miss else ""))
        if (npass, gr) in done or hop >= depth:
            return
        done.add((npass, gr))
        # popped with a choice: the registers gone at its turn; never popped / spilled: every one a neighbour took
        for r in miss if p and avail is not None else sorted(saved):
            for t in takers(npass, gr, r, p["pop"] if p else 1 << 30):
                print(f"{ind}  {reg[r]} taken by pop {t['pop']} {t['name']} (defOrd {t['defOrd']}, ben {t['ben']}, prio {t['prio']})"
                      + (" (above)" if t["pop"] in shown else ""))
                if t["pop"] in shown:
                    continue
                shown.add(t["pop"])
                for l in defs(t["name"]):
                    print(f"{ind}    IL {l.split('|', 1)[0].split()[2]}: {l.split('|', 1)[1].strip()}")
                if saved - set(t["choice"]["avail"]):  # it could have had another one: why not
                    blame(t["name"], npass, t["gr"], dict(pop=t, avail=t["choice"]["avail"], ben=t["ben"]), hop + 1)
    for m in s.get("missing", []):
        if m["name"] == var:
            print(f"{var}: {m['reason']}")
    rs = ranges(var)
    if not rs:
        sys.exit(f"{var}: no live range in {os.path.relpath(snap, M.ROOT)}")
    for (npass, gr), info in sorted(rs.items(), key=lambda kv: (kv[0][0], kv[1]["seen"])):
        p = info["pop"]
        if p and p["reg"] in ("ebx", "esi", "edi"):
            continue  # got a callee-saved register: nothing to blame
        blame(var, npass, gr, info, 0)


def slotscore(addr, fn, rest):
    import concurrent.futures, tempfile
    pat = None
    if "-e" in rest:
        k = rest.index("-e")
        pat, rest = re.compile(rest[k + 1]), rest[:k] + rest[k + 2:]

    def one(path):
        with tempfile.TemporaryDirectory() as tmp:
            r = c2run("c2trace.py", "slots", os.path.abspath(path), "--func", fn, "--image", EXE, "--va", f"{addr:x}",
                      "--export", os.path.join(tmp, "snap.json"), "--", *FLAGS, capture=True)
        t = r.stdout
        col = re.search(r"(\d+) colours, T=(\d+)", t)
        at = re.search(r"(\d+) of (\d+) elements seen in both are at the original's offset", t)
        rows = []
        if pat and "## ours against" in t:
            for l in t.split("## ours against", 1)[1].splitlines():
                f = l.split()
                if len(f) >= 5 and pat.search(f[0]):
                    rows.append(f"[{f[0]} u{f[2]} {f[3]}->{f[4]}]")
        head = (f"{col.group(1)} colours T={col.group(2)}" if col else "no trace") + \
            (f" | {at.group(1)} of {at.group(2)} at orig" if at else "")
        return f"{head} | {os.path.relpath(path)} {' '.join(rows)}"
    with concurrent.futures.ThreadPoolExecutor(6) as ex:
        for line in ex.map(one, rest):
            print(line)


def classify(orig, ours):
    """Counts of aligned instruction pairs: identical, stack offset only, other operand; plus unaligned."""
    import difflib
    raw = lambda s: re.sub(r"0x[0-9a-f]{5,}", "A", re.sub(r"^(j\w+|call|loop\w*)\s+0x[0-9a-f]+$", r"\1 T", s))
    sm = difflib.SequenceMatcher(None, [i.split()[0] for _, i in orig], [i.split()[0] for _, i in ours],
                                 autojunk=False)
    c = dict(same=0, stack=0, other=0, unaligned=0)
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op != "equal":
            c["unaligned"] += max(i2 - i1, j2 - j1)
            continue
        for k in range(i2 - i1):
            x, y = raw(orig[i1 + k][1]), raw(ours[j1 + k][1])
            if x == y:
                c["same"] += 1
            elif SM.EBP.sub("S", x) == SM.EBP.sub("S", y):
                c["stack"] += 1
            else:
                c["other"] += 1
    return c


def scan(args):
    lo = float(args[args.index("--min") + 1]) if "--min" in args else 90.0
    limit = int(args[args.index("--limit") + 1]) if "--limit" in args else 0
    exe = open(EXE, "rb").read()
    found = {a: (s, t, p) for a, s, t, p in M.annotations()}
    if "--from" in args:  # a saved `./match > FILE` (a full run takes minutes)
        text = open(args[args.index("--from") + 1]).read()
    else:
        text = subprocess.run([os.path.join(M.ROOT, "match")], cwd=M.ROOT, capture_output=True, text=True).stdout
    cands = []
    for l in text.splitlines():
        m = re.match(r"(0x[0-9a-f]+)\s+([\d.]+)%", l)
        if m and lo <= float(m.group(2)) < 100 and int(m.group(1), 16) in found:
            cands.append((int(m.group(1), 16), float(m.group(2))))
    cands = sorted(set(cands), key=lambda x: -x[1])[:limit or None]
    rows = []
    for addr, pct in cands:
        src, target, prefix = found[addr]
        parsed, _ = M.compile_unit(src, M.DEFAULT_FLAGS)  # cached per unit
        got = M.extract(addr, parsed, target, prefix, exe) if parsed else "compile error"
        if isinstance(got, str):
            continue
        mine, theirs = bytes(got[0]), bytes(got[1])
        c = classify(SM.disasm(theirs), SM.disasm(mine))
        kind = ("stack" if c["stack"] and not c["other"] and not c["unaligned"] else
                "regs" if c["other"] and not c["stack"] and not c["unaligned"] else
                "mixed" if not c["unaligned"] else "shape")
        rows.append((addr, pct, kind, c, os.path.relpath(src, M.ROOT), got[3]["name"]))
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, "scan.tsv"), "w") as f:
        f.write("addr\tpct\tkind\tsame\tstack\tother\tunaligned\tsrc\tname\n")
        for addr, pct, kind, c, src, name in rows:
            f.write(f"{addr:#x}\t{pct}\t{kind}\t{c['same']}\t{c['stack']}\t{c['other']}\t{c['unaligned']}\t{src}\t{name}\n")
    from collections import Counter
    print(f"{len(rows)} non-matching functions >= {lo}%:", dict(Counter(k for _, _, k, *_ in rows)))
    for addr, pct, kind, c, src, name in rows:
        if kind in ("stack", "regs"):
            print(f"  {addr:#x} {pct:5.1f}% {kind:5s} stack {c['stack']:3d} other {c['other']:3d}  {src}  {name}")
    print(f"-> {os.path.relpath(os.path.join(OUT, 'scan.tsv'), M.ROOT)}  (then: tools/c2.py <addr> slots --search / regmap)")


def main():
    a = sys.argv[1:]
    if not a:
        sys.exit(__doc__)
    if a[0] == "scan":
        return scan(a[1:])
    if len(a) < 2:
        sys.exit(__doc__)
    sys.exit(one(int(a[0], 16), a[1], a[2:]))


if __name__ == "__main__":
    main()
