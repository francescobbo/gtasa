#!/usr/bin/env python3
"""Compare Steam and MSVC command tables and reachable script helper calls.

Run with decimal opcodes to inspect a subset. Without arguments, audit all
27 dispatchers. This checks coverage and direct calls, not path equivalence.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import match
import relocs
import stackmap

HELPERS = {
    0x468c50: 'ReadTextLabel',
    0x468fa0: 'CollectParameters',
    0x4692e0: 'StoreParameters',
    0x469450: 'ReadParametersForNewScript',
    0x469630: 'GetIndexOfGlobalVariable',
    0x4696d0: 'GetPointerToScriptVariable',
    0x48af00: 'UpdateCompareFlag',
}


def word(data, pos):
    return struct.unpack_from('<I', data, pos)[0]


def compiled(unit, prefix):
    if not unit.parsed:
        raise ValueError(unit.msgs)
    fn = next(s for s in unit.syms.values() if s['name'].startswith(prefix))
    sec = unit.parsed[0][fn['sec'] - 1]
    code = bytearray(sec['data'])
    calls = {}
    for offset, index, kind in sec['rels']:
        sym = unit.syms[index]
        if sym['sec'] == fn['sec']:
            struct.pack_into('<I', code, offset, word(code, offset) + sym['value'])
        elif kind == 0x14:
            calls[offset - 1] = sym['name'].split('@')[0].lstrip('?')
    return code, calls


def dispatch(code, base, group):
    # All 27 have an unsigned bounds check, then an optional byte map
    # (movzx reg, byte ptr [reg+map]) and jmp [reg*4+table].
    jump = code.index(b'\xff\x24', 0, 192)
    ja = code.rindex(b'\x0f\x87', 0, jump)
    if code[ja - 3] != 0x83 or code[ja - 2] & 0xf8 != 0xf8:
        raise ValueError(f'{group}: unrecognised switch bounds')
    count = code[ja - 1] + 1
    default = ja + 6 + word(code, ja + 2)
    table = word(code, jump + 3) - base
    mapping = word(code, jump - 4) - base if code[jump - 7:jump - 5] == b'\x0f\xb6' else None
    if group == 0:
        first = 0
    elif group == 100:
        if b'\x83\xc0\x9c' not in code[:ja]:
            raise ValueError('expected add eax,-100')
        first = 100
    else:
        first, = [k for k in range(group, group + 100) if struct.pack('<i', -k) in code[:ja]]
    if first + count > group + 100 or not jump < default < table <= len(code):
        raise ValueError(f'{group}: invalid switch bounds')
    entries = {}
    for index in range(count):
        slot = code[mapping + index] if mapping is not None else index
        target = word(code, table + slot * 4) - base
        if not jump < target < table:
            raise ValueError(f'{first + index}: invalid case target {target:#x}')
        if target != default:
            entries[first + index] = target
    return entries, code[:table]


def reachable(code, base, calls):
    ins = stackmap.disasm(code)
    positions = {offset: j for j, (offset, _) in enumerate(ins)}

    def trace(entry):
        pending = [(positions[entry], None, None)]
        seen, result = set(), set()
        while pending:
            j, arg, immediate = pending.pop()
            if (j, arg, immediate) in seen or j >= len(ins):
                continue
            seen.add((j, arg, immediate))
            offset, line = ins[j]
            op, *args = line.split()
            if op.startswith('ret'):
                continue
            if op == 'push':
                arg = int(args[0], 16) if args[0].startswith('0x') else None
                if immediate and immediate[0] == args[0]:
                    arg = immediate[1]
            # Opcode 2359 uses mov ebx,1 followed by push ebx.
            m = re.fullmatch(r'mov\s+(e\w+),(0x[0-9a-f]+)', line)
            immediate = (m[1], int(m[2], 16)) if m else None
            if op == 'call':
                name = calls.get(offset)
                if base and args[0].startswith('0x'):
                    name = HELPERS.get((base + int(args[0], 16)) & 0xffffffff)
                if name in HELPERS.values():
                    if name in ('CollectParameters', 'StoreParameters', 'GetPointerToScriptVariable'):
                        name += f'({arg})'
                    result.add(name)
                arg = None
            if op.startswith('j'):
                if args[0].startswith('0x'):
                    pending.append((positions[int(args[0], 16)], arg, None))
                if op == 'jmp':
                    continue  # nested indirect jumps are outside this check
            pending.append((j + 1, arg, immediate))
        return sorted(result)
    return trace


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('opcodes', type=int, nargs='*')
    args = parser.parse_args()
    wanted = set(args.opcodes or range(2700))
    if not wanted <= set(range(2700)):
        parser.error('expected an opcode from 0 to 2699')
    groups = {k // 100 * 100 for k in wanted}
    funcs = {}
    for address, src, _, prefix in match.annotations():
        m = re.fullmatch(r'\?ProcessCommands(\d+)To\d+@CRunningScript@@', prefix or '')
        if m and int(m[1]) in groups:
            funcs[int(m[1])] = address, src, prefix
    if groups != funcs.keys():
        raise ValueError(f'missing dispatchers: {groups - funcs.keys()}')
    paths = sorted({src for _, src, _ in funcs.values()})
    Path(relocs.OBJDIR).mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(4) as pool:
        units = dict(zip(paths, pool.map(relocs.Unit, paths)))
    differences = handled = 0
    for group, (address, src, prefix) in sorted(funcs.items()):
        original, code = dispatch(match.exe_bytes(stackmap.EXE, address, 0x4000), address, group)
        obj, calls = compiled(units[src], prefix)
        ours, mine = dispatch(obj, 0, group)
        left = reachable(code, address, {})
        right = reachable(mine, 0, calls)
        for k in sorted(wanted.intersection(range(group, group + 100))):
            a = left(original[k]) if k in original else 'default'
            b = right(ours[k]) if k in ours else 'default'
            handled += k in original
            differences += a != b
            if args.opcodes or a != b:
                print(f'{k:4} {address + original[k]:#x}' if k in original else f'{k:4} default',
                      a, '==' if a == b else '!=', b)
    print(f'{len(wanted)} opcodes, {handled} non-default, {differences} differences')
    return int(bool(differences))


if __name__ == '__main__':
    sys.exit(main())
