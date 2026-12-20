#!/usr/bin/env python3
"""c2scope (MSVC back-end tracer, ported to our c2.dll 16.00) for one function by address, or a scan.

Usage: c2.py list                           discover Python tools and Rust binaries in the selected checkout
       c2.py raw TOOL [ARGS...]             native CLI, unchanged arguments, cwd = c2scope
       c2.py <addr> raw [--src FILE] TOOL [ARGS...]   expand @src @func @flags @orig @va @exe @dir @obj @regs @slots @scratch @target
       c2.py <addr> rasim COMMAND [--snap FILE | --fresh] [ARGS...]  register or scratch snapshot, generated if missing
       c2.py <addr> x87 | x87round [--why-unpaired] | x87vals [--ours] | fpp [--at-orig VA]    floating point diagnostics
       c2.py <addr> imm-why [--value INT] [--json FILE]    explain immediate register allocation
       c2.py <addr> fields [--at VA] [--bundle FILE]    trace field symbols behind x87 operand order
       c2.py <addr> sched | schedwant | force | trace | scratch-trace | inline   inline = MSVC 16.00 symbol events
       c2.py <addr> solve sorts|check|slots [ARGS...]    c2solve, including snapshot and listing for slots
       c2.py <addr> solve x87 [--max-symbols N] [ARGS...]   sorts with x87 fold pairing, local byte weights,
                                                 edit sizes 1..8 and 8 changed symbols across inline expansions
       c2.py <addr> symkeys COMMAND [ARGS...] | slot-search | slot-orig
       c2.py <addr> realize edit|scratch|slots|auto | effectmine mine|query
       c2.py <addr> realize why-scratch [--pick N] [--want REG] [--fresh]   trace the cursor and replay alternatives
       c2.py <addr> realize try-scratch [--pick N] [--dry-run] [--top N] [--out DIR]   test source edits with stock cl
       c2.py <addr> realize try-regs [--src FILE] [--dry-run] [--top N] [--out DIR] [--json FILE]   swapped callee-saved registers
       c2.py <addr> realize try-constants [--at VA] [--src FILE] [--dry-run] [--top N] [--out DIR] [--json FILE]   duplicated x87 constant loads
       c2.py <addr> ehmap [--factory ADDR ...] [--json FILE]    compare EH states with a factory (default: same class's CreateSubTask)
       c2.py <addr> realize try-scopes [--src FILE] [--dry-run] [--top N] [--out DIR]    narrow local lifetimes
       c2.py <addr> realize try-accessors --getters HEADER [--src FILE] [--dry-run] [--top N] [--out DIR]    try inline getters
       c2.py <addr> realize try-lifetimes [--src FILE] [--dry-run] [--top N] [--out DIR] [--json FILE]   reuse vectors or split output pointers
       c2.py <addr> realize try-x87 [--at VA] [--combine | --protect | --pools | --joint | --walk | --inline] [--getters HEADER] [--android-dwarf armv7|arm64] [--src FILE] [--bundle FILE] [--dry-run] [--top N] [--out DIR]
                                                 rank source edits for one x87 swap or combine edits across sites
       c2.py <addr> loadcse | constregs | icount | feshape | framefields | lift | il2c | judge
       c2.py <addr> helpersweep | rwsweep | regroles | sulever
       c2.py <addr> slots [--src FILE] [--explain-target] [--search] [ARGS]     stack-slot colouring vs the original (writes snap.json)
       c2.py <addr> want [--src FILE] [--want W ...]  slotwant: --diag by default, else levers for the wants
       c2.py <addr> what [--snap P] EDIT ...     what-if on the last `slots` snapshot (no compile)
       c2.py <addr> regmap [ARGS]                per-variable registers / x87 st(i) vs the original
       c2.py <addr> regs [--src FILE] [ARGS]     register allocator trace (writes rsnap.json)
       c2.py <addr> scratch [--src FILE] [--steps N] [--brief]   compare scratch picks by IL block.
                                                 Replay up to N edits [--replay] [--beam W] [--anneal I] [--seed S] [--keep-known].
       c2.py <addr> reg-blame VAR [--src FILE] [--depth 2]   each live range of VAR that missed ebx/esi/edi: which
                                                 earlier pop took each missing register while interfering with it,
                                                 its defining IL, then the same for that taker (rsnap.json)
       c2.py <addr> lod-why A B [--src FILE] [--all]   why element A is live at a definition of B (c2lod.py:
                                                 the def site, how A became live there, the path)
       c2.py <addr> layout [--src FILE] [--around SYM|LINE|LO-HI] [--blocks]   block placement per pass, block
                                                 weights (informational: no non-PGO layout pass reads them), the
                                                 FgCodeMotion moves/inversions (c2layout.py)
       c2.py <addr> pas-why A [B] [--src FILE]   which points-at sets hold A (and B) and why: the last
                                                 address-taken block's group becomes every throwing call's source (c2pas.py)
       c2.py <addr> use-audit [--src FILE] [--elided | --off OFF[,OFF] | --elem NAME]   every AddStackElement count
                                                 (always +1) against our listing's refs (c2uses.py)
       c2.py <addr> il [--src FILE] [ARGS]       compiler IL at pass entry; --at PASS[,PASS] and --grep RE filter it
       c2.py <addr> copies [--line N] [--at VA]    unrolled block copies from Lower to emission, vs original global loads
       c2.py <addr> colours [--src FILE] [--col C] [--elem RE] [--min-size N]   every frame colour in final order:
                                                 offset, size, uses, sort key, members, the element that opened
                                                 it and, per older colour it could have joined by size, the
                                                 members that blocked it (live at each other's definition);
                                                 --elem: the same question for any element
       c2.py <addr> slotdiff [--src FILE] [--off -0x28,-0x2c]   per colour: the original's refs to its range, ours,
                                                 c2's uses (fpp_elided = uses our listing lost), sort key, opener,
                                                 status (original offset of its members); --off: the instructions
                                                 and members that disagree at those offsets
       c2.py <addr> slotscore FILE... [-e RE]     per variant file (compiled with the slots trace, in parallel): colours,
                                                 T, elements at the original's offset; -e: rows of the per-element
                                                 ours/original offset table whose name matches RE
       c2.py scan [--min PCT] [--limit N] [--from MATCH_OUT]   non-matching functions >= PCT % (default 90) whose aligned
                                                 code differs only in stack offsets or only in registers

The source file, mangled name and flags come from the function's annotation, as in ./match; the original is
read from the exe. c2scope lives in ~/Projects/c2scope (override: C2SCOPE=...), see its docs/c2/port-1600.md.
Outputs go to build/c2/<addr>/; the scan writes build/c2/scan.tsv. See docs/c2.md for examples and build support.
"""
import os, re, subprocess, sys
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match as M  # noqa: E402
import c2guide  # noqa: E402

