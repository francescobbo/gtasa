#!/usr/bin/env python3
"""./next: build our exe, run it in the game folder, report the first missing function.

Copies build/exe/gta-sa-decomp.exe to ~/Projects/gta-sa/ (override: GTA_DIR), runs it under
Wine, then reads gta-sa-decomp.log there. See docs/exe-build.md.
"""
import argparse, bisect, os, re, shutil, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build_path import executable_build_dir  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
B = executable_build_dir(ROOT)
GAME = os.path.expanduser(os.environ.get("GTA_DIR", "~/Projects/gta-sa"))
NAME = "gta-sa-decomp"
REGIONS = [(0x401000, 0x77d704, "game code"), (0x77d704, 0x7986b0, "platform layer (no frame pointers)"),
           (0x7986b0, 0x7f5b85, "D3DX"), (0x7f5b85, 0x840ca0, "libpng/zlib"),
           (0x841eb0, 0x852efd, "QuickTime glue + CPU detection"), (0x85325f, 0x883308, "CRT"),
           (0x883308, 0x89df32, ".text$x/yc/yd: EH funclets, static initializers/atexit dtors"),
           (0x89f000, 0x89f451, "_rwcseg")]


def load_map():
    syms = []
    for l in open(os.path.join(B, NAME + ".map"), errors="replace"):
        m = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)", l)
        if m and int(m.group(2), 16):
            syms.append((int(m.group(2), 16), m.group(1), m.group(3)))
    syms.sort()
    return syms


