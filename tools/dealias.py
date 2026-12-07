#!/usr/bin/env python3
"""One name per address: collapse the per-unit aliases of a global or free function into one.

Units declare what they use themselves, and to avoid clashes they suffixed the name
(`gTimeInMs_40a`, `FindPlayerPed_4e24`, `g_c0fd74_623` all mean 0xc0fd74 / 0x560ee0). This picks,
per address, the name its aliases already agree on (the most used stem, suffixes stripped; a
placeholder `g_<addr>` / `Func_<addr>` only when no alias has a real name) and rewrites every alias
to it as a whole word, in code, comments, `target:` mangled names and docs. Members (scoped names)
are left alone: those go through tools/rename.py.

Safety: a name is not used if it already means something else (declared for another address, or
any other identifier in the tree); files that no longer parse with clang (two declarations of one
address with different types meeting in one translation unit) are restored and keep their alias.
Then run tools/rename.py --verify, tools/relocs.py, tools/declcheck.py.

  tools/dealias.py [-n]     -n: print the plan (build/rename/dealias.tsv), change nothing
"""
import collections, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangdb, relocs  # noqa: E402
from rename import ROOT, files, atomic_write, tree_lock  # noqa: E402

SUFFIX = re.compile(r"_(?:(?=[0-9a-f]*[0-9])[0-9a-f]{1,8}|[0-9a-f]|l[ab]\d*|pfx|g\d+|h|[a-z]\d+)$")
PLACEHOLDER = {"Func", "gObj", "gField", "gArr", "gUnk", "gVar", "gData", "gStruct", "sub", "dword", "byte",
               "word", "flt", "unk", "off", "stru"}
DATA_START = 0x858000  # first address past game code + libraries (.rdata); code below
PLAN = os.path.join(ROOT, "build", "rename", "dealias.tsv")


def stem(name):
    while (s := SUFFIX.sub("", name)) != name and len(s) > 1:
        name = s
    return name


DRAFTY = re.compile(r"^(g?[A-Za-z]{0,8}Draft\w*|gVtbl|gD\w{0,3}|D|DAT|g_lit|s_r|d[0-9a-f]{1,3}|g[A-Za-z]{0,6}_[0-9a-f]{5,8}\w*|Func_[0-9a-f]{5,8}\w*)$")


def is_placeholder(s):
    return len(s) <= 2 or s in PLACEHOLDER or (len(s) <= 3 and s[0] == "g" and s[1:].isupper()) or bool(DRAFTY.match(s))


def declared():
    """(scopes, name) -> {addr}: decl comments (as the exe build reads them) + annotated definitions."""
    decl = relocs.decl_addresses(0x401000, 0x2000000)
    ann = re.compile(r"^\s*//\s*0x([0-9a-f]{6,8})\s*$")
    for p in files(["src", "include"], (".cpp", ".h")):
        lines = open(p, encoding="latin-1").read().split("\n")
        for i, l in enumerate(lines[:-1]):
            if (m := ann.match(l)) and not lines[i + 1].lstrip().startswith(("//", "/*")) \
                    and (d := re.match(r"[^(=;]*?([\w:~]+)\s*\(", lines[i + 1])):
                parts = d.group(1).split("::")
                decl[(tuple(parts[:-1]), parts[-1])].add(int(m.group(1), 16))
    return decl


KEYWORDS = {"return", "for", "if", "while", "switch", "case", "do", "else", "goto", "sizeof", "new", "delete",
            "const", "static", "extern", "inline", "typedef", "using", "struct", "class", "union", "enum"}


