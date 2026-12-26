#!/usr/bin/env python3
"""Reachable x86 instruction/call recovery for the call-operation audit.

Unlike linear disassembly, this follows branches and stops at returns; jump-table
bytes and neighbouring functions are not counted as instructions. Function-size
metadata is intentionally not an input: Ghidra sizes can end mid-instruction.
Indirect calls are recorded but are not resolved. Unsupported indirect jumps make
``complete`` false, rather than silently making the recovered call set complete.

LLVM's installed C disassembler is used without additional Python dependencies.
``Decoder`` falls back to GNU objdump when LLVM is unavailable. Intel operand
formatting can differ between backends; direct branch targets come from bytes.
"""
from __future__ import annotations

import collections
import ctypes
import ctypes.util
from dataclasses import dataclass, field
import glob
import os
import re
import struct
import subprocess
import tempfile
from typing import Callable


@dataclass(frozen=True)
class Instruction:
    address: int
    size: int
    data: bytes
    mnemonic: str
    op_str: str
    target: int | None = None
    flow: str = "normal"

    @property
    def bytes(self):
        return self.data

    def as_dict(self):
        return {"address": hex(self.address), "size": self.size, "bytes": self.data.hex(),
                "mnemonic": self.mnemonic, "op_str": self.op_str,
                "target": hex(self.target) if self.target is not None else None, "flow": self.flow}


def _flow(data, address, mnemonic):
    p = 0
    while p < len(data) and data[p] in (0x26, 0x2e, 0x36, 0x3e, 0x64, 0x65, 0x66, 0x67, 0xf0, 0xf2, 0xf3):
        p += 1
    if p == len(data):
        return "normal", None
    op = data[p]
    relative = None
    if op in (0xe8, 0xe9):
        relative = int.from_bytes(data[p + 1:], "little", signed=True)
        flow = "call" if op == 0xe8 else "jmp"
    elif op == 0xeb or 0x70 <= op <= 0x7f or 0xe0 <= op <= 0xe3:
        relative = int.from_bytes(data[p + 1:p + 2], "little", signed=True)
        flow = "jmp" if op == 0xeb else "conditional"
    elif op == 0x0f and len(data) > p + 1 and 0x80 <= data[p + 1] <= 0x8f:
        relative = int.from_bytes(data[p + 2:], "little", signed=True)
        flow = "conditional"
    elif op in (0xc2, 0xc3, 0xca, 0xcb, 0xcf):
        flow = "return"
    elif op == 0xff and len(data) > p + 1 and (data[p + 1] >> 3) & 7 in (2, 3):
        flow = "indirect_call"
    elif op == 0xff and len(data) > p + 1 and (data[p + 1] >> 3) & 7 in (4, 5):
        flow = "indirect_jmp"
    elif mnemonic in ("call", "lcall"):
        flow = "indirect_call"
    elif mnemonic in ("jmp", "ljmp"):
        flow = "indirect_jmp"
    elif mnemonic.startswith("ret") or mnemonic in ("iret", "iretd"):
        flow = "return"
    elif mnemonic in ("int3", "ud2", "hlt"):
        flow = "stop"
    else:
        flow = "normal"
    target = (address + len(data) + relative) & 0xffffffff if relative is not None else None
    return flow, target


