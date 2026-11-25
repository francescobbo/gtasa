# gen2.py listing funcname: literal C transcription of straight-line init code that calls
# thiscall/cdecl helpers with pointers to stack temporaries. Emits declarations + body.
import re,sys,struct,subprocess
S='/tmp/claude-1000/-home-fb-Work-noo/fc90a683-5941-4535-a776-947c809f2edd/scratchpad'
exec(open(S+'/jt.py').read().split('# usage')[0])
RDATA=(0x858000,0x8f0000)
def retn(addr):
    out=subprocess.run([S+'/dis.sh',hex(addr)],capture_output=True,text=True).stdout
    for l in out.splitlines():
        m=re.search(r':ret\s*(0x[0-9a-f]+)?',l)
        if m: return int(m.group(1),16)//4 if m.group(1) else 0
    return 0
FRAME=0x100
st=[]; regs={}; push=[]; globs={}; callees={}; body=[]
def g(addr,t):
    globs[addr]=globs.get(addr,t); return f'g{t}_{addr:x}'
def fconst(sz,a):
    if sz=='DWORD': return repr(struct.unpack('<f',rd(a,4))[0])+'f'
    return repr(struct.unpack('<d',rd(a,8))[0])
def mem(m,wantf=False):
    m=m.strip()
    mm=re.match(r'(BYTE|WORD|DWORD|QWORD) PTR \[ebp-0x([0-9a-f]+)\]$',m)
    T={'BYTE':'B','WORD':'W','DWORD':'F' if wantf else 'D','QWORD':'Q'}
    if mm: return f'L{T[mm.group(1)]}(0x{mm.group(2)})'
    mm=re.match(r'(BYTE|WORD|DWORD|QWORD) PTR ds:0x([0-9a-f]+)$',m)
    if mm:
        a=int(mm.group(2),16)
        if RDATA[0]<=a<RDATA[1] and mm.group(1) in('DWORD','QWORD') and wantf: return fconst(mm.group(1),a)
        return g(a,T[mm.group(1)])
    mm=re.match(r'ds:0x([0-9a-f]+)$',m)
    if mm: return g(int(mm.group(1),16),'D')
    mm=re.match(r'(BYTE|WORD|DWORD) PTR \[(e[a-d]x|e[sd]i)(?:\+0x([0-9a-f]+))?\]$',m)
    if mm:
        T2={'BYTE':'unsigned char','WORD':'short','DWORD':'float' if wantf else 'int'}[mm.group(1)]
        return f'(*({T2}*)((char*)({regs.get(mm.group(2),mm.group(2))}) + 0x{mm.group(3) or "0"}))'
    return None
def val(x):
    if x in regs: return regs[x]
    if x.startswith('0x') or re.match(r'-?\d+$',x): return x
    m=mem(x)
    return m if m else x