def real_names():
    """Names a file-scope declaration line gives an address (column 0, `type name(...)/[...]/;/= ... // 0x`),
    and the type names (typedef/using/class): decl_addresses also reads `return x; // 0x...`, `cos(r); // 0x...`
    in bodies and `typedef ... CPtrNodePool; // 0x...`, and renaming those as aliases rewrote `count` to
    `return` and `__CIcos` to `cos` (2026-12-07)."""
    good, types = set(), set()
    head = re.compile(r"^(?!return\b|for\b|if\b|while\b|case\b|typedef\b|using\b|else\b|do\b)[A-Za-z_]")
    name = re.compile(r"^[^;{}=]*?\b([A-Za-z_]\w*)\s*(?:\(|\[|;|=)")
    addr = re.compile(r"//\s*0x[0-9a-f]{6,8}")
    tp = re.compile(r"(?:\btypedef\b[^;]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;|\busing\s+(\w+)\s*=|"
                    r"\b(?:class|struct|union|enum)\s+(\w+))")
    for p in files(["src", "include"], (".cpp", ".h")):
        text = open(p, encoding="latin-1").read()
        for m in tp.finditer(text):
            types.add(m.group(1) or m.group(2) or m.group(3))
        start = None  # first line of the statement being read (None: between statements)
        for l in text.split("\n"):
            code = re.sub(r"//.*|/\*.*?\*/", "", l).rstrip()
            if start is None:
                if not code.strip() or code.lstrip().startswith("#"):
                    continue
                start = [l]
            else:
                start.append(l)
            if code.endswith((";", "{", "}")) or code.endswith(")") and addr.search(l):
                if addr.search(l) and head.match(start[0]):
                    joined = " ".join(re.sub(r"//.*", "", x) for x in start)
                    if (m := name.match(joined)):
                        good.add(m.group(1))
                start = None
    return good, types


def plan():
    decl = declared()
    words = collections.Counter()
    for p in files(["src", "include"], (".cpp", ".h")):
        words.update(re.findall(r"[A-Za-z_]\w*", open(p, encoding="latin-1").read()))
    good, types = real_names()
    bad = lambda n: (n in KEYWORDS or n in types or n not in good or n.startswith(("operator_", "local_", "param_"))
                     or n.endswith("_alias"))  # `_alias`: a second name kept on purpose (not inlined)
    addr_of = collections.defaultdict(set)  # every name (any scope) -> addresses
    for (sc, n), a in decl.items():
        addr_of[n] |= a
    aliases = collections.defaultdict(set)  # addr -> free names that mean only it
    for (sc, n), a in decl.items():
        # len > 2: decl_addresses also reads struct members like `float r; // 0x8a24b8 (+0xc)` as
        # declarations; renaming `r`/`b` as whole words rewrote every `\b` and parameter named b.
        if not sc and len(n) > 2 and len(addr_of[n]) == 1 and not bad(n):
            aliases[next(iter(a))].add(n)
    defs = {}  # address -> (scopes, name) of its definition (an own-line `// 0x` annotation above the body)
    ann = re.compile(r"^\s*//\s*0x([0-9a-f]{6,8})(?:\s+target:.*)?\s*$")
    for p in files(["src", "include"], (".cpp", ".h")):
        lines = open(p, encoding="latin-1").read().split("\n")
        for i, l in enumerate(lines[:-1]):
            if (m := ann.match(l)) and (d := re.match(r"[^(=;]*?([\w:~]+)\s*\(", lines[i + 1])):
                parts = d.group(1).split("::")
                defs.setdefault(int(m.group(1), 16), (tuple(parts[:-1]), parts[-1]))
    want = {}
    member = []
    for a, names in aliases.items():
        if len(names) < 2:
            continue
        if a in defs and defs[a][0]:
            # a member's address: a free alias renamed to the member's name still is another symbol;
            # the callers must call the member (tools/rename.py / by hand), not this tool
            member.append((a, "::".join(defs[a][0] + (defs[a][1],)), "member definition"))
            continue
        if a in defs and (defs[a][1] in names or re.fullmatch(r"[A-Za-z_]\w*", defs[a][1]) and defs[a][1] not in KEYWORDS
                          and defs[a][1] != "new" and defs[a][1] != "delete"):  # the definition's name wins over the callers' vote
            want[a] = (defs[a][1], 1 << 30)
            continue
        if a in defs:  # defined under a name no alias has (an operator, a member): renaming the aliases links nothing
            member.append((a, defs[a][1], "definition named otherwise"))
            continue
        votes = collections.Counter()
        for n in names:
            if not is_placeholder(s := stem(n)):
                votes[s] += words[n]
        if votes:
            best, score = max(votes.items(), key=lambda kv: (kv[1], -len(kv[0])))
        else:
            best, score = ("Func_%x" if a < DATA_START else "g_%x") % a, 0
        want[a] = (best, score)
    free = collections.defaultdict(set)  # the exe build keys names by scope: only free names clash
    for (sc, n), a in decl.items():
        if not sc:
            free[n] |= a
    first = {}  # a stem several addresses want goes to the most used one; the others get `<stem>_<addr>`
    for a, (best, score) in sorted(want.items(), key=lambda kv: -kv[1][1]):
        first.setdefault(best, a)
    out, skipped = {}, []
    for a, (best, _) in sorted(want.items()):
        why = None
        if first[best] != a:
            why = "wanted by several addresses"
        elif free.get(best, {a}) != {a}:
            why = "declared for another address"
        elif words[best] and best not in aliases[a] and best not in addr_of:
            why = "already an identifier for something else"
        if why:
            alt = best if re.search(r"_%x$" % a, best) else f"{best}_{a:x}"
            if words[alt] and alt not in aliases[a] or free.get(alt, {a}) != {a}:
                skipped.append((a, best, why))
                continue
            skipped.append((a, best, why + f": {alt}"))
            best = alt
        for n in aliases[a] - {best}:
            out[n] = (best, a)
    return out, skipped + member


