#!/usr/bin/env python3
"""Field offsets of gta-reversed's classes, computed from their headers (no compiler: MSVC x86 rules).

Each class's fields in declaration order with their types; sizes from primitives, pointers, enums (their
declared underlying type), arrays and other classes (recursively); natural alignment, a vtable pointer for
classes with virtuals, bitfields packed per underlying type. A class's layout is trusted only when its
computed size equals gta-reversed's VALIDATE_SIZE (or a size the caller passes, e.g. ours).

  tools/grlayout.py CLASS...     print offset, size, name, type
"""
import os, re, sys

GR = os.environ.get("GTA_REVERSED", os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "..", "gta-reversed"))

PRIM = {"int8": 1, "uint8": 1, "char": 1, "bool": 1, "int8_t": 1, "uint8_t": 1, "unsigned char": 1, "signed char": 1,
        "int16": 2, "uint16": 2, "short": 2, "int16_t": 2, "uint16_t": 2, "unsigned short": 2, "wchar_t": 2, "char16_t": 2,
        "int32": 4, "uint32": 4, "int": 4, "unsigned": 4, "unsigned int": 4, "long": 4, "unsigned long": 4, "float": 4,
        "int32_t": 4, "uint32_t": 4, "DWORD": 4, "BOOL": 4, "size_t": 4, "RwBool": 4, "RwInt32": 4, "RwUInt32": 4,
        "RwReal": 4, "RwUInt8": 1, "RwInt8": 1, "RwUInt16": 2, "RwInt16": 2, "HRESULT": 4, "UINT": 4, "LONG": 4,
        "double": 8, "int64": 8, "uint64": 8, "int64_t": 8, "uint64_t": 8, "__int64": 8, "LONGLONG": 8,
        "WORD": 2, "BYTE": 1, "FLOAT": 4}
KNOWN = {"CVector": (12, 4), "CVector2D": (8, 4), "RwV3d": (12, 4), "RwV2d": (8, 4), "CRGBA": (4, 1), "RwRGBA": (4, 1),
         "RwRGBAReal": (16, 4), "CompressedVector": (6, 2), "FixedVector": (6, 2), "RwMatrix": (64, 4),
         "CRect": (16, 4), "CSphere": (16, 4), "CBox": (24, 4), "WAVEFORMATEX": (18, 1), "CRITICAL_SECTION": (24, 4),
         "GUID": (16, 4), "DSCAPS": (96, 4), "HANDLE": (4, 4), "HWND": (4, 4), "LPDIRECTSOUND8": (4, 4), "OVERLAPPED": (20, 4), "FILE": (32, 4), "RwRect": (16, 4), "RwSphere": (16, 4), "RwBBox": (24, 4), "CQuaternion": (16, 4)}

_classes = None  # name -> (base, body text, file)
_enums = {}
_alias = {}
_evals = {}
_sizes = {}


def _strip(t):
    t = re.sub(r"//[^\n]*", "", t)
    return re.sub(r"/\*.*?\*/", "", t, flags=re.S)


def _scan():
    global _classes
    if _classes is not None:
        return
    _classes = {}
    for dp, _, fs in os.walk(os.path.join(GR, "source")):
        for f in fs:
            if not f.endswith((".h", ".hpp")):
                continue
            path = os.path.join(dp, f)
            raw = open(path, errors="replace").read()
            for m in re.finditer(r"VALIDATE_SIZE\(\s*(\w+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*\)", raw):
                _sizes.setdefault(m.group(1), int(m.group(2), 0))
            t = _strip(raw)
            for m in re.finditer(r"#\s*define\s+(\w+)\s+\(?\s*(0x[0-9A-Fa-f]+|\d+)\s*\)?\s*$", t, re.M):
                _evals.setdefault(m.group(1), int(m.group(2), 0))
            for m in re.finditer(r"\bconstexpr\s+(?:static\s+)?(?:inline\s+)?[\w:]+\s+(\w+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\b", t):
                _evals.setdefault(m.group(1), int(m.group(2), 0))
            for m in re.finditer(r"\bconstexpr\s+(?:static\s+)?(?:inline\s+)?[\w:]+\s+(\w+)\s*\{\s*(0x[0-9A-Fa-f]+|\d+)\s*\}", t):
                _evals.setdefault(m.group(1), int(m.group(2), 0))
            packed = "pragma pack" in t
            for m in re.finditer(r"\busing\s+(\w+)\s*=\s*([^;{}()]+);", t):
                _alias.setdefault(m.group(1), m.group(2).strip())
            for m in re.finditer(r"\btypedef\s+([^;{}()]+?)\s+(\w+)\s*;", t):
                _alias.setdefault(m.group(2), m.group(1).strip())
            for m in re.finditer(r"enum\s+(?:class\s+)?(\w+)\s*:\s*([\w ]+?)\s*\{", t):
                _enums[m.group(1)] = m.group(2).strip()
            for m in re.finditer(r"enum\s+(?:class\s+)?(\w+)\s*\{", t):
                _enums.setdefault(m.group(1), "int32")
            for m in re.finditer(r"enum\s+(?:class\s+)?\w*\s*(?::\s*[\w ]+)?\{([^}]*)\}", t):
                v = -1
                for item in m.group(1).split(","):
                    item = item.strip()
                    if not item:
                        continue
                    k, _, e = item.partition("=")
                    k, e = k.strip(), e.strip()
                    if e:
                        try:
                            v = int(e, 0)
                        except ValueError:
                            v = _evals.get(e.split("::")[-1], v + 1) if re.match(r"^[\w:]+$", e) else v + 1
                    else:
                        v += 1
                    _evals.setdefault(k, v)
            for m in re.finditer(r"\n\s*(?:class|struct)\s+(?:NOTSA_EXPORT_VTABLE\s+)?(?:alignas\(\d+\)\s+)?(\w+)\s*(?:final\s*)?"
                                 r"(?::\s*(?:public|private|protected)?\s*([\w:<>, ]+?))?\s*\{", t):
                name, base = m.group(1), (m.group(2) or "").strip()
                i, d = m.end(), 1
                j = i
                while d and j < len(t):
                    if t[j] == "{":
                        d += 1
                    elif t[j] == "}":
                        d -= 1
                    j += 1
                if name not in _classes:
                    _classes[name] = (base.split(",")[0].strip() if base else None, t[i:j - 1], path, packed)