class Decoder:
    """One decoder context. Instances should not be shared between threads."""
    def __init__(self, library=None, backend="auto"):
        self.lib = None
        self.context = None
        self.backend = "objdump"
        if backend != "objdump":
            candidates = [library or os.environ.get("CALLOPS_LLVM"),
                          "/opt/homebrew/opt/llvm/lib/libLLVM.dylib", ctypes.util.find_library("LLVM")]
            candidates += sorted(glob.glob("/usr/lib/llvm-*/lib/libLLVM.so*"), reverse=True)
            for path in filter(None, candidates):
                try:
                    lib = ctypes.CDLL(path)
                    for name in ("LLVMInitializeX86TargetInfo", "LLVMInitializeX86Target", "LLVMInitializeX86TargetMC",
                                 "LLVMInitializeX86AsmPrinter", "LLVMInitializeX86Disassembler"):
                        getattr(lib, name)()
                    lib.LLVMCreateDisasm.argtypes = [ctypes.c_char_p, ctypes.c_void_p, ctypes.c_int,
                                                    ctypes.c_void_p, ctypes.c_void_p]
                    lib.LLVMCreateDisasm.restype = ctypes.c_void_p
                    lib.LLVMDisasmInstruction.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_uint64,
                                                         ctypes.c_uint64, ctypes.c_void_p, ctypes.c_size_t]
                    lib.LLVMDisasmInstruction.restype = ctypes.c_size_t
                    lib.LLVMSetDisasmOptions.argtypes = [ctypes.c_void_p, ctypes.c_uint64]
                    lib.LLVMDisasmDispose.argtypes = [ctypes.c_void_p]
                    context = lib.LLVMCreateDisasm(b"i386-pc-windows-msvc", None, 0, None, None)
                    if not context:
                        continue
                    lib.LLVMSetDisasmOptions(context, 6)  # Intel syntax, request hexadecimal immediates.
                    self.lib, self.context, self.backend = lib, context, "llvm"
                    break
                except (OSError, AttributeError):
                    continue
            if backend == "llvm" and not self.lib:
                raise RuntimeError("LLVM x86 disassembler unavailable; set CALLOPS_LLVM to its library")
        self._cache = {}

    def close(self):
        if self.context:
            self.lib.LLVMDisasmDispose(self.context)
            self.context = None

    def __del__(self):
        self.close()

    def decode(self, data: bytes, address: int) -> Instruction | None:
        data = bytes(data[:15])
        if not data:
            return None
        key = data, address
        if key in self._cache:
            return self._cache[key]
        if self.context:
            raw, out = ctypes.create_string_buffer(data), ctypes.create_string_buffer(512)
            size = self.lib.LLVMDisasmInstruction(self.context, raw, len(data), address, out, len(out))
            text = out.value.decode().strip()
        else:
            import match
            with tempfile.NamedTemporaryFile(suffix=".bin") as f:
                f.write(data); f.flush()
                proc = subprocess.run(["objdump", "-D", "-b", "binary", "-m", "i386", "-M", "intel",
                                       "--insn-width=16", f"--adjust-vma={address:#x}", f.name],
                                      text=True, capture_output=True, check=True)
            m = re.search(r"^\s*[0-9a-f]+:\s*((?:[0-9a-f]{2}\s+)+)\s*([^\n]+)", proc.stdout, re.M)
            size, text = (len(m.group(1).split()), m.group(2).strip()) if m else (0, "")
        if not size or not text or "(bad)" in text or text.startswith(".byte"):
            ins = None
        else:
            mnemonic, _, operands = text.partition("\t")
            if not operands:
                parts = text.split(None, 1)
                mnemonic, operands = parts[0], parts[1] if len(parts) == 2 else ""
            mnemonic, operands = mnemonic.strip().lower(), operands.strip().lower()
            flow, target = _flow(data[:size], address, mnemonic)
            ins = Instruction(address, size, data[:size], mnemonic, operands, target, flow)
        self._cache[key] = ins
        return ins


@dataclass(frozen=True)
class Call:
    address: int
    target: int | str | None
    kind: str
    operand: str = ""

    def __iter__(self):
        return iter((self.address, self.target, self.kind))

    def as_dict(self):
        return {"address": hex(self.address), "target": hex(self.target) if isinstance(self.target, int) else self.target,
                "kind": self.kind, "operand": self.operand}


@dataclass
class CFGResult:
    start: int
    instructions: dict[int, Instruction] = field(default_factory=dict)
    direct_calls: list[Call] = field(default_factory=list)
    indirect_calls: list[Call] = field(default_factory=list)
    edges: set[tuple[int, int]] = field(default_factory=set)
    complete: bool = True
    reasons: list[str] = field(default_factory=list)
    tables: list[dict] = field(default_factory=list)
    backend: str = ""

    @property
    def calls(self):
        return self.direct_calls

    def as_dict(self):
        return {"start": hex(self.start), "complete": self.complete, "reasons": self.reasons,
                "backend": self.backend, "instructions": [i.as_dict() for _, i in sorted(self.instructions.items())],
                "direct_calls": [c.as_dict() for c in self.direct_calls],
                "indirect_calls": [c.as_dict() for c in self.indirect_calls],
                "edges": [[hex(a), hex(b)] for a, b in sorted(self.edges)], "tables": self.tables}