def rewrite(p, text, renames, keep=()):
    """text with every alias replaced, except aliases of the names in keep."""
    r = {k: v[0] for k, v in renames.items() if v[0] not in keep}
    if not r:
        return text
    pat = re.compile(r"(?:(?<![\w$])|(?<=\?\?__[EF]))(" + "|".join(sorted(map(re.escape, r), key=len, reverse=True))
                     + r")(?![\w$])")
    return pat.sub(lambda m: r[m.group(1)], text)


def same_type(renames):
    """Addresses whose declarations all have one type (the declaration text with the name taken out)."""
    decl = re.compile(r"^(?:extern\s+)?([^/{}]*?);\s*//\s*0x([0-9a-f]{6,8})\b")
    names = collections.defaultdict(set)
    for n, (best, a) in renames.items():
        names[a] |= {n, best}
    types = collections.defaultdict(set)
    for p in files(["src", "include"], (".cpp", ".h")):
        for l in open(p, encoding="latin-1"):
            if (m := decl.match(l)) and (a := int(m.group(2), 16)) in names:
                t = m.group(1)
                for n in names[a]:
                    if (t2 := re.sub(r"(?<!\w)%s(?!\w)" % n, "@", t)) != t:
                        types[a].add(re.sub(r"\b[ap]\d+\b|\s+", " ", t2).strip())  # parameter names don't count
                        break
    return {a for a, ts in types.items() if len(ts) == 1}


def defined(p):
    """Addresses a file defines (an own-line `// 0x` annotation above a body)."""
    return {int(a, 16) for a in re.findall(r"^\s*//\s*0x([0-9a-f]{6,8})\s*$", open(p, encoding="latin-1").read(), re.M)}


def units_seeing_several(renames):
    """{file: {name}}: in a translation unit (a .cpp + the project headers it includes) that sees two
    or more names for one address, those names stay as they are, in every file of the unit, when they
    can matter: a definition in the unit called by its other name is not inlined (`_alias`), and two
    declarations of other types are two layouts. Same-type declarations do merge: one name is what the
    original had, and a matching function that relied on two (no-alias codegen) shows in --verify."""
    inc = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
    tok = re.compile(r"(?:(?<![\w$])|(?<=\?\?__[EF]))([A-Za-z_]\w*)")
    text, seen = {}, {}
    def load(p):
        if p not in text:
            text[p] = open(p, encoding="latin-1").read()
            seen[p] = {t for t in tok.findall(text[p]) if t in renames or t in names}
        return text[p]
    names = {v[0] for v in renames.values()}
    addr = {**{k: v[1] for k, v in renames.items()}, **{v[0]: v[1] for v in renames.values()}}
    keep = collections.defaultdict(set)
    same = same_type(renames)
    for cpp in clangdb.sources():
        tu, todo = [], [cpp]
        while todo:
            p = todo.pop()
            if p in tu or not os.path.exists(p):
                continue
            tu.append(p)
            for h in inc.findall(load(p)):
                todo += [os.path.join(os.path.dirname(p), h), os.path.join(ROOT, "include", h)]
        by_addr = collections.defaultdict(set)
        for p in tu:
            for t in seen[p]:
                by_addr[addr[t]].add(t)
        defs = set().union(*(defined(p) for p in tu))
        for a, ns in by_addr.items():
            if len(ns) > 1 and (a not in same or a in defs):
                for p in tu:
                    keep[p] |= {renames[t][0] if t in renames else t for t in ns}
    return keep