C2 = os.path.abspath(os.path.expanduser(os.environ.get("C2SCOPE", "~/Projects/c2scope")))
EXE = os.path.abspath(M.EXE)
FLAGS = M.DEFAULT_FLAGS.split() + ["/I" + d for d in M.include_dirs()]
OUT = os.path.join(M.ROOT, "build", "c2")


def resolve(addr, variant=None, obj=None):
    """(src, mangled name) of the annotated function at addr."""
    import stackmap as SM
    src, target, prefix = SM.find(addr)
    if variant is not None:
        src = variant
    parsed, msgs = M.compile_unit(src, M.DEFAULT_FLAGS, obj=obj)
    if parsed is None:
        sys.exit("\n".join(msgs))
    got = M.extract(addr, parsed, target, prefix, SM.EXE)
    if isinstance(got, str):
        sys.exit(got)
    return src, got[3]["name"]


def native_tools():
    root = Path(C2, "tools")
    if not root.is_dir():
        sys.exit(f"Missing {root}. Set C2SCOPE to the c2scope checkout.")
    tools = {}
    for folder, dirs, files in os.walk(root):
        dirs[:] = [p for p in dirs if not p.startswith((".", "__")) and p != "target"]
        for item in files:
            if item.endswith(".py"):
                path = Path(folder, item)
                name = path.relative_to(root).with_suffix("").as_posix()
                tools[name] = ["uv", "run", "python", str(path)]
    for name in ("rasim", "c2scope"):
        tools[name] = [str(root / "c2rs" / "target" / "release" / name)]
    return tools


def native(tool, args, *, capture=False, gta=False):
    name = tool.removeprefix("tools/").removesuffix(".py")
    cmd = native_tools().get(name)
    if not cmd:
        sys.exit(f"Unknown c2scope tool {tool!r}. Run c2.py list.")
    if len(cmd) == 1 and not os.path.isfile(cmd[0]):
        sys.exit(f"Missing {cmd[0]}. Run cargo build --release --manifest-path {C2}/tools/c2rs/Cargo.toml")
    env = dict(os.environ, C2_BUILD="16.00", GTA_EXE=EXE) if gta else None
    cmd = [*cmd, *args]
    if capture:
        return subprocess.run(cmd, cwd=C2, capture_output=True, text=True, env=env)
    return subprocess.call(cmd, cwd=C2, env=env)


def c2run(tool, *args, capture=False):
    return native(tool, args, capture=capture, gta=True)


def bridge(*args):
    required = "x87vals.py" if args[0] == "x87vals" else "c2solve.py"
    if not (Path(C2) / "tools" / required).is_file():
        sys.exit(f"Missing tools/{required} in {C2}. Set C2SCOPE to a checkout with this tool (see docs/c2.md).")
    helper = os.path.join(M.ROOT, "tools", "c2bridge.py")
    return subprocess.call(["uv", "run", "python", helper, *args], cwd=C2,
                           env=dict(os.environ, C2_BUILD="16.00", GTA_EXE=EXE))


def orig_s(addr, d):
    """The original's disassembly in c2scope's orig.s format (regmap compares against it)."""
    p = os.path.join(d, "orig.s")
    stamp = Path(d, "orig.image")
    image = f"{os.path.realpath(EXE)} {os.stat(EXE).st_mtime_ns}"
    if not os.path.exists(p) or not stamp.exists() or stamp.read_text() != image:
        code = ("import sys; sys.path.insert(0,'tools'); import c2slots; "
                f"open({p!r},'w').write(''.join('%x %s %s\\n'%i for i in c2slots.read_orig(None,{EXE!r},{addr:#x})))")
        subprocess.check_call(["uv", "run", "python", "-c", code], cwd=C2,
                              env=dict(os.environ, C2_BUILD="16.00"))
        stamp.write_text(image)
    return p


def take(args, option):
    """Consume a wrapper option without interpreting native positional arguments."""
    for i, arg in enumerate(args):
        if arg == option:
            if i + 1 == len(args) or args[i+1].startswith("--"):
                sys.exit(f"{option} needs a value")
            del args[i]
            return args.pop(i)
        if arg.startswith(option + "="):
            return args.pop(i).split("=", 1)[1]


def paths(mode, args):
    """Address commands run in c2scope. Keep user-supplied file paths relative to the caller."""
    options = set("--asm --asm-vs --asm-save --asm-ours --orig-src --source --want-src --export "
                  "--keep --from-keep --log --locals --bundle --out -o --directives --write-directives "
                  "--sites-file --batch --match --vs --regmap --json --getters".split())
    if mode == "fpp":
        options.add("--diff")  # il --diff takes pass names
    for i, arg in enumerate(args):
        key, eq, value = arg.partition("=")
        if key in options:
            if not eq:
                if i+1 == len(args) or args[i+1].startswith("--"):
                    sys.exit(f"{key} needs a path")
                value = args[i+1]
            if value != "-":
                args[i if eq else i+1] = (key + eq if eq else "") + os.path.abspath(value)


def raw_at(addr, d, rest):
    variant = take(rest, "--src") if rest and rest[0].split("=")[0] == "--src" else None
    if not rest:
        sys.exit("raw needs a tool name")
    tool, args = rest[0], rest[1:]
    values = {"@dir": d, "@exe": EXE, "@va": f"{addr:x}"}
    for token, name in (("@regs", "rsnap.json"), ("@slots", "snap.json"),
                        ("@scratch", "scratch.json"), ("@target", "scratch_target.json")):
        values[token] = os.path.join(d, name)
    if "@orig" in args:
        values["@orig"] = orig_s(addr, d)
    if {"@src", "@func", "@obj"}.intersection(args):
        obj = os.path.join(d, "source.obj") if "@obj" in args else None
        values["@src"], values["@func"] = resolve(addr, os.path.abspath(variant) if variant else None, obj)
        values["@obj"] = obj
    expanded = []
    for arg in args:
        expanded.extend(FLAGS if arg == "@flags" else [values.get(arg, arg)])
    return native(tool, expanded, gta=True)


