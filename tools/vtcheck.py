#!/usr/bin/env python3
"""Compare every vtable our objects emit (`??_7<Class>@@6B@`) with the original's, slot by slot.

Usage: vtcheck.py [-v] [--out FILE]     (-v also lists classes that are fine)

A class whose ctor we define gets its vtable from our compiler. A virtual the class (or a base)
doesn't declare leaves that slot `_purecall` or shifts later slots: the exe then aborts in
`_purecall` (or calls the wrong function) instead of reporting MISSING. For each class this
reads the original's slots from build/classes.tsv and resolves each of our slot symbols to an
original address the way build.py does (annotation, `// 0x` decl comment, reloc analysis, name
suffix).

Per slot (FATAL = exit 1):
  PURECALL   ours is _purecall, the original's slot is a real function
  WRONG      ours resolves to another address than the original's slot
  count      ours has fewer/more slots than the original (fewer is fatal only via the above:
             a missing tail slot is only reached through a derived class, so it is reported)
  stub       ours names a function we don't define (exe stub: reports MISSING; fine)
  unknown    ours is a function we define without an address (can't verify; an unannotated
             `??_G` deleting dtor is taken as right)

Objects: build/exe/obj or build/match (read only) where fresh, else compiled into build/vtcheck/obj.
"""
import collections, glob, os, re, struct, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "exe"))
import build, match  # noqa: E402

ROOT = match.ROOT
PURECALL_ADDR = 0x854fe7  # original _purecall (tools/lowhang/family.py)
PURECALL = {"__purecall", "_purecall"}
SCRATCH = os.path.join(ROOT, "build", "vtcheck", "obj")
VTABLE = re.compile(r"\?\?_7(.+)@@6B@$")


def objects():
    """[(src, obj)] like build.compile_units, but never writing build/exe/obj."""
    srcs = [s for s in sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.c*"), recursive=True)) + build.pending_sources()
            if s.endswith((".c", ".cpp"))]
    hdr = max([os.path.getmtime(h) for h in glob.glob(os.path.join(ROOT, "include", "**", "*"), recursive=True) + glob.glob(os.path.join(ROOT, "src", "**", "*.h"), recursive=True)] + [0])
    os.makedirs(SCRATCH, exist_ok=True)
    out, failed = [], []
    for src in srcs:
        pend = src.startswith(build.PENDING + os.sep)
        rel = os.path.relpath(src, build.PENDING if pend else os.path.join(ROOT, "src"))
        name = ("pending_" if pend else "") + os.path.splitext(rel.replace("/", "_"))[0] + ".obj"
        need = max(os.path.getmtime(src), hdr)
        # also the object `./match` left (same flags): src/ units only, named by the whole lower-case path
        mobj = os.path.join(ROOT, "build", "match", os.path.splitext(os.path.relpath(src, ROOT).replace(os.sep, "_").lower())[0] + ".obj")
        fresh = [p for p in (os.path.join(build.OBJ, name), os.path.join(SCRATCH, name), mobj)
                 if os.path.exists(p) and os.path.getsize(p) > 0 and os.path.getmtime(p) >= need]
        if fresh:
            out.append((src, fresh[0]))
            continue
        obj = os.path.join(SCRATCH, name)
        print("  cl", os.path.relpath(src, ROOT), file=sys.stderr, flush=True)
        if match.compile_unit(src, build.FLAGS, obj=obj)[0] is None:
            failed.append(src)
        else:
            out.append((src, obj))
    return out, failed


def weak_aliases(data, syms):
    """symbol index -> default name for weak externals (a vtable's `??_E` is one for `??_G`)."""
    symptr = struct.unpack_from("<I", data, 8)[0]
    return {i: syms[struct.unpack_from("<I", data, symptr + (i + 1) * 18)[0]]["name"]
            for i, s in syms.items() if s["cls"] == 105}


