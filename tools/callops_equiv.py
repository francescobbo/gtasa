#!/usr/bin/env python3
"""Bounded symbolic equivalence for straight-line x86 leaf operations.

This deliberately is not a general binary-equivalence engine. Unsupported
instructions, unresolved calls, branches, and nonstandard stack returns produce
UNKNOWN. Normal ABI stack scratch is private; observable state consists of the
selected return width, preserved registers, non-scratch memory, memory reads and
callee stack cleanup. Concrete effects/offsets/constants are never erased.

Public API:
  summarize(instructions, return_width=32, callee_bodies=None) -> LeafSummary
  equivalent(left, right, return_width=32, callee_bodies=None) -> dict

Instructions may be decoder records (mnemonic, op_str, target, address, size),
dicts with those keys, or Intel text strings. callee_bodies maps resolved target
addresses/names to instruction sequences; both CALL and tail JMP composition are
bounded, evaluated in the real current register/stack state, and recorded.
"""
from dataclasses import dataclass, field
import hashlib
import json
import re
from typing import Any

import z3

REG32 = ('eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi')
PRESERVED = ('ebx', 'ebp', 'esi', 'edi')
ALIASES = {}
for base, low16, low8, high8 in [('eax', 'ax', 'al', 'ah'), ('ebx', 'bx', 'bl', 'bh'),
                                ('ecx', 'cx', 'cl', 'ch'), ('edx', 'dx', 'dl', 'dh')]:
    ALIASES[base] = (base, 0, 32)
    ALIASES[low16] = (base, 0, 16)
    ALIASES[low8] = (base, 0, 8)
    ALIASES[high8] = (base, 8, 8)
for base in ('esp', 'ebp', 'esi', 'edi'):
    ALIASES[base] = (base, 0, 32)
    ALIASES[base[1:]] = (base, 0, 16)
WIDTHS = {'byte': 8, 'word': 16, 'dword': 32, 'qword': 64}
ASSUMPTIONS = [
    '32-bit x86 normal C/C++ ABI; no asynchronous or volatile observers',
    'callee stack scratch below its entry ESP is private, not an alias of live input objects',
    'return width is supplied by the caller; other caller-saved registers and flags are unspecified',
    'memory-read addresses and widths must agree; memory validity/fault timing is not proved',
]


class Unsupported(Exception):
    pass


def _get(ins, name, default=None):
    return ins.get(name, default) if isinstance(ins, dict) else getattr(ins, name, default)


def _parts(ins):
    if isinstance(ins, str):
        parts = ins.strip().lower().split(None, 1)
        return parts[0], parts[1] if len(parts) > 1 else ''
    return _get(ins, 'mnemonic', '').lower(), _get(ins, 'op_str', '').lower()


def _signed32(value):
    return value - (1 << 32) if value & (1 << 31) else value


def _bv(value, width=32):
    return z3.BitVecVal(value % (1 << width), width)


def _resize(expr, width, signed=False):
    if expr.size() == width:
        return expr
    if expr.size() > width:
        return z3.Extract(width - 1, 0, expr)
    return (z3.SignExt if signed else z3.ZeroExt)(width - expr.size(), expr)


def _norm(expr):
    return z3.simplify(expr)


@dataclass
class LeafSummary:
    supported: bool
    return_width: int
    reason: str = ''
    cleanup: int | None = None
    outputs: dict = field(default_factory=dict)
    memory: Any = None
    reads: list = field(default_factory=list)
    writes: list = field(default_factory=list)
    composed_calls: list = field(default_factory=list)
    instruction_count: int = 0

    @property
    def fingerprint(self):
        if not self.supported:
            return None
        encoded = {'return_width': self.return_width, 'cleanup': self.cleanup,
                   'outputs': {k: _norm(v).sexpr() for k, v in sorted(self.outputs.items())},
                   'memory': _norm(self.memory).sexpr(),
                   'reads': [(width, _norm(address).sexpr()) for address, width in self.reads]}
        return hashlib.sha256(json.dumps(encoded, sort_keys=True).encode()).hexdigest()

    def to_dict(self):
        return {'supported': self.supported, 'reason': self.reason,
                'return_width': self.return_width, 'cleanup': self.cleanup,
                'fingerprint': self.fingerprint,
                'outputs': {k: _norm(v).sexpr() for k, v in self.outputs.items()},
                'memory_reads': [{'address': _norm(a).sexpr(), 'width': w} for a, w in self.reads],
                'memory_writes': [{'address': _norm(a).sexpr(), 'width': w,
                                   'value': _norm(v).sexpr()} for a, w, v in self.writes],
                'composed_calls': self.composed_calls,
                'instruction_count': self.instruction_count, 'assumptions': ASSUMPTIONS}


