#!/usr/bin/env python3
"""Report global-owner ordering conflicts without editing source.

Run python3 -I tools/globalowners.py. Reports go to build/global-ownership/bulk.
Owners are current .cpp definitions, ordered by primary game-code intervals.
Each definition supplies one soft vote. Per storage lane, retain the largest
compatible subsequence of votes. Report consensus across ALL optimal sequences,
so ties never become arbitrary ownership claims. This is a minimum-change
hypothesis conditional on contiguous object contributions and current unit maps.
It cannot establish historical ownership or internal/external linkage.
"""

import argparse
import bisect
import collections
import csv
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import globals as globals_tool
import match


def compatible(left, right):
    return left['owner'] == right['owner'] or left['hi'] < right['lo']


def consensus(rows):
    """Return maximum retained votes and indices common to every optimum."""
    if not rows:
        return 0, set(), set()
    forward = [1] * len(rows)
    backward = [1] * len(rows)
    for j, right in enumerate(rows):
        forward[j] = 1 + max((forward[i] for i in range(j)
                              if compatible(rows[i], right)), default=0)
    for i in range(len(rows) - 1, -1, -1):
        backward[i] = 1 + max((backward[j] for j in range(i + 1, len(rows))
                               if compatible(rows[i], rows[j])), default=0)
    optimum = max(forward)
    layers = collections.defaultdict(list)
    possible = set()
    for i in range(len(rows)):
        if forward[i] + backward[i] - 1 == optimum:
            layers[forward[i]].append(i)
            possible.add(i)
    essential = {indices[0] for indices in layers.values() if len(indices) == 1}
    return optimum, essential, possible


def write_tsv(path, rows, fields):
    with path.open('w', newline='') as stream:
        writer = csv.DictWriter(stream, fieldnames=fields, delimiter='\t')
        writer.writeheader()
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output-dir', type=Path, default=Path('build/global-ownership/bulk'))
    args = parser.parse_args()
    args.output_dir.mkdir(parents=True, exist_ok=True)
    root = Path(match.ROOT)
    functions = collections.defaultdict(list)
    for address, source, _, _ in match.annotations():
        if 0x401000 <= address < 0x77d704:
            functions[str(Path(source).resolve())].append(address)
    exe = globals_tool.Exe()
    code_ranges = {str(Path(source).relative_to(root)): (min(code), max(code))
                   for source, code in functions.items()}
    overlap_counts = {
        source: sum(other != source and lo <= other_hi and other_lo <= hi
                    for other, (other_lo, other_hi) in code_ranges.items())
        for source, (lo, hi) in code_ranges.items()
    }
    lanes = collections.defaultdict(list)
    excluded = []
    for address, declarations in sorted(globals_tool.decls().items()):
        lane = exe.section(address)
        if lane not in ('.data', '.bss'):
            continue
        owners = [d for d in declarations if not d[3]]
        reason = ''
        if len(owners) != 1:
            reason = 'no_definition' if not owners else 'multiple_definitions'
        elif owners[0][0] not in functions:
            reason = 'owner_without_primary_game_functions'
        if reason:
            excluded.append(dict(address=hex(address), lane=lane, reason=reason))
            continue
        source, line, name, _, _, _ = owners[0]
        code = functions[source]
        lanes[lane].append(dict(address=address, owner=str(Path(source).relative_to(root)),
                                lo=min(code), hi=max(code), line=line + 1, name=name))
    inventory, proposals = [], []
    summary = {'assumptions': [
        'Each current source represents one contiguous primary-code object contribution.',
        'Within each storage lane, ordinary object contributions follow code link order.',
        'Every currently defined global has equal weight in the minimum-change hypothesis.',
        'Consensus anchors are inferred from current owners, not independent historical proof.'
    ], 'lanes': {}}
    for lane, rows in sorted(lanes.items()):
        optimum, essential, possible = consensus(rows)
        anchors = sorted(essential)
        counts = collections.Counter()
        for i, row in enumerate(rows):
            status = 'consensus_anchor' if i in essential else (
                'ambiguous' if i in possible else 'conflict_in_every_optimum')
            counts[status] += 1
            item = dict(lane=lane, address=hex(row['address']), source=row['owner'],
                        line=row['line'], name=row['name'], code_start=hex(row['lo']),
                        code_end=hex(row['hi']), code_overlap_owners=overlap_counts[row['owner']],
                        status=status)
            inventory.append(item)
            if i in possible:
                continue
            at = bisect.bisect_left(anchors, i)
            if at == 0 or at == len(anchors):
                continue
            left, right = rows[anchors[at - 1]], rows[anchors[at]]
            if left['owner'] == right['owner'] and row['owner'] != left['owner']:
                proposals.append(dict(lane=lane, address=hex(row['address']), name=row['name'],
                                      source=row['owner'], proposed_owner=left['owner'],
                                      source_code_overlaps=overlap_counts[row['owner']],
                                      proposed_code_overlaps=overlap_counts[left['owner']],
                                      lower_anchor=hex(left['address']), upper_anchor=hex(right['address']),
                                      evidence='same-owner consensus brackets; conditional inference'))
        summary['lanes'][lane] = dict(definitions=len(rows), retained=optimum,
                                     minimum_owner_changes=len(rows) - optimum, **counts)
    summary['proposals'] = len(proposals)
    summary['excluded'] = len(excluded)
    write_tsv(args.output_dir / 'inventory.tsv', inventory,
              ['lane', 'address', 'source', 'line', 'name', 'code_start', 'code_end',
               'code_overlap_owners', 'status'])
    write_tsv(args.output_dir / 'proposals.tsv', proposals,
              ['lane', 'address', 'name', 'source', 'proposed_owner', 'source_code_overlaps',
               'proposed_code_overlaps', 'lower_anchor', 'upper_anchor', 'evidence'])
    write_tsv(args.output_dir / 'excluded.tsv', excluded, ['address', 'lane', 'reason'])
    (args.output_dir / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n')
    print(json.dumps(summary, indent=2))


if __name__ == '__main__':
    main()
