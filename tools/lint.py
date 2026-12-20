#!/usr/bin/env python3
"""Source lints for src/ and include/, with fixes that are proven not to change the object code.

Usage: lint.py [--rule NAME]... [FILE|DIR...]      report; exit 1 if a rule has more violations than its baseline
       lint.py --update-baseline                   record the present counts in tools/lint-baseline.txt
       lint.py --fix [--rule NAME]... [FILE...]    fix them, then verify (see below)
       lint.py --list                              the rules

Rules:
  includes-top   every `#include` stands in the file's preamble: the comments, include guard, includes,
                 macros and pragmas before the first line of code. `.inc` files are exempt (data tables
                 included in the middle of an array or function). The fix moves the line to the end of the
                 preamble and drops it if that header is already included there. Includes inside an
                 `#if` block or inside braces are reported, not moved.
  no-cunk        no placeholder name with `Unk` in it: classes (`CUnk_...`, `SUnk_...`), functions and
                 globals (`Unk458_...`, `gUnk458_...`), header files (`Unk_unit_516ff4.h`, include/unk/).
                 Comments and `#include` lines count too. `IUnknown` and `...Unknown...` words do not.
  virtual-is-rtti  a class that declares a `virtual` function is one of the exe's RTTI classes
                 (build/classes.tsv). Any other one is a fake view made to reach a vtable slot.
  no-ctor-names  no identifier names a constructor or destructor by hand: `Ctor_683500`, `Dtor_...`,
                 `DeletingDtor`, `CTaskCtors`, `Construct`, `Destructor_...`. The original had real
                 constructors and destructors: `new T(...)`, a stack object, `delete p`, `p->T::~T()`.
                 Counted: every use in code (comments do not count).
  no-address-class-names  no class or struct is named after an address (`CPed_4c6`, `CVtBulkCall_639a10`):
                 such a name is a per-unit copy or view of a class that has (or needs) one real name.
                 Counted: the definitions.
  no-address-function-names  no function is named after an address or after the tool that wrote it:
                 `Func_4b1f40`, `Draft_42b6c0`, `DraftCall_...`, `VCall_...`, `VCallInt_...`, `Call_...`,
                 `CallShared_...`, `BulkCall_...` and every `...BulkCall...` (`VtBulkCall_`, `MathBulkCall_`,
                 `EhBulkCall_`, ...), and a virtual named after its slot (`Vfunc69`, `VFunc_12`). A function has the name of what it does (RTTI, a string, gta-reversed
                 by behaviour); `Ctor_` / `Dtor_` are rule no-ctor-names. A real name with an address suffix
                 (`FindPlayerCoors_56e010`) is not counted. Counted: the distinct names.
  no-address-file-names  no source file is named after an address (`unit_4e20f2.cpp`): it is named after its
                 class or subsystem once that is clear. Counted: the files.
  class-in-header  a class or struct is defined in a header (include/), never in a .cpp: a definition in
                 a source file is private to its unit, so the next unit that needs the class writes a copy.
                 Counted: the definitions in .cpp files.
  decls-top      in a source file, every declaration at file scope (globals, `extern`s, prototypes, typedefs,
                 `using`, class/enum definitions) stands above the first function definition, under the
                 includes. Explicit template instantiations (`template void X<T>::F();`) are exempt: they emit
                 code, and their place can decide the object's function order. Counted: the declarations.
  no-decl-in-source  a source file declares no `extern` variable (file or block scope) and no function
                 prototype: the declaration lives in the owner's header, and the source includes it. `static`
                 prototypes (the unit's own internal functions) are exempt. Counted: the declarations.
  no-raw-new     no allocation by a literal byte count: `operator new(0x70)`, `CTask::operator new(0x38)`,
                 `operator new[](n * 0x34)`, `malloc(0x1c)`. The size of an object is its type: write
                 `new CTaskX(...)` (or `new (place) CTaskX(...)`, `new T[n]`), or `sizeof(T)` where the raw call is
                 real (a pool or a buffer). A literal for a plain byte buffer (`new char[100]`) is not this rule.
                 Counted: every call.
  no-byte-offset  no literal byte offset from a pointer cast to bytes: `(char*)group + 0x2d0`,
                 `(intptr_t)this + index * 0x238 + 0x174`,
                 also under `// sic`. The number is the 32-bit layout's offset: a pointer field before it moves the
                 real field on a 64-bit build. Name the field (`&group->m_x`); a pun the original has is anchored
                 at its field (`*(int*)&m_nMaxHealth`). Script-space reads (gScriptSpace) are not this rule.
                 Counted: every site.
  no-address-literal  no address of the original exe's data as a number in code: `*(double*)0x8a2238`,
                 `M_(0xabbe18)`, `(intptr_t)p < 0xc36628`, `(0xcd3595 - 0xcd21e5) / 0x70`. Declare the global with
                 its type and `// 0x` address, and use array bounds for ends and counts. Counted: every literal.
  no-manual-vcall  no virtual or member call written by hand: `((void(__thiscall*)(void*, int))(*(void***)p)[0])(p, 1)`,
                 `(*(void***)veh)[0xf8 / 4]`, a `typedef ... (__thiscall* Fn)(...)`. The slot numbers are the MSVC
                 x86 vtable's: another compiler orders and sizes the table differently. Call the virtual by name
                 (`p->GetTaskType()`, `delete p`); declare it in the class if it is missing (build/classes.tsv).
                 Counted: every line with a `(void***)` cast or a `__thiscall*` function pointer.
  no-draft-helper  no Ghidra-draft call helper: `DArg` (a 4-byte stack slot that takes any pointer), `_to_fptr(...)`
                 and the other `_to_...` template casts, `DraftVirtCall(...)`. Each hides a pointer in an int or
                 a call by table offset. Declare the callee's real prototype. Counted: every use outside
                 include/DraftArg.h.
  no-long        no `long` / `unsigned long` in our code (`long long` and `long double` are not this rule): it has
                 4 bytes for MSVC and 8 on a 64-bit Unix. Write `int`, or the Win32 name (`LONG`, `DWORD`, `HRESULT`)
                 where the API has one. The `*_min.h` third-party declarations are exempt.
  no-inline-asm  no `__asm` block and no `__declspec(naked)`: x86 only. Counted: every line.
  global-overlap  no global lies inside another global's storage (two names for parts of one object: fine while
                  pinned to the original's addresses, two separate storages for any other build).
  global-defined  every global has a definition in our source: a declaration without `extern`, at file scope,
                 with the `// 0x` address (`CPool* gPedPool; // 0xb74490`). A global that is only ever `extern`
                 lives in the data sections lifted from the original exe; real source defines it once, in the
                 unit that owns it, with its initial value. Counted: the addresses without a definition.
  no-address-global-names  no global is named after its address: `g_8a3258`, `gD_00cbef38`, `gArr_c36168`,
                 `DAT_...`. A real name with an address suffix (`gRadarTxds_c365f8`) is not counted. Names need
                 evidence (a string, gta-reversed by behaviour). Counted: the distinct names.
  no-pad-access  no read or write of a field named `pad_...` (`p->pad_e[2]`, `pad_10 = 0`, `&x.pad_4`,
                 `sizeof(pad_8)`): padding is what no code touches. A use proves a real field at that offset:
                 declare it (type and offset from the access) and split the pad around it.
                 Counted: every use in code that is not the field's own declaration.
  no-field-pun   no read or write of a field's bytes as another type: `*(float*)&p->m_count`,
                 `((CVector*)&m->pad)->x`, `((short*)&c.flags)[1]`. A pun says the field is declared with the wrong
                 type (the type in the cast is the one the code uses). Not counted: value casts, which convert
                 (`(float)p->m_count`, `(CPed*)p->m_entity`), and a field's address passed on without a read.
                 A pun that the original source had (a float's bits tested as an integer) gets a `// sic`.
  no-this-offset-math  `this` is not cast to a pointer to a scalar (`(char*)this + 0x40`, `((float*)this)[3]`,
                 `(int*)this`): inside a method every byte of the object is a field of the class or of a base.
  no-pointer-int-cast  a pointer is not cast to an integer type other than `intptr_t` / `uintptr_t`:
                 `(int)this`, `(unsigned)&x`, `(int)(char*)p`. First cut, lexical: it sees `this`, `&lvalue` and a
                 nested pointer cast, not a pointer variable (that needs types).
  no-offset-field-names  no field is named after its offset (`field_5c`, `field_24_b3`): the offset is the
                 comment, the name says what the field is. Names need evidence (gta-reversed by use, a
                 string, clear behaviour). Counted: the declarations, not the uses.
  one-global-type  a global (`extern T name; // 0x...`, no parentheses) has one type at its address.
                 Counted: the declarations whose type differs from the owner's (the shared header's
                 declaration first, else the most frequent type). Array sizes are not compared.
  no-global-view  no cast of a global's address to another type: `(*(int*)&gX)`, `((CFoo*)&gBar)->...`,
                 `((T(*)[2])&gSectors)[i]`. The global has one declared type; a cast of its address reads
                 it through a second one, which is a per-unit view under another spelling.
                 Counted: every such cast in code. (`(char*)&g` and `(void*)&g` count too.)
  one-owner      a function address (`// 0x...` on a declaration in a class body) is declared in one class
                 only. Every further class that declares it is a per-unit copy of the owner, or a derived
                 class that redeclares what it inherits. Counted: the declarations beyond the first.
  one-function-name  a function has one name in the whole tree: every declaration with an address comment
                 (`Ret Name(args); // 0x...`) uses the name of the definition (the function under the
                 `// 0x...` annotation line; `target:` names count; not written yet: the name in a header,
                 else the most used one). `BulkCall_560f00` for `FindPlayerWanted` is an alias, and its
                 guessed prototype hides the real one. Compared: the unqualified name (the class is
                 one-owner's job); operators and compiler-generated functions are skipped.
                 Counted: the declarations with another name. Fix: tools/dealias.py, tools/unifydecl.py.

A rule without a fix is a ratchet: tools/lint-baseline.txt holds the accepted count per rule, the lint fails
when a count goes up, and `--update-baseline` lowers it after a cleanup. The violations of a rule are listed
when the rule is named with --rule, or when there are at most 20.

--fix takes the tree as it is as the baseline (a copy in build/lint/base). After the fix every unit is
compiled from the baseline and from the working tree (flags of ./match) and the objects are compared (debug
sections and the path-derived hash in lambda / anonymous-namespace names aside). While a unit differs or
fails, files are restored: changed headers one at a time (kept restored only if that helps), then the unit's
own source; such a source then gets its fixes one at a time, each kept only if the unit's object code stays
the same. Then clang-format runs on the files that stay changed, and the comparison runs once more.
`--reorder-ok` accepts an object with the same code in another order: the same set of sections (bytes and
relocation targets by name), the annotated functions in the same order, the dynamic initialisers in the same
order; where header inlines, data and symbols sit is free. Run it after the strict pass, for what is left.
`--no-verify` skips all of that (never commit such a result).
"""
import hashlib, os, re, shutil, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import match  # noqa: E402

