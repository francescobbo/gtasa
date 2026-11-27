#!/usr/bin/env python3
"""tools/mergeall.py, fast: one process, one clangd, a commit per merge, checks per chunk.

Each merge (tools/mergetype.py's merge(), evidence as in mergeall.py) checks only its own unit and is
committed at once. Every CHUNK merges: every unit must parse (else bisect the chunk's commits with
clang and revert the first bad one), then ./match against the chunk's start (else bisect with
--verify and revert). A revert that conflicts resets to before the bad commit instead: the merges
after it are lost from this run, their views stay in the source for the next.

  tools/mergefast.py [--chunk N] [CLASS...]
Log: build/layouts/mergeall.log.
"""
import os, re, subprocess, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangdb, layouts, mergeall, mergetype  # noqa: E402
from rename import ROOT, Clangd  # noqa: E402

BASE = os.path.join(ROOT, "build", "rename", "match_base.txt")
BAD = os.path.join(ROOT, "build", "layouts", "badmerges.tsv")  # target <tab> view <tab> unit: never again
TARGETS = os.path.join(ROOT, "build", "layouts", "targets.tsv")  # tools/targets.py


def git(*a):
    return subprocess.run(["git", *a], cwd=ROOT, capture_output=True, text=True)


def head():
    return git("rev-parse", "HEAD").stdout.strip()


def parses():
    return not clangdb.failing(clangdb.write_db())


def changed_functions():
    """[(addr, baseline status)] of functions whose ./match status differs from the baseline."""
    r = subprocess.run(["python3", "-I", "tools/rename.py", "--verify"], cwd=ROOT, capture_output=True, text=True)
    out = []
    for l in r.stdout.splitlines():
        if (m := re.match(r"(0x[0-9a-f]+) (\(.*?\)) ->", l)):
            out.append((m.group(1), m.group(2)))
    return out


def status_now(addr):
    r = subprocess.run(["./match", addr], cwd=ROOT, capture_output=True, text=True)
    for l in r.stdout.splitlines():
        f = l.split()
        if f and f[0] == addr:
            return (f[1], f[3:] if f[1] != "can't" else [])
    return None


def first_bad(commits, good):
    """Index of the first commit whose tree fails good(); trees are set with `git checkout <sha> -- src include`."""
    lo, hi = 0, len(commits) - 1
    tip = head()
    while lo < hi:
        mid = (lo + hi) // 2
        mergeall.log(f"  bisect: probing {mid + 1} of {len(commits)} ({lo + 1}..{hi + 1} left)")
        git("checkout", commits[mid], "--", "src", "include")
        if good():
            lo = mid + 1
        else:
            hi = mid
    git("checkout", tip, "--", "src", "include")
    return lo


def drop(sha, why):
    """Take one merge out, keeping history linear: rebuild from before it and replay the later merges,
    skipping those that no longer apply."""
    subj = git("log", "-1", "--format=%s", sha).stdout
    unit = [f for f in git("show", "--name-only", "--format=", sha).stdout.split() if f.startswith("src/")]
    if why.startswith("functions changed") and (m := re.match(r"(\w+): fold in (\w+)", subj)):
        # only merges that changed code; one that stopped parsing may just have lost a merge it built on
        with open(BAD, "a") as f:
            f.write(f"{m.group(1)}\t{m.group(2)}\t{unit[0] if unit else ''}\n")
    later = git("rev-list", "--reverse", f"{sha}..HEAD").stdout.split()
    git("reset", "-q", "--hard", f"{sha}~1")
    lost = 0
    for c in later:
        if git("cherry-pick", c).returncode:
            git("cherry-pick", "--abort")
            lost += 1
    mergeall.log(f"  dropped {sha[:8]} ({why}); replayed {len(later) - lost}, {lost} no longer applied")
    return lost


def settle(start):
    """Check the merges committed since `start` (a sha); drop bad ones. Returns how many survived."""
    def chunk():
        return git("rev-list", "--reverse", f"{start}..HEAD").stdout.split()
    drops = 0
    def give_up():
        git("reset", "-q", "--hard", start)
        mergeall.log(f"  gave up on this chunk after {drops} drops: reset to {start[:8]}")
        return 0
    while not parses():
        drops += 1
        if drops > 10:
            return give_up()
        cs = chunk()
        if not cs:
            sys.exit("units don't parse and no merge of this chunk is left to blame")
        drop(cs[first_bad(cs, parses)], "a unit stopped parsing")
    while (bad := changed_functions()):
        drops += 1
        if drops > 10:
            return give_up()
        # Probes re-match only these functions, one ./match each: seconds instead of minutes. A single-function
        # ./match can report other bytes than the full run, so the reference is single-function too, taken
        # at the chunk's start.
        addrs = [a for a, _ in bad]
        tip = head()
        git("checkout", start, "--", "src", "include")
        ref = {a: status_now(a) for a in addrs}
        git("checkout", tip, "--", "src", "include")
        good = lambda: all(status_now(a) == ref[a] for a in addrs)
        cs = chunk()
        if len(addrs) > 15 or good():  # many functions (one ./match each is slower than a full run), or the
            good = lambda: not changed_functions()  # change doesn't show one function at a time: full runs
        if not cs:
            sys.exit("functions changed and no merge of this chunk is left to blame: " + ", ".join(base))
        drop(cs[first_bad(cs, good)], "functions changed: " + ", ".join(addrs[:4]))
    return len(chunk())


