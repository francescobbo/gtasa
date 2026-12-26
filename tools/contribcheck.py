#!/usr/bin/env python3
"""Audit source data and COFF contributions before executable-builder pinning.

Usage: python3 -I tools/contribcheck.py [src/Audio] [--out build/contribcheck/audio]
Compiles a private object snapshot; never edits sources or uses build/match objects.
Exit 1: confirmed data differences; 2: failed/unstable snapshot; 0: no confirmed
differences (UNKNOWN/EQUIVALENT rows still require investigation).
"""
import argparse
import bisect
import collections
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
import datetime
import hashlib
import inspect
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import time
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / "exe"))
import addresses
import original
import clangdb
import fieldify
import match
import relocs
from object_selection import section_aux

ROOT = Path(match.ROOT)
DIR32, DIR32NB, REL32 = 6, 7, 20


def relative(path):
    return os.path.relpath(path, ROOT)


class Image(original.Orig):
    """Original image reads include virtual zero-fill, never adjacent file bytes."""
    def __init__(self, path):
        self.data = Path(path).read_bytes()
        pe = struct.unpack_from("<I", self.data, 0x3c)[0]
        if struct.unpack_from("<H", self.data, pe + 24)[0] != 0x10b:
            raise ValueError("requires a PE32 image")
        self.base = struct.unpack_from("<I", self.data, pe + 52)[0]
        count = struct.unpack_from("<H", self.data, pe + 6)[0]
        header = pe + 24 + struct.unpack_from("<H", self.data, pe + 20)[0]
        self.sections = {}
        for i in range(count):
            off = header + i * 40
            name = self.data[off:off + 8].rstrip(b"\0").decode()
            vs, va, rs, raw = struct.unpack_from("<IIII", self.data, off + 8)
            flags = struct.unpack_from("<I", self.data, off + 36)[0]
            self.sections[name] = self.base + va, vs, rs, raw, flags
        self.secs = [(n, a, max(vs, rs), raw) for n, (a, vs, rs, raw, _) in self.sections.items()]
        self.dirs = [struct.unpack_from("<II", self.data, pe + 120 + 8 * i) for i in range(16)]
        self.iat = self._imports()
        self.sites = set(self._reloc_sites())

    def read(self, address, size):
        if size == 0:
            return b""
        for start, virtual, raw_size, raw, _ in self.sections.values():
            offset = address - start
            if 0 <= offset and offset + size <= max(virtual, raw_size):
                available = max(0, min(size, raw_size - offset))
                payload = self.data[raw + offset:raw + offset + available] if available else b""
                if len(payload) != available:
                    return None
                return payload + bytes(size - available)
        return None

    def executable_address(self, address):
        return any(start <= address < start + max(virtual, raw_size) and flags & 0x20000000
                   for start, virtual, raw_size, _, flags in self.sections.values())


class Object:
    def __init__(self, source, path):
        self.source, self.path = str(source), str(path)
        self.raw = Path(path).read_bytes()
        self.symbols = relocs.obj_symbols(self.raw)
        self.sections = []
        symptr, count = struct.unpack_from("<II", self.raw, 8)
        strings = symptr + count * 18
        for i in range(struct.unpack_from("<H", self.raw, 2)[0]):
            off = 20 + i * 40
            name = self.raw[off:off + 8].rstrip(b"\0").decode()
            if name.startswith("/") and name[1:].isdigit():
                start = strings + int(name[1:])
                name = self.raw[start:self.raw.index(b"\0", start)].decode()
            size, raw, rp = struct.unpack_from("<III", self.raw, off + 16)
            nrel = struct.unpack_from("<H", self.raw, off + 32)[0]
            flags = struct.unpack_from("<I", self.raw, off + 36)[0]
            skip = 0
            if flags & 0x01000000:
                nrel, skip = struct.unpack_from("<I", self.raw, rp)[0], 1
            relocations = [struct.unpack_from("<IIH", self.raw, rp + j * 10) for j in range(skip, nrel)]
            zero = bool(flags & 0x80) and not raw
            payload = None if zero else self.raw[raw:raw + size]
            if payload is not None and len(payload) != size:
                raise ValueError(f"truncated section {name} in {path}")
            align_code = (flags >> 20) & 15
            self.sections.append(dict(name=name, size=size, data=payload, rels=relocations, flags=flags,
                                      zero=zero, alignment=1 << (align_code - 1) if align_code else None))
        self.parsed = self.sections, list(self.symbols.values())
        self.associations = section_aux(self.raw)
        self.types, self.type_errors, self.annotations = {}, [], {}
        starts = collections.defaultdict(set)
        for s in self.symbols.values():
            if s["func"]:
                starts[s["sec"]].add(s["value"])
        self.function_starts = {sec: sorted(v) for sec, v in starts.items()}
        self.by_place = {}  # (name, section, offset) -> first symbol there
        for s in self.symbols.values():
            self.by_place.setdefault((s["name"], s["sec"], s["value"]), s)

    def bytes(self, section, offset, size):
        sec = self.sections[section - 1]
        if offset < 0 or offset + size > sec["size"]:
            return None
        return bytes(size) if sec["zero"] else sec["data"][offset:offset + size]