def orig_slots(orig, vt, listed):
    """classes.tsv's slots, cut where the original vtable ends (no relocated code pointer)."""
    sites, out = set(orig.sites), []
    for i, a in enumerate(listed):
        if vt + 4 * i not in sites or orig.u32(vt + 4 * i) != a or not build.is_code(a):
            break
        out.append(a)
    return out


def vtables(info):
    """class -> {tuple(slot symbol names): [obj]} for every primary vtable in our objects."""
    out = collections.defaultdict(lambda: collections.defaultdict(list))
    for obj, (data, secs, syms) in info.items():
        alias = weak_aliases(data, syms)
        for s in syms.values():
            m = VTABLE.match(s["name"])
            if not m or s["sec"] <= 0 or s["cls"] != 2:
                continue
            sec = secs[s["sec"] - 1]
            rel = {va: alias.get(si, syms[si]["name"]) for va, si, _ in sec["rels"]}
            n = (len(sec["data"]) - s["value"]) // 4
            out[m.group(1).split("@")[0]][tuple(rel.get(s["value"] + 4 * i, "?") for i in range(n))].append(obj)
    return out


def classify(slots, orig, resolve):
    """[(kind, slot, text)] for our slot names against the original's slot addresses."""
    res = []
    for i, name in enumerate(slots):
        if i >= len(orig):
            res.append(("count", i, f"extra slot {name}"))
            continue
        want = orig[i]
        if name in PURECALL:
            if want != PURECALL_ADDR:
                res.append(("PURECALL", i, f"original {want:#x}"))
            continue
        a, how = resolve(name)
        if how == "unknown" and name.startswith("??_G"):
            continue  # our compiler-generated deleting dtor around our dtor: nothing to compare
        if how == "unknown":
            res.append(("unknown", i, f"{name} (original {want:#x})"))
        elif a is None:
            res.append(("stub", i, f"{name} (no address; original {want:#x})"))
        elif a != want:
            res.append(("WRONG", i, f"{name} is {a:#x} ({how}), original {want:#x}"))
        elif how == "stub":
            res.append(("stub", i, f"{name} ({a:#x})"))
    for i in range(len(slots), len(orig)):
        res.append(("count", i, f"missing slot, original {orig[i]:#x}"))
    return res


def selftest():
    names = {"?A@@": (0x401000, "ours"), "?B@@": (0x402000, "ours"), "?S@@": (0x403000, "stub"),
             "?U@@": (None, "unknown"), "?N@@": (None, None)}
    r = lambda n: names[n]  # noqa: E731
    assert classify(("?A@@", "?B@@"), [0x401000, 0x402000], r) == []
    got = classify(("?A@@", "__purecall", "?B@@", "?S@@", "?N@@", "?U@@"),
                   [0x401000, 0x405000, 0x406000, 0x403000, 0x407000, 0x408000, 0x409000], r)
    assert [k for k, _, _ in got] == ["PURECALL", "WRONG", "stub", "stub", "unknown", "count"], got
    assert classify(("__purecall",), [PURECALL_ADDR], r) == []  # abstract in both
    assert classify(("?A@@", "?B@@"), [0x401000], r)[0][0] == "count"
    assert VTABLE.match("??_7CTaskSimple@@6B@").group(1) == "CTaskSimple" and not VTABLE.match("??_7C@@6BB@@@")


def load(path, key):
    return [l.rstrip("\n").split("\t") for l in open(os.path.join(ROOT, path))][1:] if key else []