def rasim(addr, variant, d, args):
    if not args:
        sys.exit("rasim needs a command. Run c2.py raw rasim for usage.")
    command = args.pop(0)
    given = take(args, "--snap")
    fresh = "--fresh" in args
    if fresh:
        args.remove("--fresh")
    if given and (fresh or variant):
        sys.exit("--snap cannot be combined with --fresh or --src")
    trace = "scratch" if command == "scratch" else "regs"
    snap = os.path.abspath(given) if given else os.path.join(d, "scratch.json" if trace == "scratch" else "rsnap.json")
    if not given and (fresh or variant or not os.path.isfile(snap)):
        if trace == "scratch":
            rc = scratch(addr, variant, d, ["--brief"])
            if rc:
                return rc
        else:
            src, fn = resolve(addr, variant)
            result = c2run("c2trace", "regs", src, "--func", fn, "--export", snap,
                           "--export-only", "--", *FLAGS, capture=True)
            if result.returncode:
                sys.exit(result.stdout[-2000:] + result.stderr[-2000:])
    if not os.path.isfile(snap):
        sys.exit(f"No {trace} snapshot at {snap}")
    if command == "scratch" and "--target" in args:
        i = args.index("--target")
        if i+1 == len(args) or args[i+1].startswith("--"):
            args.insert(i+1, os.path.splitext(snap)[0] + "_target.json")
        else:
            args[i+1] = os.path.abspath(args[i+1])
    if command == "want" and (not args or args[0] == "@regmap"):
        src, fn = resolve(addr, variant)
        result = c2run("c2trace", "regmap", src, "--func", fn, "--asm-vs", orig_s(addr, d),
                       "--asm-func", fn, "--all", "--", *FLAGS, capture=True)
        if result.returncode:
            sys.exit(result.stdout[-2000:] + result.stderr[-2000:])
        path = Path(d, "regmap.txt")
        path.write_text(result.stdout)
        args[:1] = [str(path)]
    elif command == "want":
        args[0] = os.path.abspath(args[0])
    if command == "scratch" and "--want" in args:
        i = args.index("--want")
        if i+1 == len(args):
            sys.exit("--want requires a register map")
        args[i+1] = os.path.abspath(args[i+1])
    return c2run("rasim", command, snap, *args)


def slot_search(addr, variant, d, args, img, solve):
    """Always use a listing and snapshot from the same compile."""
    snap = take(args, "--snap")
    asm = take(args, "--asm")
    if snap or asm:
        if not (snap and asm) or variant:
            sys.exit("Supply both --snap and --asm for replay, or --src for a fresh trace")
        snap = os.path.abspath(snap)
    else:
        src, fn = resolve(addr, variant)
        keep = os.path.join(d, "slot-search")
        snap = os.path.join(keep, "snap.json")
        asm = os.path.join(keep, Path(src).stem + ".asm")
        result = c2run("c2trace", "slots", src, "--func", fn, "--export", snap, "--quiet",
                       "--keep", keep, "--", *FLAGS, capture=True)
        if result.returncode:
            sys.exit(result.stdout[-2000:] + result.stderr[-2000:])
    if solve:
        return bridge("slots", snap, "--asm", asm, *img, *args)
    return c2run("c2slots", "search", snap, "--asm", asm, *img, *args)


SOURCE_TOOLS = {
    "fields": "c2fields", "copies": "c2copy", "imm-why": "immwhy",
    "x87": "c2x87", "x87round": "x87round", "fpp": "c2fpp", "force": "c2force",
    "sched": "c2sched", "schedwant": "schedwant", "trace": "c2trace", "scratch-trace": "c2scratch",
    "inline": "symkeys", "solve": "c2solve", "il2c": "il2c",
    **{name: name for name in "symkeys loadcse constregs icount feshape framefields lift judge "
                              "helpersweep rwsweep regroles sulever realize effectmine".split()},
}


SOURCE_TRIES = ("try-x87", "try-regs", "try-constants", "try-lifetimes", "try-scopes", "try-accessors")

# Android builds both of our bike units into Bike.o on armv7 and arm64.
ANDROID_UNITS = {"BikeControl": "Bike"}


def source_command(mode, addr, d, src, fn, args, img):
    tool = SOURCE_TOOLS[mode]
    before, extra = [], []
    compare = mode in ("copies", "fields", "force", "icount", "lift", "judge", "regroles", "helpersweep", "rwsweep", "solve", "effectmine")
    if mode == "x87round":
        extra = img
    elif mode == "fpp" and "--at-orig" in args:
        extra = ["--orig", f"{addr:x}", "--exe", EXE]
    elif mode == "framefields" and "--orig-src" not in args:
        extra = ["--orig", orig_s(addr, d)]
    elif mode == "schedwant":
        compare = not any(k in args for k in ("--want-src", "--want-lex"))
    elif mode == "inline":
        callee = take(args, "--callee")
        result = c2run(tool, "events", src, "--func", fn, *args, "--", *FLAGS, capture=True)
        if result.stderr:
            sys.stderr.write(result.stderr)
        if result.returncode:
            sys.stdout.write(result.stdout)
            return result.returncode
        print(f"{fn} (symkeys inline events in compiler order)")
        for line in result.stdout.splitlines():
            if re.match(r"\s*\d+ (read inlinee|splice) .*\(call line ", line) and (not callee or callee in line):
                print(line)
        return 0
    elif mode == "il2c":
        before = ["emit"]
    elif mode in ("solve", "symkeys", "realize", "effectmine"):
        if not args:
            sys.exit(f"{mode} needs a subcommand. See docs/c2.md")
        sub = args.pop(0)
        before = [sub]
        if mode == "symkeys":
            compare = sub in ("sites", "levers") and not any(k in args for k in ("--var", "--site", "--sites-file"))
        elif mode == "realize":
            compare = True
            if sub in ("slots", "scratch"):
                before = ["--from", sub]
            elif sub == "auto":
                before = ["--from-rasim", "auto"]
            elif sub != "edit" and sub not in SOURCE_TRIES:
                sys.exit("realize expects edit, slots, scratch, why-scratch, try-scratch, "
                         + ", ".join(SOURCE_TRIES) + " or auto")
    if compare and "--asm-vs" not in args:
        extra += ["--asm-vs", orig_s(addr, d)]
    if compare and mode in ("force", "icount", "regroles", "schedwant") and "--asm-func" not in args:
        extra += ["--asm-func", fn]
    if mode == "solve":
        if sub == "x87":
            sub = "sorts"
            extra += ["--x87-folds", "--byte-weighted"]
            if not any(k == "--max-symbols" or k.startswith("--max-symbols=") for k in args):
                extra += ["--max-symbols", "8"]
            if not any(k == "--n" or k.startswith("--n=") for k in args):
                extra += ["--n", "1,2,3,4,5,6,7,8"]
        if sub not in ("sorts", "check") or (sub == "check" and "--edits" not in args):
            sys.exit("solve expects sorts, x87, slots or check --edits EDITS")
        return bridge("sorts", sub, src, "--func", fn, *extra, *args, "--", *FLAGS)
    return c2run(tool, *before, src, "--func", fn, *extra, *args, "--", *FLAGS)


