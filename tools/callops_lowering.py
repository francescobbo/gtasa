#!/usr/bin/env python3
"""Recognize a small set of compiler-lowered operations on both sides.

This module does not decide that two callers are generally equivalent. It
reports RECOGNIZED only when both decoded instruction streams contain the same
number of a narrowly identified operation. Missing or ambiguous evidence is
UNKNOWN. The caller must still check that the recognized operation is the one
under comparison.

Supported forms:
* float-to-integer conversion: a named ftol helper call, or FISTP bracketed
  by an x87 control-word sequence that explicitly selects round-toward-zero;
* stack probing: a helper call in a prologue-shaped ``mov eax, size; call``
  sequence, with the same allocation size on both sides. The x86 MSVC helper
  adjusts ESP itself, so no caller-side SUB is required.

The API accepts callops_cfg Instruction records, equivalent dicts, or Intel
instruction strings. No caller list, verdict ledger, or target-specific
allowlist is used. ``candidate_target`` only selects the raw call sites whose
classification is currently being examined; a positive result still requires
the corresponding operation pattern on the other side.
"""
from __future__ import annotations

from collections import Counter
import re


_FTOL_NAMES = {
    "ftol", "_ftol", "__ftol", "ftol2", "_ftol2", "__ftol2",
    "ftol2_sse", "_ftol2_sse", "__ftol2_sse",
}
_CHKSTK_NAMES = {"chkstk", "chkstk_ms"}
_SQRT_NAMES = {"sqrt", "sqrtf"}


def _get(ins, key, default=None):
    return ins.get(key, default) if isinstance(ins, dict) else getattr(ins, key, default)


def _parts(ins):
    if isinstance(ins, str):
        parts = ins.strip().lower().split(None, 1)
        return (parts[0], parts[1] if len(parts) > 1 else "", None, None, None)
    return (_get(ins, "mnemonic", "").lower(), _get(ins, "op_str", "").lower(),
            _get(ins, "target"), _get(ins, "address"), _get(ins, "size"))


def _contiguous(parts, previous, current):
    prev_addr, prev_size = parts[previous][3], parts[previous][4]
    cur_addr = parts[current][3]
    return (prev_addr is None or prev_size is None or cur_addr is None or
            cur_addr == prev_addr + prev_size)


def _call_name(ins):
    mnemonic, operands, target, _, _ = _parts(ins)
    if mnemonic != "call":
        return ""

    def normalize(value):
        text = str(value or "").strip().lower()
        if not text:
            return ""
        text = text.split("!", 1)[-1].rsplit(":", 1)[-1]
        text = text.split("@", 1)[0].strip().lstrip("_")
        # A decoded direct-call operand such as 0x401000 is not a symbol.
        if re.fullmatch(r"(?:0x[0-9a-f]+|[0-9]+)", text):
            return ""
        return text

    # A resolved target is more informative than the decoder's numeric
    # ``op_str``. Some integration adapters also preserve the COFF name in a
    # separate symbol field.
    for value in (_get(ins, "symbol"), target, operands):
        name = normalize(value)
        if name:
            return name
    return ""


def _is_call(ins):
    return _parts(ins)[0] == "call"


def _candidate_matches(ins, candidate_target):
    if candidate_target is None:
        return False
    _, operands, target, _, _ = _parts(ins)
    try:
        expected = int(candidate_target, 0) if isinstance(candidate_target, str) else int(candidate_target)
    except (TypeError, ValueError):
        return str(target) == str(candidate_target) or operands == str(candidate_target).lower()
    if isinstance(target, int) and target == expected:
        return True
    for value in (str(target or ""), operands):
        try:
            if int(value, 0) == expected:
                return True
        except ValueError:
            pass
    return False


def _imm(text):
    # Recognize a single immediate operand without accepting a memory address.
    text = text.strip().lower()
    if "[" in text or "]" in text:
        return None
    match = re.fullmatch(r"(?:0x[0-9a-f]+|[0-9]+)", text)
    if not match:
        return None
    try:
        return int(text, 0)
    except ValueError:
        return None


