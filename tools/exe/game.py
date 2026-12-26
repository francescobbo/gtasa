#!/usr/bin/env python3
"""./game: build our exe. ./game run: build it, run it, and report a crash or a freeze.

The exe stays in build/exe/ and runs from there, with the game folder (GTA_DIR, default ~/Projects/gta-sa) as
the working directory. `--to DIR` copies it to DIR; with `run`, DIR is then the game folder. docs/exe-build.md.
"""
import argparse, bisect, os, re, shutil, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build_path import executable_build_dir  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
NAME = "gta-sa-decomp"


def load_map(B):
    syms = []
    for l in open(os.path.join(B, NAME + ".map"), errors="replace"):
        m = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)", l)
        if m and int(m.group(2), 16):
            syms.append((int(m.group(2), 16), m.group(1), m.group(3)))
    syms.sort()
    return syms


def main():
    parser = argparse.ArgumentParser(prog="./game", description="Build the reconstructed GTA SA executable, and run it.")
    parser.add_argument("action", nargs="?", choices=["build", "run"], default="build")
    parser.add_argument("--to", metavar="DIR", help="copy the exe to DIR (with run: play from there)")
    parser.add_argument("--no-build", action="store_true", help="use the last build")
    parser.add_argument("--timeout", type=int, metavar="SEC", help="run: stop the game after SEC seconds and report where it was")
    parser.add_argument("--fpe", action="store_true",
                        help="run: trap the first x87 invalid operation (a NaN being made): CRASH c0000090 + FPU fault")
    args = parser.parse_args()
    B = executable_build_dir(ROOT)
    game = os.path.abspath(os.path.expanduser(args.to or os.environ.get("GTA_DIR", "~/Projects/gta-sa")))
    if args.to and not os.path.isdir(game):
        sys.exit(f"--to {args.to}: no such folder")
    if args.action == "run" and not os.path.isdir(os.path.join(game, "models")):
        sys.exit(f"{game} is not the game folder (no models/): set GTA_DIR or use --to")
    if not args.no_build:
        sys.stdout.flush()
        # build output goes straight to the terminal: a long rebuild or a wait for the build lock shows as it happens
        r = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "exe", "build.py")],
                           stderr=subprocess.PIPE, text=True)
        if r.returncode:
            sys.exit("BUILD FAILED\n" + r.stderr)
    exe = os.path.join(B, NAME + ".exe")
    if not os.path.exists(exe):
        sys.exit(f"no {exe}: build it first")
    if args.to:
        exe = shutil.copy(exe, game)
        print("copied to", exe)
    if args.action == "build":
        return 0
    if not args.to:  # Wine looks for a native d3d9.dll next to the exe, not in the working directory
        link, native = os.path.join(B, "d3d9.dll"), os.path.join(game, "d3d9.dll")
        if os.path.islink(link):
            os.remove(link)
        if os.path.exists(native):
            os.symlink(native, link)
    log = os.path.splitext(exe)[0] + ".log"
    if os.path.exists(log):
        os.remove(log)
    env = dict(os.environ, WINEDLLOVERRIDES=os.environ.get("WINEDLLOVERRIDES", "d3d9=n"),
               WINEPREFIX=os.path.join(game, "prefix"), WINEDEBUG=os.environ.get("WINEDEBUG", "-all"))
    if args.timeout:  # the game reports where it is shortly before it is stopped
        env["GTA_WATCHDOG"] = str(max(5, args.timeout - 10))
    else:
        env.pop("GTA_WATCHDOG", None)
    if args.fpe:
        env["GTA_FPE"] = "1"
    env.setdefault("GTA_STALL", "10")  # a freeze in play (no frame for 10 s) is logged as HANG
    for l in open(os.path.join(B, NAME + ".map"), errors="replace"):  # player infos for the STATE log
        if " ?gPlayerInfos@@3P" in l:
            env["GTA_STATE"] = l.split()[2]
            break
    print(f"run in {game}" + (f" (stops after {args.timeout}s)" if args.timeout else ""), flush=True)
    try:
        r = subprocess.run(["wine", exe], cwd=game, env=env, capture_output=True, text=True, errors="replace",
                           timeout=args.timeout)
        status = f"exit code {r.returncode:#x}"
        if "WINEDEBUG" in os.environ:  # wine's trace goes to build/wine.log
            open(os.path.join(ROOT, "build", "wine.log"), "w").write(r.stderr)
    except subprocess.TimeoutExpired:
        status = f"stopped after {args.timeout}s"
    finally:
        subprocess.run(["wineserver", "-k"], env=env, capture_output=True)

    syms = load_map(B)
    addrs = [s[0] for s in syms]
    ours = {}
    for l in open(os.path.join(B, "ours.tsv")):
        a, n = l.split()
        ours[n] = int(a, 16)

    def sym(a):
        i = bisect.bisect_right(addrs, a) - 1
        if i < 0 or a >= 0x10000000:  # outside our image (Wine DLLs)
            return f"{a:#x}"
        base, name, obj = syms[i]
        o = f"  (original {ours[name] + a - base:#x})" if name in ours else ""
        return f"{a:#x} {name}+{a - base:#x} [{obj}]{o}"

    lines = open(log, errors="replace").read().splitlines() if os.path.exists(log) else []
    print(status)
    if not lines:
        print("no log written")
        return 2
    for l in lines:
        f = l.split()
        if f[0] == "CRASH":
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
    return 0


if __name__ == "__main__":
    sys.exit(main())
