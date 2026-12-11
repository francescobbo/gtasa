"""Select native function owners and move generated initializers into one ordered table."""

import collections
import os
import re
import struct

import match
import relocs

LNK_REMOVE = 0x800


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
    return bytes(buf), sections


def write_patch(src, obj, data, info, directory, read_info):
    os.makedirs(directory, exist_ok=True)
    path = os.path.join(directory, os.path.basename(obj))
    with open(path, "wb") as f:
        f.write(data)
    info[path] = read_info(path)
    return src, path


def select_comdats(objs, info, annotations, directory, read_info, warn):
    """Discard non-owner select-any function copies; preserve ambiguous/unannotated ones."""
    definitions = collections.defaultdict(list)
    owners = collections.defaultdict(set)
    by_src = dict(objs)
    for _, obj in objs:
        data, _, syms = info[obj]
        aux = section_aux(data)
        for sym in syms.values():
            if sym["func"] and sym["cls"] == 2 and sym["sec"] > 0:
                definitions[sym["name"]].append((obj, sym["sec"], aux.get(sym["sec"], (0, 0))[0]))
    for _, src, target, prefix in annotations:
        obj = by_src.get(src)
        if not obj:
            continue
        names = {s["name"] for s in info[obj][2].values()
                 if s["func"] and s["cls"] == 2 and s["sec"] > 0 and
                 (s["name"] == target if target else prefix and s["name"].startswith(prefix))}
        if len(names) == 1:
            owners[next(iter(names))].add(obj)
    drop = collections.defaultdict(set)
    report = []
    for name, copies in definitions.items():
        if len(copies) < 2 or any(selection != 2 for _, _, selection in copies) or name not in owners:
            continue
        if len(owners[name]) != 1:
            warn(f"COMDAT {name}: {len(owners[name])} annotated owners; selection unchanged")
            continue
        owner = next(iter(owners[name]))
        for obj, sec, _ in copies:
            if obj != owner:
                drop[obj].add(sec)
        report.append(dict(symbol=name, owner=owner, discarded=[o for o, _, _ in copies if o != owner]))
    # An aliased section cannot be discarded if it also owns another native symbol.
    for name, objects in owners.items():
        for obj, sec, _ in definitions.get(name, []):
            if obj in objects and sec in drop[obj]:
                raise ValueError(f"conflicting COMDAT owners share a section: {name} in {obj}")
    out = []
    for src, obj in objs:
        if drop[obj]:
            patched, _ = discard_sections(info[obj][0], drop[obj])
            out.append(write_patch(src, obj, patched, info, directory, read_info))
        else:
            out.append((src, obj))
    return out, report


def export_symbols(data, names):
    """Rename raw-index symbols and make their definitions external, preserving relocations."""
    buf = bytearray(data)
    symptr, count = struct.unpack_from("<II", data, 8)
    table = symptr + count * 18
    length = struct.unpack_from("<I", data, table)[0]
    strings = bytearray(data[table:table + length])
    for index, name in names.items():
        off = symptr + index * 18
        struct.pack_into("<II", buf, off, 0, len(strings))
        strings += name.encode() + b"\0"
        buf[off + 16] = 2
    struct.pack_into("<I", strings, 0, len(strings))
    return bytes(buf[:table] + strings + buf[table + length:])