ROOT = match.ROOT
BUILD = os.path.join(ROOT, "build", "lint")
INCLUDE = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]')


def tracked(paths=None):
    """Our C++ sources and headers (git-tracked), relative to ROOT."""
    out = subprocess.run(["git", "ls-files", "src/*.cpp", "src/*.h", "include/*.h"], cwd=ROOT,
                         capture_output=True, text=True, check=True).stdout.split()
    out = [f for f in out if os.path.exists(os.path.join(ROOT, f))]  # deleted, not committed yet
    if paths:
        want = {os.path.relpath(os.path.abspath(p), ROOT) for p in paths}
        dirs = tuple(w.rstrip("/") + "/" for w in want if os.path.isdir(os.path.join(ROOT, w)))
        out = [f for f in out if f in want or f.startswith(dirs)]  # a directory: every file under it
    return out


def code_lines(lines):
    """Per line: the text without comments and string/char literal contents (line structure kept)."""
    out, in_block = [], False
    for l in lines:
        res, i, n = [], 0, len(l)
        while i < n:
            if in_block:
                j = l.find("*/", i)
                if j < 0:
                    i = n
                else:
                    in_block, i = False, j + 2
            elif l.startswith("//", i):
                break
            elif l.startswith("/*", i):
                in_block, i = True, i + 2
            elif l[i] in "\"'":
                q, j = l[i], i + 1
                while j < n and l[j] != q:
                    j += 2 if l[j] == "\\" else 1
                res.append(q + q)
                i = j + 1
            else:
                res.append(l[i])
                i += 1
        out.append("".join(res))
    return out


# ---------------------------------------------------------------- rule: includes-top

def scan_includes(lines):
    """-> (top_end, late): top_end = index after the file's preamble (comments, include guard, includes, macros
    and pragmas before the first line of code); late = [(index, movable, reason)] of includes below that."""
    code = code_lines(lines)
    depth_if = braces = 0
    first_code = None
    top_end = 0
    late = []
    guard = None  # `#ifndef X` + `#define X` at the top: the include guard, not a conditional block
    cont = False  # inside a directive continued with a backslash
    skip_close = None
    for i, c in enumerate(code):
        s = c.strip()
        was_cont, cont = cont, False
        if not s:
            continue
        if was_cont or s.startswith("#"):
            cont = s.endswith("\\")
            d = None if was_cont else re.match(r"#\s*(\w+)\s*(\w*)", s)
            kind = d.group(1) if d else ""
            if kind in ("if", "ifdef", "ifndef"):
                if kind == "ifndef" and first_code is None and guard is None and depth_if == 0:
                    nxt = next((x.strip() for x in code[i + 1:] if x.strip()), "")
                    if re.match(r"#\s*define\s+%s\b" % re.escape(d.group(2)), nxt):
                        guard = d.group(2)
                        top_end = i + 1
                        continue
                depth_if += 1
            elif kind == "endif":
                if depth_if:
                    depth_if -= 1
            elif kind == "include":
                m = INCLUDE.match(lines[i])
                if m and m.group(2).endswith(".inc"):
                    continue
                if first_code is not None:
                    if depth_if or braces:
                        late.append((i, False, "inside an #if block" if depth_if else "inside braces"))
                    else:
                        late.append((i, True, ""))
            if first_code is None and depth_if == 0:
                top_end = i + 1
            continue
        if first_code is None:
            if re.fullmatch(r'extern\s+"[^"]*"\s*\{', s):  # the wrapper of a C library's header, closed right after
                j = next((k for k in range(i + 1, len(code)) if code[k].strip() and not code[k].strip().startswith("#")), None)
                if j is not None and code[j].strip() == "}":
                    skip_close = j
                    continue
            if i == skip_close:
                top_end = i + 1
                continue
            first_code = i
        braces += s.count("{") - s.count("}")
    return top_end, late


def check_includes_top(path, lines):
    top_end, late = scan_includes(lines)
    return [(i + 1, "`%s` is below the first line of code%s" % (lines[i].strip(), " (%s: not auto-fixed)" % why if why else ""))
            for i, _, why in late]


def fix_includes_top(path, lines, only=None):
    """Move the late includes up (only=N: just the N-th movable one; None if there is no N-th)."""
    top_end, late = scan_includes(lines)
    move = [i for i, ok, _ in late if ok]
    if only is not None:
        move = move[only:only + 1]
    if not move:
        return None
    key = lambda l: INCLUDE.match(l).group(1, 2)
    have = {key(l) for l in lines[:top_end] if INCLUDE.match(l)}
    add = []
    for i in move:
        if key(lines[i]) not in have:
            have.add(key(lines[i]))
            add.append(lines[i].strip())
    gone = set(move)
    rest = [l for i, l in enumerate(lines) if i not in gone]
    return rest[:top_end] + add + rest[top_end:]


# ---------------------------------------------------------------- rule: no-cunk

CUNK = re.compile(r"\b\w*Unk(?![a-z])\w*")  # CUnk_4b155f, SUnk_abc170, gUnk458_RecSize, Unk_unit_516ff4.h; not IUnknown


def check_no_cunk(path, lines):
    out = [(i + 1, "placeholder name `%s`" % m) for i, l in enumerate(lines) for m in CUNK.findall(l)]
    if CUNK.search(os.path.basename(path)) or "/unk/" in path.replace(os.sep, "/"):
        out.append((1, "placeholder file name `%s`" % os.path.basename(path)))
    return out


