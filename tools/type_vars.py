#!/usr/bin/env python3
"""Type char*/int local variables that hold class pointers (fieldify's base-charptr-var / base-int-var), mechanically.

    python3 -I tools/type_vars.py --plan  [FILE...]     decisions from build/fieldify/suggest.tsv (verdict `single`), no edits
    python3 -I tools/type_vars.py --apply [FILE...]     edit, compile, compare ./match per file, restore what breaks or gets worse

For `char* v = EXPR;` (or `int v = (int)EXPR;`) whose class is shown by tools/suggest.py (one candidate class and every access
fits it):
    declaration   -> `CFoo* v = (CFoo*)(EXPR);`        (int: `(CFoo*)(intptr_t)(EXPR)`)
    every other use of v -> `((char*)v)`               (int: `((int)(intptr_t)v)`)
so that arithmetic and indexing keep their byte meaning (a CFoo* would scale `v + K` by sizeof(CFoo)); fieldify then names the
raw reads `*(T*)(((char*)v) + K)` as `v->field`. A variable that is assigned after its declaration, has its address taken, is
incremented or sits in a multi-declarator statement is skipped (a typed pointer cannot take those uses). Parameters are skipped:
typing one changes a signature or needs a typed local, a human decision.

Per file: ./match --file before/after; a function whose percent drops (or a MATCH lost) gets its text restored, a file that no
longer compiles is restored and retried one variable at a time.
"""
import collections, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import fieldify as F  # noqa: E402
import suggest as S   # noqa: E402

SUG = os.path.join(ROOT, "build", "fieldify", "suggest.tsv")


# origins whose result class is fixed by the function itself (its declared return type is a generic char*)
LEVERS = {"call FindPlayerPed": "CPed", "call FindPlayerVehicle_560da0": "CVehicle",
          "call GetColModel@?": "CColModel", "call GetPad@?": "CPad"}


def decisions(files=None, levers=False):
    """{abs file: [(line, var, class)]} for single-verdict locals (levers: also locals whose every origin is a LEVERS call)."""
    out = collections.defaultdict(list)
    for l in list(open(SUG))[1:]:
        f = l.rstrip("\n").split("\t")
        if len(f) < 9 or f[8] != "local":
            continue
        cls = None
        if f[5] == "single":
            m = re.match(r"([A-Za-z_]\w*)\(", f[6])
            cls = m.group(1) if m else None
        elif levers and len(f) > 9 and f[9]:
            cs = {LEVERS.get(o) for o in f[9].split(",")}
            cls = cs.pop() if len(cs) == 1 and None not in cs else None
        if not cls:
            continue
        loc, line = f[0].rsplit(":", 1)
        path = os.path.join(ROOT, loc)
        if files and path not in files:
            continue
        out[path].append((int(line), f[1], cls))
    return out