def type_definitions(source, ci, includes=None):
    """Exact target type extents; no next-symbol size inference. `includes` collects the files parsed."""
    tu = ci.Index.create().parse(str(source), args=clangdb.flags()[1:] + fieldify.RESOURCE_ARGS)
    errors = [str(d) for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error]
    if includes is not None:
        includes.update(str(Path(i.include.name).resolve()) for i in tu.get_includes())
    definitions, ours, texts = {}, {}, {}
    functions = (ci.CursorKind.FUNCTION_DECL, ci.CursorKind.CXX_METHOD, ci.CursorKind.CONSTRUCTOR,
                 ci.CursorKind.DESTRUCTOR, ci.CursorKind.CONVERSION_FUNCTION)

    def project_file(name):
        """Resolved once per file name: per cursor, the file system calls dominated the audit."""
        if name not in ours:
            file = Path(name).resolve()
            ours[name] = file if file.is_relative_to(ROOT / "src") or file.is_relative_to(ROOT / "include") else None
        return ours[name]

    def may_hold_static(cursor):
        """A body whose text has no `static` has no static local (no project macro expands to one)."""
        start, end = cursor.extent.start, cursor.extent.end
        if not start.file or not end.file or start.file.name != end.file.name:
            return True
        name = start.file.name
        if name not in texts:
            texts[name] = Path(name).read_bytes()
        return b"static" in texts[name][start.offset:end.offset]

    def walk(cursor):
        location = cursor.location.file
        if location and project_file(location.name) is None:
            return
        if cursor.kind in functions and not may_hold_static(cursor):
            return
        if cursor.kind == ci.CursorKind.VAR_DECL and cursor.is_definition() and cursor.location.file:
            parent = cursor.semantic_parent.kind
            local = parent in (ci.CursorKind.FUNCTION_DECL, ci.CursorKind.CXX_METHOD,
                               ci.CursorKind.CONSTRUCTOR, ci.CursorKind.DESTRUCTOR)
            if local and cursor.storage_class != ci.StorageClass.STATIC:
                return
            file = project_file(location.name)
            size, align = cursor.type.get_size(), cursor.type.get_align()
            definitions[cursor.mangled_name] = dict(name=cursor.spelling, type=cursor.type.spelling,
                                                   size=size if size >= 0 else None,
                                                   alignment=align if align > 0 else None,
                                                   file=relative(file), line=cursor.location.line,
                                                   local_static=local)
            return  # Do not walk huge aggregate initializer expressions.
        for child in cursor.get_children():
            # Ordinary locals are irrelevant, but static locals remain contributions.
            walk(child)

    walk(tu.cursor)
    return definitions, errors


def type_worker(source):
    """Process-pool entry: the cursor walk is pure Python, so threads would share one core."""
    includes = set()
    return type_definitions(source, fieldify.load_clang(), includes), sorted(includes)


def function_extent(unit, symbol):
    start, secno = symbol["value"], symbol["sec"]
    starts = unit.function_starts.get(secno, ())
    i = bisect.bisect_right(starts, start)
    return (starts[i] if i < len(starts) else unit.sections[secno - 1]["size"]) - start


def kind(name, code=False):
    if name.startswith(("??_G", "??_E")):
        return "deleting_destructor"
    if name.startswith("??__E"):
        return "initializer"
    if name.startswith("??__F"):
        return "shutdown"
    if name.startswith("??0"):
        return "constructor"
    if name.startswith("??1"):
        return "destructor"
    if name.startswith(("__unwind", "__ehhandler", "__catch")):
        return "eh_funclet" if code else "eh_data"
    if name.startswith("??_7"):
        return "vtable"
    if name.startswith("??_R"):
        return "rtti"
    if name.startswith("??_C"):
        return "string"
    if name.startswith(("__real@", "__xmm@")):
        return "numeric_constant"
    if name.startswith(("__eh", "__unwind", "__catch", "$")):
        return "eh_data" if not code else "compiler_helper"
    return "function" if code else "data"


class Progress:
    """`label: i/total (pct), elapsed, eta` on stderr at most every `every` seconds: the audit phases run for minutes."""
    def __init__(self, label, total, every=5.0):
        self.label, self.total, self.every = label, max(total, 1), every
        self.start = self.last = time.time()
        self.i = 0
        print(f"audit: {label} ({total} items)", file=sys.stderr, flush=True)

    def tick(self, detail=""):
        self.i += 1
        now = time.time()
        if now - self.last >= self.every:
            self.last = now
            spent = now - self.start
            eta = spent * (self.total - self.i) / self.i
            print(f"audit: {self.label} {self.i}/{self.total} ({100 * self.i // self.total}%) {spent:.0f}s elapsed, "
                  f"~{eta:.0f}s left {detail}", file=sys.stderr, flush=True)

    def done(self):
        print(f"audit: {self.label} done in {time.time() - self.start:.1f}s", file=sys.stderr, flush=True)