# ---------------------------------------------------------------- rule: virtual-is-rtti

CLASS_HEAD = re.compile(r"^\s*(?:class|struct)\s+(?:__declspec\(\w+\)\s+)?(\w+)\s*(?::[^{;]*)?\{")
_RTTI = None


def rtti_classes():
    global _RTTI
    if _RTTI is None:
        p = os.path.join(ROOT, "build", "classes.tsv")
        _RTTI = {l.split("\t")[0] for l in open(p)} if os.path.exists(p) else set()
        if not _RTTI:
            print("virtual-is-rtti: no build/classes.tsv (tools/classmap.py): rule skipped", file=sys.stderr)
    return _RTTI


def class_bodies(lines):
    """[(name, first line index, [body line indexes at depth 1])] for every class/struct body."""
    code, out, i = code_lines(lines), [], 0
    for i, c in enumerate(code):
        m = CLASS_HEAD.match(c)
        if not m:
            continue
        depth, body = 0, []
        for j in range(i, len(code)):
            if depth == 1 and j > i:
                body.append(j)
            depth += code[j].count("{") - code[j].count("}")
            if depth <= 0:
                break
        out.append((m.group(1), i, body))
    return out


def check_virtual_is_rtti(path, lines):
    rtti = rtti_classes()
    if not rtti or path.endswith("_min.h"):  # *_min.h: minimal declarations of third-party (COM) interfaces
        return []
    code = code_lines(lines)
    return [(i + 1, "`%s` declares a virtual function but is not an RTTI class" % name)
            for name, i, body in class_bodies(lines)
            if name not in rtti and any(re.search(r"\bvirtual\b", code[j]) for j in [i] + body)]


# ---------------------------------------------------------------- rule: no-ctor-names

CTOR_NAME = re.compile(r"\b(?:\w*(?:Ctor|Dtor)\w*|(?:Deleting)?(?:Construct|Destruct)(?:or)?(?:_[0-9a-f]{3,}\w*)?)\b")


def check_no_ctor_names(path, lines):
    code = code_lines(lines)
    # `Construct` (with `Extract`) is the real method name of the C*SaveStructure classes (gta-reversed, same
    # behaviour: it fills the save record from the game object): not a hand-named constructor.
    return [(i + 1, "hand-named constructor/destructor `%s`" % m) for i, c in enumerate(code)
            for m in CTOR_NAME.findall(c)
            if not (m == "Construct" and ("SaveStructure" in path or "SaveStructure" in c
                                          or re.search(r"(?:\.|->)Construct\(", c)))]


# ---------------------------------------------------------------- rule: no-pad-access

PAD_USE = re.compile(r"\bpad_\w*")
# the field's own declaration: `char pad_4[0x20];`, `unsigned char pad_5;`, `char pad_0[4], pad_8[8];`, `int pad_c : 4;`
PAD_DECL = re.compile(r"^\s*(?:(?:const|unsigned|signed|struct|volatile)\s+)*\w+[\s*]+"
                      r"pad_\w*\s*(?:\[[^\]]*\]\s*)*(?::\s*\w+\s*)?"
                      r"(?:,\s*\**\s*pad_\w*\s*(?:\[[^\]]*\]\s*)*)*;")


def check_no_pad_access(path, lines):
    out = []
    for i, c in enumerate(code_lines(lines)):
        if "pad_" not in c or PAD_DECL.match(c):
            continue
        for m in PAD_USE.findall(c):
            out.append((i + 1, "`%s` is used: a real field is at that offset" % m))
    return out


# ---------------------------------------------------------------- rule: no-raw-new

_NUM = r"(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*"
# a literal byte count, alone or as the stride of a count (`n * 0x34`, `0x34 * n`)
RAW_NEW = re.compile(r"\b(?:operator\s+new(?:\s*\[\s*\])?|malloc|RwMalloc)\s*\(\s*(?:" + _NUM
                     + r"|[^()]*?\*\s*" + _NUM + r"|" + _NUM + r"\s*\*[^()]*?)\s*\)")


def check_no_raw_new(path, lines):
    out = []
    for i, c in enumerate(code_lines(lines)):
        if "new" not in c and "alloc" not in c:
            continue
        for m in RAW_NEW.finditer(c):
            out.append((i + 1, "`%s`: an allocation by a literal size; name the type (new T / sizeof(T))" % m.group(0)))
    return out


# ---------------------------------------------------------------- rule: no-byte-offset

_OFFSET_NAME = r"[A-Za-z_]\w*(?:(?:->|\.)\w+)*"
_OFFSET_INDEX = rf"(?:\(\s*(?:(?:un)?signed\s+)?\w+\s*\)\s*)?{_OFFSET_NAME}"
BYTE_OFFSET = re.compile(
    r"\(\s*(?:(?:(?:const|unsigned|signed)\s+)*(?:char|void|BYTE|uint8_t)\s*\*|u?intptr_t|size_t)\s*\)\s*"
    rf"(?:{_OFFSET_NAME}|\(\s*{_OFFSET_NAME}\s*\))\s*[+-]\s*"
    rf"(?:\(?\s*{_OFFSET_INDEX}\s*(?:\*|[+-])\s*)?(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*\b")


def check_no_byte_offset(path, lines):
    out = []
    for i, c in enumerate(code_lines(lines)):
        if ")" not in c or "gScript" in c:
            continue
        for m in BYTE_OFFSET.finditer(c):
            out.append((i + 1, "`%s`: a literal byte offset from a pointer; name the field" % re.sub(r"\s+", " ", m.group(0))))
    return out


# ---------------------------------------------------------------- rule: no-address-literal

# the exe's data sections; code addresses (script dispatcher labels) are not this rule
ADDRESS_LITERAL = re.compile(r"\b0[xX](?:8[5-9a-fA-F]|[9a-cA-C][0-9a-fA-F])[0-9a-fA-F]{4}\b")
NOT_ADDRESS = ("0x98967f",)  # 9999999, a time


def check_no_address_literal(path, lines):
    out = []
    for i, c in enumerate(code_lines(lines)):
        if "0x" not in c and "0X" not in c or re.match(r"\s*case\b", c):
            continue  # a case label is a value (an RGB colour), not an address
        for m in ADDRESS_LITERAL.finditer(c):
            if m.group(0).lower() not in NOT_ADDRESS:
                out.append((i + 1, "`%s`: an address of the original exe as a number; declare the global (`extern T g; // 0x...`)" % m.group(0)))
    return out


# ---------------------------------------------------------------- rules: 64-bit portability (text)

MANUAL_VCALL = re.compile(r"\(\s*void\s*\*\s*\*\s*\*\s*\)|__thiscall\s*\*")
DRAFT_HELPER = re.compile(r"\bDArg\b|\b_to_[a-z]\w*\s*[<(]|\bDraftVirtCall\b")
LONG_T = re.compile(r"\blong\b(?!\s+(?:long|double))(?<!long long)")
INLINE_ASM = re.compile(r"\b__asm\b|__declspec\s*\(\s*naked\s*\)")


def _text_rule(rx, msg, skip=None):
    def check(path, lines):
        if skip and skip(path):
            return []
        out = []
        for i, c in enumerate(code_lines(lines)):
            m = rx.search(c)
            if m:
                out.append((i + 1, msg % re.sub(r"\s+", " ", m.group(0))))
        return out
    return check


check_no_manual_vcall = _text_rule(MANUAL_VCALL, "`%s`: a virtual or member call by hand; call it by name")
check_no_draft_helper = _text_rule(DRAFT_HELPER, "`%s`: a draft call helper; declare the real prototype",
                                   lambda p: p.endswith("include/DraftArg.h"))
check_no_long = _text_rule(LONG_T, "`%s`: 4 bytes for MSVC, 8 on a 64-bit Unix; write int or the Win32 type",
                           lambda p: p.endswith("_min.h") or "/third_party/" in p)
check_no_inline_asm = _text_rule(INLINE_ASM, "`%s`: x86 inline assembly")


# ---------------------------------------------------------------- rule: no-field-pun

