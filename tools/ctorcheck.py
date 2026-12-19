#!/usr/bin/env python3
"""Compare writes to this in annotated x86 constructors and their Steam counterparts.

python3 -I tools/ctorcheck.py --all
python3 -I tools/ctorcheck.py src/Tasks/TaskTypes/TaskGoToPoint.cpp

Only partially reproduced stores at the same offset fail. --audit also
lists missing whole stores (common for loops and out-of-line base ctors).
This checks write coverage, not values, order, or path equivalence.
"""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import abicheck
import match
import relocs

ROOT = Path(match.ROOT)
CACHE = ROOT / 'build/ctorcheck/obj'


def constructors(paths):
    units = defaultdict(list)
    for addr, src, target, prefix in match.annotations():
        if not (target or prefix or '').startswith('??0'):
            continue
        file = Path(src)
        if not paths or any(p == file or p in file.parents for p in paths):
            units[file].append((addr, target, prefix))
    return units


def object_path(src):
    return CACHE / src.relative_to(ROOT).with_suffix('.obj')


def compile_unit(src, newest):
    obj = object_path(src)
    obj.parent.mkdir(parents=True, exist_ok=True)
    if obj.exists() and obj.stat().st_size and obj.stat().st_mtime > max(newest, src.stat().st_mtime):
        return match.coff(obj.read_bytes())
    parsed, messages = match.compile_unit(str(src), match.DEFAULT_FLAGS, obj=str(obj))
    if not parsed:
        obj.unlink(missing_ok=True)
        raise RuntimeError(f"{src}: {messages}")
    return parsed


WIDTH = {'BYTE': 1, 'WORD': 2, 'DWORD': 4, 'QWORD': 8}
MEM = re.compile(r'(?:(BYTE|WORD|DWORD|QWORD) PTR )?\[(e\w\w)(?:\+(0x[\da-f]+))?\]')
FAMILY = {r: 'e' + c + 'x' for c in 'abcd' for r in (c + 'x', c + 'l', c + 'h')}
FAMILY.update(si='esi', di='edi')
GPRS = {'eax', 'ebx', 'ecx', 'edx', 'esi', 'edi'}


def address(operand, regs):
    m = MEM.fullmatch(operand)
    if m and m[2] in regs:
        return regs[m[2]] + int(m[3] or '0', 0), WIDTH.get(m[1], 0)
    return None


def writes(code):
    """Return (instruction offset, field offset, affected bits) for direct writes.

    A value (offset, mask) still carries those bits from the old field.
    Follow forward branches, intersect facts at joins and ignore back edges.
    Aggregate possible stores, without assuming that any particular path runs.
    """
    ins = abicheck.decode(code, 0)
    if not ins:
        raise RuntimeError('no instructions decoded')
    incoming = defaultdict(list)
    live = True
    regs = {'ecx': 0}
    values = {}
    constants = {}
    result = []
    for pc, (_, mn, op) in ins.items():
        for state in incoming.pop(pc, ()):
            if not live:
                regs, values, constants = state
                live = True
            else:
                for table, other in zip((regs, values, constants), state):
                    for name in list(table):
                        if table[name] != other.get(name):
                            del table[name]
        if not live:
            continue
        if mn.startswith('j'):
            target = abicheck.target(op)
            if target is not None and target > pc:
                incoming[target].append((regs.copy(), values.copy(), constants.copy()))
            live = mn != 'jmp'
            continue
        if mn == 'call':
            for reg in ('eax', 'ecx', 'edx'):
                regs.pop(reg, None)
            values.clear()
            constants.clear()
            continue
        if mn.startswith('ret'):
            live = False
            continue
        if mn in ('push', 'cmp', 'test', 'nop'):
            continue
        dst, _, src = op.partition(',')
        dest = address(dst, regs)
        source = address(src, regs)
        imm = int(src, 0) if re.fullmatch(r'0x[\da-f]+|\d+', src) else constants.get(src)
        if dest and mn in ('mov', 'fst', 'fstp', 'and', 'or'):
            off, size = dest
            mask = (1 << (size * 8)) - 1
            if mn in ('and', 'or'):
                if imm is None:
                    continue
                mask &= ~imm if mn == 'and' else imm
            elif mn == 'mov' and src in values and values[src][0] == off:
                mask &= ~values[src][1]
            if mask:
                result.append((pc, off, mask))
            continue
        reg = FAMILY.get(dst, dst)
        if reg not in GPRS:
            continue
        alias = None
        if mn == 'mov':
            alias = regs.get(src)
        elif mn == 'lea' and source:
            alias = source[0]
        value = None
        constant = None
        if mn in ('mov', 'movzx'):
            constant = imm
            if source:
                value = (source[0], (1 << (8 * source[1])) - 1)
            else:
                value = values.get(src)
        elif mn in ('and', 'or'):
            value = values.get(dst)
            if value and imm is not None:
                value = (value[0], value[1] & (imm if mn == 'and' else ~imm))
            elif mn == 'or' and src in values:
                value = values[src]
        elif mn == 'xor' and dst == src:
            constant = 0
        regs.pop(reg, None)
        if alias is not None:
            regs[reg] = alias
        for table in (values, constants):
            for name in list(table):
                if FAMILY.get(name, name) == reg:
                    del table[name]
        # MSVC commonly loads a byte via movzx and then masks the low byte.
        names = [dst]
        if dst == reg:
            names.append(reg[1:])
        if reg[1] in 'abcd' and dst.endswith('x'):
            names.append(reg[1] + 'l')
        for name in names:
            if value is not None:
                values[name] = value
            if constant is not None:
                constants[name] = constant
    return result