class Audit:
    def __init__(self, image, units, address_of, annotations):
        self.image, self.units, self.address_of = image, units, address_of
        self.relocation_sites = sorted(image.sites)
        self.known = collections.defaultdict(set)
        self.observed = collections.defaultdict(set)
        self.anchors = collections.defaultdict(list)
        self.annotation_issues = []
        self.function_rows = []
        self.library_addresses = relocs.load_libcmt()
        by_source = {u.source: u for u in units}
        for address, source, target, prefix in annotations:
            unit = by_source.get(source)
            if unit is None:
                continue
            hits = [(i, s) for i, s in unit.symbols.items() if s["func"] and s["sec"] > 0 and
                    (s["name"] == target if target else prefix and s["name"].startswith(prefix))]
            if len(hits) != 1:
                self.annotation_issues.append(dict(source=relative(source), address=hex(address),
                                                   reason="annotation does not select one emitted function",
                                                   target=target or prefix, matches=len(hits)))
                continue
            index, symbol = hits[0]
            unit.annotations[index] = address
            self.known[(unit.source, symbol["name"])].add(address)
        self._code_anchors()
        self.discover_code()

    def address(self, unit, symbol):
        local = self.known.get((unit.source, symbol["name"]), set())
        if len(local) == 1:
            return next(iter(local)), "annotation"
        address, how = self.address_of(symbol["name"])
        # Generated EH/local-static names contain their *parent function's*
        # numeric suffix. That is not the helper/data object's address.
        if how == "name suffix" and ((symbol["name"].startswith("__") and "$" in symbol["name"]) or
                                      re.match(r"\?[^@?]+@\?(?:\d|[A-P]+@)\?\?", symbol["name"])):
            address, how = None, None
        if address is not None:
            return address, how
        library = self.library_addresses.get(symbol["name"], set())
        if len(library) == 1:
            return next(iter(library)), "libcmt"
        local = relocs.local_static_address(symbol["name"], unit.source, self.image.sections[".text"][0],
                                            self.image.sections[".reloc"][0])
        if local is not None:
            return local, "local static comment"
        key = (unit.source if symbol["cls"] == 3 else "external", symbol["name"])
        observed = self.observed.get(key, set())
        if len(observed) == 1 and not symbol["name"].startswith("."):
            return next(iter(observed)), "observed reference"
        return None, None

    def observe(self, unit, symbol, point, native, reason):
        self.anchors[(unit.source, symbol["sec"])].append(dict(offset=point, address=native, reason=reason))
        if not symbol["name"].startswith("."):
            key = (unit.source if symbol["cls"] == 3 else "external", symbol["name"])
            self.observed[key].add(native - (point - symbol["value"]))

    def _code_anchors(self):
        progress = Progress("code anchors (per unit)", len(self.units))
        for unit in self.units:
            progress.tick(relative(unit.source))
            for index, symbol in unit.symbols.items():
                if not symbol["func"] or symbol["sec"] <= 0:
                    continue
                address = unit.annotations.get(index)
                row = dict(source=relative(unit.source), symbol=symbol["name"], kind=kind(symbol["name"], True),
                           section=symbol["sec"], offset=symbol["value"], size=function_extent(unit, symbol),
                           annotated_address=hex(address) if address is not None else None)
                if address is not None:
                    self.observe(unit, symbol, symbol["value"], address, "annotation")
                    result = match.extract(address, unit.parsed, symbol["name"], None, self.image.data)
                    same = not isinstance(result, str) and result[0] == result[1]
                    same = same and self.code_relocations_match(unit, symbol, address, row["size"])
                    row["body_match"] = same
                    if same:
                        sec = unit.sections[symbol["sec"] - 1]
                        for offset, si, typ in sec["rels"]:
                            if not symbol["value"] <= offset < symbol["value"] + row["size"]:
                                continue
                            field_address = address + offset - symbol["value"]
                            field = self.image.read(field_address, 4)
                            if field is None or typ not in (DIR32, REL32, DIR32NB):
                                continue
                            value = struct.unpack("<I", field)[0]
                            native = (value + field_address + 4 if typ == REL32 else
                                      value + self.image.base if typ == DIR32NB else value) & 0xffffffff
                            target = unit.symbols[si]
                            if target["sec"] > 0:
                                addend = struct.unpack_from("<i", sec["data"], offset)[0]
                                self.observe(unit, target, target["value"] + addend, native,
                                             f"matched code {address:#x}+{offset - symbol['value']:#x}")
                self.function_rows.append(row)

    def code_relocations_match(self, unit, symbol, address, size):
        source = {address + off - symbol["value"] for off, _, typ in unit.sections[symbol["sec"] - 1]["rels"]
                  if typ == DIR32 and symbol["value"] <= off < symbol["value"] + size}
        lo = bisect.bisect_left(self.relocation_sites, address)
        hi = bisect.bisect_left(self.relocation_sites, address + size)
        return source == set(self.relocation_sites[lo:hi])

    def discover_code(self):
        """Follow matching observed EH/helper code, without treating context copies as owners."""
        by_source = {relative(u.source): u for u in self.units}
        checked = set()
        for round_ in range(8):
            progress = False
            tick = Progress(f"discover code, round {round_ + 1} (per function)", len(self.function_rows))
            for row in self.function_rows:
                tick.tick(row["source"])
                if row["annotated_address"] is not None:
                    continue
                unit = by_source[row["source"]]
                symbol = unit.by_place[(row["symbol"], row["section"], row["offset"])]
                key = (unit.source if symbol["cls"] == 3 else "external", symbol["name"])
                for address in sorted(self.observed.get(key, set())):
                    visit = (unit.source, row["symbol"], address)
                    if visit in checked:
                        continue
                    checked.add(visit)
                    result = match.extract(address, unit.parsed, symbol["name"], None, self.image.data)
                    same = not isinstance(result, str) and result[0] == result[1]
                    same = same and self.code_relocations_match(unit, symbol, address, row["size"])
                    if same:
                        end = address + len(result[0])
                        same = self.image.read(end, 1) == b"\xcc" or end in match._starts() or end in match.section_ends(self.image.data)
                    row.setdefault("observed_copies", []).append(dict(address=hex(address), body_match=same))
                    if not same:
                        continue
                    sec = unit.sections[symbol["sec"] - 1]
                    for offset, si, typ in sec["rels"]:
                        if not row["offset"] <= offset < row["offset"] + row["size"] or typ not in (DIR32, DIR32NB, REL32):
                            continue
                        field_address = address + offset - row["offset"]
                        value = struct.unpack("<I", self.image.read(field_address, 4))[0]
                        native = (value + field_address + 4 if typ == REL32 else
                                  value + self.image.base if typ == DIR32NB else value) & 0xffffffff
                        target = unit.symbols[si]
                        if target["sec"] > 0:
                            addend = struct.unpack_from("<i", sec["data"], offset)[0]
                            self.observe(unit, target, target["value"] + addend, native,
                                         f"matching observed helper {address:#x}")
                    progress = True
            if not progress:
                break

    def compare(self, unit, secno, start, size, address, depth=0, seen=None):
        """Compare a bounded object, checking pointer identity or bounded target content."""
        seen = set() if seen is None else seen
        key = (unit.source, secno, start, size, address)
        if key in seen:
            return "UNKNOWN", [dict(reason="cyclic target; placement identity unresolved", unknown=True)]
        seen = seen | {key}
        ours = unit.bytes(secno, start, size)
        original = self.image.read(address, size)
        if ours is None or original is None:
            return "UNKNOWN", [dict(reason="declared extent exceeds object/image storage")]
        sec = unit.sections[secno - 1]
        masked, issues, equivalent, unknown = set(), [], False, False
        source_relocs = {off: (si, typ) for off, si, typ in sec["rels"] if start <= off < start + size}
        lo = bisect.bisect_left(self.relocation_sites, address)
        hi = bisect.bisect_left(self.relocation_sites, address + size)
        for native_site in self.relocation_sites[lo:hi]:
            if start + native_site - address not in source_relocs:
                issues.append(dict(offset=native_site - address, reason="native relocation missing from source object"))
        for offset, (si, typ) in source_relocs.items():
            local = offset - start
            if local + 4 > size:
                return "UNKNOWN", [dict(reason="relocation crosses declared object extent", offset=local)]
            masked.update(range(local, local + 4))
            target = unit.symbols[si]
            if typ not in (DIR32, DIR32NB, REL32):
                issues.append(dict(offset=local, reason=f"unsupported relocation type {typ}", unknown=True))
                unknown = True
                continue
            if typ == DIR32 and address + local not in self.image.sites:
                issues.append(dict(offset=local, reason="source pointer relocation absent from native relocation table"))
            if typ != DIR32 and address + local in self.image.sites:
                issues.append(dict(offset=local, reason="native absolute relocation differs from source relocation kind"))
            addend = struct.unpack_from("<i", ours, local)[0]
            value = struct.unpack_from("<I", original, local)[0]
            native = (value + address + local + 4 if typ == REL32 else
                      value + self.image.base if typ == DIR32NB else value) & 0xffffffff
            wanted, how = self.address(unit, target)
            if wanted is None and target["sec"] == secno and start <= target["value"] + addend < start + size:
                wanted, how = address + target["value"] - start, "inside bounded object"
            if wanted is not None:
                if native != (wanted + addend) & 0xffffffff:
                    issues.append(dict(offset=local, reason="pointer target differs", symbol=target["name"],
                                       expected=hex((wanted + addend) & 0xffffffff), actual=hex(native), evidence=how))
                elif how == "observed reference":
                    equivalent = True
                    issues.append(dict(offset=local, reason="observed target agrees; identity unresolved",
                                       symbol=target["name"], unknown=True))
                continue
            if target["name"].startswith("__imp_"):
                imp = self.image.import_at(native)
                if imp is not None and imp[1] == relocs.undecorate_c(target["name"][6:]):
                    continue
                issues.append(dict(offset=local, reason="import pointer target differs", symbol=target["name"]))
                continue
            # A local anonymous atomic contribution has a trustworthy COFF extent,
            # but content equivalence does not prove its final address/folding.
            if target["sec"] > 0:
                target_sec = unit.sections[target["sec"] - 1]
                if target["value"] == 0 and addend == 0 and not target["func"] and \
                        unit.associations.get(target["sec"], (0, 0))[0] in (2, 5) and depth < 8:
                    status, detail = self.compare(unit, target["sec"], 0, target_sec["size"], native,
                                                  depth + 1, seen)
                    self.observe(unit, target, 0, native, "native data pointer")
                    if status == "MISMATCH":
                        issues.append(dict(offset=local, reason="pointed contribution differs", symbol=target["name"], details=detail))
                    else:
                        equivalent |= status in ("MATCH", "EQUIVALENT")
                        unknown |= status == "UNKNOWN"
                        issues.append(dict(offset=local, reason="target content equivalent; identity unresolved"
                                           if status in ("MATCH", "EQUIVALENT") else "target unresolved",
                                           symbol=target["name"], unknown=True, details=detail))
                    continue
            unknown = True
            issues.append(dict(offset=local, reason="unresolved pointer target", symbol=target["name"], unknown=True))
        differences = [i for i in range(size) if i not in masked and ours[i] != original[i]]
        if differences:
            issues.append(dict(reason="literal bytes differ", count=len(differences), offsets=differences[:16],
                               source_bytes=[ours[i] for i in differences[:16]],
                               native_bytes=[original[i] for i in differences[:16]]))
        if any(not x.get("unknown") for x in issues):
            return "MISMATCH", issues
        return ("UNKNOWN" if unknown else "EQUIVALENT" if equivalent else "MATCH"), issues

    def data(self):
        rows = []
        progress = Progress("data (per unit)", len(self.units))
        for unit in self.units:
            progress.tick(relative(unit.source))
            initializers = {i for i, s in unit.symbols.items() if s["func"] and s["sec"] > 0 and s["name"].startswith("??__E")}
            init_refs = {si for i in initializers for _, si, _ in unit.sections[unit.symbols[i]["sec"] - 1]["rels"]}
            for index, symbol in unit.symbols.items():
                if symbol["func"] or symbol["sec"] <= 0 or symbol["cls"] not in (2, 3):
                    continue
                decl = unit.types.get(symbol["name"])
                if decl is None:
                    continue
                address, how = self.address(unit, symbol)
                sec = unit.sections[symbol["sec"] - 1]
                row = dict(source=relative(unit.source), symbol=symbol["name"], declaration=decl,
                           section=symbol["sec"], offset=symbol["value"], size=decl["size"],
                           storage="zero" if sec["zero"] else "initialized",
                           dynamic_initializer_reference=index in init_refs,
                           native_address=hex(address) if address is not None else None, address_evidence=how)
                if unit.type_errors:
                    status, issues = "UNKNOWN", [dict(reason="type parse has errors")]
                elif decl["size"] is None:
                    status, issues = "UNKNOWN", [dict(reason="type size unavailable")]
                elif address is None:
                    status, issues = "UNKNOWN", [dict(reason="native address unresolved")]
                elif how == "name suffix" and self.image.executable_address(address) and any(
                        address in self.known.get((unit.source, unit.symbols[i]["name"]), ()) for i in initializers):
                    # `gStatic_<hex>`: an empty anchor object named after its unit's static-init thunk (`??__E`, annotated
                    # at that address). The suffix is the thunk's address, the object has no storage in the original.
                    status, issues = "ANCHOR", [dict(reason="lifetime anchor named after a static-init thunk: no storage address")]
                elif how == "name suffix" and self.image.executable_address(address):
                    status, issues = "UNKNOWN", [dict(reason="weak data address hint points to executable code")]
                else:
                    overlap = [s["name"] for s in unit.symbols.values() if s["sec"] == symbol["sec"] and
                               s["cls"] in (2, 3) and not s["func"] and
                               symbol["value"] < s["value"] < symbol["value"] + decl["size"] and
                               not s["name"].startswith((".", "$"))]
                    if overlap:
                        status, issues = "UNKNOWN", [dict(reason="declared type extent overlaps another emitted symbol", symbols=overlap)]
                    else:
                        status, issues = self.compare(unit, symbol["sec"], symbol["value"], decl["size"], address)
                    align = decl.get("alignment")
                    if align and address % align:
                        issues.append(dict(reason="native address violates source type alignment", alignment=align))
                        status = "MISMATCH"
                    observed = self.observed.get((unit.source if symbol["cls"] == 3 else "external", symbol["name"]), set())
                    if observed and observed != {address}:
                        issues.append(dict(reason="declaration contradicts matched-code/data references",
                                           addresses=[hex(a) for a in sorted(observed)]))
                        status = "MISMATCH"
                    self.observe(unit, symbol, symbol["value"], address, "typed declaration")
                row.update(status=status, issues=issues)
                rows.append(row)
            emitted = {s["name"] for s in unit.symbols.values() if s["sec"] > 0 and not s["func"]}
            for name, decl in unit.types.items():
                if name in emitted:
                    continue
                address, how = self.address_of(name)
                if address is not None:
                    rows.append(dict(source=relative(unit.source), symbol=name, declaration=decl,
                                     section=None, offset=0, size=decl["size"], storage="not_emitted",
                                     dynamic_initializer_reference=False, native_address=hex(address),
                                     address_evidence=how, status="UNKNOWN",
                                     issues=[dict(reason="definition not emitted as section storage; common/optimized-away identity unresolved")]))
        return rows

    def contributions(self, data_rows):
        rows = []
        progress = Progress("contributions (per unit)", len(self.units))
        # one pass over the rows, not one per section: with rescanning this phase was quadratic in the tree
        by_function, by_data = collections.defaultdict(list), collections.defaultdict(list)
        for r in self.function_rows:
            by_function[(r["source"], r["section"])].append(r)
        for r in data_rows:
            by_data[(r["source"], r["section"])].append(r)
        for unit in self.units:
            progress.tick(relative(unit.source))
            unit_name = relative(unit.source)
            for number, sec in enumerate(unit.sections, 1):
                if not sec["size"]:
                    continue
                symbols = [s for s in unit.symbols.values() if s["sec"] == number and s["cls"] in (2, 3)
                           and not (s["name"].startswith(".") and s["value"] == 0 and not s["func"])]
                functions = by_function[(unit_name, number)]
                typed = by_data[(unit_name, number)]
                spans = [(r["offset"], r["offset"] + r["size"]) for r in functions + typed if r["size"] is not None]
                covered, end = 0, 0
                for a, b in sorted(spans):
                    a, b = max(0, a), min(sec["size"], b)
                    covered += max(0, b - max(end, a))
                    end = max(end, b)
                candidates = sorted({(x["offset"], x["address"]) for x in self.anchors[(unit.source, number)]})
                selection, parent = unit.associations.get(number, (0, 0))
                category = ("code" if sec["flags"] & 0x20 else "bss" if sec["zero"] else
                            "linker_directives" if sec["name"] == ".drectve" else
                            "debug" if sec["name"].startswith(".debug") else
                            "initialization_table" if sec["name"].startswith(".CRT$") else "data")
                row = dict(source=relative(unit.source), section=number, name=sec["name"], kind=category,
                           size=sec["size"], alignment=sec["alignment"], comdat_selection=selection,
                           associated_section=parent or None, symbols=[s["name"] for s in symbols],
                           symbol_kinds=sorted({kind(s["name"], s["func"]) for s in symbols}),
                           annotated_functions=sum(r["annotated_address"] is not None for r in functions),
                           unannotated_functions=sum(r["annotated_address"] is None for r in functions),
                           accounted_bytes=covered, unaccounted_bytes=sec["size"] - covered,
                           native_anchors=[dict(offset=o, address=hex(a)) for o, a in candidates],
                           placement="anchored" if candidates else "unmapped",
                           sha256=hashlib.sha256(sec["data"]).hexdigest() if sec["data"] is not None else None)
                atomic = not sec["zero"] and not sec["flags"] & 0x20 and (
                    selection in (2, 5) or
                    len(symbols) == 1 and symbols[0]["value"] == 0 and
                    kind(symbols[0]["name"]) in ("string", "numeric_constant", "vtable", "rtti", "eh_data"))
                if atomic:
                    for symbol in symbols:
                        if kind(symbol["name"]) in ("vtable", "rtti"):
                            native, _ = self.address(unit, symbol)
                            if native is not None:
                                candidates.append((symbol["value"], native))
                    bases = sorted({a - o for o, a in candidates})
                    row["content_checks"] = []
                    for base in bases:
                        status, issues = self.compare(unit, number, 0, sec["size"], base)
                        row["content_checks"].append(dict(native_base=hex(base), status=status, issues=issues))
                    if bases:
                        row["placement"] = "anchored"
                rows.append(row)
        return rows


