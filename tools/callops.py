#!/usr/bin/env python3
"""Compare recovered call operations, independently of emitted CALL instructions.

  python3 -I tools/callops.py [--jobs 8] [--limit N]

The original is decoded by reachable control flow, including guarded switch
tables. A separate /Ob0 compilation keeps source invocations visible. Synthetic
helpers are expanded, and bounded integer effects can be proved equivalent with
Z3, including composed calls. These are three different forms of evidence:
target membership, static site counts, and whole-body equivalence. Membership
does NOT prove arguments, branch conditions, or dynamic invocation counts.

Unknown dispatch, unsupported effects and count-only differences stay explicit.
No source or normal-build object is modified. Human review evidence is a
separate, dependency-checked layer; it never changes automatic classifications.
"""
from __future__ import annotations

import argparse
import collections
from dataclasses import replace
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import time
import csv

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match
import relocs as R
import declcheck
import callops_cfg as C
import callops_objects as O
import callops_equiv as E
import callops_lowering as L
import callops_review as V
import callops_inline as I

ROOT = Path(match.ROOT)


def analyzer_fingerprint():
    digest = hashlib.sha256()
    for path in sorted(Path(__file__).parent.glob('callops*.py')):
        digest.update(path.name.encode() + b'\0' + path.read_bytes())
    return digest.hexdigest()


def widths(names):
    """Use the declared ABI; AL-returning functions must not compare all EAX."""
    exe = shutil.which('llvm-undname') or '/opt/homebrew/opt/llvm/bin/llvm-undname'
    names = sorted(n for n in names if n.startswith('?'))
    out = subprocess.run([exe], input='\n'.join(names) + '\n', text=True,
                         capture_output=True, check=True).stdout.splitlines()
    decoded, current = {}, None
    for line in out:
        if line in names:
            current = line
        elif current and line.strip():
            decoded[current] = line.strip()
            current = None
    result = {}
    for name, text in decoded.items():
        parsed = declcheck.parse(text)
        if not parsed.get('func'):
            continue
        info = declcheck.tinfo(parsed['ret'])
        if info[0] in ('int', 'ptr', 'void') and info[1] in (0, 1, 2, 4, 8):
            result[name] = info[1] * 8
    return result


