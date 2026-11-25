# pc6.py: parameter counts per command = max over the case's control-flow paths (jcc both ways) of the
# parameter reads (CollectParameters / StoreParameters counts, var / label / var-index reads), plus
# varargs; command-specific helper counts for the param-reading member helpers.
import json, re, subprocess, bisect, sys
sys.setrecursionlimit(100000)
FUNCS = '46af70 46bcf0 46e2f0 481890 4829e0 483770 484790 484e70 4867a0 488f60 48ee20 48fc90 490ef0 4925d0 4943c0 496710 499ad0 49ccb0 472860 4708b0 477b70 4762c0 47a1c0 47bbc0 47d870 47fef0 47f470'.split()
EXE = '/home/fb/Projects/gta-sa/gta-sa.exe'
D = '/tmp/claude-1000/-home-fb-Work-noo/fc90a683-5941-4535-a776-947c809f2edd/scratchpad'
out = subprocess.run(['objdump', '-d', '-M', 'intel', '--no-show-raw-insn', '--start-address=0x468000', '--stop-address=0x4a0000', EXE], capture_output=True, text=True).stdout
addrs, insl = [], []
for l in out.splitlines():
    m = re.match(r'\s*([0-9a-f]+):\t(.*)', l)
    if m: addrs.append(int(m.group(1), 16)); insl.append(re.sub(r'\s+', ' ', m.group(2).strip()))
def H(cmd):  # param-reading member helpers (count for this command)
    return {
      '0x48c2f0': 8 if cmd >= 0xfe else 6, '0x48c680': 6 if cmd >= 0x104 else 5,
      '0x48c9f0': 6 if cmd >= 0x205 else 5, '0x48cd30': 6 if cmd >= 0x474 else 5,
      '0x48d070': 8 if cmd >= 0x1af else 6, '0x48d370': 8 if cmd == 0x4e6 else 6,
      '0x48db10': 9 if cmd == 0x8e4 else 7, '0x48ea50': 8 if cmd == 0x4ea else 6,
      '0x48e400': 8 if cmd == 0xa4 or 0x1a6 <= cmd <= 0x1aa else 6,
      '0x48e790': 8 if cmd in (0xb1, 0x1ac) else 6,
      '0x475930': 3 + ({0x605: 6, 0x812: 6, 0xa1a: 6, 0x88a: 8}.get(cmd, 0)),
      '0x48d610': 9 if 0x5fc <= cmd <= 0x601 else 7,
    }
memo = {}
def best(idx, dflt, cmd, depth=0):
    key = (idx, cmd)
    if key in memo: return memo[key]
    memo[key] = 0  # cycle guard
    n = 0; last = None; i = idx; steps = 0; res = None
    while i < len(insl) and steps < 800:
        steps += 1; ins = insl[i]; i += 1
        if ins.startswith('push'):
            m = re.match(r'push (0x[0-9a-f]+)$', ins); last = int(m.group(1), 16) if m else None; continue
        if ins.startswith('call'):
            t = ins.split()[-1]
            if t in ('0x468fa0', '0x4692e0'): n += last or 0
            elif t in ('0x4696d0', '0x468c50', '0x469630'): n += 1
            elif t in H(cmd): n += H(cmd)[t]
            elif t in ('0x470360',): n += best(bisect.bisect_left(addrs, int(t, 16)), -1, cmd, depth + 1)
            last = None; continue
        if ins.startswith('ret'): res = n; break
        m = re.match(r'(j[a-z]+) (0x[0-9a-f]+)$', ins)
        if m:
            tgt = int(m.group(2), 16)
            if m.group(1) == 'jmp':
                if tgt == dflt or not (0x468000 <= tgt < 0x4a0000): res = n; break
                i = bisect.bisect_left(addrs, tgt); continue
            j = bisect.bisect_left(addrs, tgt)
            other = best(j, dflt, cmd, depth + 1) if tgt != dflt else 0
            rest = best(i, dflt, cmd, depth + 1)
            res = n + max(other, rest); break
        if ins.startswith('jmp'): res = n; break
    if res is None: res = n
    memo[key] = res
    return res
res = {}
for k, f in enumerate(FUNCS):
    r = subprocess.run(['python3', D + '/cases.py', f, str(k * 100)], capture_output=True, text=True)
    dflt = int(re.search(r'default (0x[0-9a-f]+)', r.stderr).group(1), 16)
    labs = [int(x, 16) for x in re.findall(r'0x[0-9a-f]+', r.stdout.split('\n', 1)[1])][:100]
    for i, a in enumerate(labs):
        if a == dflt: continue
        cmd = k * 100 + i; memo.clear()
        n = best(bisect.bisect_left(addrs, a), dflt, cmd)
        # varargs: a call to 0x469450 on the straight path
        j = bisect.bisect_left(addrs, a); va = False
        for s in range(300):
            if j + s >= len(insl): break
            x = insl[j + s]
            if x == 'call 0x469450': va = True; break
            if x.startswith('ret'): break
        res[cmd] = [n, va]
res[0x871] = [18, False]; res[0x872] = [18, False]; res[0x180] = [1, False]
json.dump(res, open(D + '/opcodes/pcount6.json', 'w'))
old = json.load(open(D + '/opcodes/pcount5.json'))
diff = [(hex(c), old.get(str(c)), v) for c, v in sorted(res.items()) if old.get(str(c), [None])[0] != v[0]]
print(len(diff), 'differ'); print(diff[:80])
