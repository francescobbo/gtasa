#!/usr/bin/env python3
"""Conservative symbolic proof for an anchored straight-line inline slice.

The caller supplies decoded instruction streams with an ``anchor`` key on
matched instructions.  A candidate source call is compared with the original
slice between the same two anchors.  This is deliberately local: anchors must
be unique and ordered, intervals must be bounded and contain no CFG edge, and
all calls must resolve to exact bodies.  It proves the selected transfer, not
whole-function path/count equivalence.
"""
from __future__ import annotations

import z3

import callops_equiv as E


FLAGS = ('c', 'z', 's', 'o', 'p')
REGS = E.REG32


def _get(ins, key, default=None):
    return ins.get(key, default) if isinstance(ins, dict) else getattr(ins, key, default)


def _flow(ins):
    flow = _get(ins, 'flow')
    if flow:
        return flow
    op, _ = E._parts(ins)
    if op in ('jmp', 'ret', 'retl', 'retn') or op.startswith('j') or op.startswith('loop'):
        return 'branch'
    return 'normal'


def _anchor_indices(instructions, key):
    return [i for i, ins in enumerate(instructions) if _get(ins, 'anchor') == key]


def _interval(instructions, left, right, side, max_instructions):
    li, ri = _anchor_indices(instructions, left), _anchor_indices(instructions, right)
    if len(li) != 1 or len(ri) != 1:
        raise ValueError(f'{side} anchors must each occur exactly once')
    if li[0] >= ri[0]:
        raise ValueError(f'{side} anchors are not ordered')
    segment = instructions[li[0] + 1:ri[0]]
    if not segment:
        raise ValueError(f'{side} anchored interval is empty')
    if len(segment) > max_instructions:
        raise ValueError(f'{side} interval exceeds instruction budget')
    blocks = {_get(ins, 'block') for ins in instructions[li[0]:ri[0] + 1]
              if _get(ins, 'block') is not None}
    if len(blocks) > 1:
        raise ValueError(f'{side} anchors cross basic blocks')
    if any(_flow(ins) not in ('normal', 'call') for ins in segment):
        raise ValueError(f'{side} interval contains a control-flow edge')
    return segment


def _target(ins):
    target = _get(ins, 'target')
    if target is not None:
        return target
    symbol = _get(ins, 'symbol')
    return symbol


def _call_targets(segment):
    result = []
    for ins in segment:
        op, _ = E._parts(ins)
        if op == 'call':
            target = _target(ins)
            if target is None:
                raise ValueError('interval contains an unresolved call')
            result.append(target)
    return result


def _run_slice(segment, callee_bodies, max_instructions, max_depth):
    """Run an interval and expose its state with a balanced synthetic return."""
    machine = E.Machine(0, callee_bodies, max_instructions, max_depth)
    # Treat incoming flags as symbolic live-ins. Integer instructions update
    # the exact flags supported by callops_equiv; unsupported flag behavior is
    # rejected below if any flag becomes undefined.
    machine.flags = {name: z3.Bool('in_flag_' + name) for name in FLAGS}
    sequence = list(segment) + ['ret']
    try:
        machine.run(sequence)
    except (E.Unsupported, ValueError, IndexError, z3.Z3Exception) as exc:
        raise ValueError(str(exc)) from exc
    if not z3.is_true(E._norm(machine.regs['esp'] == machine.initial['esp'] + 4)):
        raise ValueError('interval has unbalanced stack effect')
    if set(machine.flags) != set(FLAGS):
        raise ValueError('interval leaves unsupported or undefined flags')
    return {
        'regs': {r: E._norm(machine.regs[r]) for r in REGS},
        'flags': {f: E._norm(machine.flags[f]) for f in FLAGS},
        'memory': E._norm(machine.memory),
        'reads': [(E._norm(a), w) for a, w in machine.reads],
        'writes': [(E._norm(a), w) for a, w, _ in machine.writes],
        'write_values': [E._norm(v) for _, _, v in machine.writes],
        'calls': machine.composed,
        'count': machine.count,
    }


