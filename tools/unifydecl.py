#!/usr/bin/env python3
"""Make every declaration of a function say what its definition says, so tools/dealias.py can merge
the names (it only merges declarations of one type).

For each free function we define (`// 0x<addr>` above the body) that other units declare with another
signature, each of those declarations becomes the definition's prototype, under the declaring unit's
own name (dealias renames afterwards). Skipped: prototypes using a type that isn't in include/ (a
unit-local layout: merge the types first), declarations sharing a line with others, members.
A unit that no longer parses gets its declarations back and is listed. Then: tools/dealias.py,
tools/rename.py --verify (codegen of matched callers), relocs.py, declcheck.py.

  tools/unifydecl.py [-n]
"""
import collections, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangdb, dealias  # noqa: E402
from rename import ROOT, files, atomic_write, tree_lock  # noqa: E402

BUILTIN = {"void", "char", "short", "int", "long", "float", "double", "bool", "unsigned", "signed", "const",
           "volatile", "struct", "class", "union", "enum", "__cdecl", "__stdcall", "__fastcall", "__thiscall",
           "static", "inline", "__inline", "__forceinline", "__declspec", "noinline", "naked", "extern"}
# Units whose own declarations are closer to the original than the definition's prototype (their
# non-matching functions compiled further from it: WinMain 99.8% -> 87.4%, 2026-11-26).
KEEP_OWN = {"src/Entity/Ped/PlayerPed.cpp", "src/platform/WinMain.cpp", "src/World/Pickups.cpp", "src/streaming/TxdStreamRead.cpp", "src/streaming/LoadingProgress.cpp"}
ANN = re.compile(r"^\s*//\s*0x([0-9a-f]{6,8})\s*$")


def shared_types():
    out = set()
    for p in files(["include", "src"], (".h",)):
        t = open(p, encoding="latin-1").read()
        out |= set(re.findall(r"^\s*(?:class|struct|union|enum)\s+(\w+)", t, re.M))
        out |= set(re.findall(r"typedef\s[^;]*?(\w+)\s*;", t))
    return out


def definitions():
    """addr -> (name, prototype text with the name as `@`) for free functions defined in src/."""
    out = {}
    for p in files(["src"], (".cpp",)):
        lines = open(p, encoding="latin-1").read().split("\n")
        for i, l in enumerate(lines[:-1]):
            if not (m := ANN.match(l)):
                continue
            head, j = "", i + 1
            while j < len(lines) and "{" not in lines[j] and ";" not in lines[j] and j < i + 6:
                head += lines[j] + " "
                j += 1
            if j >= len(lines) or "{" not in lines[j]:
                continue
            head = (head + lines[j].split("{")[0]).strip()
            f = re.match(r"^((?:[\w\s\*&:<>,]|__declspec\([^)]*\))*?)\b(\w+)\s*(\(.*\))\s*(?:const)?\s*$", head)
            if not f or "::" in head.split("(")[0]:
                continue  # not a plain free-function head, or a member
            ret = re.sub(r"\b(static|inline|__inline|__forceinline)\b", "", f.group(1)).strip()
            params = re.sub(r"\s*=\s*[^,)]+", "", f.group(3))  # default arguments live on the first declaration
            out[int(m.group(1), 16)] = (f.group(2), re.sub(r"\s+", " ", f"{ret} @{params}").strip(), p)
    return out


def main():
    if any(x in ("-h", "--help") or (x.startswith("-") and x != "-n") for x in sys.argv[1:]):
        print(__doc__)  # an unknown option must not start a whole-tree rewrite (it did, 2026-12-05)
        return
    _lock = tree_lock()  # held until the process ends
    defs = definitions()
    shared = shared_types()
    decl = re.compile(r"^(\s*)(?:extern\s+)?([^/{};]*?\b(\w+)\s*\([^;{}]*\)\s*);(\s*//\s*0x([0-9a-f]{6,8})\b.*)$")
    plan = collections.defaultdict(list)  # file -> [(line index, new line, addr)]
    skipped = collections.Counter()
    for p in files(["src", "include"], (".cpp", ".h")):
        if os.path.relpath(p, ROOT) in KEEP_OWN:
            continue
        lines = open(p, encoding="latin-1").read().split("\n")
        depth = 0
        for i, l in enumerate(lines):
            m = decl.match(l)
            if m and depth == 0 and (a := int(m.group(5), 16)) in defs and defs[a][2] != p:
                name, proto, _ = defs[a]
                types = {w for w in re.findall(r"\b[A-Za-z_]\w*", proto.replace("@", "")) if w not in BUILTIN}
                if types - shared - {"BOOL", "DWORD", "HRESULT", "HWND", "UINT", "LONG", "WORD", "BYTE", "HANDLE",
                                     "LPVOID", "size_t", "FILE", "va_list", "LPCSTR", "LPSTR"}:
                    skipped["unit-local type in the prototype"] += 1
                elif len(re.findall(r"0x[0-9a-f]{6,8}", m.group(4))) > 1:
                    skipped["several declarations on one line"] += 1
                else:
                    new = m.group(1) + proto.replace("@", m.group(3)) + ";" + m.group(4)
                    if re.sub(r"\b[ap]\d+\b|\s+", "", new) != re.sub(r"\b[ap]\d+\b|\s+", "", l):
                        plan[p].append((i, new, a))
            depth += l.split("//")[0].count("{") - l.split("//")[0].count("}")
    n = sum(map(len, plan.values()))
    print(f"{n} declarations in {len(plan)} files to rewrite; skipped: {dict(skipped)}")
    if "-n" in sys.argv:
        for p, ch in sorted(plan.items()):
            for i, new, a in ch[:2]:
                print(os.path.relpath(p, ROOT), i + 1, new.strip()[:140])
        return
    before = {}
    for p, ch in plan.items():
        lines = (before.setdefault(p, open(p, encoding="latin-1").read())).split("\n")
        for i, new, _ in ch:
            lines[i] = new
        atomic_write(p, "\n".join(lines))
    restored = set()
    while (bad := [f for f, _ in clangdb.failing(clangdb.write_db())]):
        # a failing unit gets its own declarations back, and so do the headers it sees that we changed
        todo = {f for f in bad if f in before and f not in restored}
        if not todo:
            todo = {f for f in before if f.endswith(".h") and f not in restored}
        if not todo:
            sys.exit("still failing: " + ", ".join(os.path.relpath(f, ROOT) for f in bad))
        for f in todo:
            atomic_write(f, before[f])
            restored.add(f)
    kept = sum(len(plan[p]) for p in before if p not in restored)
    print(f"{kept} declarations rewritten; {len(restored)} files kept theirs (callers need casts or other types):")
    for f in sorted(restored):
        print("  ", os.path.relpath(f, ROOT))


if __name__ == "__main__":
    main()