def scratch_stamp(src, d):
    """A variant or another trace in the address directory can replace just the listing."""
    files = (Path(src), Path(EXE), Path(d, Path(src).stem + ".asm"),
             Path(d, "scratch.json"), Path(d, "scratch_target.json"))
    if all(p.is_file() for p in files):
        return "".join(f"{p.resolve()} {p.stat().st_mtime_ns}\n" for p in files)


def realize_scratch(addr, variant, d, sub, args):
    """Keep the pick IDs, listing and target from the same traced compile."""
    if "--help" in args or "-h" in args:
        return c2run("realize", sub, "--help")
    src = variant
    if not src:
        import stackmap as SM
        src = SM.find(addr)[0]
    snap = Path(d, "scratch.json")
    target = Path(d, "scratch_target.json")
    listing = Path(d, Path(src).stem + ".asm")
    fresh = "--fresh" in args
    if fresh:
        args.remove("--fresh")
    stamp = Path(d, "scratch.source")
    if fresh or not stamp.is_file() or stamp.read_text() != scratch_stamp(src, d):
        rc = scratch(addr, variant, d, ["--brief"], quiet=True)
        if rc:
            return rc
        if not stamp.is_file():
            sys.exit("Scratch trace did not produce a listing, snapshot and aligned target.")
    if sub == "try-scratch":
        args = [*args, "--", *FLAGS]
    return c2run("realize", sub, str(snap), "--target", str(target),
                 "--src", src, "--asm", str(listing), "--asm-vs", orig_s(addr, d), *args)


def task_factories(addr):
    """Suggest annotated CreateSubTask overloads without compiling the caller."""
    factories = {}
    owner = None
    for va, _, target, prefix in M.annotations():
        name = target or prefix or ""
        symbol, _, scope = name.partition("@")
        scope = scope.partition("@@")[0]
        if va == addr:
            owner = scope
            if not owner or owner.startswith("@"):
                return []
        elif symbol == "?CreateSubTask":
            factories.setdefault(scope, []).append(va)
    return factories.get(owner, [])


def ehmap(addr, d, args):
    if "--help" in args or "-h" in args:
        print("GTA option: repeat --factory HEX_ADDRESS to override automatic CreateSubTask lookup.", flush=True)
        return c2run("ehmap", "--help")
    factories = []
    while (value := take(args, "--factory")) is not None:
        try:
            factories.append(int(value, 16))
        except ValueError:
            sys.exit(f"--factory expects a hexadecimal address, got {value!r}")
    paths("ehmap", args)
    inputs = [orig_s(addr, d)]
    for va in dict.fromkeys(factories or task_factories(addr)):
        folder = os.path.join(OUT, f"{va:x}")
        os.makedirs(folder, exist_ok=True)
        inputs.extend(["--factory", orig_s(va, folder)])
    return c2run("ehmap", *inputs, *args)