def main():
    args = sys.argv[1:]
    chunk_n = 25
    if "--chunk" in args:
        i = args.index("--chunk")
        chunk_n = int(args[i + 1])
        del args[i:i + 2]
    if git("status", "--porcelain", "--untracked-files=no").stdout.strip():
        sys.exit("the tree has uncommitted changes")
    if "--settle" in args:  # check merges a stopped run left unverified, against the baseline already taken
        start = args[args.index("--settle") + 1]
        mergeall.log(f"settle {start[:8]}..HEAD: {settle(start)} kept")
        return
    casts = set()
    if os.path.exists(mergeall.CASTS):
        casts = {tuple(l.split("\t")[:2]) for l in open(mergeall.CASTS).read().split("\n") if l}
    subprocess.run(["python3", "-I", "tools/targets.py"], cwd=ROOT, capture_output=True)  # fresh after merges
    groups = mergeall.views_by_class()
    by_evidence = {}  # local -> target from method addresses (tools/targets.py): wins over the name
    if os.path.exists(TARGETS):
        for l in open(TARGETS).read().split("\n"):
            if l:
                v, t = l.split("\t")[:2]
                by_evidence[v] = t
    for t in groups:
        groups[t] = [v for v in groups[t] if by_evidence.get(v, t) == t]
    for v, t in by_evidence.items():
        if v not in groups.setdefault(t, []):
            groups[t].append(v)
    bad = set()
    if os.path.exists(BAD):
        for l in open(BAD).read().split("\n"):
            if l:
                t, v, u = (l.split("\t") + ["", ""])[:3]
                bad |= {(t, v), (t, "unit:" + u)}
    defs = layouts.definitions()
    skip_files = set(filter(None, os.environ.get("MERGEFAST_SKIP_FILES", "").split(":")))
    order = args or sorted(groups, key=lambda t: -len(groups[t]))
    subprocess.run(["python3", "-I", "tools/rename.py", "--baseline"], cwd=ROOT, capture_output=True)
    cd = Clangd()
    cd.wait_index(clangdb.sources()[0])
    chunk, total, t0, start = [], 0, time.time(), head()
    for t in order:
        strict = re.compile(r"^%s(View|V|P|W|Fwd|Raw|Ptr)?\d?_[0-9A-Za-z]+$" % re.escape(t))
        jobs = [(v, f) for v in sorted(groups.get(t, []))
                for f in sorted(p for p in defs.get(v, ()) if "/src/" in p)]  # several units: one copy each
        for v, f in jobs:
            rel = os.path.relpath(f, ROOT)
            if rel in skip_files:  # files someone else is editing right now (MERGEFAST_SKIP_FILES)
                continue
            if (t, v) in bad or (t, "unit:" + rel) in bad:
                mergeall.log(f"  skip {v} -> {t}: a merge into {t} in {rel} broke functions before")
                continue
            trust = (t, v) in casts or bool(strict.match(v)) or by_evidence.get(v) == t
            flags = {"--trust"} if trust else set()
            notes = []
            try:
                mergetype.merge(v, t, flags, out=lambda *a: notes.append(" ".join(map(str, a))), file=f)
                ev = next((int(m.group(1)) for n in notes if (m := re.search(r"evidence: (\d+)", n))), 0)
                if not ev and not trust:
                    raise mergetype.Blocked("no evidence (shared method, cast or exact name)")
                changed = mergetype.merge(v, t, flags | {"--apply"}, cd=cd, check="all", out=lambda *_: None, file=f)
            except mergetype.Blocked as e:
                blocked = [n for n in notes if "BLOCKED" in n]
                if blocked and all("which one does the original" in n for n in blocked):
                    try:  # only signatures disagree: take the class's; the chunk's ./match check reverts it if wrong
                        changed = mergetype.merge(v, t, flags | {"--apply", "--prefer-target"}, cd=cd, check="all",
                                                  out=lambda *_: None, file=f)
                        git("add", "--", *changed)
                        git("commit", "-q", "-m", f"{t}: fold in {v}, {t}'s signatures (tools/mergefast.py)")
                        chunk.append(v)
                        continue
                    except mergetype.Blocked:
                        pass
                why = str(e) if str(e) != "blocked" else next((n for n in notes if "BLOCKED" in n), "blocked")
                mergeall.log(f"  skip {v} -> {t}: {why.strip()[:160]}")
                continue
            except Exception as e:  # a tool bug on one view must not stop the run
                git("checkout", "--", "src", "include")
                mergeall.log(f"  error {v} -> {t}: {type(e).__name__}: {str(e)[:160]}")
                continue
            git("add", "--", *changed)
            git("commit", "-q", "-m", f"{t}: fold in {v} (tools/mergefast.py)")
            chunk.append(v)
            if len(chunk) >= chunk_n:
                kept = settle(start)
                total += kept
                mergeall.log(f"chunk: {kept}/{len(chunk)} kept, {total} so far, {(time.time() - t0) / 60:.0f} min")
                chunk, start = [], head()
                subprocess.run(["python3", "-I", "tools/rename.py", "--baseline"], cwd=ROOT, capture_output=True)
                cd.changed(clangdb.sources())
    if chunk:
        kept = settle(start)
        total += kept
        mergeall.log(f"chunk: {kept}/{len(chunk)} kept, {total} in all, {(time.time() - t0) / 60:.0f} min")


if __name__ == "__main__":
    main()
