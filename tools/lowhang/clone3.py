"""CTask-family Clone slots (Vfunc1) that call their class's ctor out of line: `return new X(field_a, &field_b, 3);`.
usage: python3 -I tools/lowhang/clone3.py [--dry]
Shape: EH frame, `push size; [mov esi,ecx]; call CTask::operator new (0x639c00)`, null test, argument pushes
(fields of this, their addresses, immediates, float fields/constants), `mov ecx,eax; call <ctor>` where the ctor
is a vtable writer of the slot's own class. The ctor is declared in the class block with a `// 0x` decl comment
and placeholder parameter types; a trailing `char field_<size-1>` pads the class to the pushed size when the known
fields don't reach it. Verified per file (MATCH + relocations)."""
import collections, os, re, struct, sys
sys.path.insert(0, "tools"); sys.path.insert(0, "tools/lowhang")
import match
from lowhang import classes, rowfile, units, claimed_by_other, verify_and_merge, done
import slotsig, leaf, lowhang

C, rows, ann = classes(), units(), done()
EXE = open(match.EXE, "rb").read()
dry = "--dry" in sys.argv
SZ = {"BYTE": 1, "WORD": 2, "DWORD": 4}
TY = {(1, ""): "char", (1, "zx"): "unsigned char", (2, ""): "short", (2, "zx"): "unsigned short", (4, ""): "int"}
TSZ = lambda t: int(t[4]) if t.startswith("bits") else 4 if t.endswith("*") else {"char": 1, "unsigned char": 1, "bool": 1, "short": 2, "unsigned short": 2, "double": 8}.get(t.split("[")[0], 4)
PAT = re.compile(r"^push ebp ; mov ebp,esp ; push 0xffffffff ; push 0x[0-9a-f]+ ; mov eax,fs:0x0 ; push eax ; "
                 r"mov DWORD PTR fs:0x0,esp ; push ecx ; (?:push (?:esi|edi|ebx) ; )*push 0x([0-9a-f]+) ; "
                 r"(?:mov (esi|edi|ebx),ecx ; )?call 0x639c00 ; add esp,0x4 ; mov DWORD PTR \[ebp-0x10\],eax ; "
                 r"mov DWORD PTR \[ebp-0x4\],0x0 ; test eax,eax ; je 0x[0-9a-f]+ ; (.*?) ?mov ecx,eax ; call 0x([0-9a-f]+) ; "
                 r"(?:pop (?:esi|edi|ebx) ; )*mov ecx,DWORD PTR \[ebp-0xc\] ; (?:pop (?:esi|edi|ebx) ; )*mov DWORD PTR fs:0x0,ecx ; mov esp,ebp ; pop ebp ; ret ; ")

def fmt(v):
    r = repr(float(v)); return (r if "." in r or "e" in r else r + ".0") + "f"

def parse(t):
    """[(kind, ...)] arguments in call order, or None. kinds: f (field off, size, zx), a (address of field), i, c (float const)."""
    m = PAT.match(t + " ; ")
    if not m: return None
    size, base, args, ctor = int(m.group(1), 16), m.group(2), m.group(3), int(m.group(4), 16)
    pushes = parse_args([x.strip() for x in args.split(";") if x.strip()], base)
    return pushes and (size, ctor, pushes)

