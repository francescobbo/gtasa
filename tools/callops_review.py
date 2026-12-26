"""Dependency-checked reuse of human call-operation reviews.

Reviews never change automatic classifications. This separate evidence layer
prevents unchanged cases from returning to the manual worklist. Any change to
the executable, compiler, flags, source tree, headers, or review invalidates it.
It is a cache of review evidence, not an automatic equivalence proof.
"""
from __future__ import annotations

import csv
import hashlib
import json
from pathlib import Path


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def context(root, binary, flags):
    root = Path(root)
    files = set()
    for folder in ('src', 'include', 'third_party', 'msvc/include', 'msvc/winsdk/Include'):
        for path in (root / folder).rglob('*'):
            if path.is_file() and path.suffix.lower() in (
                    '.c', '.cpp', '.cxx', '.h', '.hh', '.hpp', '.hxx', '.inl', '.inc', '.ipp', '.tpp', '.def'):
                files.add(path)
    files.update(root / name for name in ('cl', 'tools/match.py', 'msvc/bin/cl.exe'))
    files.update(p for p in (root / 'msvc/bin').glob('*')
                 if p.is_file() and p.suffix.lower() in ('.exe', '.dll'))
    if (root / 'msvc/lib/libcmt.lib').exists():
        files.add(root / 'msvc/lib/libcmt.lib')
    digest = hashlib.sha256()
    for path in sorted(files):
        digest.update(str(path.relative_to(root)).encode() + b'\0')
        digest.update(hashlib.sha256(path.read_bytes()).digest())
    return {'binary_sha256': sha256(binary), 'source_toolchain_sha256': digest.hexdigest(),
            'flags': flags}


def seal(audit, root, binary, flags):
    """Record the context of an already performed review; never infer verdicts."""
    audit = Path(audit)
    for line in audit.read_text().splitlines():
        if line.startswith('# Original executable SHA256: '):
            if line.split(': ', 1)[1] != sha256(binary):
                raise ValueError('Executable does not match the reviewed audit')
    value = {'schema': 1, 'audit_sha256': sha256(audit.read_bytes()),
             'context': context(root, binary, flags)}
    audit.with_suffix('.context.json').write_text(json.dumps(value, indent=2) + '\n')
    return value


def load(audit, root, binary, flags):
    if not audit:
        return {}, {'status': 'DISABLED', 'reason': 'Review evidence disabled'}
    audit, root = Path(audit), Path(root)
    if not audit.exists():
        return {}, {'status': 'UNAVAILABLE', 'reason': 'Review file not found'}
    try:
        certificate = json.loads(audit.with_suffix('.context.json').read_text())
        if certificate.get('schema') != 1:
            raise ValueError('Unsupported review context schema')
        if certificate.get('audit_sha256') != sha256(audit.read_bytes()):
            raise ValueError('Review contents changed since context was recorded')
        if certificate.get('context') != context(root, binary, flags):
            raise ValueError('Source, headers, compiler, flags, or executable changed since review')
        with audit.open() as stream:
            rows = list(csv.DictReader((line for line in stream if not line.startswith('#')), delimiter='\t'))
        result = {}
        for row in rows:
            key = row['caller'], row['target']
            if key in result:
                raise ValueError('Duplicate caller/target review')
            source = (root / row['source']).resolve()
            if not source.is_relative_to(root.resolve()):
                raise ValueError('Review source escapes repository')
            if row['source_sha256'] != sha256(source.read_bytes()):
                raise ValueError('Reviewed caller source changed')
            if row['classification'] not in ('EQUIVALENT', 'FIXED') or not row['reason'].strip():
                raise ValueError('Review verdict or reason missing')
            result[key] = row
        return result, {'status': 'VALID', 'rows': len(result), 'audit': str(audit),
                        'context': certificate['context'],
                        'scope': 'Human review evidence; automatic classifications are unchanged'}
    except (OSError, ValueError, KeyError) as exc:
        return {}, {'status': 'STALE_OR_INVALID', 'reason': str(exc), 'audit': str(audit)}


def apply(row, reviews):
    """Annotate, never overwrite, the automatic result. FIXED is not an exclusion."""
    entry = reviews.get((row['addr'], row['target']))
    row['review_status'] = ('REVIEWED_EQUIVALENT' if entry and entry['classification'] == 'EQUIVALENT'
                            else 'PREVIOUSLY_FIXED' if entry else 'UNREVIEWED')
    row['review_evidence'] = ({'reason': entry['reason'], 'evidence': entry.get('evidence', '')}
                              if entry else None)
    row['needs_review'] = (row['classification'] in {
        'UNMATCHED_ORIGINAL_OPERATION', 'UNMATCHED_SOURCE_OPERATION', 'UNRESOLVED_OPERATION',
        'UNRESOLVED_SYMBOL', 'ORIGINAL_COVERAGE_INCOMPLETE', 'SOURCE_COVERAGE_INCOMPLETE',
        'ORIGINAL_DISPATCH_UNRESOLVED'}
        and row['review_status'] != 'REVIEWED_EQUIVALENT')
    return row
