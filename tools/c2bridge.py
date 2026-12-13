"""Adapters run inside c2scope's uv environment by c2.py."""
import argparse
import json
import os
import sys


def sort_solve(args):
    import c2solve

    try:
        return c2solve.main(args)
    except ValueError as exc:
        # The 16.00 model calls max(idx) on the paired sorts' symbol dependencies.
        # An integer-only function can legitimately have no such dependencies.
        tb = exc.__traceback__
        while tb.tb_next:
            tb = tb.tb_next
        if tb.tb_frame.f_code is c2solve.Model.__init__.__code__ and tb.tb_frame.f_locals.get("idx") == []:
            sys.exit("No paired operand sorts with symbol dependencies. Try symkeys sites --asm-all.")
        raise


def slot_solve(args):
    import c2slots
    import c2solve

    parser = argparse.ArgumentParser(add_help=False)
    parser.add_argument("snap")
    parser.add_argument("--asm", required=True)
    parser.add_argument("--image", required=True)
    parser.add_argument("--va", required=True)
    parser.add_argument("--out")
    a, _ = parser.parse_known_args(args)
    snapshot = c2slots.load(a.snap)
    ins = c2slots.read_orig(None, a.image, int(a.va, 16))
    mapping, _ = c2slots.orig_map(snapshot, a.asm, ins, c2slots.image_callee_pop(a.image))
    ctx = c2solve.SlotCtx(snapshot, mapping)
    if not ctx.target:
        sys.exit("No paired stack elements. Check the address, snapshot and listing.")
    if ctx.focus:
        return c2solve.main(["slots", *args])
    # The annealer samples focus with random.choice, even when it is empty.
    print(f"{ctx.base_sc}/{len(ctx.target)} paired elements at the original offset. No movable mismatches.")
    if a.out:
        with open(a.out, "w") as out:
            json.dump([dict(score=ctx.base_sc, edits=[])], out)
    return 0


def object_code(path, func):
    """Read one exact COFF symbol. EH funclets contain the same decorated name."""
    import capstone
    import coff

    sections, syms, names = coff.parse_coff(path)
    section, start = syms[func]
    data = sections[section]["data"]
    end = min((v for sec, v in syms.values() if sec == section and v > start), default=len(data))
    relocs = {off: names[idx] for off, idx, _ in sections[section]["relocs"]}
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for ins in md.disasm(data[start:end], start):
        operand = ins.op_str
        for i in range(ins.address, ins.address + ins.size):
            if i in relocs:
                symbol = relocs[i].lower()
                operand = symbol if ins.mnemonic == "call" else operand + " @" + symbol
        yield ins.address, ins.mnemonic, operand


def values(args):
    import x87vals as x

    parser = argparse.ArgumentParser(prog="c2.py ADDR x87vals")
    parser.add_argument("path")
    parser.add_argument("--func")
    parser.add_argument("--lo", type=lambda v: int(v, 16), default=0)
    parser.add_argument("--hi", type=lambda v: int(v, 16), default=1 << 32)
    parser.add_argument("--entry", type=int, default=0)
    parser.add_argument("--ci", help="comma-separated hex callees with optional :x87 argument count")
    parser.add_argument("--returns", help="comma-separated call sites returning ST(0) without x87 arguments")
    a = parser.parse_args(args)
    if a.func:
        ins = [i for i in object_code(a.path, a.func) if a.lo <= i[0] < a.hi]
    else:
        ins = x.parse_orig(a.path, a.lo, a.hi)
    if not ins:
        parser.error("empty instruction range (use original VAs or --ours object offsets)")
    for spec in (a.ci or "").split(","):
        if spec:
            address, _, count = spec.partition(":")
            x.CALLS[int(address, 16)] = int(count or 1)
    returns = {int(v, 16) for v in (a.returns or "").split(",") if v}
    if returns - {pc for pc, op, _ in ins if op == "call"}:
        parser.error("--returns needs addresses of call instructions inside the selected range")

    class Walk(x.Walk):
        def step(self, pc, op, operand, stack):
            if pc in returns:
                stack.append(self.new("call", pc, "result of " + operand))
                return
            try:
                return super().step(pc, op, operand, stack)
            except (IndexError, KeyError) as exc:
                if not isinstance(exc, IndexError) and exc.args != (None,):
                    raise
                sys.exit(f"x87 stack underflow at {pc:x} ({op} {operand}). "
                         "Check --entry, --ci and --returns or narrow --lo/--hi.")

    walk = Walk(ins, a.entry)
    walk.run()
    x.report(walk)


if __name__ == "__main__":
    sys.path.insert(0, os.path.abspath("tools"))
    sys.exit({"slots": slot_solve, "sorts": sort_solve, "x87vals": values}[sys.argv[1]](sys.argv[2:]))
