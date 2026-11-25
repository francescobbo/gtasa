"""One-screen bring-up status: work list progress per slice, run stop point, initializers."""
import re, os, glob, time, collections
os.chdir(os.path.expanduser("~/Projects/gta-sa-decomp"))
ann = set()
for f in glob.glob("src/**/*.cpp", recursive=True):
    for m in re.finditer(r"(?m)^\s*//\s*0x([0-9a-f]+)\s*(?:target:.*)?$", open(f, errors="replace").read()):
        ann.add(int(m[1], 16))
rows = [l.rstrip("\n").split("\t") for l in open("build/parallel/slices.tsv")][1:]
per = collections.defaultdict(lambda: [0, 0])
for r in rows:
    per[r[0]][0] += 1; per[r[0]][1] += int(r[3], 16) in ann
done = sum(v[1] for v in per.values()); tot = sum(v[0] for v in per.values())
print(f"work list (to cutscene): {done}/{tot} written ({100*done/tot:.0f}%)  " +
      "  ".join(f"s{k} {v[1]}/{v[0]}" for k, v in sorted(per.items())))
log = os.path.expanduser("~/Projects/gta-sa/gta-sa-decomp.log")
if os.path.exists(log):
    t = open(log, errors="replace").read()
    stop = [m.group(0) for m in re.finditer(r"(?m)^(?:MISSING|CRASH|HANG)\b.*$", t)]
    m = re.search(r"(\d+) original static initializers skipped", t) or re.search(r"SKIPPED_INITS (\d+)", t)
    age = (time.time() - os.path.getmtime(log)) / 60
    print(f"last run ({age:.0f} min ago): {stop[0] if stop else 'no stop line'}"
          + ("  | in-game frame reached" if "56b890" in t else ""))
p = "build/parallel/integrator.md"
if os.path.exists(p):
    print("integrator notes: " + " / ".join(l.strip() for l in open(p) if l.strip())[-300:])