def _equate(a, b, timeout_ms, live_outs):
    # Keep footprints ordered: this avoids treating a different-width field
    # access or an extra observable event as equivalent just because final
    # memory happens to agree.
    if len(a['reads']) != len(b['reads']):
        return {'verdict': 'DIFFERENT', 'reason': 'read event count differs'}
    if [w for _, w in a['reads']] != [w for _, w in b['reads']]:
        return {'verdict': 'DIFFERENT', 'reason': 'read widths differ'}
    if len(a['writes']) != len(b['writes']):
        return {'verdict': 'DIFFERENT', 'reason': 'write event count differs'}
    if [w for _, w in a['writes']] != [w for _, w in b['writes']]:
        return {'verdict': 'DIFFERENT', 'reason': 'write widths differ'}
    differences = [a['regs'][r] != b['regs'][r] for r in live_outs]
    differences += [a['flags'][f] != b['flags'][f] for f in FLAGS]
    differences.append(a['memory'] != b['memory'])
    differences += [x[0] != y[0] for x, y in zip(a['reads'], b['reads'])]
    differences += [x[0] != y[0] for x, y in zip(a['writes'], b['writes'])]
    differences += [x != y for x, y in zip(a['write_values'], b['write_values'])]
    solver = z3.Solver()
    solver.set(timeout=timeout_ms)
    solver.add(z3.Or(*differences))
    verdict = solver.check()
    if verdict == z3.unsat:
        return {'verdict': 'EQUIVALENT', 'reason': 'anchored transfer effects are equal',
                'proof': 'z3-unsat'}
    if verdict == z3.sat:
        model = solver.model()
        return {'verdict': 'DIFFERENT', 'reason': 'anchored transfer effects differ',
                'proof': 'z3-counterexample', 'counterexample': str(model)}
    return {'verdict': 'UNKNOWN', 'reason': 'solver returned unknown: ' + solver.reason_unknown()}


def prove_anchored_inline(original_instructions, source_instructions, *, left_anchor,
                          right_anchor, expected_callee, callee_bodies, live_outs=REGS,
                          timeout_ms=1000, max_instructions=64, max_depth=8):
    """Compare original inline effects to the exact source call slice.

    ``anchor`` metadata must be supplied by the inventory builder for matched
    neighboring calls/relocation references.  Calls are keyed by target or
    symbol in ``callee_bodies``.  The source interval must invoke
    ``expected_callee`` exactly once; the original interval must not invoke it.
    Returns UNKNOWN for any incomplete/ambiguous/unsupported situation.
    """
    try:
        left = _interval(original_instructions, left_anchor, right_anchor,
                         'original', max_instructions)
        right = _interval(source_instructions, left_anchor, right_anchor,
                          'source', max_instructions)
        source_calls = _call_targets(right)
        original_calls = _call_targets(left)
        if source_calls.count(expected_callee) != 1:
            raise ValueError('source interval does not contain exactly one expected call')
        if expected_callee in original_calls:
            raise ValueError('original interval still calls expected target')
        for target in source_calls + original_calls:
            if target not in callee_bodies:
                raise ValueError(f'no exact callee body for {target!r}')
        live_outs = tuple(live_outs)
        if not live_outs or any(r not in REGS for r in live_outs):
            raise ValueError('live_outs must name one or more x86 32-bit registers')
        a = _run_slice(left, callee_bodies, max_instructions, max_depth)
        b = _run_slice(right, callee_bodies, max_instructions, max_depth)
        result = _equate(a, b, timeout_ms, live_outs)
        result.update(left_anchor=left_anchor, right_anchor=right_anchor,
                      expected_callee=expected_callee, live_outs=list(live_outs),
                      original_instruction_count=len(left), source_instruction_count=len(right),
                      original_calls=a['calls'], source_calls=b['calls'])
        return result
    except (ValueError, KeyError) as exc:
        return {'verdict': 'UNKNOWN', 'reason': str(exc), 'left_anchor': left_anchor,
                'right_anchor': right_anchor, 'expected_callee': expected_callee}

# Nullable pointer accessor recognition is a distinct, CFG-aware proof. It is
# intentionally structural and derives every field/addend from the callee body.
import re as _re


def _unwrap_cfg(cfg):
    if isinstance(cfg, tuple):
        for item in reversed(cfg):
            if hasattr(item, 'instructions') or (isinstance(item, dict) and 'instructions' in item):
                return item
    return cfg