def one(addr, mode, rest):
    d = os.path.join(OUT, f"{addr:x}")
    os.makedirs(d, exist_ok=True)
    img = ["--image", EXE, "--va", f"{addr:x}"]
    if mode == "raw":
        return raw_at(addr, d, rest)
    if mode == "ehmap":
        return ehmap(addr, d, rest)
    if mode.startswith("c2") and mode[2:] in SOURCE_TOOLS:
        mode = mode[2:]
    if mode == "what":
        snap = take(rest, "--snap") or os.path.join(d, "snap.json")
        return c2run("c2slots.py", "what", os.path.abspath(snap), *rest)
    variant = take(rest, "--src")
    if variant:
        variant = os.path.abspath(variant)
    if mode == "rasim":
        return rasim(addr, variant, d, rest)
    if mode == "slot-orig":
        return c2run("c2slots", "orig", *img, *rest)
    paths(mode, rest)
    if mode == "realize" and rest and rest[0] in SOURCE_TRIES and ("--help" in rest or "-h" in rest):
        if rest[0] == "try-x87":
            print("GTA option: --android-dwarf armv7|arm64 reads the sibling Android object archive.")
        return c2run("realize", rest[0], "--help")
    if mode == "realize" and rest and rest[0] in ("why-scratch", "try-scratch"):
        return realize_scratch(addr, variant, d, rest[0], rest[1:])
    if mode == "slot-search" or (mode == "solve" and rest[:1] == ["slots"]):
        return slot_search(addr, variant, d, rest[1:] if mode == "solve" else rest, img, mode == "solve")
    if mode == "x87round" and "--orig-only" in rest:
        return c2run("x87round", *img, *rest)
    if mode == "x87vals":
        if "--ours" in rest or variant:
            if "--ours" in rest:
                rest.remove("--ours")
            obj = os.path.join(d, "source.obj")
            _, fn = resolve(addr, variant, obj)
            return bridge("x87vals", obj, "--func", fn, *rest)
        return bridge("x87vals", orig_s(addr, d), *rest)
    if mode == "scratch":
        return scratch(addr, variant, d, rest)
    if mode not in SOURCE_TOOLS and mode not in (
            "il", "slots", "want", "regmap", "colours", "layout", "pas-why", "use-audit",
            "lod-why", "reg-blame", "slotdiff", "slotscore", "regs"):
        sys.exit(f"Unknown address command {mode!r}. Run c2.py --help or use raw TOOL.")
    src, fn = resolve(addr, variant)
    if mode == "realize" and rest[:1] == ["try-x87"]:
        arch = take(rest, "--android-dwarf")
        if arch is not None:
            import androidlocals
            import json
            import stackmap
            import tempfile
            if arch not in ("armv7", "arm64") or any(x.split("=")[0] == "--locals" for x in rest):
                sys.exit("choose --android-dwarf armv7 or arm64, or supply --locals separately")
            archive = Path(M.ROOT).parent / "gtasa-android-matching" / "orig" / arch / "pieces.tar.zst"
            try:
                unit = Path(stackmap.find(addr)[0]).stem
                evidence = androidlocals.extract(archive, ANDROID_UNITS.get(unit, unit), fn)
            except (OSError, ValueError) as error:
                sys.exit(f"Android DWARF: {error}")
            with tempfile.TemporaryDirectory(dir=d) as tmp:
                path = Path(tmp).resolve() / "locals.json"
                path.write_text(json.dumps(dict(evidence, arch=arch)))
                return source_command(mode, addr, d, src, fn, [*rest, "--locals", str(path)], img)
    if mode in SOURCE_TOOLS:
        return source_command(mode, addr, d, src, fn, rest, img)
    if mode == "il":
        return c2run("c2trace.py", "il", src, "--func", fn, *rest, "--", *FLAGS)
    if mode == "slots":
        return c2run("c2trace.py", "slots", src, "--func", fn, *img, "--export", os.path.join(d, "snap.json"),
                     *rest, "--", *FLAGS)
    if mode == "want":
        want = rest if "--want" in rest else ["--diag", *rest]
        return c2run("slotwant.py", src, "--func", fn, *img, "--keep", os.path.join(d, "slotwant"), *want,
                     "--", *FLAGS)
    if mode == "regmap":
        return c2run("c2trace.py", "regmap", src, "--func", fn, "--asm-vs", orig_s(addr, d), "--asm-func", fn,
                     *rest, "--", *FLAGS)
    if mode == "colours":
        return colours(addr, src, fn, img, d, rest)
    if mode == "layout":
        return c2run("c2layout.py", src, "--func", fn, *rest, "--asm-vs", orig_s(addr, d), "--", *FLAGS)
    if mode == "pas-why":
        return c2run("c2pas.py", src, "--func", fn, *rest, "--", *FLAGS)
    if mode == "use-audit":
        return c2run("c2uses.py", src, "--func", fn, *rest, "--", *FLAGS)
    if mode == "lod-why":
        return c2run("c2lod.py", src, "--func", fn, *rest, "--", *FLAGS)
    if mode == "reg-blame":
        return reg_blame(src, fn, d, rest, variant is not None)
    if mode == "slotdiff":
        return slotdiff(addr, src, fn, img, d, rest)
    if mode == "slotscore":
        return slotscore(addr, fn, rest)
    if mode == "regs":
        return c2run("c2trace.py", "regs", src, "--func", fn, "--export", os.path.join(d, "rsnap.json"), *rest,
                     "--", *FLAGS)
    sys.exit(__doc__)


def colours(addr, src, fn, img, d, rest):
    """Who opened each stack colour and why its opener could not join an older one (from c2trace's snapshot)."""
    import json
    opt = lambda k, dflt=None: rest[rest.index(k) + 1] if k in rest else dflt
    snap = os.path.join(d, "colours_snap.json")
    r = c2run("c2trace.py", "slots", src, "--func", fn, *img, "--export", snap, "--", *FLAGS, capture=True)
    if r.returncode or not os.path.exists(snap):
        sys.exit(r.stdout[-2000:] + r.stderr[-2000:])
    s = json.load(open(snap))
    el = {int(k): v for k, v in s["elems"].items()}
    cols = s["obs"]["cols"]
    of = {m[0]: c["c"] for c in cols for m in c["members"]}
    size = lambda c: max(el[m[0]]["size"] for m in c["members"])
    uses = lambda c: sum(el[m[0]]["uses"] for m in c["members"])
    name = lambda e: e["name"] or "#%d" % e["idx"]
    minsz = int(opt("--min-size", 1))
    # Tries use creation IDs. The offset events number the same colours in final frame order.
    visits = {v["idx"]: v for v in s["obs"]["run"]}
    visited_at = {e: i for i, e in enumerate(visits)}
    by_creation = {v["res"][1]: of[e] for e, v in visits.items() if v["res"] and e in of}
    if not s["obs"]["undo"]:
        by_creation.update((i, of[e]) for i, e in enumerate(s["params"]) if e in of)
    by_position = {c["c"]: c for c in cols}

    def blockers(e):
        """Size-compatible colours actually tried, with the members present at this visit."""
        out = []
        visit = visits.get(e)
        if visit is None:
            return out
        for kind, made, width in visit["tries"]:
            if width is not None and el[e]["size"] > (width if kind == "p" else 2 * width):
                continue
            if made not in by_creation:
                out.append("    vs creation ID %d: final colour unavailable in trace" % made)
                continue
            c = by_position[by_creation[made]]
            if visit["res"] == [kind, made]:
                reason = "joined"
            else:
                bad = [name(el[m]) for m, _ in c["members"] if visited_at.get(m, -1) < visited_at[e]
                       and (el[e]["never"] or el[m]["never"] or m in (el[e]["lod"] or ()) or e in (el[m]["lod"] or ()))]
                reason = "blocked by " + ", ".join(bad) if bad else "rejected (no recorded live conflict)"
            out.append("    vs c%-2d %5d (%s): %s" % (c["c"], c["base"], name(el[c["members"][0][0]]), reason))
        return out

    if "--elem" in rest:
        pat = re.compile(opt("--elem"))
        for e in sorted(i for i in el if pat.search(name(el[i]))):
            if e not in of:
                continue
            print("%s (size %d, uses %d) in c%d:" % (name(el[e]), el[e]["size"], el[e]["uses"], of[e]))
            print("\n".join(blockers(e)) or "    (no size-compatible colour tried)")
        return
    want = opt("--col")
    print("  c   off size uses   key   n  opener (size, uses)")
    for c in sorted(cols, key=lambda c: -c["base"]):
        if size(c) < minsz or (want is not None and c["c"] != int(want)):
            continue
        op = el[c["members"][0][0]]
        print("%3d %5d %4d %4d %5d %3d  %s (%d, %d)" % (c["c"], c["base"], size(c), uses(c), 1000 * uses(c) // size(c),
                                                     len(c["members"]), name(op), op["size"], op["uses"]))
        if want is not None or "--why" in rest:
            print("\n".join(blockers(op["idx"])) or "    (no size-compatible colour tried)")