def _x87_chop_sites(instructions):
    """Return FISTP sites with proven x87 round-toward-zero CW provenance.

    The saved word must flow from FNSTCW through a register/slot copy; OR must
    set both round-control bits; that exact modified copy must be loaded before
    FISTP; and the untouched saved slot must be restored afterward. Calls,
    branches, unknown FLDCW sources, gaps, or overwrites invalidate the region.
    """
    parts = [_parts(i) for i in instructions]
    result = []
    slots, registers = {}, {}
    saved = set()
    active = None
    saved_start = None

    def mem_key(text):
        match = re.search(r"\[(ebp|esp)(?:\s*([+-])\s*(0x[0-9a-f]+|[0-9]+))?\]", text)
        if not match:
            return None
        base, sign, raw = match.groups()
        offset = 0 if raw is None else int(raw, 0) * (-1 if sign == "-" else 1)
        return base, offset

    def mem_width(text):
        match = re.search(r"\b(byte|word|dword|qword)\s+ptr\b", text)
        return {"byte": 1, "word": 2, "dword": 4, "qword": 8}.get(
            match.group(1) if match else None)

    def operand_width(text):
        text = text.strip().lower()
        memory_width = mem_width(text)
        if memory_width:
            return memory_width
        return {"al": 1, "ah": 1, "bl": 1, "bh": 1, "cl": 1, "ch": 1,
                "dl": 1, "dh": 1, "ax": 2, "bx": 2, "cx": 2, "dx": 2,
                "eax": 4, "ebx": 4, "ecx": 4, "edx": 4}.get(text)

    def overlaps(slot, address, width):
        if slot is None or address is None or width is None or slot[0] != address[0]:
            return False
        return address[1] < slot[1] + 2 and slot[1] < address[1] + width

    def invalidate_saved_overlap(address, width):
        nonlocal active
        if any(overlaps(slot, address, width) for slot in saved):
            drop_region()
            return True
        return False

    def reg_base(text):
        text = text.strip().lower()
        aliases = {"eax": "eax", "ax": "eax", "ah": "eax", "al": "eax",
                   "ebx": "ebx", "bx": "ebx", "bh": "ebx", "bl": "ebx",
                   "ecx": "ecx", "cx": "ecx", "ch": "ecx", "cl": "ecx",
                   "edx": "edx", "dx": "edx", "dh": "edx", "dl": "edx"}
        return aliases.get(text)

    def chop_value(value, register, immediate):
        if not (isinstance(value, tuple) and value[0] == "saved-register"):
            return None
        if register in ("ah", "bh", "ch", "dh") and immediate in (0x0c, 12):
            return ("chopped-register", value[1], value[2])
        if register in ("ax", "bx", "cx", "dx") and immediate == 0x0c00:
            return ("chopped-register", value[1], value[2])
        if register in ("eax", "ebx", "ecx", "edx") and immediate == 0x0c00 and value[2] == 32:
            return ("chopped-register", value[1], value[2])
        return None

    def register_value_for_move(value, dest_width, dest_mnemonic, source_width):
        if not isinstance(value, tuple) or value[0] not in ("saved", "chop", "saved-register", "chopped-register"):
            return None
        slot = value[1]
        is_chop = value[0] in ("chop", "chopped-register")
        if dest_width == 4:
            if dest_mnemonic == "movzx" and source_width == 2:
                return ("chopped-register" if is_chop else "saved-register", slot, 32)
            if source_width == 4 and len(value) >= 3 and value[2] == 32:
                return ("chopped-register" if is_chop else "saved-register", slot, 32)
            return None
        if dest_width == 2 and source_width >= 2:
            return ("chopped-register" if is_chop else "saved-register", slot, 16)
        return None

    def drop_region():
        nonlocal active, saved_start
        active = None
        saved_start = None
        slots.clear()
        registers.clear()
        saved.clear()

    for i, ins in enumerate(instructions):
        op, operands, _, address, size = parts[i]
        flow = _get(ins, "flow", "")
        if saved_start is not None and i - saved_start > 32:
            drop_region()
        if i and not _contiguous(parts, i - 1, i):
            drop_region()
        if flow in ("conditional", "indirect_call", "indirect_jmp", "stop") or op == "call" or op.startswith("j"):
            drop_region()
            continue

        args = [x.strip().lower() for x in operands.split(",")] if operands else []
        if op == "fnstcw" and args:
            slot = mem_key(args[0])
            if slot is None:
                drop_region()
                continue
            drop_region()
            slots[slot] = ("saved", slot)
            saved.add(slot)
            saved_start = i
            continue

        if op == "fldcw" and args:
            slot = mem_key(args[0])
            value = slots.get(slot)
            if active is not None and slot == active["saved_slot"] and value == ("saved", slot) and slot in saved:
                result.extend(active["sites"])
                active = None
                slots = {slot: ("saved", slot)}
                registers.clear()
                saved = {slot}
                saved_start = i
            elif isinstance(value, tuple) and value[0] == "chop" and value[1] in saved:
                if active is not None:
                    drop_region()
                active = {"saved_slot": value[1], "temp_slot": slot, "sites": []}
            else:
                # Do not let an arbitrary control word load bracket a FISTP.
                drop_region()
            continue

        if op in ("fistp", "fisttp") and active is not None:
            width_match = re.search(r"\b(byte|word|dword|qword)\s+ptr\b", operands)
            width = {"byte": 8, "word": 16, "dword": 32, "qword": 64}.get(
                width_match.group(1) if width_match else "")
            dest_slot = mem_key(operands)
            if width is None or ("[" in operands and dest_slot is None):
                drop_region()
                continue
            if invalidate_saved_overlap(dest_slot, (width or 0) // 8):
                continue
            active["sites"].append({"index": i, "address": address,
                                    "mnemonic": op, "operand": operands,
                                    "result_width": width})
            # FISTTP truncates independently of CW, but requiring a proven
            # active region here is intentionally conservative and uniform.
            continue

        if op == "or" and len(args) == 2:
            destination = args[0]
            immediate = _imm(args[1])
            base = reg_base(destination)
            if base:
                changed = chop_value(registers.get(base), destination, immediate)
                if changed:
                    registers[base] = changed
                else:
                    registers.pop(base, None)
            else:
                slot = mem_key(destination)
                if "[" in destination and slot is None:
                    drop_region()
                    continue
                value = slots.get(slot)
                if slot and invalidate_saved_overlap(slot, mem_width(destination) or 0):
                    continue
                if value and immediate == 0x0c00 and value[0] == "saved":
                    slots[slot] = ("chop", value[1])
                elif slot:
                    slots.pop(slot, None)
            continue

        if op in ("mov", "movzx", "movsx") and len(args) == 2:
            dest, source = args
            dest_width, source_width = operand_width(dest), operand_width(source)
            source_reg = reg_base(source)
            source_slot = mem_key(source)
            if source_reg and source_width and source_width >= 2:
                value = registers.get(source_reg)
            elif source_slot and source_width == 2:
                value = slots.get(source_slot)
            else:
                value = None
            dest_reg = reg_base(dest)
            dest_slot = mem_key(dest)
            if dest_reg:
                moved = register_value_for_move(value, dest_width or 0, op, source_width or 0)
                if moved is not None:
                    registers[dest_reg] = moved
                else:
                    registers.pop(dest_reg, None)
            elif dest_slot:
                if dest_width is None:
                    drop_region()
                    continue
                if invalidate_saved_overlap(dest_slot, dest_width):
                    continue
                if (dest_width == 2 and isinstance(value, tuple) and value[0] in
                        ("saved-register", "chopped-register")) and source_width and source_width >= 2:
                    slots[dest_slot] = ("chop" if value[0] == "chopped-register" else "saved", value[1])
                elif (dest_width == 4 and isinstance(value, tuple) and value[0] in
                      ("saved-register", "chopped-register") and value[2] == 32 and source_width == 4):
                    slots[dest_slot] = ("chop" if value[0] == "chopped-register" else "saved", value[1])
                else:
                    slots.pop(dest_slot, None)
            elif "[" in dest:
                drop_region()
            continue

        # Stack addressing through ESP/EBP changes during the saved-CW region
        # would require tracking a dynamic base delta. Refuse it.
        if args and args[0] in ("esp", "ebp") and op in ("add", "sub", "mov", "lea", "inc", "dec"):
            drop_region()
            continue

        # A write to a tracked register invalidates its saved-word provenance.
        # Preserve state across arithmetic and x87 value operations otherwise.
        if args and op in _WRITE_MNEMONICS:
            dest_reg = reg_base(args[0])
            dest_slot = mem_key(args[0])
            if dest_reg:
                registers.pop(dest_reg, None)
            if dest_slot:
                width = operand_width(args[0])
                if width is None:
                    drop_region()
                elif not invalidate_saved_overlap(dest_slot, width):
                    slots.pop(dest_slot, None)
            elif "[" in args[0]:
                drop_region()

    return list({site["index"]: site for site in result}.values())


def _ftol_sites(instructions, helper_targets=()):
    sites = []
    for i, ins in enumerate(instructions):
        if not _is_call(ins):
            continue
        name = _call_name(ins)
        target = _parts(ins)[2]
        target_match = False
        for expected in helper_targets:
            try:
                target_match |= int(target) == int(expected)
            except (TypeError, ValueError):
                target_match |= str(target) == str(expected)
        if name in _FTOL_NAMES or target_match:
            # The compiler helper returns a signed 64-bit integer in EDX:EAX.
            sites.append({"index": i, "address": _parts(ins)[3],
                          "name": name or "resolved-helper-target", "result_width": 64})
    return sites


def _target_matches(ins, helper_targets):
    target = _parts(ins)[2]
    for expected in helper_targets:
        try:
            if int(target) == int(expected):
                return True
        except (TypeError, ValueError):
            if str(target) == str(expected):
                return True
    return False


def _sqrt_helper_sites(instructions, helper_targets=()):
    sites = []
    for i, ins in enumerate(instructions):
        if not _is_call(ins):
            continue
        name = _call_name(ins)
        if name in _SQRT_NAMES or _target_matches(ins, helper_targets):
            sites.append({"index": i, "address": _parts(ins)[3],
                          "name": name or "resolved-helper-target"})
    return sites


def _fsqrt_sites(instructions):
    return [{"index": i, "address": _parts(ins)[3], "mnemonic": "fsqrt"}
            for i, ins in enumerate(instructions) if _parts(ins)[0] == "fsqrt"]


def _sqrt_wrapper_name(name):
    return (name in _SQRT_NAMES or name.startswith("?sqrt") or
            "magnitude" in name)


_STACK_MEMORY = re.compile(r"\[(?:ebp|esp)(?:\s*[+-]\s*(?:0x[0-9a-f]+|[0-9]+))?\]")
_WRITE_MNEMONICS = {
    "mov", "movsx", "movzx", "movss", "movsd", "fst", "fstp", "fistp",
    "add", "sub", "and", "or", "xor", "inc", "dec", "neg", "not",
    "shl", "sal", "shr", "sar", "imul", "mul", "div", "idiv",
}


def _eligible_sqrt_wrapper(body, helper_targets):
    """Return None for a small linear math wrapper, else an opacity reason."""
    if len(body) > 64:
        return "helper body exceeds 64-instruction bound"
    float_ops = 0
    for index, ins in enumerate(body):
        mnemonic, operands, _, _, _ = _parts(ins)
        flow = _get(ins, "flow", "")
        if flow in ("conditional", "indirect_call", "indirect_jmp", "stop"):
            return "branching or indirect helper"
        if mnemonic.startswith("j") and not (mnemonic == "jmp" and index == len(body) - 1):
            return "branching helper"
        if mnemonic.startswith("f"):
            float_ops += 1
        elif mnemonic not in {"push", "pop", "mov", "movsx", "movzx", "lea",
                              "add", "sub", "ret", "retl", "nop", "call"} and mnemonic != "jmp":
            return "non-math helper instruction " + mnemonic
        if mnemonic in _WRITE_MNEMONICS:
            dest = operands.split(",", 1)[0].strip()
            if "[" in dest and not _STACK_MEMORY.search(dest):
                return "helper writes non-stack memory"
        if mnemonic in ("call", "jmp"):
            name = _call_name(ins)
            if not (name in {"cisqrt", "_cisqrt"} or
                    _target_matches(ins, helper_targets) or
                    _sqrt_wrapper_name(name)):
                return "helper contains unrelated call"
    if not float_ops:
        return "helper has no floating-point work"
    return None


def _body_instructions(body):
    """Normalize a callback result to an instruction list, or None."""
    if body is None:
        return None
    if isinstance(body, tuple) and len(body) == 2:
        body = body[0]  # Model.normal_stream returns (linear stream, CFG).
    if hasattr(body, "instructions"):
        body = body.instructions
        if isinstance(body, dict):
            body = [ins for _, ins in sorted(body.items())]
    try:
        return list(body)
    except TypeError:
        return None


def _sqrt_operations(instructions, *, helper_targets=(), resolve_body=None,
                     max_depth=4, max_body_instructions=64):
    """Collect direct and bounded nested sqrt operations; report unsafe paths."""
    operations, chains, opaque = [], [], []

    def walk(body, chain, active, depth, is_root=False):
        if depth > max_depth:
            return "helper expansion depth limit"
        if not is_root:
            reason = _eligible_sqrt_wrapper(body, helper_targets)
            if reason:
                return reason

        for index, ins in enumerate(body):
            mnemonic, _, target, address, _ = _parts(ins)
            if mnemonic == "fsqrt":
                operations.append({"address": address, "mnemonic": "fsqrt", "via": list(chain)})
                continue
            is_call = _is_call(ins)
            is_tail = mnemonic == "jmp" and index == len(body) - 1
            if not (is_call or is_tail):
                continue
            name = _call_name(ins)
            primitive = (name in {"cisqrt", "_cisqrt"} or
                         _target_matches(ins, helper_targets))
            if primitive:
                operations.append({"address": address, "name": name or "resolved-helper-target",
                                   "via": list(chain)})
                continue

            # With no callbacks, a sqrt-named helper is useful operation
            # membership evidence. When callbacks are present, wrappers must
            # expand so their compiler primitive can be counted exactly once.
            if resolve_body is None:
                if _sqrt_wrapper_name(name):
                    operations.append({"address": address, "name": name, "via": list(chain)})
                continue

            try:
                child = _body_instructions(resolve_body(target))
            except Exception as exc:  # callbacks are evidence providers; fail closed
                return "callee body resolution failed: " + str(exc)
            if child is None:
                if _sqrt_wrapper_name(name):
                    return "sqrt wrapper body unavailable"
                opaque.append({"address": address, "target": target,
                               "reason": "wrapper body unavailable"})
                continue
            key = target if target is not None else name
            if key in active:
                if _sqrt_wrapper_name(name):
                    return "recursive math helper wrapper"
                opaque.append({"address": address, "target": key,
                               "reason": "recursive helper skipped"})
                continue
            eligibility = _eligible_sqrt_wrapper(child, helper_targets)
            if eligibility:
                opaque.append({"address": address, "target": key, "reason": eligibility})
                if _sqrt_wrapper_name(name):
                    return "sqrt wrapper is not safely expandable: " + eligibility
                continue
            child_chain = chain + [{"address": address, "target": key, "name": name}]
            chains.append(child_chain)
            reason = walk(child, child_chain, active | {key}, depth + 1)
            if reason:
                return reason
        return None

    reason = walk(list(instructions), [], set(), 0, True)
    return operations, chains, opaque, reason


def _stack_probe_sites(instructions, candidate_target=None, helper_targets=(),
                       require_named=False):
    parts = [_parts(i) for i in instructions]
    sites = []
    for i, ins in enumerate(instructions):
        if not _is_call(ins):
            continue
        name = _call_name(ins)
        candidate = _candidate_matches(ins, candidate_target)
        resolved = _target_matches(ins, helper_targets)
        if require_named and name not in _CHKSTK_NAMES:
            continue
        if not require_named and not (name in _CHKSTK_NAMES or resolved):
            continue
        if candidate_target is not None and not candidate:
            continue
        # MSVC's fixed-size stack probe is a prologue operation: size in EAX,
        # helper call, then ESP -= EAX. Keep the sequence tight and reject
        # dynamic/unknown allocation forms.
        size = None
        for p in range(max(0, i - 3), i):
            op, args, _, _, _ = parts[p]
            operands = [x.strip() for x in args.split(",")]
            if op == "mov" and len(operands) == 2 and operands[0] == "eax":
                size = _imm(operands[1])
        if size is None or size <= 0x1000:
            continue
        sites.append({"index": i, "address": parts[i][3], "size": size,
                      "name": name or "candidate-call"})
    return sites


def recognize_lowering(original, source, *, kind=None, candidate_target=None,
                       helper_targets=None, resolve_original_body=None,
                       resolve_source_body=None, max_helper_depth=4,
                       max_helper_instructions=64):
    """Return narrow evidence that a known operation is present on both sides.

    ``kind`` may be ``numeric_conversion`` or ``stack_probe``. ``helper_targets``
    may supply target addresses already resolved by a symbol/import table, in
    the form ``{"numeric_conversion": {...}, "stack_probe": {...},
    "sqrt_intrinsic": {...}}``.
    Those are semantic symbol resolutions, not caller-specific exceptions.
    ``candidate_target`` selects stack-probe-shaped original call sites for the
    current raw row; its address alone never identifies an ftol call. With no kind,
    both recognizers are attempted and exactly one must succeed. A positive
    result uses verdict ``RECOGNIZED`` (not EQUIVALENT); UNKNOWN means the
    instruction evidence does not establish a paired lowering.
    For ``sqrt_intrinsic``, optional ``resolve_original_body`` and
    ``resolve_source_body`` callbacks accept a direct call target and return its
    decoded body. Small linear wrappers are expanded to the primitive helper;
    branchy, indirect, recursive, oversized, or unavailable sqrt wrappers make
    the result UNKNOWN. Operations are counted per static call occurrence.
    """
    kinds = [kind] if kind else ["numeric_conversion", "stack_probe", "sqrt_intrinsic"]
    helper_targets = helper_targets or {}
    attempts = []
    expansion_unknowns = []
    count_questions = []
    for selected in kinds:
        if selected == "numeric_conversion":
            orig_calls = _ftol_sites(original, helper_targets.get("numeric_conversion", ()))
            src_calls = _ftol_sites(source, helper_targets.get("numeric_conversion", ()))
            orig_inline = _x87_chop_sites(original)
            src_inline = _x87_chop_sites(source)
            # Calls and inline forms are mutually exclusive representations at
            # a single site; count only the recognized sites on each side.
            orig_count = len(orig_calls) + len(orig_inline)
            src_count = len(src_calls) + len(src_inline)
            evidence = {"original": {"helper_calls": orig_calls, "x87_chop_fistp": orig_inline,
                                     "count": orig_count},
                        "source": {"helper_calls": src_calls, "x87_chop_fistp": src_inline,
                                   "count": src_count}}
            orig_widths = [x["result_width"] for x in orig_calls] + [x["result_width"] for x in orig_inline]
            src_widths = [x["result_width"] for x in src_calls] + [x["result_width"] for x in src_inline]
            evidence["original"]["result_widths"] = orig_widths
            evidence["source"]["result_widths"] = src_widths
            if orig_count > 0 and Counter(orig_widths) == Counter(src_widths) and None not in orig_widths:
                attempts.append({"kind": selected, "evidence": evidence,
                                 "semantic_equivalence": "UNKNOWN"})
        elif selected == "stack_probe":
            targets = helper_targets.get("stack_probe", ())
            orig_sites = _stack_probe_sites(original, candidate_target, targets)
            src_sites = _stack_probe_sites(source, require_named=True)
            sizes_o = sorted(x["size"] for x in orig_sites)
            sizes_s = sorted(x["size"] for x in src_sites)
            evidence = {"original": {"stack_probes": orig_sites},
                        "source": {"stack_probes": src_sites}}
            if sizes_o and sizes_o == sizes_s:
                attempts.append({"kind": selected, "evidence": evidence})
        elif selected == "sqrt_intrinsic":
            orig_ops, orig_chains, orig_opaque, orig_reason = _sqrt_operations(
                original, helper_targets=helper_targets.get("sqrt_intrinsic", ()),
                resolve_body=resolve_original_body, max_depth=max_helper_depth,
                max_body_instructions=max_helper_instructions)
            src_ops, src_chains, src_opaque, src_reason = _sqrt_operations(
                source, helper_targets=helper_targets.get("sqrt_intrinsic", ()),
                resolve_body=resolve_source_body, max_depth=max_helper_depth,
                max_body_instructions=max_helper_instructions)
            evidence = {"original": {"operations": orig_ops, "expanded_chains": orig_chains,
                                     "opaque_calls": orig_opaque,
                                     "count": len(orig_ops)},
                        "source": {"operations": src_ops, "expanded_chains": src_chains,
                                   "opaque_calls": src_opaque,
                                   "count": len(src_ops)},
                        "semantic_limit": "domain, errno, floating-point status, and helper side effects are not proved"}
            if orig_reason or src_reason:
                evidence["expansion_unknown"] = {"original": orig_reason, "source": src_reason}
                expansion_unknowns.append({"kind": selected, "reason": evidence["expansion_unknown"],
                                           "evidence": evidence})
            elif len(orig_ops) > 0 and len(src_ops) > 0:
                if len(orig_ops) == len(src_ops):
                    attempts.append({"kind": selected, "evidence": evidence,
                                     "semantic_equivalence": "UNKNOWN"})
                else:
                    count_questions.append({"kind": selected, "evidence": evidence,
                                            "original_count": len(orig_ops),
                                            "source_count": len(src_ops)})
        else:
            return {"verdict": "UNKNOWN", "kind": kind,
                    "reason": "unsupported lowering category", "evidence": {}}
    if len(attempts) == 1:
        result = attempts[0]
        return {"verdict": "RECOGNIZED", **result,
                "semantic_equivalence": result.get("semantic_equivalence", "UNKNOWN"),
                "reason": ("matching operation signatures are present on both sides; semantic behavior may remain unknown"
                           if result["kind"] in ("sqrt_intrinsic", "numeric_conversion") else
                           "matching operation signatures are present on both sides; semantic equivalence is not proven")}
    if len(attempts) > 1:
        return {"verdict": "UNKNOWN", "kind": kind,
                "reason": "multiple lowering categories matched; specify kind", "evidence": {}}
    if count_questions:
        question = count_questions[0]
        return {"verdict": "RECOGNIZED_MEMBERSHIP_COUNT_QUESTION", "kind": question["kind"],
                "reason": "the operation is present on both sides but static counts differ",
                "original_count": question["original_count"],
                "source_count": question["source_count"],
                "count_relation": f"{question['original_count']}:{question['source_count']}",
                "semantic_equivalence": "UNKNOWN", "evidence": question["evidence"]}
    if expansion_unknowns:
        return {"verdict": "UNKNOWN", "kind": kind or expansion_unknowns[0]["kind"],
                "reason": "bounded helper expansion could not establish operation counts",
                "evidence": expansion_unknowns[0]["evidence"]}
    return {"verdict": "UNKNOWN", "kind": kind,
            "reason": "no paired operation signatures established", "evidence": {}}