_REG = r"(?:eax|ebx|ecx|edx|esi|edi|ebp|esp)"
_REGEX = re.compile(r"^" + _REG + r"$")
_ALIASES = {a: r for r, aliases in {
    "eax": ("ax", "al", "ah"), "ebx": ("bx", "bl", "bh"),
    "ecx": ("cx", "cl", "ch"), "edx": ("dx", "dl", "dh"),
    "esi": ("si",), "edi": ("di",), "ebp": ("bp",), "esp": ("sp",),
}.items() for a in aliases}


def _int(text):
    try:
        return int(text.strip(), 0)
    except ValueError:
        return None


def _constant(text, finite):
    value = _int(text)
    if value is not None:
        return value
    values = finite.get(text, ())
    return values[0] if len(values) == 1 else None


def _lea_constant(text, finite):
    """Evaluate only linear LEA expressions whose registers are all constants."""
    m = re.fullmatch(r"\[([^]]+)\]", text.strip())
    if not m:
        return None
    expression = m.group(1).replace(" ", "")
    for reg in re.findall(_REG, expression):
        value = _constant(reg, finite)
        if value is None:
            return None
        expression = re.sub(r"\b" + reg + r"\b", str(value), expression)
    total = 0
    for term in re.findall(r"[+-]?[^+-]+", expression):
        sign = -1 if term.startswith("-") else 1
        parts = term.lstrip("+-").split("*")
        values = [_int(p) for p in parts]
        if any(v is None for v in values):
            return None
        product = 1
        for value in values:
            product *= value
        total += sign * product
    return total & 0xffffffff


def _indexed(operand, scale):
    """Absolute-base [reg*scale+imm] or LLVM [scale*reg+imm]. No variable base."""
    operand = operand.split("#", 1)[0].strip()
    m = re.search(r"\[([^]]+)\]", operand)
    if not m:
        return None
    text = m.group(1).replace(" ", "")
    reg = re.search(r"\b(" + _REG + r")\b", text)
    if not reg or len(re.findall(_REG, text)) != 1:
        return None
    reg = reg.group(1)
    patterns = [f"{reg}*{scale}", f"{scale}*{reg}"]
    if scale == 1:
        patterns.append(reg)
    for pat in patterns:
        if pat in text:
            rest = text.replace(pat, "", 1)
            if rest.startswith("+"):
                rest = rest[1:]
            if rest.endswith("+"):
                rest = rest[:-1]
            value = _int(rest) if rest else 0
            if value is not None:
                return reg, value & 0xffffffff
    return None