def main():
    selftest()
    verbose = "-v" in sys.argv
    outp = sys.argv[sys.argv.index("--out") + 1] if "--out" in sys.argv else None
    objs, failed = objects()
    info = {obj: build.obj_info(obj) for _, obj in objs}
    orig = build.Orig()
    ours, ours_by_name = build.our_functions(objs, info)
    address_of = build.resolver(objs, info, orig)
    defined = {s["name"] for _, (_, _, syms) in info.items() for s in syms.values()
               if s["func"] and s["sec"] > 0 and s["cls"] == 2}

    def resolve(name):
        if name in ours_by_name:
            return ours_by_name[name], "ours"
        a, how = address_of(name)
        if a is not None:
            return a, "ours" if a in ours else "stub"  # another name for an address we define links to ours
        return None, "unknown" if name in defined else None

    rows = {}
    for f in load("build/classes.tsv", 1):
        if f[2] == "0":
            rows[f[0]] = (int(f[1], 16), [int(x, 16) for x in f[4].split(",") if x], [int(x.lstrip("*"), 16) for x in f[5].split(",") if x])
    slices = [(f[0], *(int(x, 16) for x in f[1].split("-"))) for f in map(str.split, open(os.path.join(ROOT, "build", "claims.txt")))
              if len(f) == 2 and re.fullmatch(r"0x[0-9a-f]+-0x[0-9a-f]+", f[1])]
    units = [(int(f[0], 16), int(f[1], 16), f[4]) for f in map(str.split, open(os.path.join(ROOT, "units.txt")))
             if len(f) > 4 and re.fullmatch(r"[0-9a-f]{8}", f[0]) and re.fullmatch(r"[0-9a-f]{8}", f[1])]
    first = {}
    for f in load("build/trace/coverage.tsv", 1):
        first.setdefault(int(f[0], 16), int(f[1]))

    groups, fatal, nclass = collections.defaultdict(list), 0, 0
    for cls, copies in sorted(vtables(info).items()):
        if cls not in rows:
            continue  # no RTTI class of that name in the original (our own helper)
        vt, ctors, slots = rows[cls]
        slots = orig_slots(orig, vt, slots)
        hits = []
        for names, where in copies.items():
            found = classify(names, slots, resolve)
            if found or verbose:
                hits.append((found, sorted(os.path.basename(o) for o in where)))
        if not any(f for f, _ in hits):
            continue
        nclass += 1
        bad = sum(k in ("PURECALL", "WRONG") for f, _ in hits for k, _, _ in f)
        fatal += bad > 0
        ms = min((first[c] for c in ctors if c in first), default=None)
        unit = next(((lo, n) for lo, hi, n in units for c in ctors[:1] if lo <= c < hi), (ctors[0] if ctors else 0, "?"))
        owner = next((n for n, lo, hi in slices if lo <= unit[0] < hi), "unclaimed")  # the slice owning the ctor's unit
        text = [f"{cls}  vtable {vt:#x}  ctor {','.join(f'{c:#x}' for c in ctors[:3])} ({unit[1]})"
                f"  first hit {ms if ms is not None else '-'} ms  slots {len(slots)}"
                + ("  FATAL" if bad else "")]
        for found, where in hits:
            if len(hits) > 1:
                text.append(f"  copy in {', '.join(where)}:")
            for k, i, t in found:
                text.append(f"    [{i:2}] {k:8} {t}")
        groups[owner].append((ms if ms is not None else 1 << 40, bad, "\n".join(text)))

    lines = ["# tools/vtcheck.py: our vtables vs the original's. FATAL = a PURECALL or WRONG slot (declare the override);",
             "# stub = links to a MISSING stub (fine); classes per owning slice (ctor's unit), by first hit of a ctor", ""]
    for owner in sorted(groups):
        lines.append(f"== {owner} ({len(groups[owner])} classes)")
        lines += [t for _, _, t in sorted(groups[owner])]
        lines.append("")
    lines.append(f"{nclass} classes with differences, {fatal} fatal (PURECALL/WRONG)"
                 + (f"; compile failed: {', '.join(os.path.relpath(s, ROOT) for s in failed)}" if failed else ""))
    print("\n".join(lines))
    if outp:
        open(outp, "w").write("\n".join(lines) + "\n")
    sys.exit(1 if fatal else 0)


if __name__ == "__main__":
    main()
