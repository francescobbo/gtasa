"""One definition per function: keep the annotated one, discard the copies that other units inline."""

import collections
import os
import struct

import match
import relocs

LNK_REMOVE = 0x800
ANY = 2  # IMAGE_COMDAT_SELECT_ANY: an inline function or a template


def section_aux(data):
    """Section number -> (selection, associated section), including chained associations."""
    symptr, nsym = struct.unpack_from("<II", data, 8)
    count = struct.unpack_from("<H", data, 2)[0]
    out, i = {}, 0
    while i < nsym:
        off = symptr + i * 18
        value, sec, typ, cls, naux = struct.unpack_from("<IhHBB", data, off + 8)
        if cls == 3 and typ == 0 and value == 0 and naux and 0 < sec <= count and sec not in out:
            flags = struct.unpack_from("<I", data, 20 + (sec - 1) * 40 + 36)[0]
            if flags & 0x1000:
                out[sec] = (data[off + 32], struct.unpack_from("<H", data, off + 30)[0])
        i += 1 + naux
    return out


def discard_sections(data, sections):
    """Remove contributions and redirect their external symbols to retained definitions.

    LNK_REMOVE alone is insufficient: LINK can select the removed COMDAT's still-
    defined key and resolve calls to image base. Its definitions must become UNDEF.
    """
    sections = set(sections)
    associations = section_aux(data)
    while True:
        more = {s for s, (selection, parent) in associations.items()
                if selection == 5 and parent in sections}
        if more <= sections:
            break
        sections |= more
    buf = bytearray(data)
    for sec in sections:
        hdr = 20 + (sec - 1) * 40
        buf[hdr:hdr + 8] = b".discard"
        struct.pack_into("<I", buf, hdr + 36, LNK_REMOVE)
    symbols = relocs.obj_symbols(data)
    original_sections, _ = match.coff(data)
    removed_refs, live_names = set(), set()
    for secno, sec in enumerate(original_sections, 1):
        for _, index, _ in sec["rels"]:
            if secno in sections:
                removed_refs.add(index)
            else:
                live_names.add(symbols[index]["name"])
    symptr = struct.unpack_from("<I", data, 8)[0]
    for i, sym in symbols.items():
        if sym["sec"] in sections and sym["cls"] == 2:
            struct.pack_into("<Ih", buf, symptr + i * 18 + 8, 0, 0)
        elif sym["cls"] == 2 and sym["sec"] == 0 and i in removed_refs and sym["name"] not in live_names:
            # LINK still resolves UNDEF records referenced only by discarded
            # sections. Make these local absolute symbols, without exporting a
            # zero-valued definition that could capture another object's calls.
            struct.pack_into("<Ih", buf, symptr + i * 18 + 8, 0, -1)
            buf[symptr + i * 18 + 16] = 3
    return bytes(buf)


def select_comdats(objs, info, annotations, directory, warn):
    """Keep the definition that its source annotates with an address; in patched copies of the other objects, turn
    their copies into references to it. The original inlines many constructors and destructors into several units, so
    our units define them again (`inline`), and Microsoft's linker refuses an inline copy next to a normal definition."""
    definitions = collections.defaultdict(list)
    owners = collections.defaultdict(set)
    by_src = dict(objs)
    for _, obj in objs:
        data, _, syms = info[obj]
        aux = section_aux(data)
        for sym in syms.values():
            if sym["func"] and sym["cls"] == 2 and sym["sec"] > 0:
                definitions[sym["name"]].append((obj, sym["sec"], aux.get(sym["sec"], (0, 0))[0]))
    names_of = {obj: {s["name"] for s in info[obj][2].values() if s["func"] and s["cls"] == 2 and s["sec"] > 0}
                for _, obj in objs}
    for _, src, target, prefix in annotations:
        obj = by_src.get(src)
        if obj:
            names = {target} & names_of[obj] if target else {n for n in names_of[obj] if prefix and n.startswith(prefix)}
            if len(names) == 1:
                owners[next(iter(names))].add(obj)
    drop = collections.defaultdict(set)
    for name, copies in definitions.items():
        if len(copies) < 2 or name not in owners:
            continue
        if len(owners[name]) != 1:
            warn(f"{name}: annotated in {len(owners[name])} units, the linker takes the first")
            continue
        owner = next(iter(owners[name]))
        for obj, sec, selection in copies:
            if obj != owner and selection == ANY:  # a second normal definition stays: the linker reports it
                drop[obj].add(sec)
    for name, objects in owners.items():
        for obj, sec, _ in definitions.get(name, []):
            if obj in objects and sec in drop[obj]:
                raise ValueError(f"conflicting COMDAT owners share a section: {name} in {obj}")
    os.makedirs(directory, exist_ok=True)
    out = []
    for src, obj in objs:
        if drop[obj]:
            data = discard_sections(info[obj][0], drop[obj])
            obj = os.path.join(directory, os.path.basename(obj))
            with open(obj, "wb") as f:
                f.write(data)
        out.append((src, obj))
    return out
