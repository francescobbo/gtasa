#!/usr/bin/env python3
"""Draft MASM source for a range of hand-written assembly in the original exe.

Usage: masmgen.py LO HI OUT.asm [--ml ml614] [--prefix D3DX] [--title TEXT] [--block LO-HI] [--names FILE] [--data LO-HI] [--const LO-HI]
                  [--dataseg NAME] [--island LO-HI,...] [--cpu .386] [--codeseg "OPEN LINE"] [--desc FILE]

Disassembles [LO, HI) with objdump and writes one MASM file that assembles to the same bytes:
- a PROC at every address that code or data outside the range refers to, at every call target
  and at every label used from another PROC (so all other labels stay local to their PROC);
- `<prefix>Data_<addr>` / `<prefix>Func_<addr>` externs for relocated references out of the range
  (the address suffix is how relocs.py and the exe build find them);
- jump tables inside the range as `dd offset label`;
- `--data LO-HI`: the object's own initialized data: a `_DATA` segment with a label per referenced address,
  instead of externs; checked against the original too. `--const LO-HI`: the same for its read-only
  constants (a `CONST` segment, which MASM writes as `.rdata`);
- `--dataseg NAME` with `--data`: the data is a segment of that name (a PE section of its own), written
  as bytes and strings after the code, relocated dwords as `dd offset`; `--island LO-HI,...`: data bytes
  inside the code; `--cpu`, `--codeseg`, `--desc FILE`: processor directives, the code SEGMENT line and the
  header comment (defaults: the D3DX set). `--names` also names data labels and external functions
  (`@ 852bec _GetProcAddress@8`);
- `--names FILE`: names and header comments (pseudo-C, callers) per routine, kept outside the generated
  source so that a regeneration keeps them: `@ <addr> <name>` then `; ` comment lines;
- MASM `ALIGN` for the assembler's own fill bytes;
- instructions that MASM 6.14 does not know, the way a 6.14 source has to spell them: `db 66h` in
  front of the SSE/MMX form for SSE2, `db` macros for the 3DNow! extensions.
Then it assembles the file and compares the section with the original. An instruction that MASM
encodes differently is rewritten as `db` bytes and listed: each one is a rule this tool lacks or a
place where the original source was not plain MASM text. Exit 0 = identical bytes.
"""
import bisect, os, re, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match

ROOT = match.ROOT
FILL = [bytes.fromhex(x) for x in ("8da42400000000", "8d9b00000000", "8d642400", "8d4900", "8bff", "90",
                                   "8d8000000000", "8d4000", "8d8d00000000", "8d8900000000", "8da42400000000")]
SSE2_AS_66 = {"movapd": "movaps", "movupd": "movups", "mulpd": "mulps", "subpd": "subps", "addpd": "addps",
              "divpd": "divps", "andpd": "andps", "andnpd": "andnps", "orpd": "orps", "xorpd": "xorps",
              "sqrtpd": "sqrtps", "unpcklpd": "unpcklps", "unpckhpd": "unpckhps", "maxpd": "maxps",
              "minpd": "minps", "cmppd": "cmpps", "shufpd": "shufps", "movlpd": "movlps", "movhpd": "movhps",
              "comisd": "comiss", "ucomisd": "ucomiss", "cvtpd2ps": "cvtps2pd"}
MACROS = {"pswapd": 0xBB, "pfnacc": 0x8A, "pfpnacc": 0x8E}
SHIFT1 = {"shl", "shr", "sar", "sal", "rol", "ror", "rcl", "rcr"}
STRING = {"movsb", "movsw", "movsd", "stosb", "stosw", "stosd", "lodsb", "lodsw", "lodsd", "cmpsb", "cmpsw", "cmpsd", "scasb", "scasw", "scasd"}


def hexn(v):
    if v < 10:
        return str(v)
    h = "%X" % v
    return ("0" if h[0] > "9" else "") + h + "h"


