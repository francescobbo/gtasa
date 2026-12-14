#!/usr/bin/env python3
"""Rename symbols across src/ and include/ without changing a single byte of output.

  tools/rename.py OLD NEW              one rename
  tools/rename.py -f renames.txt       many: lines `OLD NEW  # evidence`, blank/# lines ignored
  tools/rename.py --baseline           save the ./match report (run before a batch)
  tools/rename.py --verify             rerun ./match: every address must keep its status (names may differ)

OLD forms:
  Func_4e4a20, g_c4ed38, CUnk_4e9a28, unit_4e20f2 ...   address-tagged placeholders: unique tokens,
      replaced as whole words everywhere (code, comments, `target:` mangled names, docs, units.txt).
      `unit_<addr>` renames the unit file (src/<dir>/unit_<addr>.cpp -> NEW.cpp) and its units.txt row.
  CTaskSimple::Vfunc7, CTask::field_4, CFoo::Bar ...    shared names: renamed by clangd at that
      declaration, which follows every reference and override; then the `target:` mangled names of
      every class whose member was renamed are patched.
Evidence goes in the code (a comment at the declaration), per AGENTS.md; this tool only renames.
"""
import json, os, re, subprocess, sys, threading, time
from urllib.parse import quote, unquote

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangdb  # noqa: E402


def atomic_write(p, s):
    """Write through a temporary file and rename: a reader (another tool, a compile) never sees a half file.
    Several agents ran this tool at once on 2026-12-05 and one read a file the other had truncated: it wrote it
    back empty (Vehicle.cpp, 10000 lines)."""
    if not s.strip() and os.path.exists(p) and os.path.getsize(p) > 200:
        raise SystemExit("refusing to empty %s" % p)
    tmp = "%s.tmp%d" % (p, os.getpid())
    with open(tmp, "w", encoding="latin-1", newline="") as f:
        f.write(s)
    os.replace(tmp, p)


def tree_lock():
    """One tree-wide rewrite at a time (rename.py, dealias.py, unifydecl.py): waits for the other to finish."""
    import fcntl
    d = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "rename")
    os.makedirs(d, exist_ok=True)
    f = open(os.path.join(d, ".lock"), "w")
    fcntl.flock(f, fcntl.LOCK_EX)
    return f


CODE_DIRS = ["src", "include"]
TEXT_FILES = ["units.txt", "handoff.md", "AGENTS.md"]
UNIQUE = re.compile(r"^[A-Za-z_]\w*_[0-9a-f]{3,8}$")  # address-tagged (3 digits: unit-name tags like CStreamingInfo_407): one symbol per spelling
BASE = os.path.join(ROOT, "build", "rename", "match_base.txt")


def files(dirs, exts=(".cpp", ".h", ".c", ".inc", ".md")):
    for top in dirs:
        top = os.path.join(ROOT, top)
        if os.path.isfile(top):
            yield top
            continue
        for d, _, fs in os.walk(top):
            for f in fs:
                if f.endswith(exts):
                    yield os.path.join(d, f)


def word(name):
    # also inside `??__E<var>@@` / `??__F<var>@@` (a global's dynamic initializer / atexit destructor)
    return re.compile(r"(?:(?<![\w$])|(?<=\?\?__[EF]))" + re.escape(name) + r"(?![\w$])")


def exists(name):
    w = word(name)
    return [p for p in files(CODE_DIRS) if w.search(open(p, encoding="latin-1").read())]


def replace_text(old, new):
    """Whole-word replace of a unique token everywhere it can appear."""
    w, n = word(old), 0
    for p in files(CODE_DIRS + ["docs"] + TEXT_FILES):
        s = open(p, encoding="latin-1").read()
        s2, k = w.subn(new, s)
        if k:
            atomic_write(p, s2)
            n += k
    return n


def rename_unit(old, new):
    hits = [p for p in files(["src"], (".cpp",)) if os.path.basename(p) == old + ".cpp"]
    if len(hits) != 1:
        sys.exit(f"{old}.cpp: {len(hits)} files")
    dst = os.path.join(os.path.dirname(hits[0]), new + ".cpp")
    if os.path.exists(dst):
        sys.exit(f"{dst} exists")
    subprocess.run(["git", "mv", hits[0], dst], cwd=ROOT, check=True)
    return replace_text(old, new)  # units.txt rows, docs, comments that mention the unit


# ---------------------------------------------------------------- clangd