def slotdiff(addr, src, fn, img, d, rest):
    """Per stack colour: the original's references to its range, ours, c2's use count (what stackpack sorted by)."""
    import collections, json, stackmap as SM
    snap = os.path.join(d, "snap.json")
    r = c2run("c2trace.py", "slots", src, "--func", fn, *img, "--export", snap, "--quiet", "--", *FLAGS, capture=True)
    if r.returncode or not os.path.exists(snap):
        sys.exit(r.stdout[-2000:] + r.stderr[-2000:])
    s = json.load(open(snap))
    el, lst = s["elems"], s["listing"]
    SM.ADDR, SM.ORIG = addr, SM.orig_bytes(addr)
    _, target, prefix = SM.find(addr)
    a, err = SM.analyse(src, target, prefix, tag="slotdiff")
    if err:
        sys.exit(err)
    ours_sym = SM.our_syms(a)
    disp = lambda ins: [int(x, 16) for x in SM.EBP.findall(ins)]
    orig_refs = collections.Counter(o for _, ins in a["orig"] for o in disp(ins))
    # every aligned instruction pair: original VA, original stack offsets, our listing name, source line
    pairs = []
    for op, i1, i2, j1, j2 in a["sm"].get_opcodes():
        if op == "equal":
            for k in range(i2 - i1):
                _, nm, line = ours_sym.get(j1 + k, (None, None, 0))
                pairs.append((addr + a["orig"][i1 + k][0], a["orig"][i1 + k][1], disp(a["orig"][i1 + k][1]), nm, line))
    lname = lambda m: (lst.get(str(m)) or {}).get("lname")
    where = collections.defaultdict(collections.Counter)  # our listing name -> original offsets it is aligned with
    for _, _, offs, nm, _ in pairs:
        if nm and len(offs) == 1:
            where[nm][offs[0]] += 1
    name = lambda m: el[str(m)]["name"] or lname(m) or "#%d" % m
    rows = []
    for c in s["obs"]["cols"]:
        ms = [m for m, _ in c["members"]]
        size = max(el[str(m)]["size"] for m in ms)
        uses = sum(el[str(m)]["uses"] for m in ms)
        refs = sum((lst.get(str(m)) or {}).get("lrefs") or 0 for m in ms)
        lo = c["base"]
        orefs = sum(n for o, n in orig_refs.items() if lo <= o < lo + size)
        votes = sum((where[lname(m)] for m in ms if lname(m)), collections.Counter())
        top = votes.most_common(1)
        status = "?" if not top else "same" if lo <= top[0][0] < lo + size else "orig -%#x" % -top[0][0]
        rows.append((lo, size, orefs, refs, uses, uses - refs, 1000 * uses // size, name(ms[0]), status, c, ms))
    print(" off      size orig_refs ours_refs c2_uses fpp_elided   key  opener                   status")
    for lo, size, orefs, refs, uses, fpp, key, op, status, c, ms in sorted(rows, key=lambda r: -r[0]):
        print("-%#-8x %4d %9d %9d %7d %10d %5d  %-24s %s" % (-lo, size, orefs, refs, uses, fpp, key, op, status))
    if "--off" not in rest:
        return
    for want in [int(x, 16) for x in rest[rest.index("--off") + 1].split(",")]:
        row = next((r for r in rows if r[0] <= want < r[0] + r[1]), None)
        print("\n## -%#x: %s" % (-want, "our colour c%d at -%#x, %d members" % (row[9]["c"], -row[0], len(row[10]))
                                  if row else "no colour of ours covers it"))
        ours = {lname(m) for m in row[10]} if row else set()
        print("original instructions at -%#x (%d) whose aligned instruction of ours is not in that colour:" % (-want, orig_refs[want]))
        for va, ins, offs, nm, line in pairs:
            if want in offs and nm not in ours:
                print("  %#x  %-40s ours: %s line %s" % (va, ins, nm or "(no stack symbol)", line))
        if row:
            print("members of our colour aligned with another original offset (#idx name uses line: original offsets):")
            for m in row[10]:
                v = where.get(lname(m), collections.Counter())
                if v and set(v) != {want}:
                    print("  #%-4d %-24s %3d  L%-5s %s" % (m, name(m), el[str(m)]["uses"], (lst.get(str(m)) or {}).get("line"),
                                                       ", ".join("-%#x x%d" % (-o, n) for o, n in v.most_common())))


def reg_blame(src, fn, d, rest, fresh):
    """Why a variable missed ebx/esi/edi: per live range, the earlier pops that took each register while
    interfering with it, then the same question for those takers (--depth), with their defining IL."""
    import json
    if not rest or rest[0].startswith("--"):
        sys.exit("reg-blame needs a variable name")
    var, depth = rest[0], int(rest[rest.index("--depth") + 1]) if "--depth" in rest else 2
    snap = os.path.join(d, "rsnap.json")
    if fresh or not os.path.exists(snap) or os.path.getmtime(snap) < os.path.getmtime(src):
        r = c2run("c2trace.py", "regs", src, "--func", fn, "--export", snap, "--", *FLAGS, capture=True)
        if r.returncode:
            sys.exit(r.stdout[-2000:] + r.stderr[-2000:])
    s = json.load(open(snap))
    reg = {int(k): v for k, v in s["regnames"].items()}
    saved = {4, 7, 8}  # ebx, esi, edi
    pops = [p for p in s["pops"] if p["cls"] == 0]
    il = [l for b in s["il"]["blocks"].values() for l in b]

    def defs(name):
        """IL lines that define `name`, and the source local a temp is copied into."""
        me = name if name.startswith("t") and name[1:].isdigit() else "_" + name
        out = [l for l in il if me + ":" in l.split("|", 1)[1].split("<-", 1)[0]]
        out += [l for l in il if me != "_" + name and " mov " in l and
                re.search(r"\| _\w+:\d+ <- %s:" % me, l)]
        return list(dict.fromkeys(out))[:4]

    def ranges(name):
        """(npass, gr) -> {pop or None, last seen avail, ben} for every live range of `name`."""
        out = {}
        for p in pops:
            for nb in (p.get("choice") or {}).get("nbrs", []):
                if nb["name"] == name:
                    out.setdefault((p["npass"], nb["gr"]), dict(pop=None, avail=nb["avail"], ben=nb["ben"], seen=p["pop"]))
                    if out[(p["npass"], nb["gr"])]["pop"] is None:
                        out[(p["npass"], nb["gr"])].update(avail=nb["avail"], seen=p["pop"])
            if p["name"] == name:
                out[(p["npass"], p["gr"])] = dict(pop=p, avail=(p.get("choice") or {}).get("avail"), ben=p["ben"], seen=p["pop"])
        return out

    def takers(npass, gr, r, before):
        return [p for p in pops if p["npass"] == npass and p["reg"] == reg[r] and p["pop"] < before
                and any(nb["gr"] == gr for nb in (p.get("choice") or {}).get("nbrs", []))]

    done, shown = set(), set()

    def blame(name, npass, gr, info, hop):
        ind = "    " * hop
        p = info["pop"]
        got = p["reg"] if p else "never popped (off the list before its turn)"
        avail = info["avail"]
        miss = sorted(saved - set(avail or ()))
        print(f"{ind}{name} [pass {npass}, gr {gr}] -> {got}; ben {info['ben']}"
              + (f", pop {p['pop']} defOrd {p['defOrd']} prio {p['prio']}" if p else "")
              + (f"; avail {','.join(reg[a] for a in avail)}" if avail is not None else "; avail not recorded")
              + (f"; missing {','.join(reg[r] for r in miss)}" if miss else ""))
        if (npass, gr) in done or hop >= depth:
            return
        done.add((npass, gr))
        # popped with a choice: the registers gone at its turn; never popped / spilled: every one a neighbour took
        for r in miss if p and avail is not None else sorted(saved):
            for t in takers(npass, gr, r, p["pop"] if p else 1 << 30):
                print(f"{ind}  {reg[r]} taken by pop {t['pop']} {t['name']} (defOrd {t['defOrd']}, ben {t['ben']}, prio {t['prio']})"
                      + (" (above)" if t["pop"] in shown else ""))
                if t["pop"] in shown:
                    continue
                shown.add(t["pop"])
                for l in defs(t["name"]):
                    print(f"{ind}    IL {l.split('|', 1)[0].split()[2]}: {l.split('|', 1)[1].strip()}")
                if saved - set(t["choice"]["avail"]):  # it could have had another one: why not
                    blame(t["name"], npass, t["gr"], dict(pop=t, avail=t["choice"]["avail"], ben=t["ben"]), hop + 1)
    for m in s.get("missing", []):
        if m["name"] == var:
            print(f"{var}: {m['reason']}")
    rs = ranges(var)
    if not rs:
        sys.exit(f"{var}: no live range in {os.path.relpath(snap, M.ROOT)}")
    for (npass, gr), info in sorted(rs.items(), key=lambda kv: (kv[0][0], kv[1]["seen"])):
        p = info["pop"]
        if p and p["reg"] in ("ebx", "esi", "edi"):
            continue  # got a callee-saved register: nothing to blame
        blame(var, npass, gr, info, 0)


def slotscore(addr, fn, rest):
    import concurrent.futures, tempfile
    pat = None
    if "-e" in rest:
        k = rest.index("-e")
        pat, rest = re.compile(rest[k + 1]), rest[:k] + rest[k + 2:]

    def one(path):
        with tempfile.TemporaryDirectory() as tmp:
            r = c2run("c2trace.py", "slots", os.path.abspath(path), "--func", fn, "--image", EXE, "--va", f"{addr:x}",
                      "--export", os.path.join(tmp, "snap.json"), "--", *FLAGS, capture=True)
        t = r.stdout
        col = re.search(r"(\d+) colours, T=(\d+)", t)
        at = re.search(r"(\d+) of (\d+) elements seen in both are at the original's offset", t)
        rows = []
        if pat and "## ours against" in t:
            for l in t.split("## ours against", 1)[1].splitlines():
                f = l.split()
                if len(f) >= 5 and pat.search(f[0]):
                    rows.append(f"[{f[0]} u{f[2]} {f[3]}->{f[4]}]")
        head = (f"{col.group(1)} colours T={col.group(2)}" if col else "no trace") + \
            (f" | {at.group(1)} of {at.group(2)} at orig" if at else "")
        return f"{head} | {os.path.relpath(path)} {' '.join(rows)}"
    with concurrent.futures.ThreadPoolExecutor(6) as ex:
        for line in ex.map(one, rest):
            print(line)


def classify(orig, ours):
    """Counts of aligned instruction pairs: identical, stack offset only, other operand; plus unaligned."""
    import difflib, stackmap as SM
    raw = lambda s: re.sub(r"0x[0-9a-f]{5,}", "A", re.sub(r"^(j\w+|call|loop\w*)\s+0x[0-9a-f]+$", r"\1 T", s))
    sm = difflib.SequenceMatcher(None, [i.split()[0] for _, i in orig], [i.split()[0] for _, i in ours],
                                 autojunk=False)
    c = dict(same=0, stack=0, other=0, unaligned=0)
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op != "equal":
            c["unaligned"] += max(i2 - i1, j2 - j1)
            continue
        for k in range(i2 - i1):
            x, y = raw(orig[i1 + k][1]), raw(ours[j1 + k][1])
            if x == y:
                c["same"] += 1
            elif SM.EBP.sub("S", x) == SM.EBP.sub("S", y):
                c["stack"] += 1
            else:
                c["other"] += 1
    return c


def scan(args):
    import stackmap as SM
    lo = float(args[args.index("--min") + 1]) if "--min" in args else 90.0
    limit = int(args[args.index("--limit") + 1]) if "--limit" in args else 0
    exe = open(EXE, "rb").read()
    found = {a: (s, t, p) for a, s, t, p in M.annotations()}
    if "--from" in args:  # a saved `./match > FILE` (a full run takes minutes)
        text = open(args[args.index("--from") + 1]).read()
    else:
        text = subprocess.run([os.path.join(M.ROOT, "match")], cwd=M.ROOT, capture_output=True, text=True).stdout
    cands = []
    for l in text.splitlines():
        m = re.match(r"(0x[0-9a-f]+)\s+([\d.]+)%", l)
        if m and lo <= float(m.group(2)) < 100 and int(m.group(1), 16) in found:
            cands.append((int(m.group(1), 16), float(m.group(2))))
    cands = sorted(set(cands), key=lambda x: -x[1])[:limit or None]
    rows = []
    for addr, pct in cands:
        src, target, prefix = found[addr]
        parsed, _ = M.compile_unit(src, M.DEFAULT_FLAGS)  # cached per unit
        got = M.extract(addr, parsed, target, prefix, exe) if parsed else "compile error"
        if isinstance(got, str):
            continue
        mine, theirs = bytes(got[0]), bytes(got[1])
        c = classify(SM.disasm(theirs), SM.disasm(mine))
        kind = ("stack" if c["stack"] and not c["other"] and not c["unaligned"] else
                "regs" if c["other"] and not c["stack"] and not c["unaligned"] else
                "mixed" if not c["unaligned"] else "shape")
        rows.append((addr, pct, kind, c, os.path.relpath(src, M.ROOT), got[3]["name"]))
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, "scan.tsv"), "w") as f:
        f.write("addr\tpct\tkind\tsame\tstack\tother\tunaligned\tsrc\tname\n")
        for addr, pct, kind, c, src, name in rows:
            f.write(f"{addr:#x}\t{pct}\t{kind}\t{c['same']}\t{c['stack']}\t{c['other']}\t{c['unaligned']}\t{src}\t{name}\n")
    from collections import Counter
    print(f"{len(rows)} non-matching functions >= {lo}%:", dict(Counter(k for _, _, k, *_ in rows)))
    for addr, pct, kind, c, src, name in rows:
        if kind in ("stack", "regs"):
            print(f"  {addr:#x} {pct:5.1f}% {kind:5s} stack {c['stack']:3d} other {c['other']:3d}  {src}  {name}")
    print(f"-> {os.path.relpath(os.path.join(OUT, 'scan.tsv'), M.ROOT)}  (then: tools/c2.py <addr> slots --search / regmap)")


