# tree.py addr [depth]: missing callees (not in src/pending, not library) recursively, with sizes
import re,subprocess,sys,os,glob
S='/tmp/claude-1000/-home-fb-Work-noo/fc90a683-5941-4535-a776-947c809f2edd/scratchpad'
have=set()
for f in glob.glob('src/**/*.cpp',recursive=True)+glob.glob('src/**/*.h',recursive=True)+glob.glob('build/exe/pending/**/*.cpp',recursive=True):
    for l in open(f,errors='ignore'):
        m=re.match(r'^// 0x([0-9a-f]+)\b',l)
        if m: have.add(int(m.group(1),16))
def dis(a): return subprocess.run([S+'/dis.sh',hex(a)],capture_output=True,text=True).stdout
seen=set()
def walk(a,d,maxd):
    if a in seen: return
    seen.add(a)
    t=dis(a); n=t.count('\n')
    print('  '*d+f'{a:#x} {n}' + ('' if a not in have else ' (have)'))
    if (a in have and d>0) or d>=maxd: return
    for m in re.finditer(r'call   0x([0-9a-f]+)',t):
        c=int(m.group(1),16)
        if c>=0x77d704 or c<0x401000: continue
        walk(c,d+1,maxd)
walk(int(sys.argv[1],16),0,int(sys.argv[2]) if len(sys.argv)>2 else 6)