class Model:
    def __init__(self, units, *, normal_units=None, normal_cache=None, header_signature=None):
        self.exe = R.Exe(match.EXE)
        self.resolver = O.AddressResolver(units, self.exe)
        self.units = units
        self.proof_units = normal_units
        self.proof_cache = normal_cache or ROOT / 'build/callops/normal'
        self.header_signature = header_signature
        self.decoder = C.Decoder()
        self.starts = match._starts()
        self.ranges = []
        raw = self.exe.data
        pe = struct.unpack_from('<I', raw, 0x3c)[0]
        opt = struct.unpack_from('<H', raw, pe + 20)[0]
        for i, (_, va, size, _) in enumerate(self.exe.secs):
            flags = struct.unpack_from('<I', raw, pe + 24 + opt + i * 40 + 36)[0]
            if flags & 0x20000000:
                self.ranges.append((va, va + size))
        self.originals = {}
        self.symbol_widths = widths(self.resolver.global_symbols)
        self.address_widths = collections.defaultdict(set)
        for name, addresses in self.resolver.global_symbols.items():
            if name in self.symbol_widths:
                for address in addresses:
                    self.address_widths[address].add(self.symbol_widths[name])
        for (src, name), addresses in self.resolver.local_symbols.items():
            if name in self.symbol_widths:
                for address in addresses:
                    self.address_widths[address].add(self.symbol_widths[name])
        self.original_summaries = {}
        self.source_bodies = {}
        self.source_units = {}
        self.normal_header_mtime = R._newest_header()
        self.stale_normal_units = []
        self.definition_sources = collections.defaultdict(set)
        for address, src, target, prefix in match.annotations():
            # Exact emitted names are already verified by AddressResolver.
            for name in self.resolver.global_symbols:
                if (target and name == target) or (not target and prefix and name.startswith(prefix)):
                    if address in self.resolver.global_symbols[name]:
                        self.definition_sources[name].add(src)
        self.callee_bodies = Bodies(self)
        self.address_definitions = collections.defaultdict(set)
        for symbol, owners in self.definition_sources.items():
            for address in self.resolver.global_symbols[symbol]:
                for owner in owners:
                    self.address_definitions[address].add((owner, symbol))
        self.diagnostic_output = O.DEFAULT_OUTPUT
        self.foreign_inventories = {}
        self.normal_streams = {}
        self.lowering_targets = {
            kind: set().union(*(self.resolver.resolve(name) for name in names))
            for kind, names in {
                'numeric_conversion': ('__ftol2_sse', '__ftol2', '_ftol'),
                'stack_probe': ('__chkstk', '_chkstk'),
                'sqrt_intrinsic': ('__CIsqrt', '_sqrt', '_sqrtf'),
            }.items()}

    def normal_stream(self, src, name):
        """Reachable normal-build instructions, including blocks after jumps.

        Relocate local tables into a private image and pin uniquely resolved
        external data. An unresolved operand is never used as an effect proof.
        """
        key = src, name
        if key in self.normal_streams:
            return self.normal_streams[key]
        unit = self.source_unit(src)
        if unit is None or name not in unit.functions:
            return None
        fn = unit.functions[name]
        images = [bytearray(s['data']) for s in unit.parsed[0]]
        transfers, tails = {}, set()
        for sec, section in enumerate(unit.parsed[0], 1):
            for off, si, typ in section['rels']:
                sym = unit.syms[si]
                if typ == R.DIR32 and off + 4 <= len(images[sec - 1]):
                    addend = struct.unpack_from('<I', images[sec - 1], off)[0]
                    addresses = self.resolver.resolve(sym['name'], src)
                    if len(addresses) == 1:
                        value = next(iter(addresses)) + addend
                    elif sym['sec'] > 0:
                        value = O.section_base(sym['sec']) + sym['value'] + addend
                    else:
                        continue
                    struct.pack_into('<I', images[sec - 1], off, value & 0xffffffff)
                if (sec == fn.sec and fn.start <= off < fn.end and typ == R.REL32
                        and off and section['data'][off - 1] in (0xe8, 0xe9)):
                    site = O.section_base(sec) + off - 1
                    transfers[site] = sym['name']
                    if section['data'][off - 1] == 0xe9:
                        tails.add(site)

        def read(address, n):
            sec, off = divmod(address - O.IMAGE_BASE, O.SECTION_STRIDE)
            if 1 <= sec <= len(images) and 0 <= off < len(images[sec - 1]):
                return bytes(images[sec - 1][off:off + n])
            return None

        base = O.section_base(fn.sec)
        cfg = C.walk_cfg(read, base + fn.start, end=base + fn.end,
                         transfer_targets=transfers, external_jumps=tails,
                         noreturn_calls={a for a, n in transfers.items() if O._noreturn_name(n)})
        calls = {c.address: c.target for c in cfg.direct_calls}
        resolved_calls = []
        for call in cfg.direct_calls:
            addresses = self.resolver.resolve(call.target, src) if isinstance(call.target, str) else set()
            resolved_calls.append(replace(call, target=next(iter(addresses))) if len(addresses) == 1 else call)
        cfg.direct_calls = resolved_calls
        stream = []
        for address, ins in sorted(cfg.instructions.items()):
            record = {k: getattr(ins, k) for k in ('address', 'size', 'mnemonic', 'op_str', 'flow', 'target')}
            if address in calls:
                record['target'] = calls[address]
                if isinstance(calls[address], str):
                    record['symbol'] = calls[address]
                    symbol = calls[address]
                    if symbol in unit.functions:
                        record['target'] = 'our:' + src + '!' + symbol
                    elif len(self.definition_sources.get(symbol, ())) == 1:
                        record['target'] = 'our:' + next(iter(self.definition_sources[symbol])) + '!' + symbol
            stream.append(record)
        self.normal_streams[key] = (stream, cfg)
        return stream, cfg

    def original_operation_body(self, target):
        if not isinstance(target, int) or not self.executable(target):
            return None
        cfg = self.original(target)
        if not cfg.complete or len(cfg.instructions) > 64:
            return None
        return [i for _, i in sorted(cfg.instructions.items())]

    def source_operation_body(self, src, target):
        if not isinstance(target, (str, int)):
            return None
        if isinstance(target, str) and target.startswith('our:'):
            owner, symbol = target[4:].split('!', 1)
        else:
            unit = self.source_unit(src)
            if isinstance(target, str) and unit and target in unit.functions:
                owner, symbol = src, target
            else:
                addresses = ({target} if isinstance(target, int)
                             else self.resolver.resolve(target, src))
                if len(addresses) != 1:
                    return None
                address = next(iter(addresses))
                definitions = self.address_definitions.get(address, set())
                if len(definitions) == 1:
                    owner, symbol = next(iter(definitions))
                elif not definitions and (isinstance(target, int) or target in O.CRT or any(
                        spelling in (self.resolver._archive_patterns or {})
                        for spelling in O._crt_symbol_spellings(target))):
                    # A resolved linked CRT wrapper has the archive-validated
                    # original body. Never substitute original game code for
                    # an unavailable source implementation.
                    return self.original_operation_body(address)
                else:
                    return None
        normal = self.normal_stream(owner, symbol)
        if normal is None or not normal[1].complete or len(normal[0]) > 64:
            return None
        return normal[0]

    def lowering(self, target, original, src, name):
        kind = next((kind for kind, targets in self.lowering_targets.items() if target in targets), None)
        if kind is None:
            return None
        normal = self.normal_stream(src, name)
        if normal is None or not normal[1].complete or not original.complete:
            return None
        result = L.recognize_lowering([i for _, i in sorted(original.instructions.items())], normal[0],
                    kind=kind, candidate_target=target, helper_targets=self.lowering_targets,
                    resolve_original_body=self.original_operation_body,
                    resolve_source_body=lambda token: self.source_operation_body(src, token))
        return result if result['verdict'] in ('RECOGNIZED', 'RECOGNIZED_MEMBERSHIP_COUNT_QUESTION') else None

    def nullable_accessor(self, target, original, src, name):
        if target is None or self.address_widths.get(target) != {32}:
            return None
        callee = self.original(target)
        if not callee.complete or len(callee.instructions) > 24:
            return None
        definitions = self.address_definitions.get(target, set())
        if len(definitions) != 1:
            return None
        owner, symbol = next(iter(definitions))
        actual = self.normal_stream(owner, symbol)
        normal = self.normal_stream(src, name)
        if actual is None or normal is None or not normal[1].complete:
            return None
        result = I.recognize_nullable_pointer_accessor(callee, original, normal[1],
                        expected_callee=target, source_callee_cfg=actual[1])
        if result['verdict'] == 'EQUIVALENT_OPERATION_MEMBERSHIP':
            return result
        return None

    def source_frontier(self, src, name, original_direct, *, max_depth=4, max_functions=64):
        """Follow addressed helper boundaries across units, with occurrence evidence.

        A nested invocation establishes membership only. The outer helper is
        retained: finding its children does not prove its remaining body equal.
        Diagnostic objects remain isolated, including lazily compiled callees.
        """
        desired = set(original_direct)
        result = O.invocation_inventory(self.units[src], name, self.resolver,
                                         expand_addressed_unless=desired)
        counts = collections.Counter(result['counts'])
        evidence = {k: list(v) for k, v in result['evidence'].items()}
        expansions, visited = [], set()

        def walk(inventory, unit, prefix, depth, active):
            if depth >= max_depth:
                return
            locally_expanded = {x['endpoint'] for x in inventory['addressed_expansions']}
            for endpoint, chains in inventory['evidence'].items():
                if endpoint in desired or endpoint in locally_expanded:
                    continue
                try:
                    address = int(endpoint, 16)
                except ValueError:
                    continue
                if address in active or (address not in visited and len(visited) >= max_functions):
                    continue
                definitions = self.address_definitions.get(address, set())
                if len(definitions) != 1:
                    continue
                owner, symbol = next(iter(definitions))
                if owner == unit.src:
                    # Already considered by the same-object inventory. Never
                    # add its nested sites a second time.
                    continue
                key = (owner, symbol, tuple(sorted(desired)))
                if key not in self.foreign_inventories:
                    if owner not in self.units:
                        self.units.update(O.build_units([owner], 1, self.diagnostic_output))
                    child_unit = self.units[owner]
                    child = O.invocation_inventory(child_unit, symbol, self.resolver,
                                                    expand_addressed_unless=desired)
                    root = child['functions'].get(symbol, {})
                    self.foreign_inventories[key] = (child_unit, child) if (
                        root.get('reachable_instructions', 161) <= 160) else None
                loaded = self.foreign_inventories[key]
                if loaded is None:
                    continue
                child_unit, child = loaded
                visited.add(address)
                for chain in chains:
                    path = prefix + chain
                    expansions.append({'endpoint': endpoint, 'source': owner,
                                       'function': symbol, 'chain': path})
                    for nested, nested_chains in child['evidence'].items():
                        counts[nested] += len(nested_chains)
                        evidence.setdefault(nested, []).extend(path + c for c in nested_chains)
                    if not child['complete']:
                        result['complete'] = False
                        for reason in child['reasons']:
                            qualified = owner + ': ' + reason
                            if qualified not in result['reasons']:
                                result['reasons'].append(qualified)
                    walk(child, child_unit, path, depth + 1, active | {address})

        walk(result, self.units[src], [], 0, set())
        result['counts'], result['evidence'] = dict(counts), evidence
        result['cross_unit_expansions'] = expansions
        return result

    def executable(self, address):
        return any(lo <= address < hi for lo, hi in self.ranges)

    def endpoint(self, target):
        if isinstance(target, int):
            imported = self.exe.import_at(target)
            return O.import_endpoint(*imported) if imported else hex(target)
        return str(target)

    def original(self, address):
        if address not in self.originals:
            self.originals[address] = C.walk_cfg(self.exe.read, address, known_starts=self.starts,
                                                decoder=self.decoder, executable=self.executable)
        return self.originals[address]

    def original_counts(self, cfg):
        counts, evidence = collections.Counter(), collections.defaultdict(list)
        for call in cfg.direct_calls:
            if isinstance(call.target, int) and self.executable(call.target):
                key = self.endpoint(call.target)
                counts[key] += 1
                evidence[key].append(call.as_dict())
        # Absolute IAT calls are operations too, not unresolved virtual calls.
        unresolved = []
        for call in cfg.indirect_calls:
            ins = cfg.instructions[call.address]
            slot = int.from_bytes(ins.data[-4:], 'little') if len(ins.data) >= 6 else None
            imported = self.exe.iat.get(slot)
            if imported and ins.data[:2] == b'\xff\x15':
                key = O.import_endpoint(*imported)
                counts[key] += 1
                evidence[key].append(call.as_dict())
            else:
                unresolved.append(call.as_dict())
        return dict(counts), dict(evidence), unresolved

    def original_frontier(self, cfg, desired, *, max_depth=4, max_functions=64):
        """Expose retained helper operations when ours instead exposes children.

        Outer endpoints remain recorded. This establishes nested membership,
        not equivalence of a helper's arithmetic, arguments or side effects.
        Only bounded small helpers are expanded, preventing whole-game reachability
        from replacing a useful comparison with an indiscriminate transitive set.
        """
        counts, evidence, _ = self.original_counts(cfg)
        result = collections.Counter(counts)
        traces = {k: list(v) for k, v in evidence.items()}
        expanded, visited = [], set()

        def walk(current, chain, depth, active):
            if depth >= max_depth or len(visited) >= max_functions:
                return
            for call in current.direct_calls:
                target = call.target
                if not isinstance(target, int) or not self.executable(target) or target in active:
                    continue
                key = self.endpoint(target)
                if key in desired or key.startswith('import:'):
                    continue
                child = self.original(target)
                if not child.complete or len(child.instructions) > 160:
                    continue
                visited.add(target)
                nested_counts, nested_evidence, _ = self.original_counts(child)
                if not nested_counts:
                    continue
                expanded.append({'target': key, 'original_site': call.as_dict(), 'via': chain})
                for endpoint, n in nested_counts.items():
                    result[endpoint] += n
                    traces.setdefault(endpoint, []).extend({**entry, 'via_helpers': chain + [call.as_dict()]}
                                                          for entry in nested_evidence[endpoint])
                walk(child, chain + [call.as_dict()], depth + 1, active | {target})

        walk(cfg, [], 0, {cfg.start})
        return dict(result), traces, expanded

    def original_summary(self, address):
        if address not in self.original_summaries:
            ws = self.address_widths.get(address, set())
            if len(ws) != 1:
                self.original_summaries[address] = None
            else:
                cfg = self.original(address)
                body = [i for _, i in sorted(cfg.instructions.items())]
                # Composing original calls uses original bodies, never ours.
                summary = E.summarize(body, return_width=next(iter(ws)),
                                      callee_bodies=OriginalBodies(self), max_instructions=128)
                self.original_summaries[address] = summary
        return self.original_summaries[address]

    def source_unit(self, src):
        # Effect proofs use the actual /Ob2 build. /Ob0 is an invocation
        # inventory, not a substitute for proving the normal compiled body.
        if src not in self.source_units and getattr(self, 'proof_units', None) is not None:
            if src not in self.proof_units:
                self.proof_units.update(O.build_units([src], 1, self.proof_cache,
                    flags=match.DEFAULT_FLAGS, header_signature=self.header_signature))
            unit = self.proof_units[src]
            self.source_units[src] = unit if unit.parsed else None
            if not unit.parsed:
                self.stale_normal_units.append(src)
        if src not in self.source_units:
            rel = os.path.splitext(os.path.relpath(src, ROOT).replace(os.sep, '_').lower())[0]
            match_obj = ROOT / 'build' / 'match' / (rel + '.obj')
            rel_obj = ROOT / 'build' / 'relocs' / (os.path.splitext(os.path.relpath(src, ROOT / 'src').replace('/', '_'))[0] + '.obj')
            required = max(os.path.getmtime(src), self.normal_header_mtime)
            candidates = [p for p in (match_obj, rel_obj) if p.exists() and p.stat().st_mtime > required]
            if candidates:
                self.source_units[src] = O.load_unit(src, max(candidates, key=lambda p: p.stat().st_mtime_ns))
            else:
                self.source_units[src] = None
                self.stale_normal_units.append(src)
        return self.source_units[src]

    def source_body(self, src, name):
        token = 'our:' + src + '!' + name
        if token in self.source_bodies:
            return token
        unit = self.source_unit(src)
        if not unit or name not in unit.functions:
            return token
        fn = unit.functions[name]
        section = unit.parsed[0][fn.sec - 1]
        data = bytearray(section['data'])
        calls = {}
        for offset, si, typ in section['rels']:
            if not fn.start <= offset < fn.end:
                continue
            symbol = unit.syms[si]['name']
            if typ == R.REL32 and offset and data[offset - 1] in (0xe8, 0xe9):
                if symbol in unit.functions:
                    callee = 'our:' + src + '!' + symbol
                elif len(self.definition_sources.get(symbol, ())) == 1:
                    callee = 'our:' + next(iter(self.definition_sources[symbol])) + '!' + symbol
                else:
                    callee = 'unknown:' + symbol
                calls[offset - 1] = callee
            elif typ == R.DIR32:
                addresses = self.resolver.resolve(symbol, src)
                if len(addresses) == 1:
                    addend = struct.unpack_from('<I', data, offset)[0]
                    struct.pack_into('<I', data, offset, (next(iter(addresses)) + addend) & 0xffffffff)
        instructions, pc = [], fn.start
        while pc < fn.end and len(instructions) <= 128:
            ins = self.decoder.decode(data[pc:fn.end], pc)
            if not ins:
                break
            if pc in calls:
                ins = replace(ins, target=calls[pc])
            instructions.append(ins)
            pc += ins.size
            if ins.flow in ('return', 'stop', 'jmp'):
                break
        self.source_bodies[token] = instructions
        return token

    def equivalent_caller(self, address, src, name):
        width = self.symbol_widths.get(name)
        if width is None:
            return {'verdict': 'UNKNOWN', 'reason': 'Unsupported or unknown return ABI'}
        original = self.original(address)
        if not original.complete:
            return {'verdict': 'UNKNOWN', 'reason': 'Original control-flow recovery incomplete'}
        token = self.source_body(src, name)
        ours = self.source_bodies.get(token)
        if not ours:
            return {'verdict': 'UNKNOWN', 'reason': 'Source body unavailable'}
        left = E.summarize([i for _, i in sorted(original.instructions.items())], return_width=width,
                           callee_bodies=OriginalBodies(self), max_instructions=128)
        if not left.supported:
            return {'verdict': 'UNKNOWN', 'reason': left.reason}
        right = E.summarize(ours, return_width=width, callee_bodies=self.callee_bodies, max_instructions=128)
        if not right.supported:
            return {'verdict': 'UNKNOWN', 'reason': right.reason}
        return E.equivalent(left, right, timeout_ms=1000)

    def source_noop(self, src, endpoint, inventory):
        """Both original AND actually invoked source bodies must be no-ops."""
        chains = inventory['evidence'].get(endpoint, [])
        if not chains:
            return False
        names = {chain[-1]['callee'] for chain in chains}
        unit = self.source_unit(src)
        if unit is None:
            return False
        for name in names:
            if name in unit.functions:
                owner = src
            elif len(self.definition_sources.get(name, ())) == 1:
                owner = next(iter(self.definition_sources[name]))
            else:
                return False
            # A void proof is legitimate only for a declared void callee.
            if self.symbol_widths.get(name) != 0:
                return False
            token = self.source_body(owner, name)
            body = self.source_bodies.get(token)
            if not body or not E.is_noop(E.summarize(body, return_width=0, callee_bodies=self.callee_bodies,
                                                     max_instructions=128)):
                return False
        return True


