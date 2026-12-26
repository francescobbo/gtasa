"""Helpers for permute.py: drop the unit's function bodies the target cannot inline, and
build batched variant definitions. Pure text work, no compiler."""
import re

KEYWORDS = re.compile(r"^\s*(typedef|template|class|struct|union|enum|namespace|extern)\b")
SKIP_NAMES = {"__declspec", "__attribute__", "alignas", "__pragma"}


def parse_items(text):
    """Split top-level C++ into items: dict(start, end, func, key, always). None = unsupported layout.
    func items end at their closing brace; everything else at `;`. Preprocessor lines/comments are filler."""
    items, n, i = [], len(text), 0
    depth = paren = tdepth = 0
    start = None
    hdr = []
    is_func = False
    bol = True
    key = always = None
    while i < n:
        c = text[i]
        if bol and c == "#":  # preprocessor line (with continuations)
            if re.match(r"#\s*(if|ifdef|ifndef|else|elif)\b", text[i:i + 12]):
                return None
            while i < n and not (text[i] == "\n" and text[i - 1] != "\\"):
                i += 1
            continue
        if c == "\n":
            bol = True
            i += 1
            continue
        if not c.isspace():
            bol = False
        if text.startswith("//", i):
            while i < n and text[i] != "\n":
                i += 1
            continue
        if text.startswith("/*", i):
            i = text.index("*/", i) + 2
            continue
        if c in "\"'":
            j = i + 1
            while text[j] != c:
                j += 2 if text[j] == "\\" else 1
            if depth == 0:
                hdr.append('""')
            i = j + 1
            continue
        if depth == 0 and start is None and not c.isspace():
            start = i
        if c == "{":
            if depth == 0:
                h = "".join(hdr)
                hh = re.sub(r"operator\s*[^\s(]+", "operator", h)
                if re.match(r'\s*extern\s*""\s*$', h):  # extern "C" { ... }: items inside are top-level too
                    tdepth += 1
                    start, hdr = None, []
                    i += 1
                    continue
                if re.match(r"\s*(namespace|extern)\b", h) and ")" not in h:
                    return None
                is_func = (")" in h and not KEYWORDS.match(h) and "=" not in re.sub(r"\([^()]*\)", "", hh))
                if is_func:
                    key, always = _key(h)
            depth += 1
        elif c == "}":
            if depth == 0 and tdepth:
                tdepth -= 1
                start, hdr = None, []
                i += 1
                continue
            depth -= 1
            if depth == 0 and is_func:
                items.append(dict(start=start, end=i + 1, func=True, key=key, always=always, open=text.index("{", start)))
                start, hdr, is_func = None, [], False
                i += 1
                continue
        elif depth == 0:
            if c == "(":
                paren += 1
            elif c == ")":
                paren -= 1
            elif c == ";" and paren == 0:
                items.append(dict(start=start, end=i + 1, func=False))
                start, hdr = None, []
                i += 1
                continue
        if depth == 0:
            hdr.append(c)
        i += 1
    return items if depth == 0 and start is None else None


def _key(h):
    """(name used to find callers, keep-always) of a function header."""
    always = "operator" in h or bool(re.search(r"\)\s*(const\s*)?:(?!:)", h))  # init lists: header is hard to cut
    for m in re.finditer(r"(~?\w+)\s*\(", h):
        if m.group(1) not in SKIP_NAMES:
            return m.group(1).lstrip("~"), always
    return "", True


def strip_unit(text, sig_off, end_off):
    """Return (pre, post): `text` before the target and after it, with unreferenced function bodies removed.
    The target item must start at sig_off and end at end_off. None when the layout is unsupported."""
    items = parse_items(text)
    if items is None:
        return None
    tgt = [it for it in items if it["start"] == sig_off and it["end"] == end_off and it["func"]]
    if not tgt:
        return None
    tgt = tgt[0]
    body = lambda it: text[it["open"]:it["end"]]
    it_text = lambda it: text[it["start"]:it["end"]]
    words = set(re.findall(r"\w+", body(tgt)))
    for it in items:  # variable definitions with initialisers can reference functions
        if not it["func"] and "=" in it_text(it) and not KEYWORDS.match(it_text(it)):
            words.update(re.findall(r"\w+", it_text(it)))
    kept = {id(tgt)}
    changed = True
    while changed:
        changed = False
        for it in items:
            if it["func"] and id(it) not in kept and (it["always"] or it["key"] in words):
                kept.add(id(it))
                words.update(re.findall(r"\w+", body(it)))
                changed = True
    pre, post, seen = [], [], False
    pos = 0
    for it in items:
        piece = text[pos:it["start"]]
        (post if seen else pre).append(piece)
        if it is tgt:
            seen = True
        elif not it["func"] or id(it) in kept:
            (post if seen else pre).append(it_text(it))
        pos = it["end"]
    post.append(text[pos:])
    return "".join(pre), "".join(post)


SIG = re.compile(r"^(?P<pre>.*?)(?P<scope>(?:\w+::)*\w+::)?(?P<name>\w+)\s*\((?P<args>.*)\)\s*(?P<q>(?:const\s*|volatile\s*)*)\{\s*$")


def variant_sig(sig, n):
    """Batch support: (decl lines before the definition, definition line) for variant n, or None
    (ctor/dtor/operator/unparsable: use unbatched)."""
    m = SIG.match(sig)
    if not m or m["name"].startswith("operator") or "operator" in m["pre"] or "~" in sig.split("(")[0]:
        return None
    pre, scope, name, args, q = m["pre"], m["scope"], m["name"], m["args"], m["q"]
    if not scope:
        return [], f"{pre}{name}__v{n}({args}) {q}{{"
    cls = scope[:-2]
    if name == cls.split("::")[-1]:
        return None
    clean = re.sub(r"\b(virtual|static|inline)\s+", "", pre)
    v = f"V{n}_x"
    decl = f"struct {v} : {cls} {{ using {cls}::{name}; {clean}{name}({args}) {q.strip()}; }};"
    return [decl], f"{pre}{v}::{name}({args}) {q}{{"