def objdump(lo, hi):
    # LLVM's objdump syntax (macOS /usr/bin/objdump; match.py puts GNU binutils first on PATH)
    out = subprocess.run([os.environ.get("LLVM_OBJDUMP", "/usr/bin/objdump"), "-d", "-M", "intel", f"--start-address={lo:#x}", f"--stop-address={hi:#x}", match.EXE],
                         capture_output=True, text=True).stdout
    ins = []
    for l in out.splitlines():
        p = l.split("\t")
        m = re.match(r"\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} ?)+)\s*$", p[0])
        if not m or len(p) < 2:
            if m and ins and ins[-1][0] + len(ins[-1][1]) == int(m[1], 16):  # continuation line of a long instruction
                ins[-1] = (ins[-1][0], ins[-1][1] + bytes.fromhex(m[2]), ins[-1][2], ins[-1][3])
            continue
        ins.append((int(m[1], 16), bytes.fromhex(m[2]), p[1].strip(), " ".join(x.strip() for x in p[2:] if x.strip())))
    return ins


class Gen:
    def __init__(self, lo, hi, prefix, block=(0, 0), islands=()):
        self.lo, self.hi, self.prefix, self.block = lo, hi, prefix, block
        self.exe = open(match.EXE, "rb").read()
        self.orig = match.exe_bytes(self.exe, lo, hi - lo)
        rel = match.base_relocs(self.exe)
        self.sites = {s: struct.unpack_from("<I", self.orig, s - lo)[0] for s in rel if lo <= s < hi - 3}
        self.inside = lambda a: lo <= a < hi
        # jump tables: a relocated dword whose own address is the target of another relocated field
        targets = set(self.sites.values())
        self.tables = {}
        for t in sorted(a for a in targets if a in self.sites and self.inside(self.sites[a])):
            if any(t0 <= t < t0 + 4 * len(e) for t0, e in self.tables.items()):
                continue
            e, a = [], t
            while a in self.sites and self.inside(self.sites[a]) and (a == t or a not in targets):
                e.append(self.sites[a]); a += 4
            self.tables[t] = e
        self.islands = sorted(islands)  # --island: data bytes between the code (written as db)
        self.data = sorted([(t, t + 4 * len(e)) for t, e in self.tables.items()] + self.islands)
        # code between the tables
        self.ins, pos = [], lo
        for s, e in self.data + [(hi, hi)]:
            if pos < s:
                self.ins += objdump(pos, s)
            pos = e
        self.at = {a: i for i, (a, *_) in enumerate(self.ins)}
        self.forced = {}  # addr -> reason, instructions written as db
        self.externs, self.labels = {}, set()
        self.names, self.notes = {}, {}
        self.own, self.owned = (0, 0), set()  # --data: [lo, hi) of the object's _DATA contribution
        self.const = (0, 0)  # --const: the same for its read-only CONST contribution (.rdata)
        self.dataseg = None  # --dataseg NAME: the object's data is a segment of its own (bytes and strings)
        self.cpu, self.codeseg, self.desc = [".686", ".K3D", ".XMM"], "_TEXT SEGMENT PAGE PUBLIC USE32 'CODE'", None

    # --- references ---
    def outside_refs(self):
        """Addresses in the range that the rest of the exe points at or calls."""
        refs = set()
        for s in match.base_relocs(self.exe):
            if self.inside(s):
                continue
            b = match.exe_bytes(self.exe, s, 4)
            if len(b) == 4 and self.inside(struct.unpack("<I", b)[0]):
                refs.add(struct.unpack("<I", b)[0])
        text = next(x for x in match.pe_sections(self.exe) if x[0] == ".text")
        blob = self.exe[text[3]:text[3] + text[2]]
        for m in re.finditer(rb"[\xe8\xe9]", blob):  # call/jmp rel32 anywhere in .text (a superset: data bytes too)
            a = text[1] + m.start()
            if self.inside(a) or m.start() + 5 > len(blob):
                continue
            t = (a + 5 + struct.unpack_from("<i", blob, m.start() + 1)[0]) & 0xffffffff
            if self.inside(t) and t in self.at:
                refs.add(t)
        return refs

    def branch_target(self, op, arg):
        m = re.match(r"0x([0-9a-f]+)", arg)
        return int(m[1], 16) if m and (op.startswith("j") or op in ("call", "loop", "jecxz")) else None

    def plan(self):
        entries = {self.lo} | {a for a in self.outside_refs() if a in self.at}
        entries |= {a for a in self.names if self.inside(a) and a in self.at}  # a named address is a routine
        jumps = []  # (from, to)
        for a, b, op, arg in self.ins:
            t = self.branch_target(op, arg)
            if t is not None and self.inside(t):
                if op == "call":
                    entries.add(t)
                else:
                    jumps.append((a, t))
        for a, b, op, arg in self.ins:  # address taken inside the range (push offset f, mov reg, offset f)
            for s in range(a, a + len(b) - 3):
                v = self.sites.get(s)
                if v is not None and self.inside(v) and v not in self.tables and v in self.at and not self._is_mem(arg, v):
                    entries.add(v)
        refs = jumps + [(t, v) for t, e in self.tables.items() for v in e]
        while True:  # a label used from another PROC becomes an entry of its own
            es = sorted(entries)
            proc = lambda a: es[bisect.bisect_right(es, a) - 1]
            more = {t for f, t in refs if proc(f) != proc(t) and t not in entries}
            if not more:
                break
            entries |= more
        self.entries = entries
        self.labels = {t for _, t in refs} - entries

    @staticmethod
    def _is_mem(arg, v):
        return bool(re.search(r"\[[^\]]*0x%x\]" % v, arg))

    # --- text ---
    def sym(self, v, code=False):
        if self.inside(v):
            if v in self.tables:
                return f"T_{v:x}"
            return self.name(v) if v in self.entries else f"L_{v:x}"
        if self.block[0] <= v < self.block[1]:  # another file of the same block: its PROC name
            self.externs[self.name(v)] = "NEAR"
            return self.name(v)
        n = self.names.get(v) or f"_{self.prefix}{'Func' if code else 'Data'}_{v:x}"
        if any(lo <= v < hi for lo, hi in (self.own, self.const)):  # this file's own data / constant segment
            self.owned.add(v)
            return n
        self.externs[n] = "NEAR" if code else "BYTE"
        return n

    def name(self, a):
        return self.names.get(a, f"_{self.prefix}Asm_{a:x}")

    def load_names(self, path):
        """`@ <addr> <name>` starts a routine; the `; ` lines after it are its header comment."""
        cur = None
        for l in open(path):
            l = l.rstrip()
            m = re.match(r"@ ([0-9a-f]+) (\S+)$", l)
            if m:
                cur = int(m[1], 16)
                self.names[cur], self.notes[cur] = m[2], []
            elif cur is not None and l.startswith(";"):
                self.notes[cur].append(l)

    def operand_text(self, a, b, op, arg):
        """MASM text of one instruction (list of lines)."""
        pre = []
        if op in ("rep", "repe", "repne", "lock") and arg:
            p = arg.split(None, 1)
            pre, op, arg = [op], p[0], p[1] if len(p) > 1 else ""
            if pre == ["rep"] and op[:4] in ("cmps", "scas"):
                pre = ["repe"]
        op = {"pushal": "pushad", "popal": "popad", "pushfl": "pushfd", "popfl": "popfd"}.get(op, op)
        if op in STRING:
            return [" ".join(pre + [op])]
        t = self.branch_target(op, arg)
        if t is not None:
            return [f"{op:<7} {self.sym(t, code=True)}"]
        arg = re.sub(r"\s*<[^>]*>", "", arg)
        arg = re.sub(r"\s*#.*", "", arg)  # objdump's shuffle comments
        # two plain registers: MASM takes the second one as the base (objdump prints base first)
        arg = re.sub(r"\[(e[a-z]{2}) \+ (e[a-z]{2})(?= [+-] 0x|\])", r"[\2 + \1", arg)
        rel = [(s - a, v) for s in range(a, a + len(b) - 3) for v in [self.sites.get(s)] if v is not None]
        mnem = op
        lines = []
        if op in MACROS and re.fullmatch(r"mm([0-7]), mm([0-7])( +#.*)?", arg):
            m = re.match(r"mm([0-7]), mm([0-7])", arg)
            return [f"{op.upper():<8}{m[1]}, {m[2]}"]
        is66 = b[:1] == b"\x66"
        if op == "cvtps2pd" and re.fullmatch(r"xmm[0-7], xmm[0-7]", arg):
            return ["CVTPS2PD " + arg.replace("xmm", "")]
        if op == "cvtpd2ps" and re.fullmatch(r"xmm[0-7], xmm[0-7]", arg):
            return ["db      66h", "CVTPS2PD " + arg.replace("xmm", "")]
        if op in SSE2_AS_66:
            lines.append("db      66h"); mnem = SSE2_AS_66[op]
        elif is66 and "xmm" in arg and op.startswith("p"):
            lines.append("db      66h"); arg = arg.replace("xmmword", "qword").replace("xmm", "mm")
        if op.startswith("punpck") and "mm" in arg:  # MASM types the memory operand as the whole register
            arg = arg.replace("dword ptr", "qword ptr")
        if op == "int3":
            return ["int     3"]
        if op in SHIFT1 and "," not in arg:
            arg += ", 1"
        # relocated fields -> symbols
        for off, v in rel:
            lit = "0x%x" % v
            if lit not in arg:
                raise ValueError(f"{a:#x}: relocated value {v:#x} not in operand text: {op} {arg}")
            mem = self._is_mem(arg, v)
            arg = arg.replace(lit, self.sym(v) if mem else "offset " + self.sym(v, code=self.inside(v) and v not in self.tables), 1)
        arg = re.sub(r"\bxmmword ptr\b", "oword ptr", arg)
        arg = re.sub(r"\b(\d)\*(e[a-z]{2})\b", r"\2*\1", arg)
        arg = re.sub(r"\bst\b(?!\()", "st(0)", arg)
        arg = re.sub(r"-0x([0-9a-f]+)", lambda m: "-" + hexn(int(m[1], 16)), arg)
        arg = re.sub(r"0x([0-9a-f]+)", lambda m: hexn(int(m[1], 16)), arg)
        arg = arg.replace(" + ", "+").replace(" - ", "-")
        if rel and "[" in arg and any(self._name_in(arg, v) for _, v in rel):
            arg = re.sub(r"(\w+ ptr )?\[", lambda m: (m[1] or "") + "ds:[", arg, count=1) if "ds:" not in arg else arg
        lines.append(f"{mnem:<7} {arg}".rstrip())
        return [" ".join(pre + [lines[0]])] + lines[1:] if pre else lines

    def _name_in(self, arg, v):
        return any(n in arg for n in (f"_{v:x}", self.names.get(v, "\0")))

    def db(self, a, b):
        """An instruction as raw bytes, relocated fields as `dd offset sym`."""
        out, i = [], 0
        while i < len(b):
            v = self.sites.get(a + i)
            if v is not None:
                out.append("dd      offset " + self.sym(v, code=self.inside(v) and v not in self.tables)); i += 4
                continue
            j = i
            while j < len(b) and (a + j) not in self.sites:
                j += 1
            out.append("db      " + ", ".join(hexn(x) for x in b[i:j])); i = j
        return out

    def fill_run(self, i):
        """Length (instructions, bytes) of an assembler fill starting at instruction i, or (0, 0)."""
        j, n = i, 0
        while j < len(self.ins) and self.ins[j][1] in FILL and self.ins[j][0] not in self.entries and self.ins[j][0] not in self.labels:
            n += len(self.ins[j][1]); j += 1
        if j == i:
            return 0, 0, 0
        end = self.ins[i][0] + n
        for al in (4, 8, 16, 32, 64):
            if end % al == 0 and n < al and (j == len(self.ins) or self.ins[j][0] == end):
                return j - i, n, al
        return 0, 0, 0

    def render(self, title, ml):
        self.externs = {}
        body, es = [], sorted(self.entries)
        cur = None
        items = sorted([(a, "i", k) for k, (a, *_) in enumerate(self.ins)] + [(t, "t", t) for t in self.tables]
                       + [(a, "d", e) for a, e in self.islands])
        self.spans = []  # (addr, len, first body line index) for the diff
        skip = 0
        for a, kind, k in items:
            if kind == "i" and skip:
                skip -= 1
                continue
            if a in self.entries:
                if cur is not None:
                    body += [f"{self.name(cur)} ENDP", ""]
                cur = a
                body += self.notes.get(a, []) + [f"; {a:#x} target: {self.name(a)}", f"{self.name(a)} PROC NEAR"]
            if kind == "d":  # data bytes in the code segment
                blob = self.orig[a - self.lo:k - self.lo]
                body.append(f"D_{a:x} LABEL BYTE")
                self.spans.append((a, k - a, len(body)))
                body += ["        db      " + ", ".join(hexn(x) for x in blob[i:i + 16]) for i in range(0, len(blob), 16)]
                continue
            if kind == "t":
                body.append(f"T_{a:x} LABEL DWORD")
                self.spans.append((a, 4 * len(self.tables[a]), len(body)))
                body += [f"        dd      offset {self.sym(v, code=True)}" for v in self.tables[a]]
                continue
            _, b, op, arg = self.ins[k]
            if a in self.labels:
                body.append(f"L_{a:x}:")
            n, nbytes, al = self.fill_run(k) if a not in self.forced else (0, 0, 0)
            if n:
                self.spans.append((a, nbytes, len(body)))
                body.append(f"        ALIGN   {al}")
                skip = n - 1
                continue
            self.spans.append((a, len(b), len(body)))
            if b in FILL and b[0] == 0x8d and a not in self.forced:  # fill bytes that are not an ALIGN: no MASM text gives them
                self.forced[a] = "fill bytes, not at an alignment boundary"
            if a in self.forced:
                lines = self.db(a, b)
                lines[0] += f"    ; {op} {re.sub(' +', ' ', arg)}  ({self.forced[a]})"
            else:
                try:
                    lines = self.operand_text(a, b, op, arg)
                except ValueError as e:
                    self.forced[a] = "relocation"
                    lines = self.db(a, b)
                    lines[0] += f"    ; {op} {arg}"
            body += ["        " + x for x in lines]
        body += [f"{self.name(cur)} ENDP", ""]
        desc = self.desc or [f"D3DX hand-written assembly, original {self.lo:#x}-{self.hi:#x} (.text). Drafted from the machine code by",
                             f"tools/masmgen.py; assembles to the same bytes with ./{ml}. Names and header comments come from",
                             "routines.txt; `Asm_<addr>` names are placeholders, the Data/Func externs are addresses outside",
                             "this file. See GTA.md."]
        head = [f"; {title}"] + ["; " + x for x in desc] + [""] + ["        " + x for x in self.cpu] + [""]
        if any(l.strip().startswith(tuple(m.upper() for m in MACROS)) for l in body):
            head += ["; 3DNow! extensions that MASM 6.14 does not know: 0Fh 0Fh modrm opcode", ""]
            for m, opc in MACROS.items():
                head += [f"{m.upper()} MACRO dst, src", f"        db      0Fh, 0Fh, 0C0h + dst*8 + src, {hexn(opc)}", "ENDM"]
            head.append("")
        if any("CVTPS2PD" in l for l in body):
            head += ["; SSE2 that MASM 6.14 does not know: 0Fh 5Ah modrm (with a 66h prefix: cvtpd2ps)",
                     "CVTPS2PD MACRO dst, src", "        db      0Fh, 5Ah, 0C0h + dst*8 + src", "ENDM", ""]
        head += [f"EXTERN  {n}:{t}" for n, t in sorted(self.externs.items())] + [""]
        if self.const[1]:
            head += self.data_segment(self.const, "CONST SEGMENT PARA PUBLIC USE32 READONLY 'CONST'", "CONST", ".rdata")
        if self.own[1] and self.dataseg:
            head += self.byte_segment(self.own, self.dataseg)
        elif self.own[1]:
            head += self.data_segment(self.own, "_DATA SEGMENT PAGE PUBLIC USE32 'DATA'", "_DATA", ".data")
        head += [self.codeseg, "        ASSUME  cs:_TEXT, ds:NOTHING, es:NOTHING, ss:NOTHING", ""]
        self.head_lines = len(head)
        return "\n".join(head + body + ["_TEXT ENDS", "        END", ""])

    def byte_segment(self, rng, seg):
        """The object's own data segment as bytes: a label at every address the code names, strings as text,
        relocated dwords as `dd offset`."""
        lo, hi = rng
        d = match.exe_bytes(self.exe, lo, hi - lo)
        sites = {s: struct.unpack_from("<I", d, s - lo)[0] for s in match.base_relocs(self.exe) if lo <= s < hi - 3}
        out = [f"; data of this object, original {lo:#x}-{hi:#x} (PE section {seg})", f"{seg} SEGMENT DWORD PUBLIC USE32 'DATA'"]
        cuts = sorted({lo, hi} | {a for a in self.owned if lo <= a < hi} | set(sites) | {s + 4 for s in sites})
        for a, b in zip(cuts, cuts[1:]):
            if a in self.owned:
                out += self.notes.get(a, []) + [f"{self.sym(a)} LABEL BYTE    ; {a:#x}"]
            if a in sites:
                v = sites[a]
                out.append("        dd      offset " + self.sym(v, code=self.inside(v)))
                continue
            i = a
            while i < b:
                m = re.match(rb"[\x20-\x7e]{4,}", d[i - lo:b - lo])
                if m and "'" not in m.group().decode():
                    out.append(f"        db      '{m.group().decode()}'"); i += len(m.group())
                    continue
                j = i
                while j < b and j - i < 16 and not (j > i and re.match(rb"[\x20-\x7e]{4,}", d[j - lo:b - lo])):
                    j += 1
                chunk = d[i - lo:j - lo]
                if len(chunk) == 16 and not any(chunk):  # runs of zeros
                    k = j
                    while k < b and d[k - lo] == 0:
                        k += 1
                    out.append(f"        db      {k - i} dup (0)"); i = k
                    continue
                out.append("        db      " + ", ".join(hexn(x) for x in chunk)); i = j
        return out + [f"{seg} ENDS", ""]

    def data_segment(self, rng, open_line, seg, where):
        """The object's initialized data as dwords (float value in the comment), a label at every address
        the code names."""
        lo, hi = rng
        d = match.exe_bytes(self.exe, lo, hi - lo)
        out = [f"; {'constants' if seg == 'CONST' else 'data'} of this object, original {lo:#x}-{hi:#x} ({where})", open_line]
        cuts = sorted({lo, hi} | {a for a in self.owned if lo <= a < hi})
        for a, b in zip(cuts, cuts[1:]):
            if a in self.owned:
                out.append(f"_{self.prefix}Data_{a:x} LABEL BYTE")
            i = a
            while i < b:
                if b - i >= 4:
                    v = struct.unpack_from("<I", d, i - lo)[0]
                    f = struct.unpack_from("<f", d, i - lo)[0]
                    note = f"    ; {f:.9g}" if v and 1e-30 < abs(f) < 1e30 else ""
                    out.append(f"        dd      {hexn(v)}{note}"); i += 4
                else:
                    out.append(f"        db      {hexn(d[i - lo])}"); i += 1
        return out + [f"{seg} ENDS", ""]

    def data_ok(self, path):
        obj = os.path.join(ROOT, "build", "masmgen", os.path.basename(path)[:-4] + ".obj")
        secs, _ = match.coff(open(obj, "rb").read())
        for name, (lo, hi) in ((self.dataseg or ".data", self.own), (".rdata", self.const)):
            sec = next((s for s in secs if s["name"] == name), None)
            if not hi:
                continue
            mine, orig = bytearray(sec["data"]) if sec else bytearray(), match.exe_bytes(self.exe, lo, hi - lo)
            for va, _, _ in (sec["rels"] if sec else []):  # relocated dwords: the linker fills them in
                mine[va:va + 4] = orig[va:va + 4]
            if bytes(mine) != orig:
                return False
        return True

    # --- check ---
    def assemble(self, path, ml):
        obj = os.path.join(ROOT, "build", "masmgen", os.path.basename(path)[:-4] + ".obj")
        os.makedirs(os.path.dirname(obj), exist_ok=True)
        if os.path.exists(obj):
            os.remove(obj)
        r = match.run([os.path.join(ROOT, ml), "/nologo", "/c", "/coff", "/Cp", "/Fo" + match.win(obj), match.win(path)])
        errs = [l for l in (r.stdout + r.stderr).splitlines() if "error" in l or "warning" in l]
        if not os.path.exists(obj):
            return None, errs
        secs, syms = match.coff(open(obj, "rb").read())
        sec = next(s for s in secs if s["name"] == ".text")
        return sec, errs

    def first_diff(self, sec):
        mine = bytearray(sec["data"])
        for va, _, _ in sec["rels"]:
            mine[va:va + 4] = self.orig[va:va + 4] if va + 4 <= len(self.orig) else b"\0\0\0\0"
        n = min(len(mine), len(self.orig))
        for i in range(n):
            if mine[i] != self.orig[i]:
                return i
        return None if len(mine) == len(self.orig) else n


