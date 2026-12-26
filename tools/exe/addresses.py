"""Our symbol names -> addresses in the original executable, for the checkers (declcheck, vtcheck, contribcheck).
The build does not need it: names in the source are enough to link."""
import collections, re, struct

from original import DIR32, REL32, match, relocs  # original.py puts tools/ on the path


def reloc_targets(objs, info, orig):
    """name -> {original addresses} from relocations inside our functions that match byte-for-byte."""
    seen = collections.defaultdict(set)
    obj_of, coffs = dict(objs), {}
    for addr, src, target, prefix in match.annotations():
        obj = obj_of.get(src)
        if not obj:
            continue
        data, secs, syms = info[obj]
        if obj not in coffs:  # once per object, not once per function
            coffs[obj] = match.coff(data)
        parsed = coffs[obj]
        got = match.extract(addr, parsed, target, prefix, orig.data)
        if isinstance(got, str):
            continue
        mine, theirs, _, fn = got
        if mine != theirs:
            continue
        sec = secs[fn["sec"] - 1]
        for va, si, typ in sec["rels"]:
            if not fn["value"] <= va < fn["value"] + len(mine):
                continue
            s = syms[si]
            if s["sec"] != 0 or s["cls"] != 2:
                continue
            fa = addr + va - fn["value"]
            field = orig.u32(fa)
            addend = struct.unpack_from("<i", sec["data"], va)[0]
            t = (fa + 4 + field) if typ == REL32 else field if typ == DIR32 else None
            if t is not None:
                seen[s["name"]].add((t - addend) & 0xffffffff)
    return seen


def resolver(objs, info, orig):
    """address_of(name) -> (original address, how) or (None, None) for our symbol names."""
    seen = reloc_targets(objs, info, orig)
    lo, hi = orig.sections[".text"][0], orig.sections[".reloc"][0]
    decl = relocs.decl_addresses(lo, hi)
    vtables = relocs.load_vtables()

    # These constructor overloads share a declaration key. Their reconstructed
    # bodies have distinct raw names and the same thiscall argument layout.
    run_anim_ctors = {
        "??0CTaskSimpleRunAnim@@QAE@HHMD@Z": 0x639f80,
        "??0CTaskSimpleRunAnim@@QAE@HHMFPBDD@Z": 0x639fd0,
    }

    def address_of(name):
        if name in run_anim_ctors:
            return run_anim_ctors[name], "constructor overload"
        k = relocs.name_key(name)
        if k and len(decl.get(k, ())) == 1:
            return next(iter(decl[k])), "decl comment"
        if name.startswith("??_7"):
            v = vtables.get(name[4:].split("@")[0])
            if v and len(v) == 1:
                return next(iter(v)), "vtable"
        if len(seen.get(name, ())) == 1:
            return next(iter(seen[name])), "reloc analysis"
        m = None if re.match(r"\?[^@?]+@\?(?:\d|[A-P]+@)\?\?", name) else re.search(r"_([0-9a-f]{6,8})(?:@|$)", k[1] if k else name)  # a function-local static carries its function's suffix
        if m and orig.in_image(int(m.group(1), 16)):
            return int(m.group(1), 16), "name suffix"
        return None, None
    return address_of
