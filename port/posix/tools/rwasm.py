#!/usr/bin/env python3
# rwasm.py ADDR [ADDR...] [-n N]: a function's asm until its last ret, calls named from the tree's `// 0x` declarations,
# calls through the device (a register loaded from gDevice 0xd23768, then its vtable) named by vtable slot from the
# Windows SDK 7.1 d3d9.h (GTA_WINSDK_D3D9, default: the main checkout's msvc/winsdk). Read-only; run from anywhere.
import re, subprocess, sys, os, functools
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
EXE = os.environ.get('GTA_EXE', os.path.expanduser('~/Projects/gta-sa/gta-sa.exe'))
@functools.lru_cache()
def names():
    out = subprocess.run(['grep', '-rhoE', r'\b[A-Za-z_][A-Za-z0-9_:~]*\s*\([^;{]*\)[^;{]*;\s*//\s*0x[0-9a-f]+', ROOT + '/src', ROOT + '/include'], capture_output=True, text=True).stdout
    d = {}
    for l in out.splitlines():
        m = re.match(r'([A-Za-z_][\w:~]*)\s*\(.*//\s*0x([0-9a-f]+)', l)
        if m: d.setdefault(int(m.group(2), 16), m.group(1))
    return d
SDK_D3D9 = os.environ.get('GTA_WINSDK_D3D9', os.path.expanduser('~/Projects/gtasa/msvc/winsdk/Include/d3d9.h'))
@functools.lru_cache()
def iface(name):
    s = open(SDK_D3D9, errors='replace').read()
    i = s.index(f'DECLARE_INTERFACE_({name}, IUnknown)'); j = s.index('};', i)
    return {k * 4: m for k, m in enumerate(re.findall(r'STDMETHOD_?\((?:[^,()]+,\s*)?(\w+)\)', s[i:j]))}
def vtable(): return iface('IDirect3DDevice9')
def dump(a, n):
    out = subprocess.run(['objdump', '-d', '-M', 'intel', '--no-show-raw-insn', f'--start-address={a}', f'--stop-address={a + 0x600}', EXE], capture_output=True, text=True).stdout
    lines = [l for l in out.splitlines() if re.match(r'\s+[0-9a-f]+:', l)]
    res = []; dev = set(); vt = set(); far = a
    for i, l in enumerate(lines):
        addr = int(l.split(':')[0], 16); ins = l.split(':', 1)[1].strip()
        if i > 0 and addr in names(): break   # the next known function
        m = re.match(r'j\w+\s+0x([0-9a-f]+)', ins)
        if m: far = max(far, int(m.group(1), 16))
        m = re.search(r'call\s+0x([0-9a-f]+)', ins)
        if m and int(m.group(1), 16) in names(): ins += '    ; ' + names()[int(m.group(1), 16)]
        # registers holding the device (0xd23768) and its vtable
        m = re.match(r'mov\s+(\w+), dword ptr \[0xd23768\]', ins)
        if m: dev.add(m.group(1)); vt.discard(m.group(1))
        else:
            m = re.match(r'mov\s+(\w+), dword ptr \[(\w+)\]$', ins)
            if m and m.group(2) in dev: vt.add(m.group(1)); dev.discard(m.group(1))
            else:
                m = re.match(r'(?:mov|lea|xor|pop|add|sub|and|or|shl|shr|imul|movzx|movsx)\s+(\w+)', ins)
                if m: dev.discard(m.group(1)); vt.discard(m.group(1))
        m = re.search(r'call\s+dword ptr \[(\w+) \+ 0x([0-9a-f]+)\]', ins)
        if m and m.group(1) in vt and int(m.group(2), 16) in vtable(): ins += '    ; dev->' + vtable()[int(m.group(2), 16)]
        elif m and m.group(1) not in vt: ins += '    ; (not the device)'
        m2 = re.search(r'call\s+dword ptr \[(\w+)\]$', ins)
        if m2 and m2.group(1) in vt: ins += '    ; dev->QueryInterface'
        if ins.startswith('call'): dev.clear(); vt.clear()   # eax/ecx/edx clobbered (conservative: all)
        res.append((addr, ins))
        nxt = lines[i + 1].split(':', 1)[1].strip() if i + 1 < len(lines) else ''
        if (ins.startswith('ret') or ins.startswith('jmp')) and addr >= far and (nxt.startswith('nop') or nxt.startswith('int3')): break
        if len(res) >= n: break
    print(f'== {a:#x} {names().get(a, "")}')
    for ad, ins in res: print(f'  {ad:x}: {ins}')
args = [x for x in sys.argv[1:]]
n = 60
if '-n' in args: i = args.index('-n'); n = int(args[i + 1]); del args[i:i + 2]
for x in args: dump(int(x, 16), n)
