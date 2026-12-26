#!/usr/bin/env python3
"""Find suspect downcasts in function bodies with the project's libclang database.

python3 -I tools/downcastcheck.py src/Tasks src/Entity/Ped/PedIntelligenceCore.cpp
python3 -I tools/downcastcheck.py --all --audit --report build/downcast-audit.tsv

wrong-task-cast / wrong-event-cast use unique constant type IDs and local guards.
--audit also lists sibling casts without a contradicting runtime type check.
layout-divergence annotates direct field accesses at a shared x86 offset which
separates on x64 (MSVC layout proxy, not a guarantee of Darwin ABI equivalence).
Review findings before editing. No general control-flow or alias analysis.
"""
import argparse
from collections import defaultdict
import json
from multiprocessing import Pool
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from typeflow import (CASTS, DB, FUNCS, K, ROOT, T, ci, class_of, kids, literal, strip)

ID = re.compile(r'\b(\w+)::(GetTaskType|GetEventType)\s*\(\s*\)\s*(?:const\s*)?'
                r'\{\s*return\s+(0x[\da-fA-F]+|\d+)[uU]?\s*;\s*\}')
# Only summarize getters that return this exact checked slot or null.
GETTER = re.compile(
    r'CTask\s*\*\s*CPedIntelligence::(\w+)\(\s*\)\s*\{\s*'
    r'CTaskManager\s*\*\s*(\w+)\s*=\s*\(&m_TaskMgr\);\s*'
    r'if\s*\((\2->GetTaskSecondary\((\d+)\))\s*&&\s*\3->GetTaskType\(\)\s*'
    r'==\s*(0x[\da-fA-F]+|\d+)\)\s*return\s+\3;\s*return\s+0;\s*\}')


def index(sources):
    ids = defaultdict(set)
    getters = {}
    for text in sources:
        text = re.sub(r'//[^\n]*|/\*.*?\*/', '', text, flags=re.S)
        for cls, method, value in ID.findall(text):
            ids[method, int(value, 0)].add(cls)
        for name, _, _, slot, value in GETTER.findall(text):
            getters[name] = (int(slot), int(value, 0))
    return {k: next(iter(v)) for k, v in ids.items() if len(v) == 1}, getters


def bases(record):
    if not record:
        return set()
    result = {record.spelling}
    for child in record.get_children():
        if child.kind == K.CXX_BASE_SPECIFIER:
            result.update(bases(child.type.get_declaration().get_definition()))
    return result


def expressions(c):
    return [x for x in c.get_children() if x.kind.is_expression()]


def key(c, aliases):
    """Identify a value by declaration, member path and constant slot."""
    c = strip(c)
    if c.kind == K.DECL_REF_EXPR:
        ident = c.referenced.hash
        return aliases.get(ident, (ident,))
    if c.kind == K.CXX_THIS_EXPR:
        return ('this',)
    if c.kind == K.UNARY_OPERATOR and next((t.spelling for t in c.get_tokens()), '') == '&':
        return key(kids(c)[0], aliases)
    if c.kind == K.MEMBER_REF_EXPR:
        ch = expressions(c)
        obj = key(ch[0], aliases) if ch else ('this',)
        if obj:
            return obj + (c.spelling,)
    if c.kind == K.CALL_EXPR and c.spelling == 'GetTaskSecondary':
        args = list(c.get_arguments())
        if len(args) == 1 and literal(args[0]) is not None:
            method = key(kids(c)[0], aliases)
            if method:
                return method + (literal(args[0]),)


def getter(c, aliases, getters):
    if c.kind == K.CALL_EXPR and c.spelling in getters and c.referenced and \
            c.referenced.semantic_parent.spelling == 'CPedIntelligence':
        method = key(kids(c)[0], aliases)
        if method:
            slot, value = getters[c.spelling]
            return method[:-1] + ('m_TaskMgr', 'GetTaskSecondary', slot), ('GetTaskType', value)