class Clangd:
    def __init__(self):
        clangdb.write_db()
        self.p = subprocess.Popen(
            ["clangd", "--compile-commands-dir=" + clangdb.OUT, "--background-index", "--rename-file-limit=0",
             "--log=error", f"-j={os.cpu_count()}"],
            stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, cwd=ROOT)
        self.id, self.replies, self.indexing = 0, {}, None
        self.cv = threading.Condition()
        threading.Thread(target=self.reader, daemon=True).start()
        self.call("initialize", {"processId": os.getpid(), "rootUri": uri(ROOT),
                                 "capabilities": {"window": {"workDoneProgress": True}}})
        self.notify("initialized", {})

    def send(self, msg):
        b = json.dumps(msg).encode()
        self.p.stdin.write(b"Content-Length: %d\r\n\r\n" % len(b) + b)
        self.p.stdin.flush()

    def reader(self):
        f = self.p.stdout
        while True:
            n = 0
            while (line := f.readline().strip()):
                if line.lower().startswith(b"content-length:"):
                    n = int(line.split(b":")[1])
            if not n:
                return
            m = json.loads(f.read(n))
            with self.cv:
                if "id" in m and "method" in m:  # server request (progress token create): accept
                    self.send({"jsonrpc": "2.0", "id": m["id"], "result": None})
                elif "id" in m:
                    self.replies[m["id"]] = m
                elif m.get("method") == "$/progress" and m["params"]["token"] == "backgroundIndexProgress":
                    v = m["params"]["value"]
                    self.indexing = v["kind"] != "end"
                    if v["kind"] == "begin":
                        print("clangd: indexing (cached in build/clang/.cache after the first run)", file=sys.stderr)
                self.cv.notify_all()

    def call(self, method, params):
        with self.cv:
            self.id += 1
            i = self.id
            self.send({"jsonrpc": "2.0", "id": i, "method": method, "params": params})
            self.cv.wait_for(lambda: i in self.replies)
            r = self.replies.pop(i)
        if "error" in r:
            raise RuntimeError(r["error"].get("message"))
        return r["result"]

    def notify(self, method, params):
        with self.cv:
            self.send({"jsonrpc": "2.0", "method": method, "params": params})

    def wait_index(self, path):
        """Opening a file starts the background index (cached in build/clang/.cache after the first run)."""
        self.notify("textDocument/didOpen", {"textDocument": {
            "uri": uri(path), "languageId": "cpp", "version": 1, "text": open(path, encoding="latin-1").read()}})
        with self.cv:
            self.cv.wait_for(lambda: self.indexing is not None, timeout=10)
            self.cv.wait_for(lambda: not self.indexing)
        self.notify("textDocument/didClose", {"textDocument": {"uri": uri(path)}})

    def rename(self, path, line, col, new):
        self.notify("textDocument/didOpen", {"textDocument": {
            "uri": uri(path), "languageId": "cpp", "version": 1, "text": open(path, encoding="latin-1").read()}})
        try:
            return self.call("textDocument/rename", {"textDocument": {"uri": uri(path)},
                                                     "position": {"line": line, "character": col}, "newName": new})
        finally:
            self.notify("textDocument/didClose", {"textDocument": {"uri": uri(path)}})

    def changed(self, paths):
        self.notify("workspace/didChangeWatchedFiles", {"changes": [{"uri": uri(p), "type": 2} for p in paths]})


def uri(p):
    return "file://" + quote(os.path.abspath(p))


def find_decl(cls, member):
    """(path, line, col) of `member` in class `cls`: an out-of-line `cls::member` definition, else the
    member inside the class body in a header."""
    q = re.compile(r"(?<![\w:])" + re.escape(cls) + r"::(" + re.escape(member) + r")(?!\w)")
    head = re.compile(r"^\s*(?:class|struct)\s+" + re.escape(cls) + r"\b[^;]*$")
    for p in sorted(files(["include"])) + sorted(files(["src"])):
        lines = open(p, encoding="latin-1").read().split("\n")
        for i, l in enumerate(lines):
            if (m := q.search(l)):
                return p, i, m.start(1)
        one = re.compile(r"^\s*(?:class|struct)\s+" + re.escape(cls) + r"\b[^{;]*\{(.*)\}\s*;")
        for i, l in enumerate(lines):  # one-line body: `struct X { R F(); };`
            if (m := one.match(l)) and (w := word(member).search(l, m.start(1))):
                return p, i, w.start()
        for i, l in enumerate(lines):
            if head.match(l) and "{" in "".join(lines[i:i + 3]):
                depth, w, nested = 0, word(member), None
                for j in range(i, len(lines)):
                    # code only: a member named in a comment further up is not its declaration
                    if depth >= 1 and (m := w.search(lines[j].split("//")[0])):
                        if depth == 1:
                            return p, j, m.start()
                        nested = nested or (p, j, m.start())  # inside an anonymous union / struct
                    depth += lines[j].count("{") - lines[j].count("}")
                    if depth <= 0 and j > i and "}" in lines[j]:
                        break
                if nested:
                    return nested
    raise LookupError(f"{cls}::{member}: declaration not found")


def owner(lines, li, col):
    """Class that a renamed token at (li, col) belongs to: `X::` before it, else the class body it is in."""
    m = re.search(r"(\w+)::$", lines[li][:col])
    if m:
        return m.group(1)
    depth = 0
    for j in range(li, -1, -1):
        l = lines[j] if j < li else lines[j][:col]
        depth += l.count("}") - l.count("{")
        if depth < 0:
            k = j
            while k >= 0 and k > j - 3:  # `class X : public Y {` possibly over a few lines
                if (c := re.match(r"^\s*(?:class|struct)\s+(\w+)", lines[k])):
                    return c.group(1)
                k -= 1
            depth = 0  # a function body or namespace: keep looking outward
    return None