def analyse(path, decs):
    """libclang pass: -> ([record {key, decl, uses}], {(line, var): reason or 'ok'}) for one file."""
    F.init()
    gates = F.gate_flags()
    args = [a for a in F.layout_flags(gates) if a not in ("-fsyntax-only",)] + F.RESOURCE_ARGS
    tu = F.ci.Index.create().parse(path, args=args, options=F.ci.TranslationUnit.PARSE_DETAILED_PROCESSING_RECORD)
    if any(d.severity >= F.ci.Diagnostic.Error for d in tu.diagnostics):
        return [], {(l, v): "unit does not parse" for l, v, _ in decs}
    K = F.K
    real = os.path.realpath(path)
    text = open(path, encoding="latin-1").read()
    want = {(l, v): c for l, v, c in decs}
    records, status = [], {}
    fn_kinds = (K.FUNCTION_DECL, K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR)

    def in_file(c):
        return c.location.file is not None and os.path.realpath(c.location.file.name) == real

    def handle(fn):
        # variables to type inside this function
        targets = {}
        def find(c, parents):
            if c.kind == K.VAR_DECL and in_file(c) and (c.location.line, c.spelling) in want:
                targets[F.dkey(c)] = (c, parents[-1] if parents else None, parents)
            for k in c.get_children():
                find(k, parents + [c])
        find(fn, [])
        if not targets:
            return
        bad = {}
        uses = collections.defaultdict(list)

        def meaningful(parents):
            i = len(parents) - 1
            while i >= 0 and parents[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                i -= 1
            return i

        def walk(c, parents):
            if c.kind == K.DECL_REF_EXPR and c.referenced is not None and F.dkey(c.referenced) in targets:
                key = F.dkey(c.referenced)
                i = meaningful(parents)
                p = parents[i] if i >= 0 else None
                why = None
                if p is not None and p.kind == K.UNARY_OPERATOR:
                    toks = [t.spelling for t in p.get_tokens()]
                    if toks[:1] == ["&"]:
                        why = "address taken"
                    elif toks[:1] in (["++"], ["--"]) or toks[-1:] in (["++"], ["--"]):
                        why = "incremented"
                if p is not None and p.kind == K.BINARY_OPERATOR:
                    kids = list(p.get_children())
                    try:
                        op = p.binary_operator
                    except Exception:
                        op = None
                    lhs = bool(kids) and kids[0].extent.start.offset <= c.extent.start.offset and c.extent.end.offset <= kids[0].extent.end.offset
                    if lhs and op is not None and (op.name == "Assign" or op.name.endswith("Assign")):
                        why = "assigned after its declaration"
                if p is not None and p.kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
                    why = "compound assignment"
                if why:
                    bad[key] = why
                uses[key].append((c.extent.start.offset, c.extent.end.offset))
            for k in c.get_children():
                walk(k, parents + [c])
        walk(fn, [])
        for key, (d, par, parents) in targets.items():
            line, name = d.location.line, d.spelling
            cls = want[(line, name)]
            vk = S.var_kind(d)
            if key in bad:
                status[(line, name)] = bad[key]
                continue
            if vk is None:
                status[(line, name)] = "not a char*/int variable"
                continue
            if par is not None and par.kind == K.DECL_STMT and len(list(par.get_children())) > 1:
                status[(line, name)] = "several declarators in one statement"
                continue
            inits = [k for k in d.get_children() if k.kind.is_expression()]
            if len(inits) != 1:
                status[(line, name)] = "no single initialiser"
                continue
            init = inits[0]
            itext = text[init.extent.start.offset:init.extent.end.offset]
            if not itext.strip():
                status[(line, name)] = "initialiser text not found"
                continue
            cast = "(intptr_t)" if vk == "int" else ""
            use_new = (lambda old_: f"((char*){old_})") if vk == "charptr" else (lambda old_: f"((int)(intptr_t){old_})")
            records.append({
                "key": (line, name),
                "decl": (d.extent.start.offset, d.extent.end.offset, init.extent.start.offset, init.extent.end.offset,
                         f"{cls}* {name} = ({cls}*){cast}"),
                "uses": [(a, b, use_new(text[a:b])) for a, b in uses[key]]})
            status[(line, name)] = "ok"

    def visit(c):
        if c.kind in fn_kinds and c.is_definition() and in_file(c):
            handle(c)
            return
        for k in c.get_children():
            if k.kind in fn_kinds or k.kind in (K.NAMESPACE, K.LINKAGE_SPEC, K.CLASS_DECL, K.STRUCT_DECL, K.UNEXPOSED_DECL):
                visit(k)
    for c in tu.cursor.get_children():
        visit(c)
    return records, status


def apply_records(text, records):
    return with_includes(_apply(text, records), {r["decl"][4].split("*")[0] for r in records},
                         min(r["decl"][0] for r in records))


def _apply(text, records):
    """Uses first (descending), then the declarations through the shifted offsets: a use inside another variable's
    initialiser ends up wrapped inside that declaration's new text."""
    uses = sorted({u for r in records for u in r["uses"]}, reverse=True)
    out = text
    for a, b, new in uses:
        out = out[:a] + new + out[b:]
    delta = lambda pos: sum(len(n) - (b - a) for a, b, n in uses if b <= pos)
    for r in sorted(records, key=lambda r: -r["decl"][0]):
        a, b, ia, ib, prefix = r["decl"]
        a2, b2, ia2, ib2 = a + delta(a), b + delta(b), ia + delta(ia), ib + delta(ib)
        out = out[:a2] + prefix + "(" + out[ia2:ib2] + ")" + out[b2:]
    return out


def header_of(cls):
    r = subprocess.run(["grep", "-rlE", rf"^\s*(struct|class)\s+{cls}\b[^;]*\{{", "include"], cwd=ROOT, capture_output=True, text=True)
    hs = sorted(r.stdout.split(), key=len)
    return os.path.basename(hs[0]) if hs else None


def with_includes(text, classes, before=None):
    """Add `#include "X.h"` after the last include for a class the file does not declare yet (a header is the only fix: no forward decls)."""
    for c in sorted(classes):
        if re.search(rf"^\s*(struct|class)\s+{c}\b[^;]*\{{", text, re.M):
            continue
        h = header_of(c)
        if not h or f'"{h}"' in text:
            continue
        ms = [m for m in re.finditer(r'^#include .*$', text, re.M) if before is None or m.start() < before]
        pos = ms[-1].end() if ms else 0
        text = text[:pos] + f'\n#include "{h}"' + text[pos:]
    return text


def snapshot(path):
    r = subprocess.run([os.path.join(ROOT, "match"), "--file", path], capture_output=True, text=True)
    snap = {}
    for l in (r.stdout + r.stderr).splitlines():
        m = re.match(r"(0x[0-9a-f]+)\s+(\S+)", l)
        if m:
            snap[m.group(1)] = m.group(2)
    return snap


def compile_errors(path):
    win = lambda q: "Z:" + q.replace("/", "\\")
    r = subprocess.run([os.path.join(ROOT, "cl"), "/nologo", "/c", "/EHsc", "/O2", "/Oy-", "/Gy", "/GS-", "/I",
                        win(os.path.join(ROOT, "include")), "/FoZ:\\tmp\\typevars.obj", win(path)], capture_output=True, text=True)
    return sum(1 for l in (r.stdout + r.stderr).splitlines() if "error" in l)


def pct(s):
    try:
        return -1.0 if s == "MATCH" else float(s.rstrip("%"))
    except ValueError:
        return -2.0


def worse(before, after):
    out = []
    for a, b in before.items():
        if a not in after:
            out.append(a)
        elif b == "MATCH" and after[a] != "MATCH":
            out.append(a)
        elif b != "MATCH" and after[a] != "MATCH" and pct(after[a]) < pct(b):
            out.append(a)
    return out


def main():
    argv = sys.argv[1:]
    apply = "--apply" in argv
    files = {os.path.realpath(a) for a in argv if not a.startswith("-")}
    if "--decide" in argv:   # --decide FILE: lines `src/x.cpp:LINE<TAB>var<TAB>Class` written by a human/agent who has the evidence
        dfile = argv[argv.index("--decide") + 1]
        files = {os.path.realpath(a) for a in argv if not a.startswith("-") and a != dfile}
        dec = collections.defaultdict(list)
        for l in open(dfile):
            f = l.rstrip("\n").split("\t")
            if len(f) >= 3 and ":" in f[0]:
                loc, line = f[0].rsplit(":", 1)
                path = os.path.join(ROOT, loc)
                if not files or path in files:
                    dec[path].append((int(line), f[1], f[2]))
    else:
        dec = decisions(files or None, "--levers" in argv)
    print(f"{sum(len(v) for v in dec.values())} single-verdict locals in {len(dec)} files")
    total = collections.Counter()
    for path, d in sorted(dec.items(), key=lambda kv: -len(kv[1])):
        records, status = analyse(path, d)
        ok = [k for k, v in status.items() if v == "ok"]
        for k, v in status.items():
            if v != "ok":
                total[v] += 1
        rel = os.path.relpath(path, ROOT)
        if not apply:
            print(f"{rel}: {len(ok)} typeable, {len(status) - len(ok)} skipped")
            total["typeable"] += len(ok)
            continue
        if not ok:
            continue
        original = open(path, encoding="latin-1").read()
        before = snapshot(path)
        open(path, "w", encoding="latin-1").write(apply_records(original, records))
        errors = compile_errors(path)
        after = snapshot(path) if not errors else {}
        w = worse(before, after) if not errors else []
        if not errors and not w:
            total["typed"] += len(ok)
            print(f"{rel}: {len(ok)} typed", flush=True)
            continue
        # one variable at a time, in order, keeping only what compiles and does not get worse
        open(path, "w", encoding="latin-1").write(original)
        kept = 0
        for r in records:
            cur = open(path, encoding="latin-1").read()
            open(path, "w", encoding="latin-1").write(apply_records(cur, [r]))
            if compile_errors(path) or worse(before, snapshot(path)):
                open(path, "w", encoding="latin-1").write(cur)
                total["restored (compile or ./match)"] += 1
            else:
                kept += 1
        total["typed"] += kept
        print(f"{rel}: {kept} of {len(ok)} typed (one at a time: {'compile errors' if errors else 'worse: ' + ','.join(w[:3])})", flush=True)
    print(dict(total))
    return 0


if __name__ == "__main__":
    sys.exit(main())