def _flat(body, nested=False):
    """Top-level statements of a class body (nested braces removed); nested=True: (stmt, inner body)."""
    out, d, cur, inner, last = [], 0, "", "", None
    for ch in body:
        if ch == "{":
            d += 1
            if d == 1:
                cur += "{}"
                inner = ""
                continue
        if ch == "}":
            d -= 1
            if d == 0:
                last = inner
                continue
        if d:
            inner += ch
            continue
        if ch == ";":
            out.append((cur.strip(), last) if nested else cur.strip())
            cur, last = "", None
        else:
            cur += ch
    return out


def has_virtual(name, seen=()):
    _scan()
    c = _classes.get(name)
    if not c:
        return False
    if re.search(r"\bvirtual\b", c[1]):
        return True
    return bool(c[0]) and has_virtual(c[0], seen + (name,))


def typesize(t):
    """(size, align) of a type spelling, or None."""
    t = re.sub(r"\b(const|volatile|mutable|struct|class|enum|static_cast)\b", "", t).strip()
    t = re.sub(r"\s+", " ", t)
    if t.endswith(("*", "&")) or re.search(r"\(\s*\*", t):
        return 4, 4
    m = re.match(r"(?:std::)?array<\s*(.+?)\s*,\s*(\w+)\s*>$", t)
    if m:
        e = typesize(m.group(1))
        n = _num(m.group(2))
        return (e[0] * n, e[1]) if e and n is not None else None
    m = re.match(r"(?:notsa::)?(?:ReferenceWrapper|FixedVector|FixedFloat|FixedRect)<\s*(\w+)", t)
    if m and m.group(1) in PRIM:
        return PRIM[m.group(1)], PRIM[m.group(1)]
    if re.match(r"(?:notsa::)?\w*(?:Ref|Ptr)\s*<", t) or re.match(r"^(LP|LPC|P)[A-Z][A-Z0-9_]*$", t):
        return 4, 4
    m = re.match(r"(?:notsa::)?WEnum([SU])(8|16|32)\s*<", t)
    if m:
        n = int(m.group(2)) // 8
        return n, n
    if t == "ov_callbacks":
        return 16, 4
    t = t.split("::")[-1]
    if t in _alias and _alias[t] != t:
        return typesize(_alias[t])
    if t in PRIM:
        return PRIM[t], min(PRIM[t], 8)
    if t in KNOWN:
        return KNOWN[t]
    if t in _enums:
        u = _enums[t].split("::")[-1]
        return (PRIM.get(u, 4),) * 2
    L = layout(t)
    if L:
        return L["size"], L["align"]
    return None


def _num(s):
    s = s.strip()
    if s.split("::")[-1] in _evals:
        return _evals[s.split("::")[-1]]
    m = re.match(r"^(\w+(?:::\w+)*)\s*([+*-])\s*(\w+)$", s)
    if m:
        a, b = _num(m.group(1)), _num(m.group(3))
        if a is not None and b is not None:
            return {"+": a + b, "-": a - b, "*": a * b}[m.group(2)]
    try:
        return int(s, 0)
    except ValueError:
        m = re.search(r"\b(?:constexpr\s+)?(?:static\s+)?(?:inline\s+)?(?:const\s+)?\w+\s+" + re.escape(s) + r"\s*=\s*(0x[0-9A-Fa-f]+|\d+)", _allconst())
        return int(m.group(1), 0) if m else None