def parse_args(xs, base, regs=None):
    """The pushed arguments in call order (see parse), or None. regs: known register values (e.g. a zero register)."""
    regs, st, pushes, resv = dict(regs or {}), [], [], set()
    k = 0
    while k < len(xs):
        x = xs[k]; k += 1
        b = re.escape(base) if base else "NONE"
        x = re.sub(r"\b([abcd])l\b", r"e\1x", x) if re.match(r"(mov|and|shr|movzx) ", x) else x  # 8-bit regs: tracked as their 32-bit register
        if mm := re.fullmatch(r"mov (\w+),(e[abcd]x)", x):
            if mm.group(2) not in regs: return None
            regs[mm.group(1)] = regs[mm.group(2)]; continue
        if mm := re.fullmatch(r"movzx (\w+),(e[abcd]x)", x):  # after the bit ops below
            v = regs.get(mm.group(2))
            if not v or v[0] != "bits" or v[4]: return None
            regs[mm.group(1)] = v; continue
        if mm := re.fullmatch(r"(and|shr) (e[abcd]x),(?:0x)?([0-9a-f]+)", x):  # 1..7-bit fields of a byte
            v = regs.get(mm.group(2)); n = int(mm.group(3), 16)
            if v and v[0] == "f" and v[2] == 1: v = ("bits", v[1], 0, 8, 0)
            if not v or v[0] != "bits": return None
            _, off, lo, w, sh = v
            if mm.group(1) == "and":
                q = (n & -n).bit_length() - 1; r_ = (n >> q).bit_length()
                if n != ((1 << r_) - 1) << q or q < sh or q + r_ > sh + w: return None
                v = ("bits", off, lo + q - sh, r_, q)
            elif n <= sh: v = ("bits", off, lo, w, sh - n)
            else: v = ("bits", off, lo + n - sh, w - (n - sh), 0)
            regs[mm.group(2)] = v; continue
        if mm := re.fullmatch(rf"(mov|movzx|movsx) (\w+),(BYTE|WORD|DWORD) PTR \[{b}(?:\+0x([0-9a-f]+))?\]", x):
            regs[mm.group(2)] = ("f", int(mm.group(4) or "0", 16), SZ[mm.group(3)], "zx" if mm.group(1) == "movzx" else ""); continue
        if mm := re.fullmatch(rf"lea (\w+),\[{b}\+0x([0-9a-f]+)\]", x): regs[mm.group(1)] = ("a", int(mm.group(2), 16)); continue
        if mm := re.fullmatch(r"xor (\w+),\1", x): regs[mm.group(1)] = ("i", 0); continue
        if mm := re.fullmatch(r"mov (\w+),0x([0-9a-f]+)", x): regs[mm.group(1)] = ("i", int(mm.group(2), 16)); continue
        if mm := re.fullmatch(rf"push DWORD PTR \[{b}(?:\+0x([0-9a-f]+))?\]", x): pushes.append(("f", int(mm.group(1) or "0", 16), 4, "")); continue
        if mm := re.fullmatch(r"push 0x([0-9a-f]+)", x): pushes.append(("i", int(mm.group(1), 16))); continue
        if mm := re.fullmatch(r"push (\w+)", x):  # an unknown register reserves a slot for a later fstp [esp+K]
            if mm.group(1) == "ecx": resv.add(len(pushes))  # `push ecx` also reserves a float slot
            pushes.append(regs.get(mm.group(1), ("slot",))); continue
        if mm := re.fullmatch(r"sub esp,0x([48c])", x): pushes += [("slot",)] * (int(mm.group(1), 16) // 4); continue
        if mm := re.fullmatch(r"fstp DWORD PTR \[esp(?:\+0x([0-9a-f]+))?\]", x):
            j = len(pushes) - 1 - int(mm.group(1) or "0", 16) // 4
            if not st or j < 0 or (pushes[j] != ("slot",) and j not in resv): return None
            pushes[j] = st.pop(); continue
        if base and (mm := re.fullmatch(rf"add {b},0x([0-9a-f]+)", x)):  # last use of this: the address of a field
            regs[base] = ("a", int(mm.group(1), 16)); base = None; continue
        if mm := re.fullmatch(rf"fld DWORD PTR \[{b}\+0x([0-9a-f]+)\]", x): st.append(("ff", int(mm.group(1), 16))); continue
        if mm := re.fullmatch(r"fld DWORD PTR ds:0x([0-9a-f]+)", x):
            st.append(("c", struct.unpack("<f", match.exe_bytes(EXE, int(mm.group(1), 16), 4))[0])); continue
        if x in ("fldz", "fld1"): st.append(("c", 0.0 if x == "fldz" else 1.0)); continue
        return None
    if st or ("slot",) in pushes: return None
    return list(reversed(pushes))

if __name__ == "__main__":
  work = collections.defaultdict(list)
  skip = collections.Counter()
  H = slotsig.parse()
  for c, r in C.items():
      if not re.fullmatch(r"\w+", c) or not r["bases"] or r["bases"][-1] != "CTask" or len(r["slots"]) < 2: continue
      inh, v = r["slots"][1]
      if inh or v in ann or c in H: continue
      p = parse(" ; ".join(x for _, x in leaf.match_body(v)))
      if not p: skip["shape"] += 1; continue
      size, ctor, args = p
      if ctor not in r["writers"]: skip["ctor not a writer"] += 1; continue
      b = r["bases"][0]
      if b not in H: skip["base not in a header"] += 1; continue
      path, row = rowfile(v, "tasks", rows)
      if claimed_by_other(path): skip["claimed"] += 1; continue
      src = open(path).read() if os.path.exists(path) else ""
      blk = re.search(rf"^class {c} [^\n]*\n(.*?)^}};", src, re.M | re.S)
      blk = blk.group(1) if blk else ""
      if re.search(rf"\b{c}\(", blk): skip["ctor declared"] += 1; continue
      known, minoff = slotsig.fields(b), slotsig.basesize(b)
      have = {o: t for o, (t, _) in leaf.existing_fields(path, c).items()}
      fields, texts, types, bad = {}, [], [], False
      def ftype(off, t):
          global bad
          cur = known.get(off) or have.get(off) or fields.get(off)
          if cur: return cur
          if off < minoff: return None
          fields[off] = t; return t
      for a in args:
          if a[0] in ("f", "ff"):
              t = ftype(a[1], "float" if a[0] == "ff" else TY[(a[2], a[3])])
              if t is None or (a[0] == "ff") != (t == "float") or (a[0] == "f" and TSZ(t) != a[2]) or "[" in t: bad = True; break
              texts.append(f"field_{a[1]:x}"); types.append(t)
          elif a[0] == "bits":
              _, off, lo, w, sh = a
              if (lo, w) == (0, 8) or lo + w > 8: bad = True; break
              t = f"bits1:{lo}+{w}"
              cur = known.get(off) or have.get(off) or fields.get(off)
              if off < minoff: bad = True; break
              if cur:
                  t = lowhang.bits_union(cur, t)
                  if not t: bad = True; break
              fields[off] = t
              texts.append(f"field_{off:x}_b{lo}"); types.append("unsigned char")
          elif a[0] == "a":
              t = ftype(a[1], "int")
              if t is None or "[" in t: bad = True; break
              texts.append(f"&field_{a[1]:x}"); types.append(t + "*")
          elif a[0] == "i":
              n = a[1] - (1 << 32) if a[1] >= 0x80000000 else a[1]
              texts.append(str(n)); types.append("int")
          else:
              texts.append(fmt(a[1])); types.append("float")
      if bad: skip["field types"] += 1; continue
      allf = {**{o: t for o, t in known.items()}, **have, **fields}
      for o, t in list(allf.items()):  # overlap check of the new fields
          if o in fields and any(o2 != o and o2 < o + TSZ(t) and o < o2 + TSZ(t2) for o2, t2 in allf.items()): bad = True
      end = max([minoff] + [o + TSZ(t) for o, t in allf.items()])
      if bad or end > size: skip["layout"] += 1; continue
      if (end + 3) // 4 * 4 < size: fields[size - 1] = "char"
      decls = [f"    {c}({', '.join(types)}); // 0x{ctor:x}"]
      if not re.search(r"\bVfunc1\(", blk): decls.append("    CTask* Vfunc1();")
      own = {i for i, (inh2, x) in enumerate(r["slots"]) if not inh2}
      hdr = open("include/" + slotsig.header_of(b)).read()
      for i, x in enumerate(slotsig.slots(b)):  # own overrides of pure slots (no abstract class for `new`)
          if x and x[0] != "~" and i in own and i != 1 and not re.search(rf"\b{x[0]}\(", blk):
              if re.search(rf"\b{x[0]}\([^)]*\)\s*=\s*0;", hdr): decls.append(f"    {x[1]} {x[0]}({', '.join(x[2])});")
      defn = f"// 0x{v:x}\nCTask* {c}::Vfunc1() {{ return new {c}({', '.join(texts)}); }}"
      work[path].append(dict(addr=v, defn=defn, cls=c, more={c: decls}, fields={o: (t, "") for o, t in fields.items()},
                             row=row, classinfo=(b, r["vt"])))
  print("skipped:", dict(skip), file=sys.stderr)
  tot = 0
  for path, items in sorted(work.items()):
      if dry:
          print("==", path); [print(it["defn"], "|", " ".join(it["more"][it["cls"]]), it["fields"]) for it in items]; continue
      res = verify_and_merge(path, min(i["row"] for i in items), items, {k: slotsig.basesize(k) for k in H}, ["Task.h"])
      m = sum(v == "MATCH" for v in res.values()); tot += m
      print(f"{path}: {m}/{len(items)}", *(f"{a:x} {v[:60]}" for a, v in res.items() if v != "MATCH"))
  print("matched", tot)