_PUN_T = r"\(\s*(?:const\s+)?(?:unsigned\s+|signed\s+|struct\s+|class\s+)?[A-Za-z_][\w:]*(?:\s+[a-z]+)?\s*\*+\s*\)"
_PUN_M = r"&\s*\(?\s*[A-Za-z_]\w*(?:\s*\[[^\]]*\])*\s*(?:->|\.)\s*\w+(?:\s*\[[^\]]*\])*(?:\s*(?:->|\.)\s*\w+(?:\s*\[[^\]]*\])*)*"
# `*(T*)&x->f` (read or write through the cast) and `((T*)&x->f)->g` / `((T*)&x->f)[i]`
FIELD_PUN = re.compile(r"\*\s*" + _PUN_T + r"\s*" + _PUN_M + r"|\(\s*" + _PUN_T + r"\s*" + _PUN_M
                       + r"\s*\)\s*(?:->|\[)")


def check_no_field_pun(path, lines):
    out = []
    for i, c in enumerate(code_lines(lines)):
        if "&" not in c:
            continue
        if re.search(r"//.*\bsic\b", lines[i]):
            continue
        for m in FIELD_PUN.finditer(c):
            out.append((i + 1, "`%s`: the field's bytes are read as another type" % re.sub(r"\s+", " ", m.group(0))[:70]))
    return out


# ---------------------------------------------------------------- rule: no-this-offset-math / no-pointer-int-cast

_SCALAR = (r"(?:(?:const|volatile)\s+)*(?:(?:unsigned|signed)\s+)?(?:char|short|int|long|float|double|bool|void|"
           r"unsigned|signed|__int64|BYTE|WORD|DWORD|uint8_t|uint16_t|uint32_t|int8_t|int16_t|int32_t)(?:\s+(?:int|long|char|short))?")
THIS_SCALAR = re.compile(r"\(\s*" + _SCALAR + r"\s*\*+\s*(?:const\s*)?\)\s*\(?\s*this\b(?!\s*->)")
_INT_T = (r"(?:(?:unsigned|signed)\s+)?(?:int|long|short|char|unsigned|signed|__int64|DWORD|WORD|BYTE|size_t|"
          r"uint32_t|int32_t|uint16_t|int16_t|uint8_t|int8_t)(?:\s+(?:int|long|char|short))?")
PTR_INT = re.compile(r"\(\s*" + _INT_T + r"\s*\)\s*(?:(?:\(\s*)?this\b(?!\s*->|\s*-\s*\w)|&\s*[A-Za-z_(]|\(\s*[A-Za-z_][\w:\s]*\*+\s*\)(?!\s*\())")


def check_no_this_offset_math(path, lines):
    out = []
    for i, c in enumerate(code_lines(lines)):
        if "this" in c:
            for m in THIS_SCALAR.finditer(c):
                out.append((i + 1, "`%s`: `this` cast to a scalar pointer" % re.sub(r"\s+", " ", m.group(0))))
    return out


def check_no_pointer_int_cast(path, lines):
    out = []
    for i, c in enumerate(code_lines(lines)):
        if ")" not in c:
            continue
        for m in PTR_INT.finditer(c):
            out.append((i + 1, "`%s`: a pointer cast to an integer type (use intptr_t / uintptr_t, or no cast)" % re.sub(r"\s+", " ", m.group(0))))
    return out


# ---------------------------------------------------------------- rule: no-offset-field-names

OFFSET_FIELD_DECL = re.compile(r"^\s*(?:(?:const|unsigned|signed|struct|class|volatile|mutable)\s+)*[A-Za-z_][\w:<>, ]*?[\s*&]+"
                               r"(field_[0-9a-f]+\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\w+\s*)?[;,]")


def check_no_offset_field_names(path, lines):
    out = []
    if path.endswith("include/FileRecords32.h"):
        return out  # each 32-bit file record keeps its memory class's field names (counted there): the port pairs them
    for i, c in enumerate(code_lines(lines)):
        if "field_" not in c or "(" in c.split("field_")[0]:
            continue
        m = OFFSET_FIELD_DECL.match(c)
        if m:
            out.append((i + 1, "`%s` is named after its offset" % m.group(1)))
    return out


# ---------------------------------------------------------------- rule: no-address-class-names

ADDR_NAME = re.compile(r"(?:_|^[A-Z]{1,2})[0-9a-f]{3,6}(?:_\w+)?$")


def check_no_address_class_names(path, lines):
    return [(i + 1, "`%s` is named after an address" % name) for name, i, body in class_bodies(lines)
            if ADDR_NAME.search(name) and re.search(r"[0-9]", ADDR_NAME.search(name).group(0))]


# ---------------------------------------------------------------- rule: no-global-view

GLOBAL_NAME = r"(g(?:_|[A-Z])\w*|Audio\w+)\b"
# `(T*)&gX`, `(T(*)[n])&gX`: not `&gX->member` / `&gX[i]->member` (the address of a member of the pointee, not of the global)
GLOBAL_VIEW = re.compile(r"\*\s*(?:const\s*)?(?:\(\s*\*\s*\)\s*(?:\[[^\]]*\])*)?\s*\)\s*\(?\s*&\s*" + GLOBAL_NAME
                         + r"(?!\s*(?:\[[^\]]*\]\s*)*->)")
# `((T*)gX)[i]`: the same view without the `&` (an array read through another element type)
GLOBAL_VIEW_INDEXED = re.compile(r"\(\s*\(\s*(?:const\s+)?[\w:]+(?:\s+\w+)?\s*\*+\s*\)\s*" + GLOBAL_NAME + r"\s*\)\s*\[")


def check_no_global_view(path, lines):
    code = code_lines(lines)
    return [(i + 1, "the address of `%s` is cast to another type" % m) for i, c in enumerate(code)
            for m in GLOBAL_VIEW.findall(c)] + \
           [(i + 1, "`%s` is indexed through a cast to another element type" % m) for i, c in enumerate(code)
            for m in GLOBAL_VIEW_INDEXED.findall(c)]


# ---------------------------------------------------------------- rule: class-in-header

def check_class_in_header(path, lines):
    if not path.endswith((".cpp", ".c")):
        return []
    return [(i + 1, "`%s` is defined in a source file" % name) for name, i, body in class_bodies(lines)]


# ---------------------------------------------------------------- rules: decls-top, no-decl-in-source

TYPE_HEAD = re.compile(r"^(?:template\s*<.*>\s*)?(?:typedef\s+)?(?:class|struct|union|enum)\b")
INSTANTIATION = re.compile(r"^(?:extern\s+)?template\s+(?!<)")  # `template void X<T>::F();`: it emits code
TRANSPARENT = re.compile(r"^(?:namespace\b[\w\s:]*|extern\s*\"\"\s*)$")  # code_lines() empties strings: "C" -> ""


def file_statements(lines):
    """[(first line index, last line index, text, kind)] of the declarations and definitions at file scope (inside
    namespaces and `extern "C" {` too). kind: 'func' (a function definition), 'type' (a class/struct/union/enum
    definition or declaration), 'inst' (an explicit template instantiation), 'decl' (anything else that ends in `;`: a variable, a prototype, a typedef...).
    Preprocessor lines are skipped; text is the code without comments, string contents and bodies."""
    code, out = code_lines(lines), []
    stack = []  # per open brace: 'ns' (transparent) or the kind of the statement that opened it
    text, start, cont = "", None, False
    for i, c in enumerate(code):
        s = c.strip()
        was_cont, cont = cont, False
        if was_cont or s.startswith("#"):
            cont = s.endswith("\\")
            continue
        for ch in c:
            opaque = any(k != "ns" for k in stack)
            if opaque:
                if ch == "{":
                    stack.append("inner")
                elif ch == "}":
                    k = stack.pop()
                    if k == "func" and not any(x != "ns" for x in stack):
                        out.append((start, i, text.strip(), "func"))
                        text, start = "", None
                continue
            if ch == "{":
                t = text.strip()
                if TRANSPARENT.match(t):
                    stack.append("ns")
                    text, start = "", None
                    continue
                if TYPE_HEAD.match(t) and "(" not in t:  # `class X* F(...) {` is a function
                    kind = "type"
                elif "(" in t and "=" not in re.sub(r"\boperator\s*[^\w\s(]+", "operator", t).split("(")[0]:
                    kind = "func"
                elif not t and out and out[-1][3] == "func" and out[-1][1] >= i - 1:
                    kind = "func"  # the body after a constructor's `m{x}` initializer
                    start = out[-1][0]
                else:
                    kind = "decl"  # an initializer: `T a[] = {...};`, `T g{1};`
                stack.append(kind)
                text += "{}"
                if start is None:
                    start = i
                continue
            if ch == "}":
                if stack:
                    stack.pop()  # closes a namespace
                text, start = "", None
                continue
            if ch == ";":
                t = text.strip()
                if t:
                    out.append((start, i, t, "type" if TYPE_HEAD.match(t) and "(" not in t else
                                "inst" if INSTANTIATION.match(t) else "decl"))
                text, start = "", None
                continue
            if start is None and not ch.isspace():
                start = i
            text += ch
        if start is not None:
            text += " "
    return out