def guards(c, aliases, getters, positive=True):
    c = strip(c)
    if c.kind == K.UNARY_OPERATOR and next((t.spelling for t in c.get_tokens()), '') == '!':
        yield from guards(kids(c)[0], aliases, getters, not positive)
    if c.kind == K.BINARY_OPERATOR:
        a, b = kids(c)
        if c.spelling == ('&&' if positive else '||'):
            for part in (a, b):
                yield from guards(part, aliases, getters, positive)
        if c.spelling == ('==' if positive else '!='):
            for call, num in ((strip(a), b), (strip(b), a)):
                if call.kind == K.CALL_EXPR and call.spelling in ('GetTaskType', 'GetEventType'):
                    path = key(kids(call)[0], aliases)
                    if path and literal(num) is not None:
                        yield path[:-1], (call.spelling, literal(num))
    if positive:
        checked = getter(c, aliases, getters)
        if checked:
            yield checked


def inspect(tu, src, ids, getters, audit):
    records = {}
    ancestry = {}
    hits = []
    funcs = []
    for c in tu.cursor.get_children():
        if c.kind in (K.CLASS_DECL, K.STRUCT_DECL) and c.is_definition():
            records[c.spelling] = c
        if c.kind in FUNCS and c.location.file and c.location.file.name == src and c.is_definition():
            funcs.append(c)

    def lineage(name):
        if name not in ancestry:
            ancestry[name] = bases(records.get(name))
        return ancestry[name]

    def visit(c, aliases, facts, field=''):
        if c.kind == K.IF_STMT:
            ch = kids(c)
            if len(ch) in (2, 3) and ch[0].kind.is_expression():
                visit(ch[0], aliases, facts)
                paths = []
                for i in range(2):
                    local = facts.copy()
                    local.update(guards(ch[0], aliases, getters, i == 0))
                    names = aliases.copy()
                    if i + 1 < len(ch):
                        branch = ch[i + 1]
                        visit(branch, names, local)
                        if branch.kind == K.RETURN_STMT:
                            continue
                    paths.append((names, local))
                # Only keep evidence common to every path that reaches the next statement.
                for j, state in enumerate((aliases, facts)):
                    state.clear()
                    if paths:
                        state.update(set.intersection(*(set(p[j].items()) for p in paths)))
                return
        if c.kind == K.BINARY_OPERATOR and c.spelling in ('&&', '||'):
            lhs, rhs = kids(c)
            visit(lhs, aliases, facts)
            local = facts.copy()
            local.update(guards(lhs, aliases, getters, c.spelling == '&&'))
            visit(rhs, aliases, local)
            for path in list(facts):
                if path not in local:
                    del facts[path]
            return
        if c.kind == K.VAR_DECL and c.type.get_canonical().kind == T.POINTER:
            init = expressions(c)
            if init:
                path = key(init[-1], aliases)
                if path:
                    aliases[c.hash] = path
                checked = getter(strip(init[-1]), aliases, getters)
                if checked:
                    facts[(c.hash,)] = checked[1]
        if c.kind in CASTS:
            dst = class_of(c.type)
            args = expressions(c)
            if dst and len(args) == 1:
                arg = strip(args[0])
                checked = getter(arg, aliases, getters)
                proof = checked[1] if checked else facts.get(key(arg, aliases))
                actual = ids.get(proof)
                if not actual and audit:
                    actual = class_of(arg.type)
                if actual and actual != dst and lineage(actual) & lineage(dst) and \
                        actual not in lineage(dst) and dst not in lineage(actual):
                    rule = 'sibling-cast'
                    reason = 'declared type'
                    if proof in ids:
                        rule = 'wrong-task-cast' if proof[0] == 'GetTaskType' else 'wrong-event-cast'
                        reason = '%s == %d' % proof
                    hits.append((c.location.line, c.location.column, rule, reason, actual, dst, field))
        if c.kind == K.MEMBER_REF_EXPR and c.referenced and c.referenced.kind == K.FIELD_DECL:
            field = c.spelling
        elif c.kind not in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            field = ''
        for x in c.get_children():
            visit(x, aliases, facts, field)
        invalidate(c, aliases, facts)

    for fn in funcs:
        visit(fn, {}, {})
    return hits, records


