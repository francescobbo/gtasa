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


def git(*a):
    return subprocess.run(["git", *a], cwd=ROOT, capture_output=True, text=True)


def head():
    return git("rev-parse", "HEAD").stdout.strip()


def parses():
    return not clangdb.failing(clangdb.write_db())


def matches():
    r = subprocess.run(["python3", "-I", "tools/rename.py", "--verify"], cwd=ROOT, capture_output=True, text=True)
    return r.returncode == 0, r.stdout[-400:]


def first_bad(commits, good):
    """Index of the first commit whose tree fails good(); trees are set with `git checkout <sha> -- src include`."""
    lo, hi = 0, len(commits) - 1
    tip = head()
    while lo < hi:
        mid = (lo + hi) // 2
        git("checkout", commits[mid], "--", "src", "include")
        ok = good()
        if ok:
            lo = mid + 1
        else:
            hi = mid
    git("checkout", tip, "--", "src", "include")
    return lo


def drop(sha, why):
    """Take one merge out: revert it, or (when that conflicts) rebuild from before it, replaying the later
    merges one by one and skipping only those that no longer apply."""
    r = git("revert", "--no-edit", sha)
    if not r.returncode:
        mergeall.log(f"  reverted {sha[:8]} ({why})")
        return
    git("revert", "--abort")
    later = git("rev-list", "--reverse", f"{sha}..HEAD").stdout.split()
    git("reset", "-q", "--hard", f"{sha}~1")
    lost = 0
    for c in later:
        if git("cherry-pick", c).returncode:
            git("cherry-pick", "--abort")
            lost += 1
    mergeall.log(f"  dropped {sha[:8]} ({why}); replayed {len(later) - lost}, {lost} no longer applied")


def settle(chunk):
    """chunk: [(sha, label)] committed since the baseline. Returns how many survived."""
    shas = [s for s, _ in chunk]
    while not parses():
        live = [s for s in shas if git("merge-base", "--is-ancestor", s, "HEAD").returncode == 0]
        if not live:
            sys.exit("units don't parse and no merge of this chunk is left to blame")
        i = first_bad(live, parses)
        drop(live[i], "a unit stopped parsing")
    while True:
        ok, tail = matches()
        if ok:
            break
        live = [s for s in shas if git("merge-base", "--is-ancestor", s, "HEAD").returncode == 0]
        if not live:
            sys.exit("./match changed and no merge of this chunk is left to blame:\n" + tail)
        i = first_bad(live, lambda: matches()[0])
        drop(live[i], "functions changed")
    return sum(1 for s in shas if git("merge-base", "--is-ancestor", s, "HEAD").returncode == 0)


def main():
    args = sys.argv[1:]
    chunk_n = 100
    if "--chunk" in args:
        i = args.index("--chunk")
        chunk_n = int(args[i + 1])
        del args[i:i + 2]
    if git("status", "--porcelain", "--untracked-files=no").stdout.strip():
        sys.exit("the tree has uncommitted changes")
    casts = set()
    if os.path.exists(mergeall.CASTS):
        casts = {tuple(l.split("\t")[:2]) for l in open(mergeall.CASTS).read().split("\n") if l}
    groups = mergeall.views_by_class()
    order = args or sorted(groups, key=lambda t: -len(groups[t]))
    subprocess.run(["python3", "-I", "tools/rename.py", "--baseline"], cwd=ROOT, capture_output=True)
    cd = Clangd()
    cd.wait_index(clangdb.sources()[0])
    chunk, total, t0 = [], 0, time.time()
    for t in order:
        strict = re.compile(r"^%s(View|V|P|W|Fwd|Raw|Ptr)?\d?_[0-9A-Za-z]+$" % re.escape(t))
        for v in sorted(groups.get(t, [])):
            trust = (t, v) in casts or bool(strict.match(v))
            flags = {"--trust"} if trust else set()
            notes = []
            try:
                mergetype.merge(v, t, flags, out=lambda *a: notes.append(" ".join(map(str, a))))
                ev = next((int(m.group(1)) for n in notes if (m := re.search(r"evidence: (\d+)", n))), 0)
                if not ev and not trust:
                    raise mergetype.Blocked("no evidence (shared method, cast or exact name)")
                changed = mergetype.merge(v, t, flags | {"--apply"}, cd=cd, check="all", out=lambda *_: None)
            except mergetype.Blocked as e:
                blocked = [n for n in notes if "BLOCKED" in n]
                if blocked and all("which one does the original" in n for n in blocked):
                    try:  # only signatures disagree: take the class's; the chunk's ./match check reverts it if wrong
                        changed = mergetype.merge(v, t, flags | {"--apply", "--prefer-target"}, cd=cd, check="all",
                                                  out=lambda *_: None)
                        git("add", "--", *changed)
                        git("commit", "-q", "-m", f"{t}: fold in {v}, {t}'s signatures (tools/mergefast.py)")
                        chunk.append((head(), f"{v} -> {t}"))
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
            chunk.append((head(), f"{v} -> {t}"))
            if len(chunk) >= chunk_n:
                kept = settle(chunk)
                total += kept
                mergeall.log(f"chunk: {kept}/{len(chunk)} kept, {total} so far, {(time.time() - t0) / 60:.0f} min")
                chunk = []
                subprocess.run(["python3", "-I", "tools/rename.py", "--baseline"], cwd=ROOT, capture_output=True)
                cd.changed(clangdb.sources())
    if chunk:
        kept = settle(chunk)
        total += kept
        mergeall.log(f"chunk: {kept}/{len(chunk)} kept, {total} in all, {(time.time() - t0) / 60:.0f} min")


if __name__ == "__main__":
    main()