def check_decls_top(path, lines):
    """Every non-function at file scope of a source file stands above its first function definition."""
    if not path.endswith((".cpp", ".c")):
        return []
    st = file_statements(lines)
    first = next((a for a, b, t, k in st if k == "func"), None)
    if first is None:
        return []
    return [(a + 1, "`%s` is below the first function (line %d)" % (re.sub(r"\s+", " ", t)[:80], first + 1))
            for a, b, t, k in st if k not in ("func", "inst") and a > first]


def _is_prototype(t):
    """A file-scope declaration that declares a function, not a variable: the name is followed by a parameter list
    (`int F(int);`, `void (*G())();`), not by constructor arguments (`CVector g(0.0f, 1.0f, 0.0f);`)."""
    if re.match(r"^(?:typedef|using|friend|template\s+(?:class|struct)|static_assert)\b", t):
        return False
    head = t.split("=")[0]
    m = re.search(r"\b(?:operator\s*\S+?|~?[A-Za-z_]\w*)\s*\(", head)
    if not m or re.match(r"^\(\s*\*", head[m.end() - 1:]):  # `T (*fp)(int);`: a pointer variable
        return False
    depth, j = 1, m.end()
    while j < len(head) and depth:
        depth += {"(": 1, ")": -1}.get(head[j], 0)
        j += 1
    args = head[m.end():j - 1].strip()
    if not args or args == "void":
        return True
    # constructor arguments: a literal, an address, an arithmetic or a string
    return not any(re.match(r'^\s*(?:[-+]?[\d.]|&|""|\w+\s*[-+/]\s*\w|true\b|false\b|nullptr\b|NULL\b)', a)
                   for a in args.split(","))


def check_no_decl_in_source(path, lines):
    """No `extern` variable and no function prototype in a source file: the declaration has a header home.
    `static` prototypes (the unit's own functions) are not counted."""
    if not path.endswith((".cpp", ".c")):
        return []
    out, st = [], file_statements(lines)
    for a, b, t, k in st:
        if k != "decl" or re.match(r"^(?:static|inline\s+static|static\s+inline)\b", t):
            continue
        if _is_prototype(t):
            out.append((a + 1, "function declaration `%s` in a source file" % re.sub(r"\s+", " ", t)[:80]))
        elif re.match(r"^extern\b", t) and "=" not in t:
            out.append((a + 1, "extern variable `%s` in a source file" % re.sub(r"\s+", " ", t)[:80]))
    # block scope: `extern T x;` inside a function body
    code = code_lines(lines)
    for a, b, t, k in st:
        if k == "func":
            for i in range(a, b + 1):
                seg = code[i] if i > a else code[i][code[i].find("{") + 1:] if "{" in code[i] else ""
                for m in re.finditer(r"(?:^|[{;}])\s*(extern\b(?!\s*\"\")[^(;{]*);", seg):
                    out.append((i + 1, "extern variable `%s` in a function body" % m.group(1).strip()[:80]))
    return sorted(out)


# ---------------------------------------------------------------- rule: one-global-type (whole tree)

GLOBAL_DECL = re.compile(r"^\s*(?:extern\s+)?(?:static\s+)?([\w:<>,\s\*&]+?)\s*\b(\w+)\s*((?:\[[^\]]*\])*)\s*(?:=[^;]*)?;"
                         r"\s*//\s*0x([0-9a-f]{6,8})\b")
# `T name[n] = { // 0xADDR`: a definition whose initializer spans lines (the `;` comes later)
GLOBAL_DEF_OPEN = re.compile(r"^(?:static\s+)?([\w:<>,\s\*&]+?)\s*\b(\w+)\s*((?:\[[^\]]*\])*)\s*=\s*\{\s*//\s*0x([0-9a-f]{6,8})\b")


def check_one_global_type(files):
    """-> [(file, line, message)]: declarations of a global whose type is not the owner's."""
    by_addr = {}
    for f in files:
        for i, l in enumerate(open(os.path.join(ROOT, f), errors="replace").read().split("\n")):
            if "0x" not in l or "(" in l.split("//")[0]:
                continue
            m = GLOBAL_DECL.match(l) or GLOBAL_DEF_OPEN.match(l)
            if not m or not m.group(1).strip() or m.group(1).split()[0] in ("return", "typedef", "goto", "case", "using", "delete"):
                continue
            typ = re.sub(r"\s+", " ", m.group(1)).replace(" *", "*").replace("* ", "*").strip()
            if "," in typ:  # `double a, b;`: not parsed
                continue
            typ = re.sub(r"\bunsigned(?! (?:int|char|short|long|__int64))", "unsigned int", typ + " ").strip()
            typ = re.sub(r"\bunsigned int\*", "unsigned int*", typ.replace("unsigned int *", "unsigned int*"))
            typ = re.sub(r"\s*\b\w+::$", "", typ)  # `CPedList CFormation::m_Peds`: a static member's definition
            typ = re.sub(r"^(?:struct|class) ", "", typ) + ("[]" * m.group(3).count("["))
            by_addr.setdefault(m.group(4).lstrip("0"), []).append((typ, f, i + 1, m.group(2)))
    out = []
    for addr, decls in by_addr.items():
        types = [t for t, _, _, _ in decls]
        if len(set(types)) < 2:
            continue
        owner = min(set(types), key=lambda t: (not any(f.endswith(".h") for t2, f, _, _ in decls if t2 == t),
                                               -types.count(t), t))
        for t, f, ln, name in decls:
            if t != owner:
                out.append((f, ln, "0x%s `%s` is declared `%s`, the owner declares `%s`" % (addr, name, t, owner)))
    return sorted(out)


# ---------------------------------------------------------------- rules: global-defined, no-address-global-names (whole tree)

ADDR_GLOBAL = re.compile(r"^(?:g[A-Za-z]{0,6}_[0-9a-fA-F]{5,8}(?:_\w*)?|gD_\w+|D_[0-9a-fA-F]{6,8}\w*|DAT_[0-9a-fA-F]{6,8}\w*)$")


def _global_decls(files):
    """{addr: [(file, line, name, is_extern)]} of the address-annotated global declarations (one-global-type's parse)."""
    by_addr = {}
    import glob as _glob
    inc = [os.path.relpath(x, ROOT) for x in _glob.glob(os.path.join(ROOT, "src/**/*.inc"), recursive=True)]  # data tables
    for f in list(files) + sorted(inc):
        for i, l in enumerate(open(os.path.join(ROOT, f), errors="replace").read().split("\n")):
            if "0x" not in l:
                continue
            # `T name(70, 70, 70, 255); // 0x...` at file scope: an object defined by its constructor (literal
            # arguments; a function declaration names its parameter types)
            cm = re.match(r"^([A-Za-z_][\w:<>]*)\s+(\w+)\(\s*[-+0-9][-+0-9.xXa-fA-Ff, ]*\);\s*//\s*0x([0-9a-fA-F]+)", l)
            if cm and not re.match(r"\s*extern\b", l):
                by_addr.setdefault(cm.group(3).lower().lstrip("0"), []).append((f, i + 1, cm.group(2), False))
                continue
            if "(" in l.split("//")[0].split("=")[0]:
                continue
            m = GLOBAL_DECL.match(l) or GLOBAL_DEF_OPEN.match(l)
            if not m or not m.group(1).strip() or m.group(1).split()[0] in ("return", "typedef", "goto", "case", "using", "delete"):
                continue
            ext = bool(re.match(r"\s*extern\b", l)) and "=" not in l.split("//")[0]  # `extern const T x = {...};` defines x
            if not ext and l[:1] in (" ", "\t"):  # an indented non-extern line is a local or a field, not a definition
                continue
            by_addr.setdefault(m.group(4).lstrip("0"), []).append((f, i + 1, m.group(2), ext))
    return by_addr


