#!/usr/bin/env python3
"""Build our own gta-sa-decomp.exe from src/, third_party/ and the library objects of tools/extract_libs.py.
Run it through ./game; docs/exe-build.md explains it.

Outputs in build/exe/: obj/*.obj, gta-sa-decomp.exe and .map, ours.tsv (original address -> our symbol, for the
crash reports), link.rsp (the linker's command line).
"""
import collections, glob, os, shutil, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import match, relocs  # noqa: E402
from build_path import executable_build_dir  # noqa: E402
from object_selection import select_comdats  # noqa: E402
from original import Coff, DIR32, LIB_DIR  # noqa: E402

ROOT = match.ROOT
B = executable_build_dir(ROOT)
OBJ = os.path.join(B, "obj")
LINK = os.path.join(ROOT, "tools", "exe", "link")
EXE_NAME = "gta-sa-decomp.exe"
FLAGS = match.DEFAULT_FLAGS
win = match.win
# d3dx9 and dinput8 come from the DirectX 9.0 SDK. Not Xinput.lib: that is xinput9_1_0, the game imports xinput1_3.
LIBS = ["d3dx9", "kernel32", "user32", "gdi32", "advapi32", "ole32", "oleaut32", "shell32", "winmm",
        "dsound", "dinput8", "d3d9", "ws2_32", "uuid", "version"]
# DLLs that no SDK here has an import library for: what the game uses of them.
DLLS = {"vorbisfile": ["ov_clear", "ov_info", "ov_open_callbacks", "ov_read", "ov_time_seek_page", "ov_time_tell",
                       "ov_time_total"],
        "xinput1_3": ["XInputGetState@8 @2 NONAME"],
        "eax": ["EAXDirectSoundCreate8@12 @6 NONAME"],
        "ddraw": ["DirectDrawCreateEx@16"]}
EXTRACTED = ["renderware.obj", "quicktime.obj", "gta.res"]  # tools/extract_libs.py
SECOND_NAMES = os.path.join(ROOT, "tools", "exe", "second_names.txt")
# third_party folders the exe leaves out; ./match still builds them. Nothing in the game calls the dongle library.
NOT_LINKED = ("hasp",)
# Functions whose calls runtime.c watches: the first call logs the label.
MARKS = {0x56b890: "FIRST_FRAME",  # first in-game world render (0x54ecc0, fade not full)
         0x637290: "FIRST_PRESENT@FIRST_FRAME#2",  # second frame-end call after FIRST_FRAME; then counts frames
         0x5cac20: "FIRST_CUTSCENE_CLEANUP",
         0x708a20: "FIRST_TRAIN_CONTROL"}


# ---------------------------------------------------------------- compile


_lock = None


def newest(files):
    return max((os.path.getmtime(f) for f in files if os.path.exists(f)), default=0)


def unit_dependencies(units):
    """{source: headers it includes}, from `clang -MM`, kept next to the object (.d) until one of them changes. Where
    clang cannot tell (assembly, third_party): every header of ours."""
    every = [h for d in ("include", "src") for h in glob.glob(os.path.join(ROOT, d, "**", "*.[hi]*"), recursive=True)]

    def one(unit):
        src, obj = unit
        if not src.endswith(".cpp") or os.sep + "third_party" + os.sep in src:
            return src, every
        path = os.path.splitext(obj)[0] + ".d"
        if os.path.exists(path):
            files = open(path).read().split("\n")
            if all(map(os.path.exists, files)) and os.path.getmtime(path) > newest([src] + files):
                return src, files
        r = subprocess.run(clangdb.flags() + ["-MM", "-MG", src], capture_output=True, text=True, cwd=ROOT)
        if r.returncode:
            return src, every
        files = [os.path.join(ROOT, f) for f in r.stdout.replace("\\\n", " ").split(":", 1)[1].split()]
        with open(path, "w") as f:
            f.write("\n".join(files))
        return src, files
    os.makedirs(OBJ, exist_ok=True)
    import clangdb
    clangdb.write_db()
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        return dict(ex.map(one, units))


def lock_holder(path):
    """Who holds the flock on path (lslocks), for the waiting message."""
    if not shutil.which("lslocks"):  # Linux only (util-linux); macOS has no equivalent
        return "another build.py / declcheck.py run"
    r = subprocess.run(["lslocks", "-n", "-o", "PID,PATH"], capture_output=True, text=True)
    for line in r.stdout.splitlines():
        f = line.split(None, 1)
        if len(f) == 2 and f[1].strip() == os.path.realpath(path) and f[0] != str(os.getpid()):
            try:
                cmd = open(f"/proc/{f[0]}/cmdline", "rb").read().replace(b"\0", b" ").decode().strip()
            except OSError:
                cmd = "?"
            return f"pid {f[0]} ({cmd[:120]})"
    return "another build.py / declcheck run"