def _cfg_parts(cfg):
    cfg = _unwrap_cfg(cfg)
    get = lambda k, d=None: cfg.get(k, d) if isinstance(cfg, dict) else getattr(cfg, k, d)
    raw = get('instructions', {})
    if isinstance(raw, dict):
        insns = dict(raw)
    else:
        insns = {_get(i, 'address'): i for i in raw}
    edges = get('edges', ())
    edges = {(int(a, 0) if isinstance(a, str) else a,
              int(b, 0) if isinstance(b, str) else b) for a, b in edges}
    return insns, edges, bool(get('complete', True))


def _op(ins):
    return E._parts(ins)


def _imm(text):
    try:
        return int(text.strip(), 0)
    except ValueError:
        return None


def _mem_expr(text):
    m = _re.fullmatch(r'\s*(?:dword\s+ptr\s*)?\[\s*([a-z][a-z0-9]*)\s*([+-]\s*(?:0x[0-9a-f]+|\d+))?\s*\]\s*', text)
    if not m:
        return None
    reg = m.group(1).lower()
    offset = _imm(m.group(2).replace(' ', '')) if m.group(2) else 0
    if offset is None:
        return None
    return reg, offset


def _lea_expr(text, env):
    m = _re.fullmatch(r'\s*\[\s*([a-z][a-z0-9]*)\s*([+-]\s*(?:0x[0-9a-f]+|\d+))?\s*\]\s*', text)
    if not m:
        return None
    reg = m.group(1).lower()
    offset = _imm(m.group(2).replace(' ', '')) if m.group(2) else 0
    if offset is None:
        return None
    return _plus(env.get(reg, ('in', reg)), offset)


def _plus(expr, amount):
    if amount == 0:
        return expr
    if expr[0] == 'plus':
        return ('plus', expr[1], expr[2] + amount)
    return ('plus', expr, amount)


def _is_reg(s):
    return s.strip().lower() in E.ALIASES and E.ALIASES[s.strip().lower()][2] == 32


def _execute_expr(ins, env):
    """Interpret only mov-load, lea, immediate add, and transparent nops."""
    op, operands = _op(ins)
    if op in ('nop', 'endbr32'):
        return None
    args = [x.strip().lower() for x in operands.split(',')] if operands else []
    if op == 'mov' and len(args) == 2 and _is_reg(args[0]):
        load = _mem_expr(args[1])
        if load:
            base, offset = load
            env[args[0]] = ('load32', env.get(base, ('in', base)), offset)
        elif _is_reg(args[1]):
            env[args[0]] = env.get(args[1], ('in', args[1]))
        else:
            imm = _imm(args[1])
            if imm is None:
                raise ValueError('unsupported mov in accessor path')
            env[args[0]] = ('const', imm & 0xffffffff)
        return None
    if op == 'lea' and len(args) == 2 and _is_reg(args[0]):
        expr = _lea_expr(args[1], env)
        if expr is None:
            raise ValueError('unsupported lea in accessor path')
        env[args[0]] = expr
        return None
    if op == 'add' and len(args) == 2 and _is_reg(args[0]):
        amount = _imm(args[1])
        if amount is None:
            raise ValueError('nonconstant add in accessor path')
        env[args[0]] = _plus(env.get(args[0], ('in', args[0])), amount)
        return None
    if op in ('test', 'cmp'):
        return None
    if op in ('ret', 'retl', 'retn'):
        cleanup = _imm(operands) if operands.strip() else 0
        if cleanup != 0:
            raise ValueError('nullable accessor has nonzero return stack cleanup')
        return ('return', env.get('eax', ('in', 'eax')))
    raise ValueError(f'unsupported instruction in accessor path: {op} {operands}')