def main():
    if any(x in ("-h", "--help") or (x.startswith("-") and x != "-n") for x in sys.argv[1:]):
        print(__doc__)  # an unknown option must not start a whole-tree rewrite (it did, 2026-12-05)
        return
    _lock = tree_lock()  # held until the process ends
    renames, skipped = plan()
    os.makedirs(os.path.dirname(PLAN), exist_ok=True)
    with open(PLAN, "w") as f:
        for n, (best, a) in sorted(renames.items(), key=lambda kv: (kv[1][1], kv[0])):
            f.write(f"{a:#x}\t{n}\t{best}\n")
        for a, best, why in skipped:
            f.write(f"{a:#x}\t-\t{best}\t{'NOTE' if ': ' in why else 'SKIP'} {why}\n")
    print(f"{len(renames)} aliases -> {len(set(b for b, _ in renames.values()))} names; "
          f"{sum(': ' not in w for _, _, w in skipped)} addresses skipped; plan: {os.path.relpath(PLAN, ROOT)}")
    if "-n" in sys.argv:
        return
    keep, forced = units_seeing_several(renames), collections.defaultdict(set)  # before any rewrite
    keep = collections.defaultdict(set, {os.path.normpath(p): k for p, k in keep.items()})
    before = {}
    for p in files(["src", "include", "docs", "units.txt", "handoff.md", "AGENTS.md"]):
        s = open(p, encoding="latin-1").read()
        if (s2 := rewrite(p, s, renames, keep[p])) != s:
            before[p] = s
            atomic_write(p, s2)
    print(f"{len(before)} files rewritten; checking that every unit still parses")
    # Two declarations of one address with different types (a header's and a unit's own) now share a
    # name and clash: keep the alias, in that file, of every new name on an error line. A file that then
    # uses a name whose declaration (in a header) changed the other way follows it (`forced`, final).
    names = {v[0] for v in renames.values()}
    loc = re.compile(r"^(/[^:]+):(\d+):\d+: error: (.*)")
    while (errs := clangdb.failing(clangdb.write_db())):
        progress = False
        for _, lines in errs:
            for l in lines:
                if not (m := loc.match(l)) or (p := m.group(1)) not in before:
                    continue
                if (u := re.search(r"undeclared identifier '(\w+)'", m.group(3))):
                    x = u.group(1)
                    if x in renames and renames[x][0] in keep[p]:  # old name, its declaration was renamed
                        keep[p].discard(renames[x][0])
                        forced[p].add(renames[x][0])
                        progress = True
                    elif x in names and x not in keep[p] and x not in forced[p]:  # new name, declaration kept the old
                        keep[p].add(x)
                        progress = True
                    continue
                line = open(p, encoding="latin-1").read().split("\n")[int(m.group(2)) - 1]
                new = {w for w in re.findall(r"[A-Za-z_]\w*", line) if w in names} - keep[p] - forced[p]
                if new:
                    keep[p] |= new
                    progress = True
        if not progress:  # a unit needs both spellings (two layouts of one object): leave that address alone
            drop = {w for _, ls in errs for l in ls if (m := loc.match(l)) and m.group(1) in before
                    for w in re.findall(r"[A-Za-z_]\w*", open(m.group(1), encoding="latin-1").read()
                                        .split("\n")[int(m.group(2)) - 1]) if w in names}
            if not drop:
                sys.exit("still failing:\n" + "\n".join(l for _, ls in errs for l in ls[:3]))
            print("left alone (two layouts of one object meet in a unit):", ", ".join(sorted(drop)))
            renames = {k: v for k, v in renames.items() if v[0] not in drop}
            names -= drop
            for p in before:
                atomic_write(p, rewrite(p, before[p], renames, keep[p]))
            continue
        for p in before:
            atomic_write(p, rewrite(p, before[p], renames, keep[p]))
    kept = sum(len(keep[p]) for p in before)
    print(f"{len(before)} files changed; {kept} names kept as aliases in {len(keep)} files "
          f"(clashing declarations; build/rename/dealias_kept.tsv)")
    with open(os.path.join(ROOT, "build", "rename", "dealias_kept.tsv"), "w") as f:
        for p, k in sorted(keep.items()):
            for n in sorted(k):
                f.write(f"{os.path.relpath(p, ROOT)}\t{n}\n")


if __name__ == "__main__":
    main()
