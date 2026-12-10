"""Progress grid: one square per function, in address order.

Usage: ./match | python3 tools/progress.py   ->  build/progress.html
green = MATCH or linked from the original .lib (build/libcmt_hits.txt, build/libcmt_sections.txt), orange = annotated but not matching, striped gray = linked library (units.txt lib/crt), gray = not started.
EH funclets (units.txt eh) are left out: the compiler emits them with their game functions.
"""
import bisect, json, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

funcs = [(int(a, 16), name) for a, _, name in (l.rstrip("\n").split("\t") for l in open(f"{ROOT}/build/functions.tsv"))]
ranges = []
for l in open(f"{ROOT}/units.txt"):
    p = l.split()
    if len(p) >= 4 and not l.startswith("#"):
        ranges.append((int(p[0], 16), int(p[1], 16), p[3]))

def kind(a):
    return next((k for s, e, k in ranges if s <= a < e), "?")

status = {}  # addr -> "m" (match) / "w" (started)
spans = []  # (start, end) of matched functions
extra = []  # (addr, name) of every function ./match names
for l in sys.stdin:
    m = re.match(r"(0x[0-9a-f]+)\s+(\S+)(?:\s+(\S+)\s+(\d+)b)?", l)
    if m:
        m = [m[0], m[1], m[2], m[4], m[3]]
        if m[4]:
            extra.append((int(m[1], 16), m[4]))
        status[int(m[1], 16)] = "m" if m[2] == "MATCH" else "w"
        if m[2] == "MATCH" and m[3]:
            spans.append((int(m[1], 16), int(m[1], 16) + int(m[3])))
assert status, "no ./match output on stdin"
# Not functions of their own, so no square: tails Ghidra split off a matched function after an early return
# (inside its bytes), and catch blocks (MSVC emits them right after their function's body)
# functions we have source for that the Ghidra list (build/functions.tsv) lacks: hand-written assembly that is
# reached through pointer tables only. They get a square too.
ours = dict(extra)
funcs = [(a, ours[a] if n.startswith("FUN_") and a in ours else n) for a, n in funcs]  # our name beats Ghidra's placeholder
known = {a for a, _ in funcs}
for l in extra:
    if l[0] not in known:
        funcs.append(l)
funcs.sort()
starts = [a for a, _ in funcs]
inside = {a for s, e in spans for a in starts[bisect.bisect_right(starts, s):bisect.bisect_left(starts, e)] if a not in status}

# runtime functions byte-identical to the original libcmt.lib (tools/libscan.py): linked from that .lib
orig_lib = set()
if os.path.exists(f"{ROOT}/build/libcmt_hits.txt"):
    orig_lib = {int(l.split()[0], 16) for l in open(f"{ROOT}/build/libcmt_hits.txt") if l.startswith("0x")}
# every byte of a located libcmt section is linked from the .lib: labels and SEH blocks that Ghidra lists
# as functions have no symbol of their own (libscan.py --sections)
lib_secs = []
for _f in ("libcmt_sections.txt", "libcpmt_sections.txt", "d3dx9_sections.txt", "implib_sections.txt"):  # implib: import thunks + dinput8.lib tables 0x84bd20-0x84c8a2 (written by hand, see units.txt)
# next comment line describes the first three:  # libcpmt: C++ library part 0x852efd-0x85324b; d3dx9: DirectX 9.0 SDK d3dx9.lib
    if os.path.exists(f"{ROOT}/build/{_f}"):
        lib_secs += [(int(p[0], 16), int(p[0], 16) + int(p[1])) for p in (l.split() for l in open(f"{ROOT}/build/{_f}"))]
lib_secs.sort()

def in_lib_sec(a):
    i = bisect.bisect_right(lib_secs, (a, 1 << 40))
    return i > 0 and lib_secs[i - 1][1] > a

cells = []
for a, name in funcs:
    k = kind(a)
    if k == "eh" or a in inside or name.startswith("Catch"):
        continue
    cells.append([a, name, status.get(a) or ("o" if a in orig_lib or in_lib_sec(a) else "l" if k in ("lib", "crt") else "n")])

counts = {s: sum(c[2] == s for c in cells) for s in "mowln"}
html = """<!doctype html><meta charset="utf-8"><title>Decomp Progress</title>
<style>
body{background:#111;color:#ddd;font:14px system-ui;margin:16px}
canvas{display:block;image-rendering:pixelated;max-width:100%}
.k{display:inline-block;width:12px;height:12px;vertical-align:-2px;margin:0 4px 0 14px}
#tip{position:fixed;pointer-events:none;background:#000;padding:3px 6px;font:12px monospace;display:none}
</style>
<p>__SUMMARY__</p><canvas id="c"></canvas><div id="tip"></div>
<script>
const D=__DATA__, COLS=100, S=7, G=1;
const C={m:"#3fb950",o:"#3fb950",w:"#f0883e",n:"#555",l:"#333"};
const c=document.getElementById("c"), x=c.getContext("2d"), rows=Math.ceil(D.length/COLS);
c.width=COLS*S; c.height=rows*S;
D.forEach(([a,n,s],i)=>{const px=i%COLS*S, py=(i/COLS|0)*S;
  x.fillStyle=C[s]; x.fillRect(px,py,S-G,S-G);
  if(s=="l"){x.strokeStyle="#aaa";x.beginPath();x.moveTo(px,py+S-G);x.lineTo(px+S-G,py);x.stroke();}});
const tip=document.getElementById("tip"), L={m:"match",o:"original .lib",w:"started",n:"not started",l:"library"};
c.onmousemove=e=>{const r=c.getBoundingClientRect(), k=c.width/r.width,
  i=((e.clientY-r.top)*k/S|0)*COLS+((e.clientX-r.left)*k/S|0), d=D[i];
  if(!d){tip.style.display="none";return}
  tip.textContent=`0x${d[0].toString(16)} ${d[1]} (${L[d[2]]})`;
  tip.style.cssText=`display:block;left:${e.clientX+12}px;top:${e.clientY+12}px`};
c.onmouseleave=()=>tip.style.display="none";
</script>"""
key = lambda col, extra="": f'<span class="k" style="background:{col}{extra}"></span>'
stripe = ";background-image:linear-gradient(135deg,transparent 45%,#aaa 45%,#aaa 55%,transparent 55%)"
summary = (f"{len(cells)} functions:" + key("#3fb950") + f"{counts['m']} match, {counts['o']} linked from the original .lib" + key("#f0883e") + f"{counts['w']} started"
           + key("#333", stripe) + f"{counts['l']} library" + key("#555") + f"{counts['n']} not started")
out = f"{ROOT}/build/progress.html"
open(out, "w").write(html.replace("__SUMMARY__", summary).replace("__DATA__", json.dumps(cells)))
print(f"{out}: {counts}")