class Machine:
    def __init__(self, return_width, callee_bodies, max_instructions, max_depth):
        self.return_width = return_width
        self.regs = {r: z3.BitVec('in_' + r, 32) for r in REG32}
        self.initial = dict(self.regs)
        self.memory = z3.Array('in_memory', z3.BitVecSort(32), z3.BitVecSort(8))
        self.stack = {}
        self.reads, self.writes = [], []
        self.flags = {}
        # A lazily populated mapping may initially be empty yet resolve targets
        # through __contains__/__getitem__. Preserve its lookup behavior.
        self.callee_bodies = callee_bodies if callee_bodies is not None else {}
        self.composed = []
        self.count = 0
        self.max_instructions, self.max_depth = max_instructions, max_depth

    def reg(self, name):
        if name not in ALIASES:
            raise Unsupported('unknown register ' + name)
        base, offset, width = ALIASES[name]
        return z3.Extract(offset + width - 1, offset, self.regs[base]) if width != 32 else self.regs[base]

    def putreg(self, name, value):
        if name not in ALIASES:
            raise Unsupported('unknown destination register ' + name)
        base, offset, width = ALIASES[name]
        value = _resize(value, width)
        if width == 32:
            self.regs[base] = _norm(value)
        elif offset == 0:
            self.regs[base] = _norm(z3.Concat(z3.Extract(31, width, self.regs[base]), value))
        else:
            self.regs[base] = _norm(z3.Concat(z3.Extract(31, offset + width, self.regs[base]),
                                             value, z3.Extract(offset - 1, 0, self.regs[base])))

    def stackoffset(self, address):
        delta = _norm(address - self.initial['esp'])
        return _signed32(delta.as_long()) if z3.is_bv_value(delta) else None

    def address(self, operand):
        if ':' in operand:
            raise Unsupported('segmented memory operand')
        m = re.search(r'\[([^]]+)\]', operand)
        if not m:
            raise Unsupported('unrecognized address ' + operand)
        text = m.group(1).replace(' ', '')
        if re.search(r'[^a-z0-9x+*\-]', text):
            raise Unsupported('complex address ' + operand)
        value = _bv(0)
        for term in re.findall(r'[+\-]?[^+\-]+', text):
            sign = -1 if term.startswith('-') else 1
            term = term.lstrip('+-')
            factors = term.split('*')
            if len(factors) > 2:
                raise Unsupported('complex address term ' + term)
            product = _bv(1)
            for factor in factors:
                if factor in ALIASES:
                    if ALIASES[factor][2] != 32:
                        raise Unsupported('non-32-bit address register')
                    product = product * self.reg(factor)
                else:
                    try:
                        product = product * _bv(int(factor, 0))
                    except ValueError:
                        raise Unsupported('unknown address term ' + factor)
            value = value + sign * product
        return _norm(value)

    def width(self, operand, default=None):
        operand = operand.strip()
        if operand in ALIASES:
            return ALIASES[operand][2]
        m = re.search(r'\b(byte|word|dword|qword)\s+ptr\b', operand)
        if m:
            return WIDTHS[m.group(1)]
        if default is not None:
            return default
        raise Unsupported('unknown operand width ' + operand)

    def load(self, address, width):
        if width not in (8, 16, 32, 64):
            raise Unsupported('unsupported memory width')
        offset = self.stackoffset(address)
        if offset is not None and offset < 0:
            values = [self.stack.get(offset + i) for i in range(width // 8)]
            if any(v is None for v in values):
                raise Unsupported('read of uninitialized private stack')
        else:
            values = [z3.Select(self.memory, address + i) for i in range(width // 8)]
            # Argument stack reads are implementation details, not object reads.
            if offset is None or offset < 0:
                self.reads.append((address, width))
        return _norm(values[0] if width == 8 else z3.Concat(*reversed(values)))

    def store(self, address, value, width):
        value = _resize(value, width)
        offset = self.stackoffset(address)
        if offset == 0:
            raise Unsupported('write of root return address')
        for i in range(width // 8):
            byte = z3.Extract(i * 8 + 7, i * 8, value)
            if offset is not None and offset < 0:
                self.stack[offset + i] = byte
            else:
                self.memory = z3.Store(self.memory, address + i, byte)
        if offset is None or offset >= 0:
            self.writes.append((address, width, value))

    def read(self, operand, width=None):
        operand = operand.strip()
        if operand in ALIASES:
            return _resize(self.reg(operand), width) if width else self.reg(operand)
        if '[' in operand:
            return self.load(self.address(operand), self.width(operand, width))
        try:
            return _bv(int(operand, 0), width or 32)
        except ValueError:
            raise Unsupported('unknown operand ' + operand)

    def write(self, operand, value, width=None):
        if operand in ALIASES:
            self.putreg(operand, value)
        elif '[' in operand:
            self.store(self.address(operand), value, self.width(operand, width))
        else:
            raise Unsupported('invalid destination ' + operand)

    def logic_flags(self, result):
        width = result.size()
        low = _resize(result, 8)
        parity = z3.BoolVal(False)
        for i in range(8):
            parity = z3.Xor(parity, z3.Extract(i, i, low) == 1)
        self.flags = {'z': result == 0, 's': z3.Extract(width - 1, width - 1, result) == 1,
                      'c': z3.BoolVal(False), 'o': z3.BoolVal(False),
                      'p': z3.Not(parity)}

    def arithmetic_flags(self, left, right, result, subtract=False, keep_carry=False):
        old_carry = self.flags.get('c')
        self.logic_flags(result)
        width = left.size()
        ls, rs, out = [z3.Extract(width - 1, width - 1, x) for x in (left, right, result)]
        self.flags['c'] = z3.ULT(left, right) if subtract else z3.ULT(result, left)
        self.flags['o'] = z3.And(ls != rs, out != ls) if subtract else z3.And(ls == rs, out != ls)
        if keep_carry:
            if old_carry is None:
                self.flags.pop('c', None)
            else:
                self.flags['c'] = old_carry

    def condition(self, suffix):
        aliases = {'e': 'z', 'ne': 'nz', 'b': 'c', 'nae': 'c', 'ae': 'nc', 'nb': 'nc',
                   'na': 'be', 'nbe': 'a', 'nge': 'l', 'nl': 'ge', 'ng': 'le', 'nle': 'g',
                   'pe': 'p', 'po': 'np'}
        suffix = aliases.get(suffix, suffix)
        def f(name):
            if name not in self.flags:
                raise Unsupported('condition uses unsupported/undefined flags')
            return self.flags[name]
        if suffix in ('z', 's', 'c', 'o', 'p'):
            return f(suffix)
        if suffix in ('nz', 'ns', 'nc', 'no', 'np'):
            return z3.Not(f(suffix[1:]))
        if suffix == 'be': return z3.Or(f('c'), f('z'))
        if suffix == 'a': return z3.Not(z3.Or(f('c'), f('z')))
        if suffix == 'l': return f('s') != f('o')
        if suffix == 'ge': return f('s') == f('o')
        if suffix == 'le': return z3.Or(f('z'), f('s') != f('o'))
        if suffix == 'g': return z3.And(z3.Not(f('z')), f('s') == f('o'))
        raise Unsupported('unknown condition ' + suffix)

    def resolve(self, ins, operands):
        target = _get(ins, 'target')
        symbol = _get(ins, 'symbol')
        for key in (symbol, target, operands):
            if key is not None and key in self.callee_bodies:
                return key, self.callee_bodies[key]
        raise Unsupported('unresolved call/tail target ' + str(symbol or target or operands))

    def run(self, instructions, depth=0, expected_entry=None, expected_return=None):
        if depth > self.max_depth:
            raise Unsupported('callee composition depth limit')
        entry = self.regs['esp'] if expected_entry is None else expected_entry
        for ins in instructions:
            self.count += 1
            if self.count > self.max_instructions:
                raise Unsupported('instruction budget')
            op, operands = _parts(ins)
            args = [x.strip() for x in operands.split(',')] if operands else []
            if op in ('nop', 'endbr32'):
                continue
            if op in ('ret', 'retl', 'retn'):
                cleanup = int(operands, 0) if operands else 0
                if not z3.is_true(_norm(self.regs['esp'] == entry)):
                    raise Unsupported('nonstandard/unbalanced return stack')
                if expected_return is not None:
                    actual = self.load(self.regs['esp'], 32)
                    if not z3.is_true(_norm(actual == expected_return)):
                        raise Unsupported('modified composed return address')
                self.regs['esp'] = _norm(self.regs['esp'] + 4 + cleanup)
                return cleanup
            if op in ('call', 'jmp'):
                key, body = self.resolve(ins, operands)
                self.composed.append({'kind': op, 'target': str(key), 'depth': depth})
                if op == 'jmp':
                    return self.run(body, depth + 1, entry, expected_return)
                address = _get(ins, 'address', 0)
                size = _get(ins, 'size', 1)
                return_address = _bv((address or 0) + (size or 1))
                self.regs['esp'] = _norm(self.regs['esp'] - 4)
                self.store(self.regs['esp'], return_address, 32)
                self.run(body, depth + 1, self.regs['esp'], return_address)
                continue
            if op.startswith('j') or op.startswith('loop'):
                raise Unsupported('branching leaf body')
            if op == 'push':
                value = self.read(args[0], 32)
                self.regs['esp'] = _norm(self.regs['esp'] - 4)
                self.store(self.regs['esp'], value, 32)
            elif op == 'pop':
                value = self.load(self.regs['esp'], 32)
                self.regs['esp'] = _norm(self.regs['esp'] + 4)
                self.write(args[0], value, 32)
            elif op == 'leave':
                self.regs['esp'] = self.regs['ebp']
                value = self.load(self.regs['esp'], 32)
                self.regs['esp'] = _norm(self.regs['esp'] + 4)
                self.putreg('ebp', value)
            elif op == 'mov':
                width = self.width(args[0], self.width(args[1], 32))
                self.write(args[0], self.read(args[1], width), width)
            elif op in ('movzx', 'movsx'):
                value = self.read(args[1], self.width(args[1]))
                self.write(args[0], _resize(value, self.width(args[0]), op == 'movsx'))
            elif op == 'lea':
                self.write(args[0], self.address(args[1]))
            elif op in ('xor', 'and', 'or', 'add', 'sub', 'cmp', 'test'):
                width = self.width(args[0], self.width(args[1], 32))
                left, right = self.read(args[0], width), self.read(args[1], width)
                if op in ('xor', 'and', 'or', 'test'):
                    result = {'xor': lambda: left ^ right, 'and': lambda: left & right,
                              'or': lambda: left | right, 'test': lambda: left & right}[op]()
                    self.logic_flags(result)
                else:
                    result = left - right if op in ('sub', 'cmp') else left + right
                    self.arithmetic_flags(left, right, result, op in ('sub', 'cmp'))
                if op not in ('cmp', 'test'):
                    self.write(args[0], result, width)
            elif op in ('inc', 'dec', 'neg', 'not'):
                width = self.width(args[0])
                left = self.read(args[0], width)
                if op == 'not':
                    result = ~left
                else:
                    right = _bv(1, width) if op != 'neg' else left
                    base = left if op != 'neg' else _bv(0, width)
                    result = base + right if op == 'inc' else base - right
                    self.arithmetic_flags(base, right, result, op != 'inc', op in ('inc', 'dec'))
                self.write(args[0], result, width)
            elif op in ('shl', 'sal', 'shr', 'sar'):
                width = self.width(args[0])
                left = self.read(args[0], width)
                count = _resize(self.read(args[1]), width) & _bv(31, width)
                result = left << count if op in ('shl', 'sal') else (z3.LShR(left, count) if op == 'shr' else left >> count)
                self.write(args[0], result, width)
                # Shift flag semantics depend on count; do not infer conditions.
                self.flags = {}
            elif op.startswith('set'):
                if self.width(args[0]) != 8:
                    raise Unsupported('non-byte setcc')
                self.write(args[0], z3.If(self.condition(op[3:]), _bv(1, 8), _bv(0, 8)), 8)
            elif op == 'cdq':
                self.regs['edx'] = self.regs['eax'] >> 31
            else:
                raise Unsupported('unsupported instruction ' + op)
        raise Unsupported('body has no normal return')


def summarize(instructions, *, return_width=32, callee_bodies=None,
              max_instructions=256, max_depth=8, resolve_tail=None):
    """Produce explicit bounded effects or an unsupported summary.

    return_width: 0(void), 8(AL), 16(AX), 32(EAX), or 64(EDX:EAX).
    resolve_tail is an optional callable fallback for JMP targets only.
    """
    if return_width not in (0, 8, 16, 32, 64):
        return LeafSummary(False, return_width, 'unsupported return width')
    machine = Machine(return_width, callee_bodies, max_instructions, max_depth)
    if resolve_tail:
        original_resolve = machine.resolve
        def resolve(ins, operands):
            try:
                return original_resolve(ins, operands)
            except Unsupported:
                if _parts(ins)[0] == 'jmp':
                    target = _get(ins, 'target')
                    body = resolve_tail(target)
                    if body is not None:
                        return target, body
                raise
        machine.resolve = resolve
    try:
        cleanup = machine.run(instructions)
        outputs = {r: _norm(machine.regs[r]) for r in PRESERVED}
        if return_width:
            outputs['return'] = (_norm(z3.Concat(machine.regs['edx'], machine.regs['eax']))
                                 if return_width == 64 else _norm(_resize(machine.regs['eax'], return_width)))
        return LeafSummary(True, return_width, cleanup=cleanup, outputs=outputs,
                           memory=_norm(machine.memory), reads=machine.reads, writes=machine.writes,
                           composed_calls=machine.composed, instruction_count=machine.count)
    except (Unsupported, ValueError, IndexError, z3.Z3Exception) as exc:
        return LeafSummary(False, return_width, str(exc), composed_calls=machine.composed,
                           instruction_count=machine.count)


def equivalent(left, right, *, return_width=32, callee_bodies=None,
               timeout_ms=1000, max_instructions=256, resolve_tail=None):
    """Return EQUIVALENT / DIFFERENT / UNKNOWN, with serialized proof evidence.

    Equivalence covers this model's call effects, not arbitrary C++ behavior or
    path counts. DIFFERENT never establishes a missing call by itself.
    """
    a = left if isinstance(left, LeafSummary) else summarize(left, return_width=return_width,
            callee_bodies=callee_bodies, max_instructions=max_instructions, resolve_tail=resolve_tail)
    b = right if isinstance(right, LeafSummary) else summarize(right, return_width=return_width,
            callee_bodies=callee_bodies, max_instructions=max_instructions, resolve_tail=resolve_tail)
    result = {'verdict': 'UNKNOWN', 'left': a.to_dict(), 'right': b.to_dict(), 'assumptions': ASSUMPTIONS}
    if not a.supported or not b.supported:
        result['reason'] = 'unsupported body: ' + '; '.join(x.reason for x in (a, b) if not x.supported)
        return result
    if a.return_width != b.return_width or a.cleanup != b.cleanup:
        result.update(verdict='DIFFERENT', reason='return width or stack cleanup differs')
        return result
    if len(a.reads) != len(b.reads) or any(x[1] != y[1] for x, y in zip(a.reads, b.reads)):
        result.update(verdict='DIFFERENT', reason='observable memory-read footprint differs')
        return result
    if a.fingerprint == b.fingerprint:
        result.update(verdict='EQUIVALENT', reason='identical symbolic effects', proof='symbolic-normal-form')
        return result
    differences = [a.memory != b.memory]
    differences += [a.outputs[k] != b.outputs[k] for k in a.outputs]
    differences += [x[0] != y[0] for x, y in zip(a.reads, b.reads)]
    solver = z3.Solver()
    solver.set(timeout=timeout_ms)
    solver.add(z3.Or(*differences))
    check = solver.check()
    if check == z3.unsat:
        result.update(verdict='EQUIVALENT', reason='effect difference unsatisfiable', proof='z3-unsat')
    elif check == z3.sat:
        result.update(verdict='DIFFERENT', reason='symbolic effects differ for an input', proof='z3-counterexample')
    else:
        result['reason'] = 'solver returned unknown: ' + solver.reason_unknown()
    return result


def is_noop(summary):
    """Prove a void summary has no object reads/writes or preserved-state effects.

    Stack cleanup is intentionally retained in the summary, so callers must
    still simulate this operation's argument removal when composing it.
    """
    if not summary.supported or summary.return_width != 0 or summary.reads:
        return False
    initial_memory = z3.Array('in_memory', z3.BitVecSort(32), z3.BitVecSort(8))
    if not z3.is_true(_norm(summary.memory == initial_memory)):
        return False
    return all(z3.is_true(_norm(summary.outputs[r] == z3.BitVec('in_' + r, 32)))
               for r in PRESERVED)