def fingerprints(files):
    out = {}
    for path in files:
        try:
            out[str(path)] = hashlib.sha256(path.read_bytes()).hexdigest()
        except FileNotFoundError:
            out[str(path)] = None
    return out


def input_files(scope):
    sources = sorted(scope.rglob("*.cpp")) if scope.is_dir() else [scope] if scope.is_file() else []
    headers = {p for root in (ROOT / "src", ROOT / "include") for p in root.rglob("*")
               if p.is_file() and p.suffix in (".h", ".hpp", ".inc", ".inl")}
    return sources, sorted(set(sources) | headers)


def result_status(counts, failures=(), changed=()):
    if failures or changed or not sum(counts.values()):
        return 2
    if counts.get("MISMATCH", 0):
        return 1
    return 0 if counts.get("MATCH", 0) + counts.get("EQUIVALENT", 0) else 2


def write_reports(out, report):
    out.mkdir(parents=True, exist_ok=True)
    (out / "report.json").write_text(json.dumps(report, indent=2) + "\n")
    with (out / "data.tsv").open("w") as f:
        f.write("status\tstorage\tsize\tnative\tsource\tsymbol\treason\n")
        for r in report["data"]:
            reasons = "; ".join(i["reason"] for i in r["issues"])
            f.write(f"{r['status']}\t{r['storage']}\t{r['size']}\t{r['native_address'] or ''}\t{r['source']}\t{r['symbol']}\t{reasons}\n")
    with (out / "contributions.tsv").open("w") as f:
        f.write("source\tsection\tkind\tsize\talignment\tselection\tplacement\tcontent\tunaccounted_bytes\tsymbols\n")
        for r in report["contributions"]:
            content = ",".join(sorted({x["status"] for x in r.get("content_checks", [])}))
            f.write(f"{r['source']}\t{r['name']}\t{r['kind']}\t{r['size']}\t{r['alignment']}\t{r['comdat_selection']}\t{r['placement']}\t{content}\t{r['unaccounted_bytes']}\t{','.join(r['symbols'])}\n")
    counts = report["summary"]
    lines = ["# Source-data and object-contribution audit", "", f"Scope: `{report['scope']}`.", "",
             f"Data: {dict(counts['data'])}.", f"Contribution sections: {len(report['contributions'])}.",
             f"Atomic compiler-data candidate comparisons: {counts.get('atomic_content', {})}.",
             f"Snapshot stable: {report['snapshot_stable']}.", "",
             "MATCH checks the complete declared object extent, including padding and relocation presence.",
             "Zero storage is checked before dynamic initialization; post-constructor values are not verified.",
             "EQUIVALENT means pointed contents agree but exact identity/placement is unresolved.",
             "Unmapped helpers are inventory items, not proof of extra original code.",
             "Atomic contribution comparisons include unselected copies; differences still need ownership/layout evidence.",
             "Function MATCH and final linked layout remain separate checks.", "", "## Source data differences", ""]
    for r in report["data"]:
        if r["status"] == "MISMATCH":
            lines.append(f"- `{r['symbol']}` in `{r['source']}` at {r['native_address']}: " + "; ".join(i["reason"] for i in r["issues"]))
    lines += ["", "## Annotation selections requiring investigation", ""]
    for r in report["annotation_issues"]:
        lines.append(f"- {r['address']} `{r['target']}` in `{r['source']}`: {r['matches']} matching emitted functions.")
    if report["changed_inputs"]:
        lines += ["", "## Incomplete current-tree snapshot", "", "Inputs changed while auditing; rerun before relying on aggregate results.", ""]
        lines += [f"- `{p}`" for p in report["changed_inputs"]]
    (out / "summary.md").write_text("\n".join(lines) + "\n")