class OriginalBodies(dict):
    def __init__(self, model):
        self.model = model

    def __contains__(self, key):
        if isinstance(key, int) and self.model.executable(key):
            if not dict.__contains__(self, key):
                cfg = self.model.original(key)
                dict.__setitem__(self, key, [i for _, i in sorted(cfg.instructions.items())])
            return True
        return False


class Bodies(dict):
    def __init__(self, model):
        self.model = model

    def __contains__(self, key):
        if isinstance(key, str) and key.startswith('our:'):
            src, name = key[4:].split('!', 1)
            self.model.source_body(src, name)
            if key in self.model.source_bodies:
                dict.__setitem__(self, key, self.model.source_bodies[key])
                return True
        return dict.__contains__(self, key)


def classify(row, original, source, cfg_complete, equiv, noop=False, original_direct=None,
             source_complete=True, original_dispatch_complete=True):
    """Return narrowly scoped evidence; no blanket semantic-equivalence claim."""
    key = row['endpoint']
    o, s = original.get(key, 0), source.get(key, 0)
    direct = original if original_direct is None else original_direct
    if equiv.get('verdict') == 'EQUIVALENT':
        return 'EQUIVALENT_CALLER_PROVED'
    if row['kind'] == 'UNRESOLVED':
        if row.get('helper_expanded'):
            return 'HELPER_EXPANDED'
        if not row.get('symbol_resolved'):
            return 'UNRESOLVED_SYMBOL'
    if row['kind'] != 'UNRESOLVED' and int(row['orig']) > 0 and not direct.get(key, 0) and cfg_complete:
        return 'RAW_MEASUREMENT_ERROR'
    if row['kind'] != 'UNRESOLVED' and int(row['orig']) == 0 and direct.get(key, 0):
        return 'RAW_MEASUREMENT_ERROR'
    if noop:
        return 'ZERO_EFFECT_VOID_OPERATION'
    if o and s:
        return 'CALL_SITES_ALIGN' if o == s else 'TARGET_PRESENT_COUNT_DIFFERS'
    if o and not s:
        if not source_complete:
            return 'SOURCE_COVERAGE_INCOMPLETE'
        return 'UNMATCHED_ORIGINAL_OPERATION'
    if s and not o:
        if cfg_complete and not original_dispatch_complete:
            return 'ORIGINAL_DISPATCH_UNRESOLVED'
        return 'UNMATCHED_SOURCE_OPERATION' if cfg_complete else 'ORIGINAL_COVERAGE_INCOMPLETE'
    return 'UNRESOLVED_OPERATION'


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--input', default='build/calldiff.tsv')
    parser.add_argument('--output-dir', default='build/callops')
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--limit', type=int)
    parser.add_argument('--reviewed', default='', help='Optional regression oracle; does not decide automatic results')
    parser.add_argument('--audit', default='docs/bringup/call-operation-audit-2026-12-09.tsv',
                        help='Dependency-checked human reviews, reported separately; empty string disables')
    parser.add_argument('--object-cache', default=str(O.DEFAULT_OUTPUT), help='Content-keyed diagnostic object cache')
    parser.add_argument('--normal-cache', default=str(ROOT / 'build/callops/normal'), help='Content-keyed normal-build proof cache')
    args = parser.parse_args()
    started = time.monotonic()
    analyzer_signature = analyzer_fingerprint()
    out = Path(args.output_dir)
    out.mkdir(parents=True, exist_ok=True)
    raw_bytes = Path(args.input).read_bytes()
    input_context = V.context(ROOT, Path(match.EXE).read_bytes(), O.FLAGS)
    rows = list(csv.DictReader(raw_bytes.decode().splitlines(), delimiter='\t'))
    by_caller = collections.defaultdict(list)
    for row in rows:
        by_caller[(row['addr'], row['src'], row['function'])].append(row)
    selected = list(sorted(by_caller))[:args.limit]
    selected_sources = {str(ROOT / src) for _, src, _ in selected}
    header_signature = O.header_fingerprint()
    units = O.build_units(selected_sources, args.jobs, args.object_cache,
                          lambda done, total, unit: print(f'Objects {done}/{total}', flush=True) if done % 50 == 0 or done == total else None,
                          header_signature=header_signature)
    failures = {s: u.errors for s, u in units.items() if not u.parsed}
    if failures:
        (out / 'compile-failures.json').write_text(json.dumps(failures, indent=2) + '\n')
        raise SystemExit('Diagnostic compile failed; see compile-failures.json')
    normal_units = O.build_units(selected_sources, args.jobs, args.normal_cache,
                        lambda done, total, unit: print(f'Normal objects {done}/{total}', flush=True) if done % 50 == 0 or done == total else None,
                        flags=match.DEFAULT_FLAGS, header_signature=header_signature)
    normal_failures = {s: u.errors for s, u in normal_units.items() if not u.parsed}
    if normal_failures:
        (out / 'normal-compile-failures.json').write_text(json.dumps(normal_failures, indent=2) + '\n')
        raise SystemExit('Normal proof compilation failed; see normal-compile-failures.json')
    model = Model(units, normal_units=normal_units, normal_cache=args.normal_cache, header_signature=header_signature)
    model.diagnostic_output = Path(args.object_cache)
    reviews, review_context = V.load(args.audit, ROOT, model.exe.data, O.FLAGS)
    results, callers = [], {}
    for index, (address, src, name) in enumerate(selected):
        absolute = str(ROOT / src)
        cfg = model.original(int(address, 16))
        original_direct, _, indirect = model.original_counts(cfg)
        source = model.source_frontier(absolute, name, original_direct)
        original, original_evidence, original_expansions = model.original_frontier(cfg, set(source['counts']))
        eq = model.equivalent_caller(int(address, 16), absolute, name)
        helper_names = {step['callee'] for chains in source['evidence'].values() for chain in chains for step in chain[:-1]}
        for raw in by_caller[address, src, name]:
            row = dict(raw)
            try:
                target = int(row['target'], 16)
                endpoint = model.endpoint(target)
            except ValueError:
                target, endpoint = None, 'external:' + row['target']
                addresses = model.resolver.resolve(row['target'], absolute)
                if len(addresses) == 1:
                    target = next(iter(addresses))
                    endpoint = model.endpoint(target)
                elif not addresses:
                    endpoint = model.resolver.endpoint(row['target'], absolute) or endpoint
            row['endpoint'] = endpoint
            row['symbol_resolved'] = not endpoint.startswith(('external:', 'ambiguous:'))
            row['helper_expanded'] = row['target'] in helper_names
            summary = model.original_summary(target) if target is not None and model.executable(target) else None
            noop = bool(summary and E.is_noop(summary) and model.source_noop(absolute, endpoint, source))
            row['classification'] = classify(row, original, source['counts'], cfg.complete, eq, noop, original_direct,
                source_complete=source['complete'], original_dispatch_complete=not indirect)
            lowering = (model.lowering(target, cfg, absolute, name)
                        if row['classification'] in ('UNMATCHED_ORIGINAL_OPERATION', 'UNMATCHED_SOURCE_OPERATION',
                            'SOURCE_COVERAGE_INCOMPLETE', 'ORIGINAL_DISPATCH_UNRESOLVED')
                        else None)
            if lowering:
                row['classification'] = ('COMPILER_OPERATION_COUNT_QUESTION'
                    if lowering['verdict'] == 'RECOGNIZED_MEMBERSHIP_COUNT_QUESTION' else 'COMPILER_OPERATION_PRESENT')
            accessor = (model.nullable_accessor(target, cfg, absolute, name)
                        if row['classification'] in ('UNMATCHED_SOURCE_OPERATION', 'ORIGINAL_DISPATCH_UNRESOLVED') else None)
            if accessor:
                row['classification'] = ('INLINE_ACCESSOR_PRESENT' if accessor['count_relation'] == 'equal'
                                         else 'INLINE_ACCESSOR_COUNT_QUESTION')
            row['original_recovered_sites'] = original.get(endpoint, 0)
            row['source_noinline_sites'] = source['counts'].get(endpoint, 0)
            row['original_cfg_complete'] = cfg.complete
            row['source_inventory_complete'] = source['complete']
            row['evidence'] = {'original': original_evidence.get(endpoint, []),
                               'source': source['evidence'].get(endpoint, []),
                               'equivalence': eq if eq.get('verdict') == 'EQUIVALENT' else None,
                               'zero_effect': summary.to_dict() if noop else None,
                               'compiler_lowering': lowering, 'inline_accessor': accessor}
            V.apply(row, reviews)
            results.append(row)
        callers[address] = {'source': src, 'function': name, 'original': {
            'counts': original, 'direct_counts': original_direct, 'sites': original_evidence,
            'addressed_expansions': original_expansions, 'complete': cfg.complete,
            'reasons': cfg.reasons, 'unresolved_indirect_calls': indirect, 'switch_tables': cfg.tables},
            'source_noinline': source, 'whole_caller_equivalence': eq}
        if (index + 1) % 100 == 0 or index + 1 == len(selected):
            print(f'Compared {index + 1}/{len(selected)} callers ({time.monotonic() - started:.1f}s)', flush=True)
    counts = dict(collections.Counter(r['classification'] for r in results))
    if (input_context != V.context(ROOT, Path(match.EXE).read_bytes(), O.FLAGS)
            or analyzer_signature != analyzer_fingerprint()):
        (out / 'input-changed.json').write_text(json.dumps({
            'status': 'INPUT_CHANGED', 'reason': 'Analyzer, source, headers, toolchain or executable changed during analysis; rerun'}, indent=2) + '\n')
        raise SystemExit('Analysis inputs changed during this run; no new report published')
    worklist = []
    grouped = collections.defaultdict(list)
    for row in results:
        grouped[row['addr']].append(row)
    for address, items in grouped.items():
        status = collections.Counter(r['classification'] for r in items)
        pending = collections.Counter(r['classification'] for r in items if r['needs_review'])
        unreviewed = collections.Counter(r['classification'] for r in items
                                         if r['review_status'] != 'REVIEWED_EQUIVALENT')
        caller = callers[address]
        worklist.append({'caller': address, 'source': caller['source'], 'function': caller['function'],
                         'unmatched_original_targets': pending['UNMATCHED_ORIGINAL_OPERATION'],
                         'unmatched_source_targets': pending['UNMATCHED_SOURCE_OPERATION'],
                         'automatic_unmatched_original_targets': status['UNMATCHED_ORIGINAL_OPERATION'],
                         'automatic_unmatched_source_targets': status['UNMATCHED_SOURCE_OPERATION'],
                         'count_path_questions': (unreviewed['TARGET_PRESENT_COUNT_DIFFERS']
                             + unreviewed['INLINE_ACCESSOR_COUNT_QUESTION'] + unreviewed['COMPILER_OPERATION_COUNT_QUESTION']),
                         'unresolved': sum(pending[k] for k in ('UNRESOLVED_SYMBOL', 'UNRESOLVED_OPERATION',
                             'ORIGINAL_COVERAGE_INCOMPLETE', 'SOURCE_COVERAGE_INCOMPLETE', 'ORIGINAL_DISPATCH_UNRESOLVED')),
                         'unreviewed_candidates': sum(r['needs_review'] for r in items),
                         'reviewed_equivalent': sum(r['review_status'] == 'REVIEWED_EQUIVALENT' for r in items),
                         'original_cfg_complete': caller['original']['complete'],
                         'source_inventory_complete': caller['source_noinline']['complete']})
    worklist.sort(key=lambda r: (-r['unreviewed_candidates'],
                                 -r['unmatched_original_targets'] - r['unmatched_source_targets'],
                                 -r['unresolved'], -r['count_path_questions'], r['caller']))
    oracle = {'checked': 0, 'contradictions': []}
    if args.reviewed and Path(args.reviewed).exists():
        ledger = json.loads(Path(args.reviewed).read_text())
        if ledger.get('input_sha256') != hashlib.sha256(raw_bytes).hexdigest():
            raise SystemExit('Regression ledger is for a different raw input; use --reviewed "" or the matching ledger')
        actual = {(r['addr'], r['target'], r['kind']): r for r in results}
        for entry in ledger['entries']:
            row = actual.get((entry['caller'], entry['target'], entry['kind']))
            if not row:
                continue
            oracle['checked'] += 1
            if entry['verdict'].startswith('CONFIRMED_'):
                if row['classification'] in ('EQUIVALENT_CALLER_PROVED', 'RAW_MEASUREMENT_ERROR', 'ZERO_EFFECT_VOID_OPERATION'):
                    oracle['contradictions'].append({'reviewed': entry, 'automatic': row})
    summary = {'input_rows': len(rows), 'analyzed_rows': len(results), 'analyzed_callers': len(callers),
               'input_sha256': hashlib.sha256(raw_bytes).hexdigest(),
               'binary_sha256': hashlib.sha256(model.exe.data).hexdigest(),
               'input_context': input_context, 'run_inputs_stable': True,
               'analyzer_sha256': analyzer_signature,
               'diagnostic_flags': O.FLAGS, 'diagnostic_compile_failures': failures,
               'normal_proof_flags': match.DEFAULT_FLAGS, 'normal_proof_cache_content_keyed': True,
               'automatic_evidence_categories': counts,
               'review_evidence': {**review_context,
                   'matching_rows': sum(r['review_status'] != 'UNREVIEWED' for r in results),
                   'equivalent_rows': sum(r['review_status'] == 'REVIEWED_EQUIVALENT' for r in results),
                   'unreviewed_candidates': sum(r['needs_review'] for r in results)},
               'original_cfg_complete': sum(c['original']['complete'] for c in callers.values()),
               'source_inventory_complete': sum(c['source_noinline']['complete'] for c in callers.values()),
               'normal_effect_proof_unavailable_units': model.stale_normal_units,
               'regression_oracle': oracle, 'elapsed_seconds': round(time.monotonic() - started, 2),
               'exact_semantic_total': None,
               'scope': ['Membership and static call sites are separate from branch conditions, argument correctness and runtime counts.',
                         'CALL_SITES_ALIGN means recovered static sites align after disabling inlining, not full semantic equivalence.',
                         'TARGET_PRESENT_COUNT_DIFFERS is a multiplicity/path question, never a proved extra or missing function.',
                         'HELPER_EXPANDED removes a synthetic helper identity only; its nested operations remain in caller inventories.',
                         'COMPILER_OPERATION_PRESENT pairs compiler-lowering signatures, not argument, domain, errno or floating-point-state equivalence.',
                         'COMPILER_OPERATION_COUNT_QUESTION and INLINE_ACCESSOR_COUNT_QUESTION establish operation presence while retaining observed multiplicity differences as questions.',
                         'INLINE_ACCESSOR_PRESENT recognizes matching reachable accessor CFGs, including its source implementation; branch paths and caller arguments remain separate questions.',
                         'Human reviews are separate from automatic results; any source/header/toolchain/executable change invalidates their context.',
                         'Bounded effect proofs cover supported integer code with ABI-preserved registers, memory effects and return width; unsupported code is unknown.',
                         'Effect proofs use fresh normal-build objects; diagnostic /Ob0 objects are used only for call inventories. Stale normal bodies cannot supply proofs.',
                         'Unknown indirect calls and unsupported switch dispatch remain explicit; unmatched operations are candidates, not proved bugs.']}
    for filename, value in [('summary.json', summary), ('callers.json', callers)]:
        (out / filename).write_text(json.dumps(value, indent=2) + '\n')
    with (out / 'comparisons.tsv').open('w') as stream:
        fields = list(results[0]) if results else ['classification']
        writer = csv.DictWriter(stream, fieldnames=fields, delimiter='\t')
        writer.writeheader()
        writer.writerows({**r, 'evidence': json.dumps(r['evidence'], sort_keys=True),
                          'review_evidence': json.dumps(r['review_evidence'], sort_keys=True)} for r in results)
    for filename, rows_to_write in [
        ('caller-summary.tsv', worklist),
        ('worklist.tsv', [r for r in worklist if r['unreviewed_candidates']]),
        ('count-questions.tsv', [r for r in worklist if r['count_path_questions']]),
    ]:
        with (out / filename).open('w') as stream:
            fields = list(worklist[0]) if worklist else ['caller']
            writer = csv.DictWriter(stream, fieldnames=fields, delimiter='\t')
            writer.writeheader()
            writer.writerows(rows_to_write)
    print(json.dumps(summary, indent=2))
    if oracle['contradictions']:
        raise SystemExit('Automatic results contradict reviewed evidence; see summary.json')


if __name__ == '__main__':
    main()