def invalidate(c, aliases, facts):
    if c.kind == K.CALL_EXPR and c.spelling == 'SetTaskSecondary':
        facts.clear()
        aliases.clear()
    if c.kind == K.BINARY_OPERATOR and c.spelling == '=':
        lhs = strip(kids(c)[0])
        if lhs.type.get_canonical().kind == T.POINTER:
            aliases.clear()
            facts.clear()


def fields(records, cls):
    if cls not in records:
        return {}
    return {f.spelling: (f.get_field_offsetof() // 8, f.type.get_size())
            for f in records[cls].type.get_fields() if f.get_field_offsetof() >= 0}


def layout(x86, x64, actual, dst, member):
    if not member:
        return ''
    off, size = fields(x86, dst).get(member, (-1, -1))
    candidates = [k for k, v in fields(x86, actual).items() if v == (off, size)]
    if len(candidates) != 1:
        return ''
    name = candidates[0]
    native = fields(x64, actual)
    a = native.get(name, (-1,))[0]
    b = fields(x64, dst).get(member, (-1,))[0]
    if min(a, b) < 0 or a == b:
        return ''
    overlap = next((k for k, (start, width) in native.items() if start <= b < start + width), '?')
    return f'layout-divergence x86 +{off:#x}, x64 {name} +{a:#x}, {member} +{b:#x} overlaps {overlap}'


def scan(job):
    entry, ids, getters, audit = job
    src = entry['file']
    args = [x for x in entry['arguments'][1:] if x not in ('-c', src)]
    def parse(flags):
        tu = ci.Index.create().parse(src, args=flags)
        for diag in tu.diagnostics:
            if diag.severity >= ci.Diagnostic.Error:
                raise ValueError(str(diag))
        return tu
    try:
        tu = parse(args)
        hits, records = inspect(tu, src, ids, getters, audit)
        native = {}
        if any(h[-1] for h in hits):
            other = parse([a.replace('i686-pc-windows-msvc', 'x86_64-pc-windows-msvc') for a in args])
            native = {c.spelling: c for c in other.cursor.get_children()
                      if c.kind in (K.CLASS_DECL, K.STRUCT_DECL) and c.is_definition()}
        return [(*h, layout(records, native, *h[-3:])) for h in hits], None
    except (ValueError, ci.TranslationUnitLoadError) as e:
        return [], str(e)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('paths', nargs='*', type=Path)
    parser.add_argument('--all', action='store_true')
    parser.add_argument('--audit', action='store_true', help='include speculative sibling casts for manual review')
    parser.add_argument('--report', type=Path)
    parser.add_argument('-j', type=int, default=6)
    args = parser.parse_args()
    if args.j < 1:
        parser.error('-j must be positive')
    if args.all == bool(args.paths):
        parser.error('specify files/directories or --all')
    db = json.loads(Path(DB).read_text())
    selected = set()
    for path in args.paths:
        path = path.resolve()
        matches = {e['file'] for e in db if Path(e['file']).is_relative_to(path)}
        if not matches:
            parser.error(f'no compile commands for {path}')
        selected.update(matches)
    entries = [e for e in db if args.all or e['file'] in selected]
    if not entries:
        parser.error('empty compile database')
    # Index small constant definitions even when only one caller was requested.
    ids, getters = index(Path(e['file']).read_text(errors='replace') for e in db
                         if Path(e['file']).is_file())
    rows = []
    errors = 0
    with Pool(min(args.j, len(entries))) as pool:
        jobs = ((e, ids, getters, args.audit) for e in entries)
        for entry, (hits, error) in zip(entries, pool.imap(scan, jobs)):
            path = Path(entry['file']).relative_to(ROOT)
            if error:
                print(f'{path}: {error}', file=sys.stderr)
                errors += 1
            rows.extend((f'{path}:{ln}:{col}', *h) for ln, col, *h in hits)
    lines = ['\t'.join(row) for row in sorted(rows)]
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text('location\trule\tevidence\tinferred\tcast\tfield\tlayout\n' +
                               ''.join(line + '\n' for line in lines))
    else:
        for line in lines:
            print(line)
    print(f'{len(entries)} units, {len(rows)} findings, {errors} errors', file=sys.stderr)
    return int(bool(errors))


if __name__ == '__main__':
    sys.exit(main())