for l in open(sys.argv[1]):
    m=re.match(r'\s*([0-9a-f]+):(\S+)\s*(.*)$',l.rstrip())
    if not m: continue
    a,op,args=m.groups(); args=args.strip()
    if a=='%x'%int(sys.argv[3],16) if len(sys.argv)>3 else False: break
    try:
        if op in('push',) and args in('ebp','ebx','esi','edi') and not push and not body: continue
        if op=='mov' and args=='ebp,esp': continue
        if op=='sub' and args.startswith('esp,'): continue
        if op in('pop','ret','leave'): continue
        if op=='mov' and args=='esp,ebp': continue
        if op=='fldz': st.append('0.0f'); continue
        if op=='fld1': st.append('1.0f'); continue
        if op=='fld':
            mm=re.match(r'st\((\d)\)$',args)
            if mm: st.append(st[-1-int(mm.group(1))]); continue
            st.append(mem(args,True)); continue
        if op=='fild': st.append(f'(float){mem(args)}'); continue
        if op in('fst','fstp'):
            if args=='DWORD PTR [esp]':
                push[-1]=('f',st[-1])
            else:
                body.append(f'    {mem(args,True)} = {st[-1]};')
            if op=='fstp': st.pop()
            continue
        if op=='fxch':
            i=int(re.match(r'st\((\d)\)',args).group(1)); st[-1],st[-1-i]=st[-1-i],st[-1]; continue
        mo=re.match(r'(fadd|fsub|fmul|fdiv)(p?)$',op)
        if mo:
            o={'fadd':'+','fsub':'-','fmul':'*','fdiv':'/'}[mo.group(1)]
            mm=re.match(r'st\((\d)\),st$',args)
            if mm:
                i=int(mm.group(1)); st[-1-i]=f'({st[-1-i]} {o} {st[-1]})'
                if mo.group(2): st.pop()
                continue
            mm=re.match(r'st,st\((\d)\)$',args)
            if mm: i=int(mm.group(1)); st[-1]=f'({st[-1]} {o} {st[-1-i]})'; continue
            st[-1]=f'({st[-1]} {o} {mem(args,True)})'; continue
        if op=='xor':
            r=args.split(',')
            if r[0]==r[1]: regs[r[0]]='0'; regs[{'eax':'al','ebx':'bl','ecx':'cl','edx':'dl'}.get(r[0],'')]='0'; continue
        if op=='lea':
            dst,s=args.split(',',1)
            mm=re.match(r'\[ebp-0x([0-9a-f]+)\]$',s)
            if mm: regs[dst]=f'(int)(frame + 0x{FRAME:x} - 0x{mm.group(1)})'; continue
            mm=re.match(r'\[(e[a-d]x|e[sd]i)\+0x([0-9a-f]+)\]$',s)
            if mm: regs[dst]=f'(int)((char*)({regs.get(mm.group(1),mm.group(1))}) + 0x{mm.group(2)})'; continue
        if op=='mov':
            dst,s=[x.strip() for x in args.split(',',1)]
            if re.match(r'(e[a-d]x|e[sd]i|[a-d]l)$',dst):
                if s.startswith('0x'): regs[dst]=s; continue
                if s in regs: regs[dst]=regs[s]; continue
                regs[dst]=val(s); continue
            dd=mem(dst)
            if dd:
                v=val(s)
                if dd.startswith('gD_') and re.match(r'[a-d]l$',s): dd='gB_'+dd[3:]; globs[int(dd[3:],16)]='B'
                body.append(f'    {dd} = {v};'); continue
        if op=='push':
            v=val(args); push.append(('i',v)); continue
        if op=='add' and re.match(r'e[a-d]x|e[sd]i',args) and args.split(',')[0] in regs and args.split(',')[1].startswith('0x'):
            r_,k_=args.split(','); regs[r_]=f'(int)((char*)({regs[r_]}) + {k_})'; continue
        if op=='add' and args.startswith('esp,'):
            n=int(args.split(',')[1],16)//4; del push[max(0,len(push)-n):]; continue
        if op=='call':
            t=int(args,16); n=retn(t)
            thisc = n>0 or True
            ecx=regs.get('ecx')
            argsl=list(reversed(push[len(push)-n:])) if n else []
            if n: del push[len(push)-n:]
            sig=','.join('float' if k=='f' else 'int' for k,_ in argsl)
            name=f'T_{t:x}'
            callees[t]=(name,sig)
            argstr=', '.join(v for _,v in argsl)
            obj = ecx if ecx else '0'
            if obj.startswith('0x'): obj=g(int(obj,16),'O')
            body.append(f'    (({name}*)({obj}))->Call({argstr});')
            regs.pop('eax',None)
            continue
    except Exception as e:
        body.append(f'    // !! {a} {op} {args} ({e})'); continue
    body.append(f'    // {a} {op} {args}')
for t,(n,sig) in sorted(callees.items()):
    print(f'struct {n} {{ void Call({sig}); }}; // 0x{t:x}')
for a,t in sorted(globs.items()):
    ty={'B':'unsigned char','W':'short','D':'int','F':'float','O':'char'}[t]
    print(f'extern {ty} g{t}_{a:x}{"[]" if t=="O" else ""}; // 0x{a:x}')
print('---')
print('\n'.join(body))
print(f'    // x87 left {st} pushes left {push}')
