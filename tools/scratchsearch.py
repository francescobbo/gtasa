"""Search cumulative scratch rotations using c2scope's rasim as the scoring oracle."""
import json
import math
import random
import re
import subprocess
from functools import lru_cache


def parse_scan(out):
    base = re.search(r"^baseline: (\d+) of (\d+) known picks .*?; (\d+) of (\d+) groups exact", out, re.M)
    if "warning:" in out or not base:
        raise ValueError(out)
    hits, total, groups, count = map(int, base.groups())
    rows = []
    for line in out.splitlines():
        if line.startswith("edit "):
            m = re.match(r"edit ((?:ins|drop):\d+) .*?net ([+-]\d+) .*?picks ([+-]\d+)", line)
            if not m:
                raise ValueError(line)
            rows.append((m[1], int(m[2]), int(m[3])))
    return (groups, hits), (count, total), rows


def search(scan, moves, known, steps, width, iterations, seed):
    """States are multisets. Inserting twice is meaningful, dropping twice isn't."""
    def rank(state, score):
        return (*score, -len(state), -sum(e in known for e in state))

    best = ()
    score = scan(best)[0]
    beam = [best]
    for _ in range(steps):
        children = {}
        for state in beam:
            (g, h), _, rows = scan(state)
            for edit, dg, dh in rows:
                if edit not in moves:
                    continue
                if width == 1 and (dg, dh) <= (0, 0):
                    break
                child = tuple(sorted((*state, edit)))
                children[child] = (g + dg, h + dh)
                if width == 1:
                    break  # Preserve rasim's greedy tie order.
        if not children:
            break
        beam = sorted(children, key=lambda s: rank(s, children[s]), reverse=True)[:width]
        if rank(beam[0], children[beam[0]]) > rank(best, score):
            best, score = beam[0], children[beam[0]]
    if scan(best)[0] != score:
        raise ValueError("rasim replay disagrees with predicted score")
    beam_best = best
    rng = random.Random(seed)
    state, current = best, score
    for i in range(iterations):
        proposal = list(state)
        if proposal and (len(proposal) == steps or rng.random() < .7):
            proposal.pop(rng.randrange(len(proposal)))
        if rng.random() < .9:
            # Mix promising replacements with random moves, including neutral
            # rotations which rasim omits from the ranked output.
            choices = []
            if rng.random() < .7:
                choices = [e for e, _, _ in scan(tuple(proposal))[2] if e in moves][:6]
            if not choices:
                choices = [e for e in moves if e.startswith("ins:") or e not in proposal]
            if choices:
                proposal.append(rng.choice(choices))
        candidate = tuple(sorted(proposal))
        if candidate == state:
            continue
        result = scan(candidate)[0]
        if rank(candidate, result) > rank(best, score):
            best, score = candidate, result
        temperature = 2 * .01 ** (i / max(1, iterations - 1))
        delta = result[0] - current[0] + .1 * (result[1] - current[1])
        if delta >= 0 or rng.random() < math.exp(delta / temperature):
            state, current = candidate, result
    return beam_best, best


def reversed_rotations(picks, want):
    """Find adjacent blocks whose only rotation picks need each other's registers."""
    from itertools import groupby

    previous = None
    for block, group in groupby(picks, key=lambda p: p.get("block")):
        rotations = [p for p in group if p["cls"] == "int" and p["how"] == "ROT"]
        if not rotations:
            continue
        current = rotations[0] if len(rotations) == 1 and block is not None else None
        if (previous and current and previous["block"] != block
                and previous["reg"] != current["reg"]
                and previous.get("cand") and previous["cand"] == current.get("cand")
                and previous.get("cur_after") == current.get("cur")
                and want.get(previous["n"]) == current["reg"]
                and want.get(current["n"]) == previous["reg"]):
            yield previous, current
        previous = current


def run(rasim, snap, target, args):
    with open(target) as f:
        data = json.load(f)
    with open(snap) as f:
        runs = json.load(f)["runs"]
    if not runs:
        raise ValueError("scratch trace has no runs")
    body = next((r for r in runs if r["body"]), runs[0])
    known = {f"drop:{n}" for n, _ in data["want"]}
    picks = {p["n"]: p for p in body["picks"] if p["cls"] == "int"}
    # Keep trace order for seeded random draws and fast membership for beam expansion.
    moves = dict.fromkeys(f"{kind}:{n}" for n in data.get("cands", picks) if n in picks
                          for kind in ("ins", "drop"))
    if args.keep_known:
        for edit in known:
            moves.pop(edit, None)

    @lru_cache(maxsize=2048)
    def scan(state):
        cmd = [rasim, "scratch", snap, "--target", target, "--top", str(2 * len(picks)), *state]
        return parse_scan(subprocess.check_output(cmd, text=True))

    def report(label, state):
        (g, h), (ng, nh), _ = scan(state)
        drops = sum(e in known for e in state)
        print(f"{label}: {g}/{ng} groups, {h}/{nh} picks ({h-drops} retained hits, {drops} known drops)",
              *state)

    print("# Simulated only. rasim scores dropped picks as hits. Verify by recompiling.")
    report("baseline", ())
    for a, b in reversed_rotations(body["picks"], dict(data["want"])):
        print(f"  Check IL order: block {b['block']} before {a['block']} "
              f"(picks {b['n']} and {a['n']} want each other's registers).")
    beam, best = search(scan, moves, known, args.steps, args.beam, args.anneal, args.seed)
    report("greedy" if args.beam == 1 else f"beam {args.beam}", beam)
    if args.anneal:
        report(f"anneal {args.anneal} seed {args.seed}", best)
    for edit in sorted(best, key=lambda e: int(e.split(":")[1])):
        p = picks[int(edit.split(":")[1])]
        off = f"+{p['off']:#x}" if p.get("off") is not None else "?"
        print(f"  {edit} {off} {p['instr']}")