def _block_graph(cfg):
    cfg = _unwrap_cfg(cfg)
    get = lambda k, d=None: cfg.get(k, d) if isinstance(cfg, dict) else getattr(cfg, k, d)
    insns, edges, complete = _cfg_parts(cfg)
    if not insns:
        raise ValueError('CFG has no reachable instructions')
    leaders = {min(insns)}
    ordered = sorted(insns)
    for src, dst in edges:
        source = insns.get(src)
        if source is not None and _flow(source) in ('conditional', 'jmp') and dst in insns:
            leaders.add(dst)
    for i, address in enumerate(ordered[:-1]):
        op, _ = _op(insns[address])
        if op in ('ret', 'retl', 'retn', 'jmp') or op.startswith('j'):
            leaders.add(ordered[i + 1])
    block_for, blocks = {}, {}
    current = None
    for address in ordered:
        if address in leaders or current is None:
            current = address
            blocks[current] = []
        blocks[current].append(address)
        block_for[address] = current
    succ = {start: set() for start in blocks}
    for src, dst in edges:
        if src in block_for and dst in block_for and block_for[src] != block_for[dst]:
            succ[block_for[src]].add(block_for[dst])
    # Account for the ordinary fallthrough edge if the CFG edge set omits it.
    for start, seq in blocks.items():
        last = insns[seq[-1]]
        op, _ = _op(last)
        flow = _flow(last)
        if flow in ('conditional', 'call') or (op.startswith('j') and op not in ('jmp',)):
            target = _get(last, 'target')
            fall = _get(last, 'address', seq[-1]) + _get(last, 'size', 1)
            if target in block_for:
                succ[start].add(block_for[target])
            if fall in block_for:
                succ[start].add(block_for[fall])
        elif flow == 'normal' and seq[-1] != ordered[-1]:
            nxt = next((x for x in ordered if x > seq[-1]), None)
            if nxt in block_for:
                succ[start].add(block_for[nxt])
    start_addr = get('start', min(insns))
    start_block = block_for.get(start_addr, min(blocks))
    reachable, queue = {start_block}, [start_block]
    while queue:
        node = queue.pop(0)
        for nxt in succ.get(node, ()):
            if nxt not in reachable:
                reachable.add(nxt)
                queue.append(nxt)
    blocks = {b: seq for b, seq in blocks.items() if b in reachable}
    block_for = {a: b for a, b in block_for.items() if b in reachable}
    succ = {b: {n for n in ns if n in reachable} for b, ns in succ.items() if b in reachable}
    return insns, edges, complete, blocks, block_for, succ


def _path_return(start, blocks, succ, insns, env, *, max_blocks=4):
    seen, node = set(), start
    for _ in range(max_blocks):
        if node in seen:
            raise ValueError('loop in nullable accessor path')
        seen.add(node)
        nexts = succ.get(node, set())
        for address in blocks[node]:
            value = _execute_expr(insns[address], env)
            if value and value[0] == 'return':
                return value[1], seen
        if len(nexts) != 1:
            raise ValueError('accessor path is not a unique straight-line path')
        node = next(iter(nexts))
    raise ValueError('accessor path exceeds block bound')


def _test_register(ins):
    op, operands = _op(ins)
    args = [x.strip().lower() for x in operands.split(',')]
    if op != 'test' or len(args) != 2 or args[0] != args[1] or not _is_reg(args[0]):
        return None
    return args[0]


def _branch_zero_taken(ins):
    op, _ = _op(ins)
    if op in ('je', 'jz'): return True
    if op in ('jne', 'jnz'): return False
    return None