def check_global_defined(files):
    """-> one per address whose global is only ever declared `extern`: its storage is the original exe's."""
    out = []
    for addr, decls in _global_decls(files).items():
        if all(e for _, _, _, e in decls):
            if all(f == "include/rw_api.h" for f, _, _, _ in decls):
                continue  # RenderWare library data under its SDK name: the library defines it, as in the SDK headers
            f, ln, name, _ = min(decls)
            out.append((f, ln, "0x%s `%s` has no definition: every declaration is `extern` (%d)" % (addr, name, len(decls))))
    return sorted(out)


def check_global_overlap(files):
    """-> one per global that lies inside another global's storage (sizes of integer / float / pointer scalars and
    arrays; class objects are not sized here). Two names for parts of one object: pinned to the original's addresses
    they work, as separate objects (another compiler, 64-bit) they are two storages."""
    import importlib.util
    spec = importlib.util.spec_from_file_location("gta_globals", os.path.join(HERE, "globals.py"))
    gl = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(gl)
    spans = []
    for a, ds in gl.decls().items():
        f, li, name, _, typ, arr = min(ds, key=lambda x: (x[3], x[0], x[1]))
        typ = typ.replace("const ", "").strip()
        es = 4 if typ.endswith("*") else gl.SIZES.get(typ, (None,))[0]
        n = 1
        for dim in re.findall(r"\[([^\]]*)\]", arr):
            try:
                n *= int(dim, 0)
            except ValueError:
                n = 1
        spans.append((a, a + (es or 1) * n, name, os.path.relpath(f, ROOT), li + 1))
    spans.sort()
    out = []
    cur = None
    for sp in spans:
        if cur and sp[0] < cur[1]:
            out.append((sp[3], sp[4], "0x%x `%s` lies inside `%s` (0x%x..0x%x, %s:%d): two names for one object"
                        % (sp[0], sp[2], cur[2], cur[0], cur[1], cur[3], cur[4])))
            if sp[1] > cur[1]:
                cur = sp
        else:
            cur = sp
    return sorted(out)


def check_no_address_global_names(files):
    """-> one per distinct global named after its address, at its first declaration."""
    first = {}
    for addr, decls in _global_decls(files).items():
        for f, ln, name, _ in decls:
            if ADDR_GLOBAL.match(name):
                first.setdefault(name, (f, ln))
    return [(f, ln, "global `%s` is named after its address" % n) for n, (f, ln) in sorted(first.items(), key=lambda kv: (kv[1], kv[0]))]


# ---------------------------------------------------------------- rule: one-owner (whole tree)

def check_one_owner(files):
    """-> [(file, line, message)]: class-scope declarations of an address that another class declares too."""
    by_addr = {}
    for f in files:
        lines = open(os.path.join(ROOT, f), errors="replace").read().split("\n")
        for name, i, body in class_bodies(lines):
            for j in body:
                if "(" not in lines[j].split("//")[0]:
                    continue
                m = re.search(r"//.*?\b0x([0-9a-f]{6})\b", lines[j])
                if m:
                    by_addr.setdefault(m.group(1), []).append((name, f, j + 1))
    canon = rtti_classes()
    out = []
    for addr, decls in by_addr.items():
        names = {n for n, _, _ in decls}
        if len(names) < 2:
            continue
        # the owner: a shared header's class first, then an RTTI name, then the shortest name
        owner = min(names, key=lambda n: (not any(f.endswith(".h") for m_, f, _ in decls if m_ == n),
                                          n not in canon, len(n), n))
        for n, f, ln in decls:
            if n != owner:
                out.append((f, ln, "0x%s is declared in `%s` and in `%s`" % (addr, owner, n)))
    return sorted(out)


# per file: name -> (check(path, lines), fix or None); whole tree: name -> check(files)
# ---------------------------------------------------------------- rule: one-function-name (whole tree)

FN_ANNOT = re.compile(r"^// 0x([0-9a-f]+)(?: target: (\S+))?\s*$")
FN_DECL = re.compile(r"^(?P<code>[^/]*\([^/]*[;}])\s*//\s*0x(?P<addr>[0-9a-f]{6})\b")
FN_NOT_A_NAME = {"return", "if", "else", "while", "for", "switch", "delete", "new", "case", "goto", "throw", "sizeof",
                 "void", "int", "char", "short", "long", "float", "double", "bool", "unsigned", "signed", "extern"}


def _fn_name(code, header):
    """The function name a declaration/definition line gives (unqualified), or None if the line is not one."""
    code = re.sub(r"__declspec\(\w+\)|\b(?:__cdecl|__stdcall|__fastcall|__thiscall)\b", " ", code)
    head = code.split("(")[0]
    if "=" in head or "operator" in code or "(*" in code.replace(" ", "") or head.lstrip().startswith(("#", "typedef")):
        return None
    toks = head.replace("*", " ").replace("&", " ").split()
    if not toks or toks[0] in ("return", "delete", "throw", "goto", "case", "else", "new"):
        return None
    name = toks[-1].split("::")[-1]
    if not re.match(r"~?[A-Za-z_]\w*$", name) or name in FN_NOT_A_NAME:
        return None
    if len(toks) == 1 and not (header or name.startswith("~") or "::" in toks[0]):
        return None  # `Foo(x); // 0x...` in a .cpp is a call, not a constructor declaration
    return name


def _fn_target_name(t):
    m = re.match(r"\?\?([01])(\w+?)@@", t)
    if m:
        return ("~" if m.group(1) == "1" else "") + m.group(2)
    m = re.match(r"\?([A-Za-z_]\w*?)@", t)
    return m.group(1) if m else None  # other ?? forms (operators, ??_G, templates): not compared


def check_one_function_name(files):
    """-> [(file, line, message)]: declarations that give a function another name than its definition has (the
    definition is the annotated `// 0x...` one; no definition yet: the name in a header, else the most used)."""
    defs, decls = {}, {}
    for f in files:
        lines = open(os.path.join(ROOT, f), errors="replace").read().split("\n")
        header = f.endswith(".h")
        for i, l in enumerate(lines):
            m = FN_ANNOT.match(l)
            if m:
                addr = m.group(1).lstrip("0")
                nxt = next((x for x in lines[i + 1:i + 4] if x.strip()), "")
                name = None
                if "(" in nxt and not nxt.lstrip().startswith("//"):
                    name = _fn_name(nxt, True)
                    if name is None and "operator" in nxt:
                        name = "<operator>"
                elif m.group(2):
                    name = _fn_target_name(m.group(2)) or "<special>"
                if name:
                    defs.setdefault(addr, (name, f, i + 1))
                continue
            m = FN_DECL.match(l)
            if m:
                name = _fn_name(m.group("code"), header)
                if name:
                    decls.setdefault(m.group("addr").lstrip("0"), []).append((name, f, i + 1))
    out = []
    for addr, ds in decls.items():
        if addr in defs:
            owner, where = defs[addr][0], "%s:%d" % defs[addr][1:]
            if owner.startswith("<"):
                continue
        else:
            names = [n for n, _, _ in ds]
            if len(set(names)) < 2:
                continue
            owner = min(set(names), key=lambda n: (not any(f.endswith(".h") for n2, f, _ in ds if n2 == n),
                                                   -names.count(n), n))
            where = "not written yet"
        for n, f, ln in ds:
            if n != owner:
                out.append((f, ln, "0x%s is declared `%s`, its name is `%s` (%s)" % (addr, n, owner, where)))
    return sorted(out)