def main():
    parser = argparse.ArgumentParser(description="Build and run the reconstructed GTA SA executable.")
    parser.add_argument("--no-build", action="store_true", help="reuse the last build")
    parser.add_argument("--timeout", type=int, metavar="SEC", help="stop Wine after SEC seconds (default: 60 with watchdog enabled)")
    parser.add_argument("--no-watchdog", action="store_true", help="disable the game watchdog and the default timeout")
    parser.add_argument("--fpe", action="store_true",
                        help="trap the first x87 invalid operation (a NaN being made) during play: CRASH c0000090 + FPU fault")
    args = parser.parse_args()
    timeout = args.timeout
    if timeout is None and not args.no_watchdog:
        timeout = 60
    if not args.no_build:
        sys.stdout.flush()
        # build output goes straight to the terminal: a long rebuild or a wait for the build lock shows as it happens
        r = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "exe", "build.py")],
                           stderr=subprocess.PIPE, text=True)
        if r.returncode:
            sys.exit("BUILD FAILED (nothing run)\n" + r.stderr)
    exe, log = os.path.join(GAME, NAME + ".exe"), os.path.join(GAME, NAME + ".log")
    shutil.copy(os.path.join(B, NAME + ".exe"), exe)
    if os.path.exists(log):
        os.remove(log)
    env = dict(os.environ, WINEDLLOVERRIDES=os.environ.get("WINEDLLOVERRIDES", "d3d9=n"),
               WINEPREFIX=os.path.join(GAME, "prefix"), WINEDEBUG=os.environ.get("WINEDEBUG", "-all"))
    if args.no_watchdog:
        env.pop("GTA_WATCHDOG", None)
    else:
        env["GTA_WATCHDOG"] = str(max(5, timeout - 10))
    if args.fpe:
        env["GTA_FPE"] = "1"
    env.setdefault("GTA_STALL", "10")  # a freeze in play (no frame for 10 s) is logged as HANG
    for l in open(os.path.join(B, NAME + ".map"), errors="replace"):  # player infos for the STATE log
        if "?gCurrentPlayer_c100bc@@3EA " in l:
            env["GTA_STATE"] = "%x" % (int(l.split()[2], 16) - 0xc100bc + 0xc100d0)
            break
    print(f"run (timeout {timeout}s)" if timeout is not None else "run (no timeout)", flush=True)
    try:
        r = subprocess.run(["wine", NAME + ".exe"], cwd=GAME, env=env, capture_output=True, text=True, errors="replace",
                           timeout=timeout)
        status = f"exit code {r.returncode:#x}"
        if "WINEDEBUG" in os.environ:  # wine's trace goes to build/wine.log
            open(os.path.join(ROOT, "build", "wine.log"), "w").write(r.stderr)
    except subprocess.TimeoutExpired:
        status = f"TIMEOUT after {timeout}s (killed)"
    finally:
        subprocess.run(["wineserver", "-k"], env=env, capture_output=True)

    syms = load_map()
    addrs = [s[0] for s in syms]
    ours = {}
    for l in open(os.path.join(B, "ours.tsv")):
        a, n = l.split()
        ours[n] = int(a, 16)
    stubs = {}
    for l in open(os.path.join(B, "symbols.tsv")):
        a, size, names = l.rstrip("\n").split("\t")
        stubs[int(a, 16)] = (size, names)

    def sym(a):
        i = bisect.bisect_right(addrs, a) - 1
        if i < 0 or a >= 0x10000000:  # outside our image (Wine DLLs)
            return f"{a:#x}"
        base, name, obj = syms[i]
        o = f"  (original {ours[name] + a - base:#x})" if name in ours else ""
        return f"{a:#x} {name}+{a - base:#x} [{obj}]{o}"

    def context(a):
        region = next((r for lo, hi, r in REGIONS if lo <= a < hi), "?")
        size, names = stubs.get(a, ("", ""))
        row = ""
        for l in open(os.path.join(ROOT, "units.txt")):
            f = l.split()
            if len(f) >= 2 and re.fullmatch(r"[0-9a-f]{8}", f[0]) and int(f[0], 16) <= a < int(f[1], 16):
                row = l.rstrip()
        return [f"  region: {region}", f"  ghidra size: {size or '?'}" + (f", our names: {names}" if names else ""),
                f"  units.txt: {row or '-'}"]

    lines = open(log, errors="replace").read().splitlines() if os.path.exists(log) else []
    print(status)
    if not lines:
        print("no log written")
        return 2
    skipped = [l.split()[1] for l in lines if l.startswith("SKIPINIT")]
    for l in lines:
        f = l.split()
        if f[0] == "MISSING":
            a = int(f[1], 16)
            print(f"MISSING {a:#x}" + (f" {' '.join(f[2:])}" if len(f) > 2 else "")
                  + ("" if a else "  (no address known: name-only stub)"))
            print("\n".join(context(a)))
        elif f[0] == "CRASH":
            print(l)
            print("  at " + sym(int(f[3], 16)))
        elif f[0] == "HANG":
            print(l + "  (watchdog: still running after GTA_WATCHDOG seconds)")
            print("  at " + sym(int(f[2], 16)))
        elif f[0] == "CALLER":
            print("  called from " + sym(int(f[1], 16)))
        elif f[0] == "FRAME":
            print("    " + sym(int(f[1], 16)))
        elif f[0] == "ECXOBJ":  # dwords at ecx; the first is the vtable when ecx is an object
            print(f"  ecx object: {' '.join(f[1:])} (vtable? {sym(int(f[1], 16))})")
        elif f[0] in ("REGS", "REGOBJ"):  # callee-saved registers at the crash (and what they point to)
            print("  " + l)
        elif f[0] == "MODULE":
            print("  in " + l[7:])
        elif f[0] == "STACK":  # stack scan: dwords into our image near ESP, not all are return addresses
            print(f"    stack {f[1]}: " + sym(int(f[2], 16)))
        elif f[0].startswith("FIRST_"):  # build.py MARKS: label addr ms
            print(f"MILESTONE {f[0]} at {f[2] if len(f) > 2 else '?'} ms (call of {sym(int(f[1], 16))})")
        elif f[0] == "MARKCOUNT":
            print(f"  {f[1]} counted {f[2]} (frames) by {f[3]} ms")
    states = [l for l in lines if l.startswith("STATE ")]
    if states:
        print("last " + states[-1])
    if skipped:
        print(f"{len(skipped)} original static initializers skipped (not implemented), first {skipped[0]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