def _derive_nullable_descriptor(callee_cfg):
    insns, _, complete, blocks, block_for, succ = _block_graph(callee_cfg)
    if not complete:
        raise ValueError('callee CFG is incomplete')
    # The function is a leaf accessor: any write to a nonvolatile GPR or ESP
    # makes its ABI effect nontrivial, even if a later assignment restores the
    # apparent exit value.
    write_ops = {'mov', 'movzx', 'movsx', 'lea', 'add', 'sub', 'xor', 'and', 'or',
                 'inc', 'dec', 'neg', 'not', 'shl', 'sal', 'shr', 'sar', 'pop',
                 'seta', 'setae', 'setb', 'setbe', 'sete', 'setg', 'setge', 'setl',
                 'setle', 'setne', 'setnz', 'setz'}
    for ins in insns.values():
        op, operands = _op(ins)
        if op not in write_ops:
            continue
        dest = operands.split(',', 1)[0].strip().lower()
        alias = E.ALIASES.get(dest)
        if alias and alias[0] in (*E.PRESERVED, 'esp'):
            raise ValueError('callee modifies a preserved register or stack pointer')
    found = []
    for start, seq in blocks.items():
        last = insns[seq[-1]]
        zero_taken = _branch_zero_taken(last)
        if zero_taken is None or len(succ[start]) != 2:
            continue
        jcc_idx = len(seq) - 1
        test_idx = next((i for i in range(jcc_idx - 1, -1, -1)
                         if _test_register(insns[seq[i]]) is not None), None)
        if test_idx is None:
            continue
        ptr = _test_register(insns[seq[test_idx]])
        load_idx = next((i for i in range(test_idx - 1, -1, -1)
                         if _op(insns[seq[i]])[0] == 'mov'
                         and len(_op(insns[seq[i]])[1].split(',')) == 2
                         and _op(insns[seq[i]])[1].split(',')[0].strip().lower() == ptr
                         and _mem_expr(_op(insns[seq[i]])[1].split(',', 1)[1])), None)
        if load_idx is None:
            continue
        load_args = [x.strip().lower() for x in _op(insns[seq[load_idx]])[1].split(',', 1)]
        mem_base, field = _mem_expr(load_args[1])
        # The callee must have exactly the selected pointer read and no call
        # anywhere on either reachable branch.
        all_reads = []
        for address, candidate in insns.items():
            op, operands = _op(candidate)
            if op == 'call':
                all_reads.append(('call', address))
            elif '[' in operands and op != 'lea':
                all_reads.append(('read', address))
        if all_reads != [('read', seq[load_idx])]:
            continue
        if any(_op(insns[seq[i]])[0] != 'nop' for i in range(load_idx)):
            continue
        if any(_op(insns[seq[i]])[0] not in ('nop', 'mov', 'lea')
               for i in range(test_idx + 1, len(seq) - 1)):
            continue
        env0 = {r: ('in', r) for r in E.REG32}
        try:
            for address in seq[load_idx:test_idx]:
                _execute_expr(insns[address], env0)
            ptr_expr = env0.get(ptr)
            if not ptr_expr or ptr_expr[0] != 'load32':
                continue
            branch_true, branch_false = _branch_successors(last, succ[start], blocks, block_for)
            if branch_true is None:
                continue
            env_t, env_f = dict(env0), dict(env0)
            val_t, path_t = _path_return(branch_true, blocks, succ, insns, env_t)
            val_f, path_f = _path_return(branch_false, blocks, succ, insns, env_f)
            if any(env.get(reg, ('in', reg)) != ('in', reg)
                   for env in (env_t, env_f) for reg in (*E.PRESERVED, 'esp')):
                continue
            if set(blocks) != ({start} | path_t | path_f):
                continue
            zero_val, nonzero_val = (val_t, val_f) if zero_taken else (val_f, val_t)
            base_expr = ('in', mem_base)
            if ptr_expr[1] != base_expr:
                continue
            if not (nonzero_val[0] == 'plus' and nonzero_val[1] == ptr_expr):
                continue
            if not (zero_val[0] == 'plus' and zero_val[1] == base_expr):
                continue
            found.append({'field_offset': field, 'nonnull_addend': nonzero_val[2],
                          'null_addend': zero_val[2], 'base_register': mem_base,
                          'pointer_register': ptr, 'return_register': 'eax',
                          'branch': _op(last)[0], 'condition_register': ptr,
                          'blocks': sorted({start} | path_t | path_f)})
        except (ValueError, KeyError, IndexError):
            continue
    if len(found) != 1:
        raise ValueError('callee does not have one unique nullable-pointer accessor diamond')
    return found[0]


def _branch_successors(branch_ins, successors, blocks, block_for):
    target = _get(branch_ins, 'target')
    target_block = block_for.get(target)
    address = _get(branch_ins, 'address')
    fall_block = block_for.get(address + _get(branch_ins, 'size', 1))
    candidates = set(successors)
    if target_block not in candidates or fall_block not in candidates:
        return None, None
    return target_block, fall_block


def derive_nullable_pointer_descriptor(callee_cfg):
    """Return the supported null-pointer accessor semantics learned from CFG."""
    return _derive_nullable_descriptor(callee_cfg)