_cc = None


def _allconst():
    global _cc
    if _cc is None:
        _cc = "\n".join(c[1] for c in _classes.values())
    return _cc


_cache = {}


def layout(name):
    """{'size', 'align', 'fields': [(off, size, name, type)]} or None (unknown type, packed, unparsable)."""
    _scan()
    if name in _cache:
        return _cache[name]
    _cache[name] = None  # recursion guard
    c = _classes.get(name)
    if not c or c[3]:
        return None
    base, body, path, _ = c
    off, align, fields = 0, 1, []
    if base:
        b = layout(base.split("<")[0].split("::")[-1])
        if not b:
            return None
        off, align = b["size"], b["align"]
        fields = list(b["fields"])
    elif has_virtual(name):
        off, align = 4, 4
    r = _body(body, off, align, fields, False)
    if not r:
        return None
    off, align, fields = r
    size = (off + align - 1) // align * align
    if size == 0:
        size = 1
    r = {"size": size, "align": align, "fields": fields, "validated": _sizes.get(name)}
    _cache[name] = r
    return r


def _body(body, off, align, fields, is_union):
    """Lay out a body's fields from `off`; returns (end, align, fields) or None. A union: every member at `off`."""
    start, end = off, off
    bit = None  # (unit size, used bits, unit offset)
    for st, inner in _flat(body, nested=True):
        st = re.sub(r"^(public|private|protected)\s*:\s*", "", st).strip()
        if is_union:
            off, bit = start, None
        mu = re.match(r"(union|struct)\s*(\w*)\s*\{\}\s*(\w*)\s*$", st)
        if mu and inner is not None:
            off = off  # nested aggregate: its own alignment
            r = _body(inner, 0, 1, [], mu.group(1) == "union")
            if not r:
                return None
            sz, al, sub = r[0], r[1], r[2]
            sz = (sz + al - 1) // al * al
            off = (off + al - 1) // al * al
            fields += [(off + o, s_, n_, t_) for o, s_, n_, t_ in sub]
            if mu.group(3):
                fields.append((off, sz, mu.group(3), mu.group(1)))
            off += sz
            align = max(align, al)
            end = max(end, off)
            bit = None
            continue
        if not st or re.match(r"(static|using|typedef|friend|template|enum|class|struct|union|virtual|explicit|inline|constexpr|operator|~|#)", st):
            continue
        if "(" in st and not re.search(r"\(\s*\*\s*\w+\s*\)", st):
            continue  # a function
        st = re.sub(r"\{\}|=.*$", "", st).strip()
        m = re.match(r"(.+?)\b(\w+)\s*((?:\[[^\]]*\])*)\s*(?::\s*(\d+))?$", st)
        if not m:
            if os.environ.get("GRDEBUG"):
                print("  unparsed:", st[:80], file=sys.stderr)
            return None
        ty, nm, dims, bits = m.group(1).strip(), m.group(2), m.group(3), m.group(4)
        ts = typesize(ty)
        if not ts:
            if os.environ.get("GRDEBUG"):
                print("  unknown type:", ty, "in", st[:80], file=sys.stderr)
            return None
        sz, al = ts
        n = 1
        for dd in re.findall(r"\[([^\]]*)\]", dims):
            v = _num(dd.strip())
            if v is None:
                if os.environ.get("GRDEBUG"):
                    print("  array size:", dd, "in", st[:80], file=sys.stderr)
                return None
            n *= v
        if bits is not None:
            b = int(bits)
            if bit and bit[0] == sz and bit[1] + b <= sz * 8:
                fields.append((bit[2], sz, nm, ty + f":{b}@{bit[1]}"))
                bit = (sz, bit[1] + b, bit[2])
                continue
            off = (off + al - 1) // al * al
            fields.append((off, sz, nm, ty + f":{b}@0"))
            bit = (sz, b, off)
            off += sz
            align = max(align, al)
            end = max(end, off)
            continue
        bit = None
        off = (off + al - 1) // al * al
        fields.append((off, sz * n, nm, ty + dims))
        off += sz * n
        align = max(align, al)
        end = max(end, off)
    return end, align, fields


def trusted(name, size=None):
    """The layout when its size equals gta-reversed's VALIDATE_SIZE (or `size`), else None."""
    L = layout(name)
    want = size or (_sizes.get(name) if _classes is not None else None)
    if L and want and L["size"] == want:
        return L
    return None


if __name__ == "__main__":
    for n in sys.argv[1:]:
        L = layout(n)
        if not L:
            print(n, "not computable")
            continue
        print(f"{n}: size {L['size']:#x} (VALIDATE_SIZE {L['validated'] and hex(L['validated'])}) align {L['align']}")
        for o, s, nm, t in L["fields"]:
            print(f"  +{o:#x} {s:#x} {nm} ({t})")
