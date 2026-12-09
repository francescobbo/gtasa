#!/usr/bin/env python3
"""Pool slots on 64-bit: does every class a pool holds fit in the pool's slot?

The game's pools (include/PoolClasses.h, created by Func_566000 in src/Core/Pools.cpp) allocate count slots of
sizeof(slot type) and construct objects in them with placement new. On 32-bit the slot type has the size of the
largest class the pool holds (the task pool's 0x80 = CTaskSimpleSlideToCoord). Pointers and vtable pointers grow
to 8 bytes on 64-bit (branch macos-port), so classes grow, and a class bigger than its slot overwrites the next
slot. This compiles every header under src/ and include/ once for i686-pc-windows-msvc and once for
x86_64-pc-windows-msvc (clang, flags from build/clang/compile_commands.json, `-fdump-record-layouts-complete`)
and, for each pool, compares the slot type's size with the size of every class it holds:

  * the pools and their slot types: the `typedef GamePool<Slot> Name; // 0x<global>` lines of PoolClasses.h;
  * the classes a pool holds: the slot's base class (HOLDS below, for slots that are byte arrays or a derived
    class; otherwise the slot type itself) and every class derived from it.

  tools/layout64.py       one line per pool, then every class larger than its slot (exit 1 if any)
  tools/layout64.py -v    also every class each pool holds, with both sizes

A class bigger than its slot on 32-bit is reported too (a header that disagrees with the binary). Headers that
conflict with each other (clang errors) are counted on stderr; a class whose header fails to parse is missing.
Needs build/clang/compile_commands.json (python3 -I tools/clangdb.py).
"""
import glob, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "build", "layout64")
POOL_HEADER = os.path.join(ROOT, "include", "PoolClasses.h")
TARGETS = ("i686-pc-windows-msvc", "x86_64-pc-windows-msvc")
# slot type -> the base class of what the pool holds, where the slot is not that class itself
HOLDS = {
    "CCopPed": "CPed",
    "CTaskPoolSlot": "CTask",
    "CEventPoolSlot": "CEvent",
    "CVehiclePoolSlot": "CVehicle",
    "CCutsceneObject": "CObject",
    "CTaskAllocatorPoolSlot": "CTaskAllocator",
    "CPedAttractorSlot": "CPedAttractor",
}
RECORD = re.compile(r"^\s*0 \| (?:class|struct|union) (.+?)\s*$")
BASE = re.compile(r"^\s*\d+ \|\s+(?:class|struct) (.+?) \((?:primary |virtual )?base\)\s*$")
SIZE = re.compile(r"\[sizeof=(\d+)")


def pools():
    """[(storage type, pool name, global address)] from PoolClasses.h."""
    text = open(POOL_HEADER).read()
    return [("CCopPed" if slot == "CPed" else slot, name, addr)
            for slot, name, addr in re.findall(r"^typedef GamePool<(\w+)> (\w+);\s*// (0x[0-9a-f]+)", text, re.M)]


def compile_args():
    db = os.path.join(ROOT, "build", "clang", "compile_commands.json")
    if not os.path.exists(db):
        sys.exit(f"{db} missing: run python3 -I tools/clangdb.py")
    args = json.load(open(db))[0]["arguments"]
    return args[:args.index("-c")]


def dump(target, tu, args):
    """{record: (size, {transitive bases})} for one target."""
    a = [f"--target={target}" if x.startswith("--target=") else x for x in args]
    r = subprocess.run(a + ["-fsyntax-only", "-Wno-everything", "-Xclang", "-fdump-record-layouts-complete", tu],
                       capture_output=True, text=True)
    errors = r.stderr.count(" error: ")
    out, name, bases = {}, None, set()
    for line in r.stdout.split("\n"):
        if line.startswith("*** Dumping AST Record Layout"):
            name, bases = None, set()
        elif name is None and (m := RECORD.match(line)):
            name = m.group(1)
        elif name is not None and (m := BASE.match(line)):
            bases.add(m.group(1))
        elif name is not None and (m := SIZE.search(line)):
            out.setdefault(name, (int(m.group(1)), bases))
            name = None
    return out, errors


def main():
    verbose = "-v" in sys.argv[1:]
    os.makedirs(OUT, exist_ok=True)
    headers = sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.h"), recursive=True) +
                     glob.glob(os.path.join(ROOT, "include", "**", "*.h"), recursive=True))
    tu = os.path.join(OUT, "headers.cpp")
    with open(tu, "w") as f:
        f.writelines(f'#include "{h}"\n' for h in headers)  # absolute: not every folder is on the include path
    args = compile_args()
    with ThreadPoolExecutor(2) as ex:
        (l32, e32), (l64, e64) = ex.map(lambda t: dump(t, tu, args), TARGETS)
    if e32 or e64:
        print(f"note: {e32} / {e64} clang errors (32 / 64-bit) in {len(headers)} headers "
              f"(conflicting headers; their classes may be missing)", file=sys.stderr)

    bad = []
    for slot, pool, glob_addr in pools():
        base = HOLDS.get(slot, slot)
        if slot not in l32 or slot not in l64 or base not in l64:
            bad.append(f"{pool}: slot {slot} or base {base} not found in the layouts")
            continue
        s32, s64 = l32[slot][0], l64[slot][0]
        held = sorted(n for n, (_, b) in l64.items() if n == base or base in b)
        biggest = max(held, key=lambda n: l64[n][0])
        print(f"{pool:22} {glob_addr}  slot {slot:24} 0x{s32:x} / 0x{s64:x}  {len(held):3} classes from {base}, "
              f"largest 64-bit: {biggest} 0x{l64[biggest][0]:x}")
        for n in held:
            c32, c64 = l32.get(n, (0, ()))[0], l64[n][0]
            over = []
            if c32 > s32:
                over.append(f"32-bit 0x{c32:x} > 0x{s32:x}")
            if c64 > s64:
                over.append(f"64-bit 0x{c64:x} > 0x{s64:x}")
            if over:
                bad.append(f"{pool}: {n} {', '.join(over)}")
            if verbose:
                print(f"    {n:50} 0x{c32:x} / 0x{c64:x}{'  OVER' if over else ''}")
    for b in bad:
        print("OVER " + b)
    print(f"{len(bad)} class(es) larger than their pool slot")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