def _find_inline_diamonds(caller_cfg, descriptor, *, max_region_blocks=4):
    insns, _, complete, blocks, block_for, succ = _block_graph(caller_cfg)
    if not complete:
        raise ValueError('original caller CFG is incomplete')
    found = []
    for start, seq in blocks.items():
        last = insns[seq[-1]]
        zero_taken = _branch_zero_taken(last)
        if zero_taken is None or len(succ[start]) != 2:
            continue
        test_idx = next((i for i in range(len(seq) - 2, -1, -1)
                         if _test_register(insns[seq[i]]) is not None), None)
        if test_idx is None:
            continue
        ptr = _test_register(insns[seq[test_idx]])
        load_address = None
        load_sequence = seq[:test_idx]
        load_block = start
        load_idx = next((i for i in range(len(load_sequence) - 1, -1, -1)
                         if _op(insns[load_sequence[i]])[0] == 'mov'
                         and len(_op(insns[load_sequence[i]])[1].split(',')) == 2
                         and _op(insns[load_sequence[i]])[1].split(',')[0].strip().lower() == ptr
                         and _mem_expr(_op(insns[load_sequence[i]])[1].split(',', 1)[1])), None)
        if load_idx is None:
            # Optimizers can place the null test in the successor block after
            # an unrelated condition. Accept one unique predecessor carrying
            # the pointer load; reject a join with multiple reaching paths.
            preds = [b for b, nexts in succ.items() if start in nexts]
            if len(preds) != 1:
                continue
            load_block = preds[0]
            load_sequence = blocks[load_block]
            load_idx = next((i for i in range(len(load_sequence) - 1, -1, -1)
                             if _op(insns[load_sequence[i]])[0] == 'mov'
                             and len(_op(insns[load_sequence[i]])[1].split(',')) == 2
                             and _op(insns[load_sequence[i]])[1].split(',')[0].strip().lower() == ptr
                             and _mem_expr(_op(insns[load_sequence[i]])[1].split(',', 1)[1])), None)
            if load_idx is None:
                continue
            # The predecessor must flow to this branch block along its
            # fallthrough edge, so its pointer definition reaches this path.
            pred_last = insns[load_sequence[-1]]
            if _branch_zero_taken(pred_last) is None:
                continue
            fall = _get(pred_last, 'address') + _get(pred_last, 'size', 1)
            if block_for.get(fall) != start:
                continue
        load_address = load_sequence[load_idx]
        load_operands = _op(insns[load_address])[1].split(',', 1)
        base, field = _mem_expr(load_operands[1])
        if field != descriptor['field_offset']:
            continue
        if any(_op(insns[seq[i]])[0] not in ('nop', 'mov', 'lea')
               for i in range(test_idx + 1, len(seq) - 1)):
            continue

        # Track only the candidate object and pointer values through the local
        # slice. Unrelated instructions may surround an inline operation inside
        # a large block; they do not prove equivalence, but they must not rewrite
        # the values on which this diamond depends.
        base_expr = ('in', base)
        pointer_expr = ('load32', base_expr, field)
        env = {r: ('in', r) for r in E.REG32}
        env[ptr] = pointer_expr
        bad = False
        prefix_addresses = (load_sequence[load_idx + 1:test_idx] if load_block == start
                           else load_sequence[load_idx + 1:] + seq[:test_idx])
        for address in prefix_addresses:
            ins = insns[address]
            op, operands = _op(ins)
            if op == 'call':
                if ptr not in E.PRESERVED or base not in E.PRESERVED:
                    bad = True
                    break
                # The ABI preserves the object and nullable pointer across this
                # intervening call. Caller-saved values become unknown.
                for volatile in ('eax', 'ecx', 'edx'):
                    env[volatile] = ('unknown', address)
                continue
            args = [x.strip().lower() for x in operands.split(',')] if operands else []
            dest = args[0] if args and _is_reg(args[0]) and op not in ('push', 'call', 'test', 'cmp', 'jmp') and not op.startswith('j') else None
            if dest in (base, ptr):
                bad = True
                break
            if op == 'mov' and len(args) == 2 and dest:
                if _is_reg(args[1]):
                    env[dest] = env.get(args[1], ('in', args[1]))
                else:
                    env[dest] = ('unknown', address)
            elif op == 'lea' and len(args) == 2 and dest:
                expr = _lea_expr(args[1], env)
                env[dest] = expr if expr is not None else ('unknown', address)
            elif op == 'add' and len(args) == 2 and dest:
                amount = _imm(args[1])
                env[dest] = _plus(env.get(dest, ('in', dest)), amount) if amount is not None else ('unknown', address)
            elif dest:
                env[dest] = ('unknown', address)
        if bad:
            continue
        true_succ, false_succ = _branch_successors(last, succ[start], blocks, block_for)
        if true_succ is None:
            continue
        zero_start = true_succ if zero_taken else false_succ
        nonzero_start = false_succ if zero_taken else true_succ
        merge = _nearest_common_block(zero_start, nonzero_start, succ, max_region_blocks)
        if merge is None:
            continue
        zero_blocks = _blocks_before_merge(zero_start, merge, succ, max_region_blocks)
        nonzero_blocks = _blocks_before_merge(nonzero_start, merge, succ, max_region_blocks)
        if zero_blocks is None or nonzero_blocks is None:
            continue
        region = {start, load_block} | zero_blocks | nonzero_blocks
        if len(region) > max_region_blocks + 1:
            continue

        # Null branch must assign base + null_addend. It defines the output
        # register; all other operations on that arm are restricted to nops/jmp.
        fallbacks = []
        bad = False
        for b in sorted(zero_blocks):
            for address in blocks[b]:
                op, operands = _op(insns[address])
                if op in ('nop', 'jmp'):
                    continue
                if op != 'lea':
                    bad = True
                    break
                args = [x.strip().lower() for x in operands.split(',')]
                if len(args) != 2 or not _is_reg(args[0]):
                    bad = True
                    break
                expr = _lea_expr(args[1], env)
                if expr == _plus(base_expr, descriptor['null_addend']):
                    fallbacks.append((args[0], address))
                else:
                    bad = True
                    break
        if bad or len(fallbacks) != 1:
            continue
        outreg, fallback_address = fallbacks[0]

        # Non-null result may be built before the test (LEA into a separate
        # output register) or on the non-null arm (ADD in place / LEA). Both
        # shapes arise from ordinary compiler lowering of the same expression.
        high_expr = _plus(pointer_expr, descriptor['nonnull_addend'])
        high_precomputed = env.get(outreg) == high_expr
        high_ops = []
        for b in sorted(nonzero_blocks):
            for address in blocks[b]:
                op, operands = _op(insns[address])
                if op in ('nop', 'jmp'):
                    continue
                args = [x.strip().lower() for x in operands.split(',')]
                if op == 'add' and len(args) == 2 and args[0] == outreg:
                    amount = _imm(args[1])
                    if amount is not None and _plus(env.get(outreg, ('in', outreg)), amount) == high_expr:
                        high_ops.append(address)
                        env[outreg] = high_expr
                        continue
                if op == 'lea' and len(args) == 2 and args[0] == outreg:
                    expr = _lea_expr(args[1], env)
                    if expr == high_expr:
                        high_ops.append(address)
                        env[outreg] = high_expr
                        continue
                bad = True
                break
        if bad or (not high_precomputed and len(high_ops) != 1):
            continue
        if high_precomputed and high_ops:
            continue
        if env.get(outreg) != high_expr:
            continue

        # A call inside either branch arm could add behavior to only one path.
        # Calls between the pointer load and test are allowed only when both
        # operands live in ABI-preserved registers (handled above).
        interval_calls = []
        for address in seq[load_idx:]:
            if _op(insns[address])[0] == 'call':
                interval_calls.append(address)
        arm_calls = [a for b in (zero_blocks | nonzero_blocks) for a in blocks[b]
                     if _op(insns[a])[0] == 'call']
        if arm_calls:
            continue
        found.append({'branch_address': _get(last, 'address'), 'branch': _op(last)[0],
                      'pointer_register': ptr, 'base_register': base,
                      'field_offset': field, 'result_register': outreg,
                      'nonnull_addend': descriptor['nonnull_addend'],
                      'null_addend': descriptor['null_addend'],
                      'fallback_address': fallback_address, 'pointer_load_address': load_address,
                      'nonnull_arithmetic_addresses': high_ops,
                      'blocks': sorted(region), 'merge_block': merge})
    return found

