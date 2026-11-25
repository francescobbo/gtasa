#!/usr/bin/env python3
"""Coverage trace of the original gta-sa.exe (docs/exe-build.md, "Coverage tracer").

  python3 -I tools/trace/run.py [--timeout 300] [--keys KEYS] [--all] [--no-run]

Plants an int3 at every function start of build/functions.tsv (game code only unless --all), runs
the original under build/trace/tracer.exe, then writes build/trace/coverage.tsv and summary.txt.
--no-run only redoes the report from the last build/trace/trace.log.
"""
import bisect, collections, os, struct, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import match  # noqa: E402

T = os.path.join(ROOT, "build", "trace")
GAME = os.path.expanduser(os.environ.get("GTA_DIR", "~/Projects/gta-sa"))
GAME_LO, GAME_HI = 0x401000, 0x77d704
# Main menu is up ~5 s in (gta_sa.set here skips the movies); Enter twice = Start Game -> New Game.
KEYS = "wait:8000,enter,wait:1500,enter"


def win(p):
    return "Z:" + os.path.abspath(p).replace("/", "\\")


def reloc_sites(data, secs):
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    rva, size = struct.unpack_from("<II", data, pe + 24 + 96 + 5 * 8)
    base = secs[0][1] - 0x1000

    def off(a):
        for _, va, sz, raw in secs:
            if va <= a < va + sz:
                return raw + a - va

    p, out = off(base + rva), set()
    end = p + size
    while p < end:
        page, bs = struct.unpack_from("<II", data, p)
        for i in range((bs - 8) // 2):
            w = struct.unpack_from("<H", data, p + 8 + 2 * i)[0]
            if w >> 12 == 3:
                out.add(base + page + (w & 0xfff))
        p += bs
    return out


def functions():
    out = {}
    for l in open(os.path.join(ROOT, "build", "functions.tsv")):
        a, size, name = l.rstrip("\n").split("\t")[:3]
        out[int(a, 16)] = (int(size), name)
    return out


def addresses(funcs, all_code):
    data = open(match.EXE, "rb").read()
    sites = reloc_sites(data, match.pe_sections(data))
    keep = []
    for a in sorted(funcs):
        if not all_code and not GAME_LO <= a < GAME_HI:
            continue
        if not all_code and a >= 0x77d704:
            continue
        if any(a - k in sites for k in range(4)):  # a relocated dword: data inside code, not an entry
            continue
        keep.append(a)
    return keep


def build_tracer():
    exe, src = os.path.join(T, "tracer.exe"), os.path.join(ROOT, "tools", "trace", "tracer.c")
    if not os.path.exists(exe) or os.path.getmtime(exe) < os.path.getmtime(src):
        subprocess.run([os.path.join(ROOT, "cl"), "/nologo", "/O1", "/Fe" + win(exe), "/Fo" + win(T) + "\\",
                        win(src)], capture_output=True)
        if not os.path.exists(exe) or os.path.getmtime(exe) < os.path.getmtime(src):
            sys.exit("tracer.c failed to compile")


def run(timeout, keys, all_code):
    os.makedirs(T, exist_ok=True)
    build_tracer()
    funcs = functions()
    addrs = addresses(funcs, all_code)
    lst = os.path.join(T, "addrs.txt")
    with open(lst, "w") as f:
        f.writelines(f"{a:x}\n" for a in addrs)
    print(f"{len(addrs)} breakpoints, timeout {timeout}s", flush=True)
    env = dict(os.environ, WINEDLLOVERRIDES="d3d9=n", WINEPREFIX=os.path.join(GAME, "prefix"), WINEDEBUG="-all",
               DXVK_LOG_LEVEL="none")
    log = os.path.join(T, "trace.log")
    try:
        with open(os.path.join(T, "wine.log"), "w") as out:
            subprocess.run(["wine", os.path.join(T, "tracer.exe"), win(lst), win(log), str(timeout), keys,
                            win(os.path.join(GAME, "gta-sa.exe"))], cwd=GAME, env=env, timeout=timeout + 60,
                           stdout=out, stderr=subprocess.STDOUT)
    except subprocess.TimeoutExpired:
        print("tracer did not exit: killed", flush=True)
    subprocess.run(["wineserver", "-k"], env=env, capture_output=True)


def main():
    a = sys.argv[1:]
    opt = lambda k, d: a[a.index(k) + 1] if k in a else d  # noqa: E731
    if "--no-run" not in a:
        run(int(opt("--timeout", "300")), opt("--keys", KEYS), "--all" in a)
    report()


# First in-game frame: the game-world branch of the idle handler 0x54ecc0 (rsIDLE, reached from
# WinMain state 9 via 0x637a10 -> 0x54f000) calls 0x56b890 only when the menu (0xc33994) is off.
INGAME = 0x56b890


def units():
    rows = []
    for l in open(os.path.join(ROOT, "units.txt")):
        if l.startswith("#") or not l.strip():
            continue
        f = l.split()
        rows.append((int(f[0], 16), int(f[1], 16), f[3], f[4], l.rstrip("\n")))
    return rows


def annotated_files():
    out = {}
    for d, _, fs in os.walk(os.path.join(ROOT, "src")):
        for fn in fs:
            if fn.endswith((".cpp", ".c")):
                path = os.path.relpath(os.path.join(d, fn), ROOT)
                for l in open(os.path.join(d, fn), errors="replace"):
                    if l.startswith("// 0x"):
                        try:
                            out.setdefault(int(l.split()[1], 16), path)
                        except ValueError:
                            pass
    return out


def report():
    funcs = functions()
    ours = {int(l.split()[0], 16) for l in open(os.path.join(ROOT, "build", "exe", "ours.tsv"))}
    files = annotated_files()
    rows = units()
    starts = [r[0] for r in rows]
    row_file = {}
    for a, path in files.items():  # a unit's file: where its annotated functions live
        i = bisect.bisect_right(starts, a) - 1
        if i >= 0 and a < rows[i][1]:
            row_file.setdefault(i, collections.Counter())[path] += 1

    hits, keys, marks = [], [], []
    for l in open(os.path.join(T, "trace.log")):
        f = l.rstrip("\n").split("\t")
        if l.startswith("#KEY ") and "unknown" not in l:
            keys.append(int(f[-1]))
        elif l.startswith("#MARK"):
            marks.append((int(f[-1]), f[0][6:]))
        elif not l.startswith("#"):
            hits.append((int(f[0], 16), int(f[1]), f[2]))
    t_load = keys[-1] if keys else 0
    t_game = next((t for a, t, _ in hits if a == INGAME), None)

    def phase(t):
        if t < t_load:
            return "boot"
        if t_game is None or t < t_game:
            return "load"
        m = [name or "mark" for tm, name in marks if tm <= t]
        return "game" + (":" + m[-1] if m else "")

    out = open(os.path.join(T, "coverage.tsv"), "w")
    out.write("addr\tms\tthread\tphase\tsize\tours\tfile\tunit\n")
    by_row = collections.defaultdict(lambda: collections.Counter())
    tot = collections.Counter()
    for a, t, tid in hits:
        i = bisect.bisect_right(starts, a) - 1
        row = rows[i] if i >= 0 and a < rows[i][1] else None
        f = files.get(a) or (row_file[i].most_common(1)[0][0] if row and i in row_file else "")
        mine = a in ours
        ph = phase(t)
        out.write(f"{a:x}\t{t}\t{tid}\t{ph}\t{funcs.get(a, (0,))[0]}\t{'yes' if mine else 'no'}\t{f}\t"
                  f"{row[4] if row else ''}\n")
        k = i if row else -1
        by_row[k][ph, mine] += 1
        tot[ph, mine] += 1
    out.close()

    phases = sorted({p for p, _ in tot}, key=lambda p: ["boot", "load"].index(p) if p in ["boot", "load"] else 2)
    s = [f"trace: {len(hits)} functions hit; keys at {keys} ms; load starts {t_load} ms (last key); "
         f"first in-game frame ({INGAME:#x}) at {t_game} ms; marks {marks}", "",
         "phase      hit  ours  missing"]
    for p in phases:
        s.append(f"{p:<9} {tot[p, True] + tot[p, False]:>5} {tot[p, True]:>5} {tot[p, False]:>8}")
    s.append(f"{'total':<9} {len(hits):>5} {sum(v for (p, m), v in tot.items() if m):>5} "
             f"{sum(v for (p, m), v in tot.items() if not m):>8}")
    s += ["", "timeline (new functions first hit per 10 s: hit / missing):"]
    tl = collections.defaultdict(lambda: [0, 0])
    for a, t, _ in hits:
        tl[t // 10000][0] += 1
        tl[t // 10000][1] += a not in ours
    s += [f"  {k * 10:>4}-{k * 10 + 10:<4}s {v[0]:>5} {v[1]:>5}" for k, v in sorted(tl.items())]
    s += ["", "units.txt rows by missing functions hit (missing per phase, then ours):",
          "missing  " + "  ".join(f"{p:>5}" for p in phases) + "  ours  unit"]
    order = sorted(by_row, key=lambda k: -sum(v for (p, m), v in by_row[k].items() if not m))
    for k in order:
        c = by_row[k]
        miss = sum(v for (p, m), v in c.items() if not m)
        if not miss:
            continue
        r = rows[k] if k >= 0 else None
        name = f"{r[0]:08x} {r[2]:<5} {r[3]}" if r else "(no units.txt row)"
        f = row_file[k].most_common(1)[0][0] if k in row_file else ""
        s.append(f"{miss:>7}  " + "  ".join(f"{c[p, False]:>5}" for p in phases) +
                 f"  {sum(v for (p, m), v in c.items() if m):>4}  {name} {f}")
    open(os.path.join(T, "summary.txt"), "w").write("\n".join(s) + "\n")
    print("\n".join(s[:12]))
    print(f"... {os.path.join(T, 'summary.txt')}, {os.path.join(T, 'coverage.tsv')}")


if __name__ == "__main__":
    main()