def order_initializers(objs, info, annotations, native_entries, directory, read_info):
    """Export annotated init functions and remove their compiler-made .CRT$XCU entries.

    Unknown entries fail closed: leaving them would silently keep an extra early
    initializer, while discarding them could lose required side effects.
    """
    targets = collections.defaultdict(lambda: collections.defaultdict(set))
    for addr, src, target, _ in annotations:
        if target and target.startswith("??__E"):
            targets[src][target].add(addr)
    native = set(native_entries)
    exports, out = {}, []
    for src, obj in objs:
        data, secs, syms = info[obj]
        remove, names = set(), {}
        for secno, sec in enumerate(secs, 1):
            if sec["name"] != ".CRT$XCU":
                continue
            if len(sec["data"]) != 4 * len(sec["rels"]) or {r[0] for r in sec["rels"]} != set(range(0, len(sec["data"]), 4)):
                raise ValueError(f"unsupported .CRT$XCU layout in {src}")
            for _, index, typ in sec["rels"]:
                sym = syms[index]
                addresses = targets[src].get(sym["name"], set())
                if typ != 6 or not sym["func"] or sym["sec"] <= 0 or len(addresses) != 1:
                    raise ValueError(f"unmapped .CRT$XCU initializer in {src}: {sym['name']}")
                addr = next(iter(addresses))
                if addr not in native:
                    raise ValueError(f"initializer {addr:#x} in {src} is absent from the native table")
                name = f"GtaInit_{addr:x}"
                if addr in exports:
                    raise ValueError(f"duplicate initializer owner at {addr:#x}")
                names[index] = name
                exports[addr] = name
            remove.add(secno)
        if remove:
            patched = export_symbols(data, names)
            patched, _ = discard_sections(patched, remove)
            out.append(write_patch(src, obj, patched, info, directory, read_info))
        else:
            out.append((src, obj))
    return out, exports


def verify_linked_layout(executable, mapfile, comdats, initializer_order):
    """Verify actual selected code and every initializer pointer in the linked image."""
    with open(executable, "rb") as f:
        image = f.read()
    with open(mapfile) as f:
        maptext = f.read()
    symbols = {}
    for line in maptext.splitlines():
        hit = re.match(r"\s+[0-9a-f]+:[0-9a-f]+\s+(\S+)\s+([0-9a-f]+)\s+(.+)", line, re.I)
        if hit:
            symbols[hit[1]] = (int(hit[2], 16), hit[3].split()[-1].replace("\\", "/").split("/")[-1])
    for row in comdats:
        name, owner = row["symbol"], row["owner"]
        actual = symbols.get(name)
        if actual is None or actual[1].lower() != os.path.basename(owner).lower():
            raise ValueError(f"linked COMDAT owner differs for {name}: {actual}, wanted {owner}")
        with open(owner, "rb") as f:
            object_data = f.read()
        secs, syms = match.coff(object_data)
        fn = next(s for s in syms if s["name"] == name and s["func"] and s["sec"] > 0)
        sec, start = secs[fn["sec"] - 1], fn["value"]
        end = min([s["value"] for s in syms if s["func"] and s["sec"] == fn["sec"] and s["value"] > start]
                  + [len(sec["data"])])
        expected = bytearray(sec["data"][start:end])
        linked = bytearray(match.exe_bytes(image, actual[0], end - start))
        for offset, _, _ in sec["rels"]:
            if start <= offset < end:
                expected[offset - start:offset - start + 4] = bytes(4)
                linked[offset - start:offset - start + 4] = bytes(4)
        if expected != linked:
            raise ValueError(f"linked COMDAT body differs from owner: {name}")
    tables = []
    for line in maptext.splitlines():
        hit = re.match(r"\s+([0-9a-f]+):([0-9a-f]+)\s+([0-9a-f]+)H\s+\.CRT\$XCU\s", line, re.I)
        if hit:
            tables.append(tuple(int(hit[i], 16) for i in (1, 2, 3)))
    if len(tables) != 1 or tables[0][2] != 4 * len(initializer_order):
        raise ValueError(f"linked initializer table size differs: {tables}, expected {len(initializer_order)} entries")
    segment, offset, size = tables[0]
    address = match.pe_sections(image)[segment - 1][1] + offset
    pointers = struct.unpack(f"<{len(initializer_order)}I", match.exe_bytes(image, address, size))
    for index, ((original, name), pointer) in enumerate(zip(initializer_order, pointers)):
        if name not in symbols or pointer != symbols[name][0]:
            raise ValueError(f"initializer #{index} ({original:#x}, {name}) points to {pointer:#x}")
    return dict(canonical_comdats=len(comdats), initializer_entries=len(pointers), initializer_table=hex(address))