def _updates(ins, bounds, finite, comparison, read):
    """Conservative unsigned index domains; no speculative switch-case scans."""
    bounds, finite = dict(bounds), dict(finite)
    args = [x.strip() for x in ins.op_str.split(",")]
    op = ins.mnemonic
    if op == "cmp" and len(args) == 2 and (_REGEX.fullmatch(args[0]) or "[" in args[0]):
        value = _constant(args[1], finite)
        return bounds, finite, (args[0], value) if value is not None and 0 <= value <= 0xffffffff else None
    if not (op in ("mov", "movzx", "movsx", "lea", "push", "pop", "nop", "leave", "xchg", "bswap", "cdq", "cwd", "cwde")
            or op.startswith("f") and op not in ("fcomi", "fcomip", "fucomi", "fucomip")):
        comparison = None
    if ins.flow in ("call", "indirect_call"):
        for reg in ("eax", "ecx", "edx"):
            bounds.pop(reg, None); finite.pop(reg, None)
        for location in [k for k in set(bounds) | set(finite) if "[" in k]:
            bounds.pop(location, None); finite.pop(location, None)
        return bounds, finite, None
    implicit = {"mul": ("eax", "edx"), "div": ("eax", "edx"), "idiv": ("eax", "edx"),
                "cdq": ("edx",), "cwd": ("edx",), "cwde": ("eax",),
                "cpuid": ("eax", "ebx", "ecx", "edx"), "rdtsc": ("eax", "edx"),
                "popal": ("eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "esp")}
    killed = implicit.get(op, ())
    raw_opcode = 0
    while raw_opcode < len(ins.data) and ins.data[raw_opcode] in (0x26, 0x2e, 0x36, 0x3e, 0x64, 0x65, 0x66, 0x67, 0xf0, 0xf2, 0xf3):
        raw_opcode += 1
    opcode = ins.data[raw_opcode] if raw_opcode < len(ins.data) else None
    if opcode in (0xa4, 0xa5, 0xa6, 0xa7):  # MOVS/CMPS update both string pointers.
        killed += ("esi", "edi")
    elif opcode in (0xac, 0xad):  # LODS
        killed += ("eax", "esi")
    elif opcode in (0xaa, 0xab, 0xae, 0xaf):  # STOS/SCAS
        killed += ("edi",)
    if opcode in range(0xa4, 0xb0) and any(p in (0xf2, 0xf3) for p in ins.data[:raw_opcode]):
        killed += ("ecx",)
    if op.startswith(("push", "pop")):
        killed += ("esp",)
    if op == "leave":
        killed += ("esp", "ebp")
    if op == "imul" and len(args) == 1:
        killed = ("eax", "edx")
    if op == "xchg" and len(args) == 2:
        killed = (args[1], _ALIASES.get(args[1], args[1]))
    for reg in killed:
        bounds.pop(reg, None); finite.pop(reg, None)
        for location in [k for k in set(bounds) | set(finite) if "[" in k and re.search(r"\b" + reg + r"\b", k)]:
            bounds.pop(location, None); finite.pop(location, None)
        if comparison and (comparison[0] == reg or re.search(r"\b" + reg + r"\b", comparison[0])):
            comparison = None
    no_write = {"cmp", "test", "push", "nop", "bt", "prefetchnta"}
    if args and "[" in args[0] and op not in no_write and not (op.startswith("f") and not op.startswith(("fst", "fnst", "fsave", "fnsave"))):
        # A store through an unknown pointer may alias a guarded stack/field
        # location. Do not retain memory domains across any such store.
        for location in [k for k in set(bounds) | set(finite) if "[" in k]:
            bounds.pop(location, None); finite.pop(location, None)
        if comparison and "[" in comparison[0]:
            comparison = None
    if args and args[0] in _ALIASES and op not in no_write and ins.flow == "normal":
        full = _ALIASES[args[0]]
        bounds.pop(full, None); finite.pop(full, None)
        if comparison and re.search(r"\b" + full + r"\b", comparison[0]):
            comparison = None
    if not args or not _REGEX.fullmatch(args[0]) or op in no_write or ins.flow != "normal":
        return bounds, finite, comparison
    dest = args[0]
    if comparison and re.search(r"\b" + dest + r"\b", comparison[0]):
        comparison = None
    old_bounds, old_finite = dict(bounds), dict(finite)
    for location in [k for k in set(bounds) | set(finite) if "[" in k and re.search(r"\b" + dest + r"\b", k)]:
        bounds.pop(location, None); finite.pop(location, None)
    bounds.pop(dest, None); finite.pop(dest, None)
    if op == "mov" and len(args) == 2:
        if args[1] in old_bounds:
            bounds[dest] = old_bounds[args[1]]
        if args[1] in old_finite:
            finite[dest] = old_finite[args[1]]
        value = _int(args[1])
        if value is not None:
            finite[dest] = (value & 0xffffffff,)
    elif op == "lea" and len(args) == 2 and (value := _lea_constant(args[1], old_finite)) is not None:
        finite[dest] = (value,)
    elif op == "xor" and len(args) == 2 and args[0] == args[1]:
        finite[dest] = (0,)
    elif op == "and" and len(args) == 2 and (value := _int(args[1])) is not None:
        bounds[dest] = value & 0xffffffff
    elif op == "movzx" and len(args) == 2 and ("byte ptr" in args[1] or "word ptr" in args[1]):
        width = 1 if "byte ptr" in args[1] else 2
        bounds[dest] = (1 << (width * 8)) - 1
        indexed = _indexed(args[1], 1)
        if indexed:
            reg, base = indexed
            indices = old_finite.get(reg)
            if indices is None and old_bounds.get(reg, 4096) < 4096:
                indices = range(old_bounds[reg] + 1)
            if indices is not None:
                values = []
                for index in indices:
                    raw = read((base + index * width) & 0xffffffff, width)
                    if raw is None or len(raw) != width:
                        break
                    values.append(int.from_bytes(raw, "little"))
                else:
                    finite[dest] = tuple(sorted(set(values)))
    return bounds, finite, comparison


def walk_cfg(read: Callable[[int, int], bytes | None], start: int, *, known_starts=(), end=None,
             max_instructions=100000, max_states=200000, max_span=0x100000, decoder=None,
             executable=None, transfer_targets=None, external_jumps=(), noreturn_targets=(),
             noreturn_calls=()) -> CFGResult:
    """Recover reachable instructions/calls from ``start`` using a byte reader.

    ``end`` is an optional hard exclusive bound (use for COFF function sections,
    never pass Ghidra's estimated original size). ``known_starts`` prevents linear
    fallthrough into neighbours and turns jumps to known entries into tailcalls.
    COFF users can override relocated transfers using ``transfer_targets`` keyed
    by instruction address, and mark relocated external JMPs in ``external_jumps``.
    Reader returns partial buffers near boundaries; returning None means unmapped.

    Completeness is of *direct-call recovery*. Indirect calls are explicitly
    exposed separately, even when complete=True; it is not a full callgraph proof.
    """
    decoder = decoder or Decoder()
    result = CFGResult(start, backend=decoder.backend)
    known_starts, external_jumps, noreturn_targets = set(known_starts), set(external_jumps), set(noreturn_targets)
    noreturn_calls = set(noreturn_calls)
    transfer_targets = transfer_targets or {}
    queue = collections.deque([(start, (), (), None)])
    visited, seen_calls, seen_indirect, seen_tables = set(), set(), set(), set()
    occupied = {}
    abstract_at = {start: ({}, {}, None)}

    def incomplete(reason):
        result.complete = False
        if reason not in result.reasons:
            result.reasons.append(reason)

    def add_call(pc, target, kind, operand=""):
        item = (pc, target, kind)
        if item not in seen_calls:
            seen_calls.add(item); result.direct_calls.append(Call(pc, target, kind, operand))

    def enqueue(source, target, bounds, finite, comparison):
        if target is None:
            return
        if any(not values for values in finite.values()):
            return  # A proven finite index domain was made impossible by a guard.
        result.edges.add((source, target))
        if target in abstract_at:
            old_bounds, old_finite, old_comparison = abstract_at[target]
            merged_bounds, merged_finite = {}, {}
            for key in (set(old_bounds) | set(old_finite)) & (set(bounds) | set(finite)):
                if key in old_finite and key in finite:
                    values = tuple(sorted(set(old_finite[key]) | set(finite[key])))
                    if len(values) <= 32:
                        merged_finite[key] = values
                        continue
                before = min(old_bounds.get(key, 0xffffffff), max(old_finite.get(key, (0xffffffff,))))
                after = min(bounds.get(key, 0xffffffff), max(finite.get(key, (0xffffffff,))))
                upper = max(before, after)
                if upper < 0xffffffff:
                    merged_bounds[key] = upper
            comparison = comparison if comparison == old_comparison else None
            bounds, finite = merged_bounds, merged_finite
            if (bounds, finite, comparison) == abstract_at[target]:
                return
        abstract_at[target] = (dict(bounds), dict(finite), comparison)
        queue.append((target, tuple(sorted(bounds.items())), tuple(sorted(finite.items())), comparison))

    while queue:
        if len(visited) >= max_states:
            incomplete("state exploration limit reached"); break
        pc, bound_key, finite_key, comparison = queue.popleft()
        state = (pc, bound_key, finite_key, comparison)
        if state in visited:
            continue
        visited.add(state)
        bounds, finite = dict(bound_key), dict(finite_key)
        if pc != start and pc in known_starts:
            incomplete(f"fallthrough into known function entry {pc:#x}"); continue
        if abs(pc - start) > max_span or pc < start or (end is not None and pc >= end):
            incomplete(f"control flow outside function bounds at {pc:#x}"); continue
        if executable and not executable(pc):
            incomplete(f"control flow into non-executable address {pc:#x}"); continue
        if pc in occupied and occupied[pc] != pc:
            incomplete(f"overlapping instruction starts at {pc:#x}"); continue
        if pc not in result.instructions:
            raw = read(pc, min(15, end - pc) if end is not None else 15)
            ins = decoder.decode(raw or b"", pc)
            if not ins:
                incomplete(f"undecodable instruction at {pc:#x}"); continue
            if len(result.instructions) >= max_instructions:
                incomplete("instruction exploration limit reached"); break
            if any(pc + n in occupied and occupied[pc + n] != pc for n in range(ins.size)):
                incomplete(f"overlapping instruction bytes at {pc:#x}"); continue
            result.instructions[pc] = ins
            for n in range(ins.size):
                occupied[pc + n] = pc
        ins = result.instructions[pc]
        next_pc = pc + ins.size
        target = transfer_targets.get(pc, ins.target)
        if ins.flow in ("return", "stop"):
            if ins.flow == "stop":
                incomplete(f"reachable trap/stop at {pc:#x}")
            continue
        if ins.flow == "call":
            add_call(pc, target, "call", ins.op_str)
            if target in noreturn_targets or pc in noreturn_calls:
                continue
        elif ins.flow == "indirect_call":
            if pc in transfer_targets:
                add_call(pc, target, "indirect_resolved", ins.op_str)
                if target in noreturn_targets or pc in noreturn_calls:
                    continue
            elif pc not in seen_indirect:
                seen_indirect.add(pc); result.indirect_calls.append(Call(pc, None, "indirect_call", ins.op_str))
            if pc in noreturn_calls:
                continue
        elif ins.flow in ("jmp", "conditional"):
            external = (pc in external_jumps or not isinstance(target, int) or target < start
                        or (target != start and target in known_starts)
                        or (end is not None and target >= end))
            if external:
                add_call(pc, target, "tailcall" if ins.flow == "jmp" else "conditional_tailcall", ins.op_str)
            elif ins.flow == "jmp":
                enqueue(pc, target, bounds, finite, None)
            if ins.flow == "jmp":
                continue
            taken_bounds, taken_finite = dict(bounds), dict(finite)
            fall_bounds, fall_finite = dict(bounds), dict(finite)
            if ins.mnemonic.startswith("loop"):
                for b, f in ((taken_bounds, taken_finite), (fall_bounds, fall_finite)):
                    b.pop("ecx", None); f.pop("ecx", None)
            if comparison:
                reg, value = comparison
                if ins.mnemonic in ("ja", "jbe", "jae", "jb"):
                    upper_on_taken = ins.mnemonic in ("jbe", "jb")
                    upper = value - (ins.mnemonic in ("jae", "jb"))
                    b, f = (taken_bounds, taken_finite) if upper_on_taken else (fall_bounds, fall_finite)
                    if upper >= 0:
                        b[reg] = min(b.get(reg, 0xffffffff), upper)
                        if reg in f:
                            f[reg] = tuple(x for x in f[reg] if x <= upper)
            if not external:
                enqueue(pc, target, taken_bounds, taken_finite, None)
            enqueue(pc, next_pc, fall_bounds, fall_finite, None)
            continue
        elif ins.flow == "indirect_jmp":
            if pc in transfer_targets:
                add_call(pc, target, "tailcall", ins.op_str)
                continue
            indexed = _indexed(ins.op_str, 4)
            table_targets = None
            if indexed:
                reg, base = indexed
                indices = finite.get(reg)
                if indices is None and bounds.get(reg, 4096) < 4096:
                    indices = tuple(range(bounds[reg] + 1))
                if indices is not None and indices:
                    table_targets = []
                    for index in indices:
                        raw = read((base + index * 4) & 0xffffffff, 4)
                        if raw is None or len(raw) != 4:
                            table_targets = None; break
                        destination = struct.unpack("<I", raw)[0]
                        if (destination < start or abs(destination - start) > max_span
                                or (end is not None and destination >= end)
                                or (executable and not executable(destination))):
                            table_targets = None; break
                        table_targets.append(destination)
                    key = (pc, base, tuple(indices))
                    if table_targets is not None and key not in seen_tables:
                        seen_tables.add(key)
                        result.tables.append({"instruction": hex(pc), "base": hex(base), "index_register": reg,
                                              "indices": list(indices), "targets": [hex(t) for t in table_targets],
                                              "proof": "unsigned index domain propagated through reachable cmp/branch or finite mapping"})
            if table_targets is None:
                incomplete(f"unresolved indirect jump at {pc:#x}: {ins.op_str}")
            else:
                for destination in set(table_targets):
                    enqueue(pc, destination, bounds, finite, None)
            continue
        bounds, finite, comparison = _updates(ins, bounds, finite, comparison, read)
        enqueue(pc, next_pc, bounds, finite, comparison)
    result.direct_calls.sort(key=lambda c: (c.address, str(c.target), c.kind))
    result.indirect_calls.sort(key=lambda c: c.address)
    return result