ADDR_FUNC = re.compile(r"\b((?:Func|Draft|DraftCall|VCall|VCallInt|Call|CallShared)_[0-9a-f]{3,8}\w*"
                       r"|\w*BulkCall\w*|V[Ff]unc_?[0-9]+\w*)\s*\(")


def check_no_address_function_names(files):
    """-> [(file, line, message)]: one per distinct placeholder function name, at its first use."""
    first = {}
    for f in files:
        lines = open(os.path.join(ROOT, f), errors="replace").read().split("\n")
        for i, c in enumerate(code_lines(lines)):
            for m in ADDR_FUNC.findall(c):
                first.setdefault(m, (f, i + 1))
    return [(f, ln, "function `%s` is named after an address / a generator" % n)
            for n, (f, ln) in sorted(first.items(), key=lambda kv: (kv[1], kv[0]))]


def check_no_address_file_names(files):
    """-> one per source file named after an address (`unit_4e20f2.cpp`): name it after its class / subsystem
    (`tools/rename.py unit_<addr> NewName` renames the file and its units.txt row)."""
    return [(f, 1, "file is named after an address") for f in sorted(files)
            if re.match(r"unit_[0-9a-f]+\.(cpp|h)$", os.path.basename(f))]


RULES = {"includes-top": (check_includes_top, fix_includes_top),
         "no-cunk": (check_no_cunk, None),
         "virtual-is-rtti": (check_virtual_is_rtti, None),
         "no-ctor-names": (check_no_ctor_names, None),
         "no-address-class-names": (check_no_address_class_names, None),
         "class-in-header": (check_class_in_header, None),
         "decls-top": (check_decls_top, None),
         "no-decl-in-source": (check_no_decl_in_source, None),
         "no-global-view": (check_no_global_view, None),
         "no-pad-access": (check_no_pad_access, None),
         "no-raw-new": (check_no_raw_new, None),
         "no-byte-offset": (check_no_byte_offset, None),
         "no-address-literal": (check_no_address_literal, None),
         "no-manual-vcall": (check_no_manual_vcall, None),
         "no-draft-helper": (check_no_draft_helper, None),
         "no-long": (check_no_long, None),
         "no-inline-asm": (check_no_inline_asm, None),
         "no-field-pun": (check_no_field_pun, None),
         "no-offset-field-names": (check_no_offset_field_names, None),
         "no-this-offset-math": (check_no_this_offset_math, None),
         "no-pointer-int-cast": (check_no_pointer_int_cast, None)}
TREE_RULES = {"one-owner": check_one_owner, "one-global-type": check_one_global_type,
              "one-function-name": check_one_function_name,
              "no-address-function-names": check_no_address_function_names,
              "no-address-file-names": check_no_address_file_names,
              "global-defined": check_global_defined,
              "global-overlap": check_global_overlap,
              "no-address-global-names": check_no_address_global_names}
BASELINE = os.path.join(HERE, "lint-baseline.txt")


def baseline():
    if not os.path.exists(BASELINE):
        return {}
    return {a: int(b) for a, b in (l.split() for l in open(BASELINE) if l.strip() and not l.startswith("#"))}


# ---------------------------------------------------------------- verification

def win(p):
    return "Z:" + p.replace("/", "\\")


LOOSE = False  # --reorder-ok: accept the same code in another section / symbol order
_ANNOT = None


def annotated(unit):
    """[(addr, target, prefix)] of the unit's `// 0x` function annotations."""
    global _ANNOT
    if _ANNOT is None:
        _ANNOT = {}
        for addr, src, target, prefix in match.annotations():
            _ANNOT.setdefault(os.path.relpath(src, ROOT), []).append((addr, target, prefix))
    return _ANNOT.get(unit, [])


def unit_digest(root, unit, tag):
    """Digest of the unit's object code compiled from tree `root`, or 'FAIL: ...'.
    Strict: sections (debug aside), relocations and symbols as they are. With --reorder-ok: the set of
    sections with their bytes and relocation targets by name (compiler-numbered names like `$SG123` and the
    path hash of anonymous-namespace names made equal), the order of the annotated functions and the order of
    the dynamic initialisers; the order of everything else (header inlines, data, symbol table) is free."""
    obj = os.path.join(BUILD, "obj", tag + "_" + unit.replace("/", "_")[:-4] + ".obj")
    if os.path.exists(obj):
        os.remove(obj)
    r = subprocess.run([os.path.join(ROOT, "cl"), *match.DEFAULT_FLAGS.split(), *["/I" + win(os.path.join(root, os.path.relpath(d, ROOT))) for d in match.include_dirs()],
                        "/Fo" + win(obj), win(os.path.join(root, unit))], capture_output=True, text=True, errors="replace")
    if not (os.path.exists(obj) and os.path.getsize(obj)):
        msg = [l for l in (r.stdout + r.stderr).splitlines() if "error" in l]
        return "FAIL: " + (msg[0].strip() if msg else "no object")
    raw = open(obj, "rb").read()
    secs, syms = match.coff(raw)
    h = hashlib.sha256()
    anon = lambda n: re.sub(r"\?A0x[0-9a-f]{8}", "?A0x", n)  # hash of the source path
    if not LOOSE:
        for s in secs:
            if s["name"].startswith(".debug"):
                continue
            data = b"" if s["name"] == ".bss" else bytes(s["data"])  # .bss has no raw data
            h.update(repr((s["name"], len(s["data"]), data, s["rels"])).encode())
        h.update(repr([(anon(s["name"]), s["value"], s["sec"], s["func"], s["cls"]) for s in syms]).encode())
        return h.hexdigest()
    symptr, nsym = struct.unpack_from("<II", raw, 8)
    strtab = symptr + nsym * 18

    def symname(i):  # by symbol-table index (match.coff drops the aux records)
        q = raw[symptr + i * 18:symptr + i * 18 + 8]
        if q[:4] == b"\0\0\0\0":
            o = strtab + struct.unpack_from("<I", q, 4)[0]
            n = raw[o:raw.index(b"\0", o)].decode(errors="replace")
        else:
            n = q.rstrip(b"\0").decode(errors="replace")
        return re.sub(r"(\$[A-Za-z_]*\$?)\d+", r"\1N", anon(n))

    owner = {}
    for s in syms:
        if s["sec"] > 0 and s["cls"] in (2, 3) and s["value"] == 0 and not s["name"].startswith("."):
            owner.setdefault(s["sec"], re.sub(r"(\$[A-Za-z_]*\$?)\d+", r"\1N", anon(s["name"])))
    bag, inits = [], []
    for k, s in enumerate(secs):
        if s["name"].startswith(".debug") or s["name"] in (".drectve", ".sxdata"):  # .sxdata: symbol indices
            continue
        rels = tuple((r[0], symname(r[1]), r[2]) for r in s["rels"])
        data = b"" if s["name"] == ".bss" else bytes(s["data"])
        bag.append(repr((s["name"], owner.get(k + 1, ""), len(s["data"]), data, rels)))
        if s["name"].startswith(".CRT$"):
            inits.append(rels)
    funcs = [f for f in syms if f["func"] and f["sec"] > 0 and f["cls"] in (2, 3)]
    order = []
    for addr, target, prefix in annotated(unit):
        hit = [f for f in funcs if (f["name"] == target if target else prefix and f["name"].startswith(prefix))]
        if len(hit) == 1:
            order.append((hit[0]["sec"], hit[0]["value"], addr))
    norm = lambda n: re.sub(r"(\$[A-Za-z_]*\$?)\d+", r"\1N", anon(n))
    data = sorted((secs[d["sec"] - 1]["name"], d["value"], norm(d["name"])) for d in syms  # where each variable sits
                  if 0 < d["sec"] <= len(secs) and secs[d["sec"] - 1]["name"] in (".bss", ".data") and not d["name"].startswith("."))
    h.update(repr((sorted(bag), inits, data, [a for _, _, a in sorted(order)])).encode())
    return h.hexdigest()


def digests(root, units, tag):
    os.makedirs(os.path.join(BUILD, "obj"), exist_ok=True)
    with ThreadPoolExecutor(os.cpu_count() or 4) as pool:
        return dict(zip(units, pool.map(lambda u: unit_digest(root, u, tag), units)))