def main():
    lo, hi, out = int(sys.argv[1], 16), int(sys.argv[2], 16), sys.argv[3]
    opt = lambda k, d: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else d
    ml, prefix, title = opt("--ml", "ml614"), opt("--prefix", "D3DX"), opt("--title", "hand-written assembly")
    block = tuple(int(x, 16) for x in opt("--block", "0-0").split("-"))  # the other files of this set: LO-HI
    islands = [tuple(int(x, 16) for x in r.split("-")) for r in opt("--island", "").split(",") if r]
    g = Gen(lo, hi, prefix, block, islands)
    g.dataseg = opt("--dataseg", None)
    if "--cpu" in sys.argv:
        g.cpu = opt("--cpu", "").split(",")
    if "--codeseg" in sys.argv:
        g.codeseg = opt("--codeseg", "")
    if "--desc" in sys.argv:
        g.desc = open(opt("--desc", "")).read().splitlines()
    if "--data" in sys.argv:
        g.own = tuple(int(x, 16) for x in opt("--data", "").split("-"))
    if "--const" in sys.argv:
        g.const = tuple(int(x, 16) for x in opt("--const", "").split("-"))
    if "--names" in sys.argv:
        g.load_names(opt("--names", ""))
    g.plan()
    for rounds in range(400):
        open(out, "w").write(g.render(title, ml))
        sec, errs = g.assemble(out, ml)
        if sec is None:
            bad = False
            for e in errs:  # an instruction MASM rejects: write it as bytes and go on
                m = re.search(r"\((\d+)\) : error (A\d+): (.*)", e)
                if not m:
                    continue
                line = int(m[1]) - 1 - g.head_lines
                span = max((s for s in g.spans if s[2] <= line), key=lambda s: s[2], default=None)
                if span and span[0] in g.at and span[0] not in g.forced:
                    g.forced[span[0]] = f"ml: {m[2]} {m[3].strip()}"; bad = True
            if not bad:
                print("\n".join(errs[:20]))
                sys.exit("assembly failed")
            continue
        d = g.first_diff(sec)
        if d is None:
            break
        a = lo + d
        span = max((s for s in g.spans if s[0] <= a), key=lambda s: s[0])
        if span[0] in g.forced or span[0] not in g.at:
            sys.exit(f"differs at {a:#x} inside {span[0]:#x}, which is already bytes or a table")
        g.forced[span[0]] = "MASM encodes the text differently"
    else:
        sys.exit("no convergence")
    if (g.own[1] or g.const[1]) and not g.data_ok(out):
        sys.exit("code identical, but the data segment differs from the original")
    print(f"{out}: {hi - lo} bytes identical; {len(g.entries)} PROCs, {len(g.labels)} labels, {len(g.tables)} jump tables, "
          f"{len(g.externs)} externs, {len(sec['rels'])} relocations, {len(g.forced)} instructions as db")
    for a, why in sorted(g.forced.items()):
        _, b, op, arg = g.ins[g.at[a]]
        print(f"  db {a:#x}  {b.hex(' '):<32} {op} {arg}   [{why}]")


if __name__ == "__main__":
    main()