def compile_units():
    """Compile what changed. -> [(source, object)], [(source, compiler messages)] of the failures"""
    global _lock
    os.makedirs(OBJ, exist_ok=True)
    if _lock is None:  # concurrent build.py / declcheck runs share build/exe/obj: one at a time, held until exit
        import fcntl
        _lock = open(os.path.join(OBJ, ".lock"), "w")
        try:
            fcntl.flock(_lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            print(f"  waiting for the build lock: {lock_holder(_lock.name)}", flush=True)
            fcntl.flock(_lock, fcntl.LOCK_EX)
    # one persistent wineserver for the compiler prefix (not the game's): ~8x faster cl starts
    subprocess.run(["wineserver", "-p600"], env=dict(os.environ, WINEPREFIX=os.path.join(ROOT, "prefix")),
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)  # a capture pipe would be held open by the daemon
    # boot the prefix (services.exe etc.) with no pipes: started by the first cl they would keep its capture pipe open forever
    # (some installs have no `wineboot` link: use `wine wineboot`)
    subprocess.run(["wineboot", "-u"] if shutil.which("wineboot") else ["wine", "wineboot", "-u"],
                   env=dict(os.environ, WINEPREFIX=os.path.join(ROOT, "prefix"), WINEDEBUG="-all"),
                   stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    srcs = sorted(f for d in match.SRC_DIRS for f in glob.glob(os.path.join(d, "**", "*"), recursive=True)
                  if f.endswith((".c", ".cpp", ".asm")) and not any(os.sep + n + os.sep in f for n in NOT_LINKED))
    units = [(s, os.path.join(OBJ, os.path.splitext(os.path.relpath(s, os.path.join(ROOT, "src")).replace(".." + os.sep, "")
                                                    .replace(os.sep, "_"))[0] + ".obj")) for s in srcs]
    inputs = unit_dependencies(units)
    stale = [(s, o) for s, o in units if not os.path.exists(o) or os.path.getmtime(o) < newest([s] + inputs[s])]
    failed = []
    if stale:
        print(f"  compiling {len(stale)} stale unit(s)", flush=True)

    def one(u):  # each cl writes its own .obj, so units compile in parallel
        src, obj = u
        # Keep the Wine bring-up workaround out of the byte-matching build.
        flags = FLAGS
        if src == os.path.join(ROOT, "src", "streaming", "CdStream.cpp"):
            flags += " /DGTA_WINE_CDSTREAM_WORKAROUND"
        parsed, msgs = match.compile_unit(src, flags, obj=obj)
        print("  cl", os.path.relpath(src, ROOT), "" if parsed is not None else "FAILED", flush=True)
        return src, obj, parsed is not None, msgs
    bad = set()
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        for src, obj, ok, msgs in ex.map(one, stale):
            if not ok:
                failed.append((src, msgs))
                bad.add(src)
                if os.path.exists(obj):
                    os.remove(obj)
    objs = [(s, o) for s, o in units if s not in bad]
    return objs, failed


def obj_info(path):
    with open(path, "rb") as f:
        data = f.read()
    secs, _ = match.coff(data)
    syms = relocs.obj_symbols(data)
    return data, secs, syms


def our_functions(objs, info):
    """original address -> our external symbol, for annotated functions."""
    out, by_name, objects = {}, {}, dict(objs)
    for addr, src, target, prefix in match.annotations():
        obj = objects.get(src)
        if not obj:
            continue
        data, secs, syms = info[obj]
        cands = [s for s in syms.values() if s["func"] and s["sec"] > 0 and s["cls"] == 2 and
                 (s["name"] == target if target else prefix and s["name"].startswith(prefix))]
        if len({s["name"] for s in cands}) == 1:
            out[addr] = cands[0]["name"]
            by_name[cands[0]["name"]] = addr
    return out, by_name


# ---------------------------------------------------------------- link


def find_lib(name):
    # DirectX 9.0 SDK first: its dinput8.lib has the data-format tables in .text, as the original
    for d in (os.path.join(ROOT, "msvc-dx9sdk", "Lib"), os.path.join(ROOT, "msvc", "lib"), os.path.join(ROOT, "msvc", "winsdk", "Lib")):
        if not os.path.isdir(d):
            continue
        for f in os.listdir(d):
            if f.lower() == name.lower() + ".lib":
                return os.path.join(d, f)
    sys.exit(f"{name}.lib not found: see docs/setup.md")


def undecorate_stdcall(lib):
    """Short import objects for `name@N` get IMPORT_OBJECT_NAME_UNDECORATE, so the DLL is asked for
    `name` (lib /DEF keeps the decoration otherwise)."""
    d = bytearray(open(lib, "rb").read())
    p = 8
    while p + 60 <= len(d):
        size = int(d[p + 48:p + 58])
        m = p + 60
        if d[m:m + 4] == b"\0\0\xff\xff":
            typ = struct.unpack_from("<H", d, m + 18)[0]
            name = bytes(d[m + 20:m + 20 + size - 20]).split(b"\0")[0]
            if (typ >> 2) & 7 in (1, 2) and b"@" in name:  # by name (NAME or NO_PREFIX), decorated
                struct.pack_into("<H", d, m + 18, (typ & ~0x1c) | (3 << 2))
        p = m + size + (size & 1)
    open(lib, "wb").write(d)


def import_library(dll, names):
    path = os.path.join(B, dll + ".lib")
    if not os.path.exists(path) or os.path.getmtime(path) < os.path.getmtime(__file__):
        definition = os.path.join(B, dll + ".def")
        with open(definition, "w") as f:
            f.write("\n".join([f"LIBRARY {dll}.dll", "EXPORTS"] + ["  " + n for n in names]) + "\n")
        subprocess.run([LINK, "/lib", "/nologo", "/machine:x86", "/def:" + win(definition), "/out:" + win(path)],
                       check=True, stdout=subprocess.DEVNULL)
        undecorate_stdcall(path)
    return path


def marks_object(ours):
    """marks.obj: gta_marks, the {function, label} pairs of MARKS that runtime.c reads, 0-terminated."""
    co = Coff()
    labels = b"".join(l.encode() + b"\0" for l in MARKS.values())
    text = co.section(".rdata", labels, 0x40300040)
    table = co.section(".rdata", bytearray(8 * len(MARKS) + 8), 0x40300040)
    at = 0
    for i, (addr, label) in enumerate(MARKS.items()):
        co.reloc(table, 8 * i, ours[addr], DIR32)
        struct.pack_into("<I", co.secs[table - 1]["data"], 8 * i + 4, at)
        co.reloc(table, 8 * i + 4, ("sec", text), DIR32)
        at += len(label) + 1
    co.define("_gta_marks", table, 0)
    path = os.path.join(B, "marks.obj")
    co.write(path)
    return path


def second_names():
    """[(second name, name of the definition)]"""
    return [l.split() for l in open(SECOND_NAMES) if l.strip() and not l.startswith("#")]


def main():
    extracted = [os.path.join(LIB_DIR, n) for n in EXTRACTED]
    names = os.path.join(ROOT, "tools", "library_names.txt")
    if not all(map(os.path.exists, extracted)) or os.path.getmtime(extracted[0]) < os.path.getmtime(names):
        subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "extract_libs.py")], check=True)

    print("compile", flush=True)
    objs, failed = compile_units()
    for src, msgs in failed:
        print(f"COMPILE FAILED {os.path.relpath(src, ROOT)}:", *msgs[-5:], sep="\n  ", file=sys.stderr)
    if failed:
        sys.exit(f"{len(failed)} unit(s) failed to compile")
    runtime_src, runtime = os.path.join(ROOT, "tools", "exe", "runtime.c"), os.path.join(B, "runtime.obj")
    if not os.path.exists(runtime) or os.path.getmtime(runtime) < os.path.getmtime(runtime_src):
        parsed, msgs = match.compile_unit(runtime_src, "/nologo /c /O1 /Oy- /GS-", obj=runtime)
        if parsed is None:
            sys.exit("runtime.c: " + "\n".join(msgs))

    info = {obj: obj_info(obj) for _, obj in objs}
    ours, _ = our_functions(objs, info)
    with open(os.path.join(B, "ours.tsv"), "w") as f:
        f.writelines(f"{a:x}\t{n}\n" for a, n in sorted(ours.items()))
    # C++ initializers run in link order: the units go in the order of the original's initializers
    first = collections.defaultdict(lambda: 1 << 32)
    for addr, src, target, _ in match.annotations():
        if target and target.startswith("??__E"):
            first[src] = min(first[src], addr)
    objs.sort(key=lambda unit: first[unit[0]])
    objs = select_comdats(objs, info, list(match.annotations()), os.path.join(B, "selected"),
                          lambda message: print("  " + message))

    print("link", flush=True)
    out = os.path.join(B, EXE_NAME)
    args = ["/NOLOGO", "/OUT:" + win(out), "/MAP:" + win(os.path.splitext(out)[0] + ".map"),
            "/SUBSYSTEM:WINDOWS", "/DYNAMICBASE:NO", "/FIXED:NO", "/SAFESEH:NO", "/INCREMENTAL:NO",
            "/MANIFEST:NO",  # no /DEBUG: link.exe fails on mspdb100.dll under Wine (LNK1101)
            "/OPT:NOREF", "/OPT:NOICF",
            "/NODEFAULTLIB:LIBC"]  # VC6-built third_party objects name VC6's single-threaded CRT; the game uses libcmt
    args += map(win, [o for _, o in objs] + [runtime, marks_object(ours)] + extracted + [find_lib(l) for l in LIBS]
                + [import_library(dll, names) for dll, names in DLLS.items()])
    args += [f"/ALTERNATENAME:{second}={name}" for second, name in second_names()]
    rsp = os.path.join(B, "link.rsp")  # the command line passes Windows' limit of 32,767 characters
    with open(rsp, "w") as f:
        f.writelines(f'"{a}"\n' for a in args)
    if os.path.exists(out):
        os.remove(out)
    r = subprocess.run([LINK, "@" + win(rsp)], capture_output=True, text=True)
    messages = [l for l in (r.stdout + r.stderr).splitlines() if l.strip()]
    print(*("  " + l for l in messages[:40]), sep="\n", end="\n" if messages else "")
    if r.returncode or not os.path.exists(out):
        sys.exit("link failed" + ("" if messages else f": exit code {r.returncode:#x}, no output"))
    print("ok", out)


if __name__ == "__main__":
    main()