def snapshot():
    """Copy of src/ and include/ as they are now (git-tracked files): the baseline of this run."""
    d = os.path.join(BUILD, "base")
    shutil.rmtree(d, ignore_errors=True)
    files = subprocess.run(["git", "ls-files", "src", "include"], cwd=ROOT, capture_output=True, text=True, check=True).stdout.split("\n")
    for f in filter(None, files):
        os.makedirs(os.path.dirname(os.path.join(d, f)), exist_ok=True)
        shutil.copy2(os.path.join(ROOT, f), os.path.join(d, f))
    return d


def closure(unit):
    """Project files the unit includes, transitively (by name: next to the includer, else include/)."""
    seen, todo = set(), [unit]
    while todo:
        f = todo.pop()
        for l in open(os.path.join(ROOT, f), errors="replace"):
            m = INCLUDE.match(l)
            if not m:
                continue
            for cand in [os.path.join(os.path.dirname(f), m.group(2))] + [os.path.join(os.path.relpath(d, ROOT), m.group(2)) for d in match.include_dirs()]:
                cand = os.path.normpath(cand)
                if cand not in seen and os.path.exists(os.path.join(ROOT, cand)):
                    seen.add(cand)
                    todo.append(cand)
                    break
    return seen


def restore(files):
    for f in files:
        shutil.copy2(os.path.join(BUILD, "base", f), os.path.join(ROOT, f))


def verify(fixed, units, base):
    """fixed: {file: fixed text}, already written. Restore files from the baseline until every unit compiles to its
    object code: headers are tested one at a time against the units that differ, then a unit's own source.
    -> files still changed."""
    changed = set(fixed)
    todo = units
    while True:
        new = digests(ROOT, todo, "b")
        bad = sorted(u for u in todo if new[u] != base[u])
        if not bad:
            return changed
        print("  %d unit(s) differ, e.g. %s%s" % (len(bad), bad[0], "  (" + new[bad[0]] + ")" if new[bad[0]].startswith("FAIL") else ""),
              flush=True)
        sample = bad[:16]
        named = " ".join(new[u] for u in sample).replace("\\", "/").lower()
        hdrs = sorted(set().union(*(closure(u) for u in sample)) & changed,
                      key=lambda h: (h.lower() not in named, h))  # headers named in an error message first
        n_bad = len(sample)
        for h in hdrs:
            restore([h])
            d = digests(ROOT, sample, "b")
            left = sum(d[u] != base[u] for u in sample)
            if left < n_bad:
                print("  restored %s" % h, flush=True)
                changed.discard(h)
                n_bad = left
                if not left:
                    break
            else:  # not the cause: put the fix back
                open(os.path.join(ROOT, h), "w").write(fixed[h])
        if hdrs and n_bad < len(sample):
            todo = units  # a header reaches other units too
            continue
        own = [u for u in bad if u in changed]
        if not own:
            sys.exit("verify: %s differ from the baseline but no changed file is left to restore" % ", ".join(bad[:5]))
        print("  restoring %d source file(s)" % len(own), flush=True)
        restore(own)
        changed -= set(own)
        todo = bad


def refine(unit, rules, base):
    """A source file whose whole fix changed its object code: apply the fixes one at a time and keep each one
    only if the unit still compiles to the baseline's object code. -> number of single fixes kept."""
    p = os.path.join(ROOT, unit)
    lines = open(p, errors="replace").read().split("\n")
    kept = 0
    for r in rules:
        n = 0
        while True:
            new = RULES[r][1](unit, lines, only=n)
            if new is None:
                break
            open(p, "w").write("\n".join(new))
            if unit_digest(ROOT, unit, "b") == base:
                lines, kept = new, kept + 1  # the list of open fixes shrank: same n again
            else:
                n += 1
    open(p, "w").write("\n".join(lines))
    return kept


def clang_format(files):
    for _ in range(3):
        subprocess.run(["clang-format", "-i", *files], cwd=ROOT, check=True)
        r = subprocess.run(["clang-format", "--dry-run", *files], cwd=ROOT, capture_output=True, text=True)
        if "warning" not in r.stderr:
            return


# ---------------------------------------------------------------- main

def main():
    args = sys.argv[1:]
    if "--list" in args:
        for n in list(RULES) + list(TREE_RULES):
            print(n)
        return
    fix, no_verify = "--fix" in args, "--no-verify" in args
    rules, paths, i = [], [], 0
    while i < len(args):
        if args[i] == "--rule":
            rules.append(args[i + 1])
            i += 1
        elif not args[i].startswith("--"):
            paths.append(args[i])
        i += 1
    for r in rules:
        if r not in RULES and r not in TREE_RULES:
            sys.exit("unknown rule %s (--list)" % r)
    named = bool(rules)
    rules = rules or list(RULES) + list(TREE_RULES)
    files = tracked(paths)
    if not fix:
        found = {r: [] for r in rules}
        for f in files:
            lines = open(os.path.join(ROOT, f), errors="replace").read().split("\n")
            for r in rules:
                if r in RULES:
                    found[r] += [(f, ln, msg) for ln, msg in RULES[r][0](f, lines)]
        for r in rules:
            if r in TREE_RULES:
                found[r] = TREE_RULES[r](files)
        if "--update-baseline" in args:
            if paths or named:
                sys.exit("--update-baseline takes the whole tree and every rule")
            with open(BASELINE, "w") as out:
                out.write("# accepted violation count per rule (tools/lint.py --update-baseline); it may only go down\n")
                for r in rules:
                    out.write("%s %d\n" % (r, len(found[r])))
        base, bad = baseline(), False
        for r in rules:
            n, b = len(found[r]), base.get(r, 0)
            if named or n <= 20:
                for f, ln, msg in found[r]:
                    print("%s:%d: %s: %s" % (f, ln, r, msg))
            worse = n > b and not paths  # a file list has no baseline to compare with
            bad = bad or worse
            print("%-16s %5d violation(s)%s%s" % (r, n, "" if paths else "  (baseline %d)" % b,
                                                 "  <-- MORE THAN THE BASELINE" if worse else
                                                 "  (lower: run --update-baseline)" if n < b and not paths else ""))
        sys.exit(1 if bad or (paths and any(found.values())) else 0)
    rules = [r for r in rules if r in RULES and RULES[r][1]]
    global LOOSE
    LOOSE = "--reorder-ok" in args
    base_dir = None if no_verify else snapshot()
    annotated("")  # fill the cache before the threads start
    fixed = {}
    for f in files:
        p = os.path.join(ROOT, f)
        text = open(p, errors="replace").read()
        lines = text.split("\n")
        for r in rules:
            new = RULES[r][1](f, lines)
            if new is not None:
                lines = new
        if "\n".join(lines) != text:
            fixed[f] = "\n".join(lines)
            open(p, "w").write(fixed[f])
    print("fixed %d file(s)" % len(fixed), flush=True)
    if not fixed or no_verify:
        return
    units = [f for f in tracked() if f.startswith("src/") and f.endswith(".cpp")]
    print("verify: compiling %d units before and after the fix%s" % (len(units), " (--reorder-ok)" if LOOSE else ""), flush=True)
    base = digests(base_dir, units, "a")
    broken = sorted(u for u in units if base[u].startswith("FAIL"))
    if broken:
        sys.exit("the tree did not compile before the fix: " + ", ".join(broken[:5]))
    kept = verify(fixed, units, base)
    partial = sorted(f for f in set(fixed) - kept if f in base)  # restored sources: one fix at a time
    if partial:
        print("refine: %d source file(s), one fix at a time" % len(partial), flush=True)
        with ThreadPoolExecutor(os.cpu_count() or 4) as pool:
            for f, n in zip(partial, pool.map(lambda u: refine(u, rules, base[u]), partial)):
                if n:
                    print("  %s: %d fix(es) kept" % (f, n), flush=True)
                    kept.add(f)
    if kept:
        clang_format(sorted(kept))
        formatted = {f: open(os.path.join(ROOT, f), errors="replace").read() for f in kept}
        kept = verify(formatted, units, base)
    print("kept %d file(s), restored %d" % (len(kept), len(fixed) - len(kept)))
    for f in sorted(set(fixed) - kept):
        print("  not fixed: %s" % f)


if __name__ == "__main__":
    main()