def coverage(stores):
    covered = defaultdict(int)
    for _, off, mask in stores:
        while mask:
            covered[off] |= mask & 255
            mask >>= 8
            off += 1
    return covered


def missing(original, ours):
    """A partial initialization with a common start is stronger than an unmatched store."""
    covered = coverage(ours)
    starts = defaultdict(int)
    for _, off, mask in ours:
        starts[off] |= mask
    seen = set()
    for pc, off, mask in original:
        gap = mask
        for i in range((mask.bit_length() + 7) // 8):
            gap &= ~(covered[off + i] << (8 * i))
        if gap and (off, gap) not in seen:
            seen.add((off, gap))
            yield pc, off, gap, bool(starts[off] & mask)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('paths', nargs='*', type=Path)
    parser.add_argument('--all', action='store_true', help='check every annotated constructor')
    parser.add_argument('--audit', action='store_true', help='also show unmatched stores for manual review')
    args = parser.parse_args()
    if args.all == bool(args.paths):
        parser.error('specify --all or source paths')
    for path in args.paths:
        if not path.exists():
            parser.error(f'no such path: {path}')
    units = constructors([p.resolve() for p in args.paths])
    if not units:
        parser.error('no annotated constructors found')
    exe = Path(match.EXE).read_bytes()
    lines = (ROOT / 'build/functions.tsv').read_text().splitlines()
    sizes = {int(a, 16): int(n) for a, n, _ in (line.split('\t') for line in lines)}
    starts = set(sizes) | {a for a, _, _, _ in match.annotations()}
    newest = relocs._newest_header()

    def prepare(src):
        parsed = compile_unit(src, newest)
        return {s['name'] for s in parsed[1] if s['func'] and s['sec'] > 0 and s['name'].startswith('??0')}

    def check(item):
        src, entries = item
        parsed = match.coff(object_path(src).read_bytes())
        rows = []
        checked = 0
        for addr, target, prefix in entries:
            got = match.extract(addr, parsed, target, prefix, exe)
            if isinstance(got, str):
                raise RuntimeError(f"{src.name}: {addr:#x} cannot resolve {target or prefix} in selected units")
            mine, theirs, _, fn = got
            end = addr + len(mine)
            # A matching prefix can still leave out stores at the end.
            if mine == theirs and (end in starts or match.exe_bytes(exe, end, 1) == b'\xcc'):
                continue
            checked += 1
            raw = parsed[0][fn['sec'] - 1]['data'][fn['value']:][:len(mine)]
            if addr not in sizes:
                raise RuntimeError(f"{addr:#x} missing from build/functions.tsv")
            original = match.exe_bytes(exe, addr, sizes[addr])
            for pc, off, gap, partial in missing(writes(original), writes(raw)):
                if partial or args.audit:
                    rows.append((addr, partial, f"{src.relative_to(ROOT)} {fn['name'].split('@')[0][3:]} "
                                 f"Steam {addr+pc:#x} this+{off:#x} missing mask {gap:#x}"))
        return checked, rows

    total = sum(map(len, units.values()))
    with ThreadPoolExecutor(int(os.environ.get('MATCH_JOBS', 6))) as pool:
        # Header-defined constructors may only be emitted in a caller. Only
        # redirect exact decorated names, never a possibly overloaded prefix.
        emitted = dict(zip(units, pool.map(prepare, units)))
        owners = {name: src for src in sorted(emitted) for name in emitted[src]}
        selected = defaultdict(list)
        for src, annotations in units.items():
            for entry in annotations:
                target = entry[1]
                owner = src if target in emitted[src] else owners.get(target, src)
                selected[owner].append(entry)
        results = list(pool.map(check, selected.items()))
    rows = sorted(row for _, findings in results for row in findings)
    for addr, partial, detail in rows:
        print(f"{addr:#x} {'PARTIAL' if partial else 'AUDIT'} {detail}")
    errors = sum(partial for _, partial, _ in rows)
    print(f"{total} constructors, {sum(n for n, _ in results)} nonmatching, {errors} partial stores")
    return int(bool(errors))


if __name__ == '__main__':
    try:
        sys.exit(main())
    except (OSError, RuntimeError) as error:
        sys.exit(str(error))