def _reachable(start, succ, limit):
    seen = {start}
    queue = [(start, 0)]
    while queue:
        node, depth = queue.pop(0)
        if depth >= limit:
            continue
        for nxt in succ.get(node, ()):
            if nxt not in seen:
                seen.add(nxt)
                queue.append((nxt, depth + 1))
    return seen


def _nearest_common_block(a, b, succ, limit):
    aa, bb = _reachable(a, succ, limit), _reachable(b, succ, limit)
    common = aa & bb
    if not common:
        return None
    distances = {}
    for root in (a, b):
        dist, queue = {root: 0}, [root]
        while queue:
            node = queue.pop(0)
            for nxt in succ.get(node, ()):
                if nxt not in dist and dist[node] < limit:
                    dist[nxt] = dist[node] + 1
                    queue.append(nxt)
        distances[root] = dist
    return min(common, key=lambda n: (distances[a].get(n, 999) + distances[b].get(n, 999), n))


def _blocks_before_merge(start, merge, succ, limit):
    result, node = set(), start
    while node != merge and len(result) < limit:
        if node in result or len(succ.get(node, ())) != 1:
            return None
        result.add(node)
        node = next(iter(succ[node]))
    return result if node == merge else None


def _count_calls(cfg, target):
    cfg = _unwrap_cfg(cfg)
    get = lambda k, d=None: cfg.get(k, d) if isinstance(cfg, dict) else getattr(cfg, k, d)
    calls = get('direct_calls', ())
    matched = []
    for call in calls:
        value = _get(call, 'target')
        if value == target:
            matched.append(_get(call, 'address'))
    if matched:
        return matched
    insns, _, _ = _cfg_parts(cfg)
    for address, ins in insns.items():
        op, _ = _op(ins)
        if op == 'call' and _target(ins) == target:
            matched.append(address)
    return matched