def scratch(addr, variant, d, rest, *, quiet=False):
    """Rank changes in compiler pick order. Each replay includes the previous edits."""
    import argparse
    import scratchsearch
    parser = argparse.ArgumentParser(description=scratch.__doc__)
    parser.add_argument("--steps", type=int, default=0, help="maximum cumulative edits")
    parser.add_argument("--brief", action="store_true")
    parser.add_argument("--replay", action="store_true", help="reuse the last scratch trace without compiling")
    parser.add_argument("--beam", type=int, default=1, help="states retained at each depth (1 = greedy)")
    parser.add_argument("--anneal", type=int, default=0, help="refinement iterations after beam search")
    parser.add_argument("--seed", type=int, default=1)
    parser.add_argument("--keep-known", action="store_true", help="never drop a pick with a known target")
    args = parser.parse_args(rest)
    if args.steps < 0 or args.anneal < 0 or args.beam < 1:
        parser.error("require --steps >= 0, --anneal >= 0 and --beam >= 1")
    if not args.steps and (args.replay or args.anneal or args.beam > 1 or args.keep_known):
        parser.error("search requires --steps N with N > 0")
    snap = os.path.join(d, "scratch.json")
    target = os.path.join(d, "scratch_target.json")
    if args.replay:
        if variant:
            parser.error("--replay cannot be combined with --src")
    else:
        src, fn = resolve(addr, variant, os.path.join(d, "source.obj") if variant else None)
        if os.path.exists(target):
            os.remove(target)  # Never replay a previous compile if alignment failed.
        rc = c2run("c2scratch.py", src, "--func", fn, "--phase", orig_s(addr, d), "--by", "block",
                   "--export", snap, "--keep", d, *(["--brief"] if args.brief else []), "--", *FLAGS,
                   capture=quiet)
        if quiet:
            if rc.returncode or not os.path.isfile(target):
                sys.stderr.write(rc.stdout)
            sys.stderr.write(rc.stderr)
            rc = rc.returncode
        stamp = Path(d, "scratch.source")
        stamp.unlink(missing_ok=True)
        if not rc and (identity := scratch_stamp(src, d)):
            stamp.write_text(identity)
        if rc or not args.steps:
            return rc
    if not all(map(os.path.isfile, (snap, target))):
        parser.error("missing scratch trace or target; run scratch without --replay first")
    rasim = os.path.join(C2, "tools", "c2rs", "target", "release", "rasim")
    try:
        scratchsearch.run(rasim, snap, target, args)
    except ValueError as exc:
        sys.exit(str(exc))
    return 0


def main():
    a = sys.argv[1:]
    if not a or a[0] in ("-h", "--help"):
        print(c2guide.HELP)
        return 0
    if a[0] == "--help-all":
        print(__doc__)
        return 0
    if a[0] == "find":
        return c2guide.find(a[1:])
    if a[0] == "list":
        print(f"Native tools in {C2} (c2.py raw TOOL ...)")
        for name, cmd in sorted(native_tools().items()):
            print(name + (" (unbuilt)" if len(cmd) == 1 and not os.path.isfile(cmd[0]) else ""))
        return 0
    if a[0] == "raw":
        if len(a) < 2:
            sys.exit("raw needs a tool name. Run c2.py list.")
        return native(a[1], a[2:])
    if a[0] == "scan":
        return scan(a[1:])
    try:
        addr = int(a[0], 16)
    except ValueError:
        sys.exit(f"Expected a hexadecimal address, got {a[0]!r}. Run c2.py --help.")
    if len(a) == 1:
        import score
        return score.diagnose(addr)
    return one(addr, a[1], a[2:])


if __name__ == "__main__":
    sys.exit(main())