def rename_member(cd, cls, old, new):
    path, line, col = find_decl(cls, old)
    edit = cd.rename(path, line, col, new)
    changes = edit.get("changes") or {d["textDocument"]["uri"]: d["edits"] for d in edit.get("documentChanges", [])}
    classes, touched, n = set(), [], 0
    for u, edits in changes.items():
        p = unquote(u[len("file://"):])
        if not p.startswith(ROOT):
            sys.exit(f"clangd wants to edit {p} (outside the repo): stopping")
        lines = open(p, encoding="latin-1").read().split("\n")
        for e in edits:
            s = e["range"]["start"]
            classes.add(owner(lines, s["line"], s["character"]))
        for e in sorted(edits, key=lambda e: (e["range"]["start"]["line"], e["range"]["start"]["character"]),
                        reverse=True):
            s, t = e["range"]["start"], e["range"]["end"]
            assert s["line"] == t["line"]
            l = lines[s["line"]]
            assert l[s["character"]:t["character"]] == old, (p, s, l)
            lines[s["line"]] = l[:s["character"]] + e["newText"] + l[t["character"]:]
            n += 1
        atomic_write(p, "\n".join(lines))
        touched.append(p)
    classes.discard(None)
    # what clangd doesn't touch: mangled `target:` annotations (?Old@Class@@...) and comments (Class::Old)
    alt = "|".join(map(re.escape, classes)) or "(?!)"
    mangled = re.compile(r"(?<=[?@])" + re.escape(old) + r"@(" + alt + r")@")
    qualified = re.compile(r"(?<![\w:])(" + alt + r")::" + re.escape(old) + r"(?!\w)")
    for p in files(CODE_DIRS + ["docs"] + TEXT_FILES):
        s = open(p, encoding="latin-1").read()
        out = [qualified.sub(lambda m: m.group(1) + "::" + new,
                             mangled.sub(lambda m: new + "@" + m.group(1) + "@", l) if "target:" in l else l)
               for l in s.split("\n")]
        if (s2 := "\n".join(out)) != s:
            atomic_write(p, s2)
            n += sum(a != b for a, b in zip(s.split("\n"), out))
            touched.append(p)
    cd.changed(touched)
    return n, sorted(classes)


# ---------------------------------------------------------------- verify

def match_report():
    r = subprocess.run([os.path.join(ROOT, "match")], cwd=ROOT, capture_output=True, text=True)
    return r.stdout


def statuses(report):
    """addr -> status + size/percent, without the symbol name."""
    out = {}
    for l in report.splitlines():
        f = l.split()
        if f and f[0].startswith("0x"):
            out[f[0]] = (f[1], f[3:] if f[1] != "can't" else [])  # can't: its message lists symbol names
    return out


def main():
    _lock = tree_lock()  # held until the process ends
    a = sys.argv[1:]
    if a == ["--baseline"]:
        os.makedirs(os.path.dirname(BASE), exist_ok=True)
        open(BASE, "w").write(rep := match_report())
        print(rep.strip().splitlines()[-1], "->", os.path.relpath(BASE, ROOT))
        return
    if a == ["--verify"]:
        old, new = statuses(open(BASE).read()), statuses(match_report())
        bad = [(k, old.get(k), new.get(k)) for k in sorted(set(old) | set(new)) if old.get(k) != new.get(k)]
        for k, o, n in bad:
            print(k, o, "->", n)
        print(f"{len(new)} functions, {len(bad)} changed")
        sys.exit(1 if bad else 0)
    if len(a) == 2 and a[0] == "-f":
        pairs = [l.split("#")[0].split() for l in open(a[1])]
        pairs = [p for p in pairs if p]
    elif len(a) == 2:
        pairs = [a]
    else:
        sys.exit(__doc__)
    cd = None
    for p in pairs:
        if len(p) != 2:
            sys.exit(f"bad line: {p}")
        old, new = p
        if not re.match(r"^[A-Za-z_]\w*$", new):
            sys.exit(f"{new}: not an identifier")
        clash = exists(new) if "::" not in old else []
        if clash:
            sys.exit(f"{new} already used in {', '.join(os.path.relpath(c, ROOT) for c in clash[:3])}")
        if old.startswith("unit_") and UNIQUE.match(old):
            print(old, "->", new, f"(file, {rename_unit(old, new)} mentions)")
        elif "::" not in old and UNIQUE.match(old):
            n = replace_text(old, new)
            if not n:
                sys.exit(f"{old}: not found")
            print(old, "->", new, f"({n} places)")
            if cd:
                cd.changed(list(files(CODE_DIRS)))
        elif "::" in old:
            if cd is None:
                cd = Clangd()
                cd.wait_index(clangdb.sources()[0])
            cls, member = old.rsplit("::", 1)
            try:
                n, classes = rename_member(cd, cls, member, new)
            except (LookupError, RuntimeError) as e:  # gone already (an earlier run), or clangd refused
                print(f"{old}: skipped ({e})")
                continue
            print(old, "->", new, f"({n} places; classes: {', '.join(classes)})")
        else:
            sys.exit(f"{old}: use Class::{old} for a shared name")


if __name__ == "__main__":
    main()
