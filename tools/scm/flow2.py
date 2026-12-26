# flow.py: flow-following decode of main.scm. Roots: main entry; START_NEW_SCRIPT targets; LOAD_AND_LAUNCH_MISSION missions.
import json, struct, sys
ORDER = []
import os
HERE = os.path.dirname(os.path.abspath(__file__))
GAME = os.path.expanduser(os.environ.get('GTA_DIR', '~/Projects/gta-sa'))
pc = {int(k): v for k, v in json.load(open(os.path.join(HERE, 'pcount6.json'))).items()}
pc[0x871] = [18, False]; pc[0x872] = [18, False]
OV = {0x180: 1, 0x4e5: 6, 0x4e6: 8, 0x8e3: 7, 0x8e4: 9, 0x4e9: 6, 0x4ea: 8, 0x1ab: 6, 0x1ac: 8}
for c in range(0xec, 0xf2): OV[c] = 6
for c in range(0xfe, 0x104): OV[c] = 8
for c in (0xf2, 0xf3, 0xf4, 0x202, 0x203, 0x204, 0x471, 0x472, 0x473): OV[c] = 5
for c in (0x104, 0x105, 0x106, 0x205, 0x206, 0x207, 0x474, 0x475, 0x476): OV[c] = 6
for c in (0x1ad, 0x1ae): OV[c] = 6
for c in (0x1af, 0x1b0): OV[c] = 8
for c in range(0x1a1, 0x1a6): OV[c] = 6
for c in range(0x1a6, 0x1ab): OV[c] = 8
for c, n in OV.items(): pc[c] = [n, False]
d = open(os.path.join(GAME, 'data', 'script', 'main.scm'), 'rb').read()
SZ = {1: 4, 2: 2, 3: 2, 4: 1, 5: 2, 6: 4, 7: 6, 8: 6, 9: 8, 0xa: 2, 0xb: 2, 0xc: 6, 0xd: 6, 0xf: 16, 0x10: 2, 0x11: 2, 0x12: 6, 0x13: 6}
CODE0 = 0xdaa8
nmis = struct.unpack_from('<H', d, 0xcfa4 + 8 + 8)[0]
MIS = list(struct.unpack_from(f'<{nmis}i', d, 0xcfa4 + 24))
def param(p):
    t = d[p]
    if t == 0xe: return p + 2 + d[p + 1], t, None
    if t in SZ:
        v = None
        if t == 1: v = struct.unpack_from('<i', d, p + 1)[0]
        elif t == 4: v = struct.unpack_from('<b', d, p + 1)[0]
        elif t == 5: v = struct.unpack_from('<h', d, p + 1)[0]
        return p + 1 + SZ[t], t, v
    if t > 0x13: return p + 8, 9, None
    raise ValueError(f'type {t} at {p:#x}')
def op(p):
    w = struct.unpack_from('<H', d, p)[0]; c = w & 0x7fff; q = p + 2
    if c not in pc: raise ValueError(f'unknown op {c:#x} at {p:#x}')
    n, va = pc[c]; vals = []
    for _ in range(n):
        q, t, v = param(q); vals.append(v)
    if va:
        while d[q] != 0:
            q, t, v = param(q); vals.append(v)
        q += 1
    if c == 0x5b6: q += 0x80
    return q, c, vals
def resolve(v, base):
    if v is None: raise ValueError('bad label')
    return base - v if v < 0 else v
def walk(root, base, tag, seen, ops, roots, errs):
    work = [root]
    while work:
        p = work.pop()
        while p not in seen:
            seen.add(p)
            try: q, c, vals = op(p)
            except Exception as e: errs.append((tag, str(e))); break
            if c not in ops: ORDER.append((c, tag, p))
            ops.setdefault(c, set()).add(tag)
            nxt = q
            try: _ = [resolve(vals[0], base) for _ in [0] if c in (0x2,0x4c,0x4d,0x50,0x4f,0xd7)]
            except Exception: errs.append((tag, f'bad label op {c:#x} at {p:#x}')); break
            if c in (0x2, 0x4c, 0x4d, 0x50): work.append(resolve(vals[0], base))
            if c == 0x2 or c in (0x51, 0x4e): break
            if c in (0x4f, 0xd7): roots.append((resolve(vals[0], base), base, f'{tag}>s{resolve(vals[0],base):x}'))
            if c == 0x417 and (tag == 'main' or vals[0] <= 3 and tag.startswith('m')) and vals[0] <= 3: roots.append((MIS[vals[0]], MIS[vals[0]], f'm{vals[0]}'))
            if c in (0x871, 0x872):
                if c == 0x871: work.append(resolve(vals[3], base)); pairs = vals[4:]
                else: pairs = vals
                for i in range(0, len(pairs), 2):
                    if pairs[i+1] is not None and pairs[i] != -1: work.append(resolve(pairs[i+1], base))
            p = nxt
if __name__ == '__main__':
    ops, seen, errs, done = {}, set(), [], set()
    roots = [(CODE0, 0, 'main')]
    while roots:
        r, b, t = roots.pop(0)
        if (r, b) in done: continue
        done.add((r, b)); walk(r, b, t, seen, ops, roots, errs)
    json.dump({hex(k): sorted(v) for k, v in ops.items()}, open('ops_intro.json', 'w'), indent=0)
    print(sorted(t for _, _, t in [(0,0,x[2]) for x in []]))
    print(errs)
    W=set(json.load(open('written.json')))
    rem=[(hex(c),t,hex(p)) for c,t,p in ORDER if c not in W]
    json.dump(rem,open('remaining.json','w'))
    print(len(rem),'remaining')
    print(len(ops), 'opcodes', len(done), 'roots', len(errs), 'errors'); print(errs[:20])
