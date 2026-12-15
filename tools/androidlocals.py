"""Read lexical locals from the split DWARF in gtasa-android-matching's pieces."""
from pathlib import Path
import re
import subprocess
import tempfile


def parse(dump, linkage):
    """Keep only the defining lexical blocks. Inline expansions own separate locals."""
    stack, rows, matches = [], [], 0
    for block in dump.split("\n\n"):
        m = re.search(r"^(0x[\da-f]+):( +)DW_TAG_(\w+)", block, re.M)
        if not m:
            continue
        offset, indent, kind = m.groups()
        while stack and len(indent) <= stack[-1][0]:
            stack.pop()
        attrs = dict(re.findall(r"DW_AT_(\w+)\s+\((.*)\)", block))
        if kind == "subprogram":
            symbol = attrs.get("specification", attrs.get("linkage_name", "")).split('"')
            if "declaration" not in attrs and len(symbol) > 1 and symbol[1].startswith(linkage):
                matches += 1
            else:
                kind = "skip"
        elif kind == "variable" and stack and stack[0][1] == "subprogram" and all(
                s[1] == "lexical_block" for s in stack[1:]):
            if all(k in attrs for k in ("name", "decl_line", "type")):
                rows.append(dict(scope=[s[2] for s in stack], line=int(attrs["decl_line"], 0),
                                 name=attrs["name"].strip('"'), type=attrs["type"].split('"')[1]))
        stack.append((len(indent), kind, offset))
    if matches != 1:
        raise ValueError(f"expected one Android definition for {linkage}, found {matches}")
    return sorted(rows, key=lambda row: row["line"])


def extract(archive, unit, func):
    match = re.fullmatch(r"\?(\w+)@(\w+)@@.*", func)
    if not match or not re.fullmatch(r"[\w.-]+", unit):
        raise ValueError("expected an MSVC class method and an Android unit basename")
    name, owner = match.groups()
    linkage = f"_ZN{len(owner)}{owner}{len(name)}{name}E"
    with tempfile.TemporaryDirectory() as tmp:
        def run(*cmd):
            p = subprocess.run(cmd, cwd=tmp, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            # Split pieces omit location lists. Only declaration attributes are needed.
            if p.returncode and not (cmd[0] == "llvm-dwarfdump" and b"DW_TAG_" in p.stdout):
                raise ValueError(f"{cmd[0]} failed: {p.stderr[:400].decode(errors='replace')}")
            return p.stdout

        root = Path(tmp)
        obj = "obj/ARM-Android-NVIDIA/OSWFinalRelease/" + unit + ".o"
        (root / "unit.o").write_bytes(run("tar", "-xOf", str(Path(archive).resolve()), obj))
        run("llvm-objcopy", "--dump-section", ".debug_info=info", "--dump-section", ".debug_str=str",
            "unit.o", "copy.o")
        # DWARF32 v4, one CU. The split object retains offsets into the linked library.
        info = bytearray((root / "info").read_bytes())
        if info[4:6] != b"\x04\x00" or int.from_bytes(info[:4], "little") + 4 != len(info):
            raise ValueError("expected a single DWARF32 v4 compilation unit")
        info[6:10] = bytes(4)
        (root / "info").write_bytes(info)
        run("llvm-objcopy", "--update-section", ".debug_info=info", "unit.o", "local.o")
        raw = run("llvm-dwarfdump", "-v", "--debug-info", "local.o")
        offsets = sorted(set(int(x, 16) for x in re.findall(rb"\.debug_str\[(0x[0-9a-f]+)\]", raw)))
        strings = (root / "str").read_bytes().split(b"\0")[:-1]
        if not offsets or len(offsets) != len(strings) or offsets[-1] > 128 << 20:
            raise ValueError("cannot reconstruct split DWARF string offsets")
        table = bytearray(offsets[-1] + len(strings[-1]) + 1)
        for off, string in zip(offsets, strings):
            table[off:off+len(string)] = string
        (root / "strings").write_bytes(table)
        run("llvm-objcopy", "--update-section", ".debug_str=strings", "local.o", "symbols.o")
        dump = run("llvm-dwarfdump", "--debug-info", "--name=" + name, "--show-children", "symbols.o")
        return dict(func=func, unit=unit, locals=parse(dump.decode(errors="replace"), linkage))
