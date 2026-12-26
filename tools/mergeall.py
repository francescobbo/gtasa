#!/usr/bin/env python3
"""Fold unit views into every shared class, one class per commit, each proven by ./match.

For each class in include/, the views are the src/ classes named after it (CEntity -> CEntity_4762,
CEntityCol_44b, CEntityView_620; a name goes to the longest class name that prefixes it). A view is
merged (tools/mergetype.py --apply) only if nothing blocks it and there is evidence: a method address
shared with the class, a cast from the class's pointer to the view (tools/casts.py), or a name that is
exactly the class plus a view marker and suffix (CPed_6ac, CPedView_632). After each class: tools/rename.py --verify; no function may change, else the class's
merges are dropped and logged. Then a commit.

  tools/mergeall.py [CLASS...]     default: all shared classes, most views first
Log: build/layouts/mergeall.log (merged / blocked, with the reason).
"""
import os, re, subprocess, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layouts  # noqa: E402
from rename import ROOT  # noqa: E402

LOG = os.path.join(ROOT, "build", "layouts", "mergeall.log")
CASTS = os.path.join(ROOT, "build", "layouts", "casts.tsv")  # tools/casts.py


def run(*a, **k):
    return subprocess.run(list(a), cwd=ROOT, capture_output=True, text=True, **k)


def log(msg):
    print(msg, flush=True)
    with open(LOG, "a") as f:
        f.write(time.strftime("%H:%M ") + msg + "\n")


def views_by_class():
    defs = layouts.definitions()
    shared = sorted((n for n, ps in defs.items() if any("/include/" in p for p in ps)), key=len, reverse=True)
    out = {}
    for n, ps in defs.items():
        if not any("/src/" in p for p in ps) or n in shared:
            continue
        for t in shared:  # longest first
            if n.startswith(t) and len(n) > len(t) and (n[len(t)].isupper() or n[len(t)] in "_0123456789"):
                out.setdefault(t, []).append(n)
                break
    return out


def main():
    os.makedirs(os.path.dirname(LOG), exist_ok=True)
    groups = views_by_class()
    order = sys.argv[1:] or sorted(groups, key=lambda t: -len(groups[t]))
    for t in order:
        views = sorted(groups.get(t, []))
        if not views:
            continue
        if run("git", "status", "--porcelain", "--untracked-files=no").stdout.strip():
            sys.exit("the tree has uncommitted changes: commit or drop them first")
        run("python3", "-I", "tools/rename.py", "--baseline")
        merged = []
        casts = set()
        if os.path.exists(CASTS):
            casts = {tuple(l.split("\t")[:2]) for l in open(CASTS).read().split("\n") if l}
        strict = re.compile(r"^%s(View|V|P|W|Fwd|Raw|Ptr)?\d?_[0-9A-Za-z]+$" % re.escape(t))
        for v in views:
            # evidence besides a shared method address: a cast from the class's pointer to the view, or a
            # name that is exactly the class plus a view marker (CPed_6ac, CPedView_632, CPedP_57f)
            trust = (t, v) in casts or bool(strict.match(v))
            dry = run("python3", "-I", "tools/mergetype.py", v, t, *(["--trust"] if trust else []))
            out = dry.stdout + dry.stderr
            ev = re.search(r"evidence: (\d+)", out)
            if dry.returncode or not ev or (ev.group(1) == "0" and not trust):
                why = re.search(r"BLOCKED: (.*)|(defined in .*)|(no such record.*)|(laid out no such.*)", out)
                log(f"  skip {v} -> {t}: " + ((why.group(0)[:160] if why else "no shared method address")))
                continue
            r = run("python3", "-I", "tools/mergetype.py", v, t, "--apply", *(["--trust"] if trust else []))
            if r.returncode:
                log(f"  fail {v} -> {t}: {(r.stdout + r.stderr).strip().splitlines()[-1][:160]}")
            else:
                merged.append(v)
        if not merged:
            log(f"{t}: nothing merged")
            continue
        ver = run("python3", "-I", "tools/rename.py", "--verify")
        if ver.returncode:
            log(f"{t}: {len(merged)} merges dropped, functions changed:\n" + ver.stdout[-600:])
            run("git", "checkout", "--", "src", "include")
            continue
        run("git", "add", "-u", "--", "src", "include")
        run("git", "commit", "-q", "-m", f"{t}: {len(merged)} unit views folded in (tools/mergeall.py)\n\n"
            f"{', '.join(merged)}\nChecks: ./match 0 functions changed, all units parse.")
        log(f"{t}: {len(merged)} merged, committed")


if __name__ == "__main__":
    main()