def main(argv=None):
    tool_hash = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("scope", nargs="?", default="src/Audio")
    parser.add_argument("--out", default="build/contribcheck/audio")
    parser.add_argument("--jobs", type=int, default=os.cpu_count() or 1)
    parser.add_argument("--no-cache", action="store_true", help="recompile every source (default: reuse objects whose source, "
                        "headers, flags and tool are unchanged; build/contribcheck/cache)")
    args = parser.parse_args(argv)
    scope, out = Path(args.scope).resolve(), Path(args.out).resolve()
    sources, inputs = input_files(scope)
    if not sources or not all(p.is_file() for p in sources) or args.jobs < 1:
        parser.error("scope must contain C++ sources and jobs must be positive")
    clangdb.build_shim()
    before = fingerprints(inputs)
    run = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%SZ") + f"-{os.getpid()}"
    # a persistent wineserver for the compiler prefix: without it Wine starts and stops one around bursts of cl
    subprocess.run(["wineserver", "-p600"], env=dict(os.environ, WINEPREFIX=str(ROOT / "prefix")),
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    objects = out / "objects" / run
    objects.mkdir(parents=True, exist_ok=True)
    cache = ROOT / "build" / "contribcheck" / "cache"
    cache.mkdir(parents=True, exist_ok=True)
    # only what shapes a cached object: the compile flags and the type extents parse; editing the audit code keeps the cache
    parse_hash = hashlib.sha256((inspect.getsource(type_definitions) + inspect.getsource(type_worker)).encode()).hexdigest()

    def cache_key(source):
        return hashlib.sha256(f"{before[str(source)]}|{match.DEFAULT_FLAGS}|{parse_hash}|{source}".encode()).hexdigest()[:24]

    # the headers a source really includes (recorded by its parse) decide if its object is still good;
    # a new header can shadow another one of the same name, so the list of header names counts too
    header_names = hashlib.sha256("\n".join(sorted(p for p in before if not p.endswith(".cpp"))).encode()).hexdigest()

    def cached(path, meta):
        if args.no_cache or not path.exists() or not meta.exists():
            return None
        entry = json.loads(meta.read_text())
        fresh = entry["header_names"] == header_names and all(before.get(p) == h for p, h in entry["headers"].items())
        return entry["types"] if fresh else None

    # cl (a Wine process) and libclang each take about a second per file and share nothing: run both
    # at once, and many files at once. The parse walks cursors in Python: processes, not threads
    pool = ProcessPoolExecutor(args.jobs)

    def compile_source(source):
        key = cache_key(source)
        path, meta = cache / (key + ".obj"), cache / (key + ".json")
        types = cached(path, meta)
        if types is not None:
            unit = Object(source, path)
            unit.types, unit.type_errors = types
            print(f"cached {relative(source)}", flush=True)
            return unit, None
        types_future = pool.submit(type_worker, source)
        parsed, messages = match.compile_unit(str(source), match.DEFAULT_FLAGS, obj=str(objects / (key + ".obj")))
        types, includes = types_future.result()
        if parsed is None:
            return None, dict(source=relative(source), errors=messages)
        os.replace(objects / (key + ".obj"), path)
        meta.write_text(json.dumps(dict(types=types, header_names=header_names,
                                        headers={p: before[p] for p in includes if p in before})))
        unit = Object(source, path)
        unit.types, unit.type_errors = types
        print(f"compiled {relative(source)}", flush=True)
        return unit, None

    with ThreadPoolExecutor(args.jobs) as outer:
        results = list(outer.map(compile_source, sources))
    pool.shutdown()
    units, failures = [u for u, _ in results if u is not None], [e for _, e in results if e is not None]
    def phase(name, t0=[time.time()]):
        now = time.time()
        print(f"phase: {name} ({now - t0[0]:.1f}s since the previous phase)", file=sys.stderr, flush=True)
        t0[0] = now

    phase("compile + parse finished")
    image = Image(match.EXE)
    phase("original image read")
    pairs = [(u.source, u.path) for u in units]
    info = {u.path: (u.raw, u.sections, u.symbols) for u in units}
    address_of = addresses.resolver(pairs, info, image)
    phase("address resolver built")
    annotations = list(match.annotations())
    phase(f"annotations listed ({len(annotations)})")
    audit = Audit(image, units, address_of, annotations)
    phase("audit constructed (code anchors + discover code)")
    data = audit.data()
    phase("data rows")
    audit.discover_code()
    phase("discover code, second pass")
    contributions = audit.contributions(data)
    phase("contributions")
    _, final_inputs = input_files(scope)
    after = fingerprints(final_inputs)
    changed = [relative(p) for p in sorted(before.keys() | after.keys()) if before.get(p) != after.get(p)]
    counts = collections.Counter(r["status"] for r in data)
    untyped = [dict(source=relative(u.source), symbol=s["name"], section=s["sec"], offset=s["value"],
                    reason="no exact source type extent; not sized from neighboring symbols")
               for u in units for s in u.symbols.values() if s["sec"] > 0 and not s["func"] and
               s["cls"] in (2, 3) and not s["name"].startswith((".", "$", "??", "__")) and s["name"] not in u.types]
    summary = dict(data=dict(counts), initialized_bytes_examined=sum(r["size"] or 0 for r in data if r["storage"] == "initialized"),
                   zero_storage_bytes_examined=sum(r["size"] or 0 for r in data if r["storage"] == "zero"),
                   matching_initialized_bytes=sum(r["size"] or 0 for r in data if r["storage"] == "initialized" and r["status"] == "MATCH"),
                   matching_zero_storage_bytes=sum(r["size"] or 0 for r in data if r["storage"] == "zero" and r["status"] == "MATCH"),
                   unmapped_sections=sum(r["placement"] == "unmapped" for r in contributions),
                   unannotated_functions=sum(r["annotated_address"] is None for r in audit.function_rows),
                   untyped_named_data_symbols=len(untyped),
                   atomic_content=dict(collections.Counter(c["status"] for r in contributions for c in r.get("content_checks", []))))
    report = dict(scope=relative(scope), tool_sha256=tool_hash, executable=match.EXE, executable_sha256=hashlib.sha256(image.data).hexdigest(),
                  flags=match.DEFAULT_FLAGS, target="i686-pc-windows-msvc", snapshot_stable=not changed,
                  changed_inputs=changed, input_hashes={relative(p): h for p, h in before.items()},
                  objects=[dict(source=relative(u.source), path=relative(u.path), sha256=hashlib.sha256(u.raw).hexdigest(),
                                type_errors=u.type_errors) for u in units], failures=failures,
                  summary=summary, data=data, untyped_data=untyped, contributions=contributions, functions=audit.function_rows,
                  annotation_issues=audit.annotation_issues,
                  multiple_observed_targets=[dict(scope=s, symbol=n, addresses=[hex(a) for a in sorted(v)])
                                             for (s, n), v in sorted(audit.observed.items()) if len(v) > 1])
    write_reports(out, report)
    print(json.dumps(summary, indent=2))
    print(f"Report: {out / 'summary.md'}")
    return result_status(counts, failures, changed)


if __name__ == "__main__":
    sys.exit(main())