def recognize_nullable_pointer_accessor(callee_cfg, original_caller_cfg, normal_caller_cfg, *,
                                        expected_callee=None, target=None, source_callee_cfg=None,
                                        max_region_blocks=4):
    """Recognize caller inlines of a nullable-pointer accessor from CFG evidence.

    This reports operation membership, not whole-caller behavioral equivalence.
    The callee shape is learned from its reachable CFG; no function/class address
    or field/addend table is used. Unreachable bytes are absent from CFGResult.
    """
    try:
        if expected_callee is None:
            expected_callee = target
        elif target is not None and target != expected_callee:
            raise ValueError('target and expected_callee disagree')
        if expected_callee is None:
            raise ValueError('expected_callee/target must identify the source call')
        descriptor = _derive_nullable_descriptor(callee_cfg)
        source_descriptor = None
        if source_callee_cfg is not None:
            source_descriptor = _derive_nullable_descriptor(source_callee_cfg)
            semantic_keys = ('field_offset', 'nonnull_addend', 'null_addend', 'base_register',
                             'return_register')
            if any(source_descriptor[k] != descriptor[k] for k in semantic_keys):
                return {'verdict': 'UNKNOWN', 'reason': 'normal source callee semantics differ from original target',
                        'descriptor': descriptor, 'source_descriptor': source_descriptor,
                        'expected_callee': expected_callee}
        source_calls = _count_calls(normal_caller_cfg, expected_callee)
        if not source_calls:
            return {'verdict': 'UNKNOWN', 'reason': 'normal caller has no resolved call to accessor',
                    'descriptor': descriptor, 'source_descriptor': source_descriptor, 'source_call_sites': []}
        occurrences = _find_inline_diamonds(original_caller_cfg, descriptor,
                                             max_region_blocks=max_region_blocks)
        result = {'verdict': 'UNKNOWN', 'reason': 'inline occurrence count is ambiguous or incomplete',
                  'descriptor': descriptor, 'source_descriptor': source_descriptor, 'source_call_sites': source_calls,
                  'source_call_count': len(source_calls), 'inline_occurrences': occurrences,
                  'inline_occurrence_count': len(occurrences)}
        if occurrences:
            relation = ('equal' if len(occurrences) == len(source_calls) else
                        'fewer' if len(occurrences) < len(source_calls) else 'more')
            result.update(verdict='EQUIVALENT_OPERATION_MEMBERSHIP', count_relation=relation,
                          reason='derived nullable-accessor operation is present in both reachable original and normal source CFGs; counts remain separate evidence')
        else:
            result.update(verdict='INCOMPLETE', count_relation='no_original_witness',
                          reason='normal source call is present but no matching original inline diamond was proven')
        return result
    except (ValueError, KeyError, TypeError) as exc:
        return {'verdict': 'UNKNOWN', 'reason': str(exc), 'expected_callee': expected_callee}
