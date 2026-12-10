#!/usr/bin/env python3
"""Reachable source-call inventory from a separate /Ob0 diagnostic build.

The retail-match objects and source files are never modified.  Disabling
inlining makes source invocations visible to the compiler, unlike a syntactic
AST inventory which can include code after a noreturn marker.  Unaddressed
same-object helpers are expanded; addressed functions remain call endpoints.
This compares static invocation sites, not runtime counts, argument values, or
path equivalence.  Unsupported CFGs and unresolved dispatch stay explicit.
"""
from __future__ import annotations

import argparse
import collections
from concurrent.futures import ThreadPoolExecutor
import csv
from dataclasses import dataclass, field
import hashlib
from functools import lru_cache
import json
import os
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match
import relocs as R
from calldiff import CRT

ROOT = Path(match.ROOT)
FLAGS = match.DEFAULT_FLAGS + " /Ob0"
DEFAULT_OUTPUT = ROOT / "build" / "callops" / "noinline"
SECTION_STRIDE = 0x100000
IMAGE_BASE = 0x10000000


@dataclass(frozen=True)
class Function:
    name: str
    sec: int
    start: int
    end: int
    cls: int = 2


@dataclass
class Unit:
    src: str
    obj: str
    parsed: tuple | None
    syms: dict[int, dict] = field(default_factory=dict)
    functions: dict[str, Function] = field(default_factory=dict)
    errors: list[str] = field(default_factory=list)
    cached: bool = False
    fingerprint: str = ""


def header_fingerprint(root=ROOT):
    """Content signature for inputs that can change the diagnostic object.

    The compiler driver loads the x86 front ends/back end from DLLs, and its
    INCLUDE path contains both the VC and Windows SDK trees. Hash their
    contents instead of their mtimes so restoring timestamps cannot make a
    stale /Ob0 object appear current.
    """
    root = Path(root).resolve()
    h = hashlib.sha256()
    header_exts = {".h", ".hh", ".hpp", ".hxx", ".inl", ".inc", ".ipp", ".tpp"}
    header_roots = ("include", "src", "msvc/include", "msvc/winsdk/Include")
    for relroot in header_roots:
        top = root / relroot
        if not top.exists():
            h.update((relroot + "\0MISSING").encode())
            continue
        for path in sorted(p for p in top.rglob("*") if p.is_file() and p.suffix.lower() in header_exts):
            h.update(str(path.relative_to(root)).encode() + b"\0")
            h.update(hashlib.sha256(path.read_bytes()).digest())
    for name in ("cl", "tools/match.py"):
        path = root / name
        h.update(name.encode() + b"\0")
        h.update(hashlib.sha256(path.read_bytes()).digest())
    for name in ("cl.exe", "c1.dll", "c1xx.dll", "c2.dll"):
        path = root / "msvc" / "bin" / name
        h.update(str(path.relative_to(root)).encode() + b"\0")
        h.update(hashlib.sha256(path.read_bytes()).digest() if path.exists() else b"MISSING")
    return h.hexdigest()


def load_unit(src, obj, *, cached=False, fingerprint="", errors=()):
    src, obj = os.path.abspath(src), os.path.abspath(obj)
    try:
        raw = Path(obj).read_bytes()
        parsed = match.coff(raw)
        syms = R.obj_symbols(raw)
    except (OSError, ValueError, struct.error, IndexError) as exc:
        return Unit(src, obj, None, errors=[*errors, str(exc)], cached=cached, fingerprint=fingerprint)
    sections, symbols = parsed
    functions = {}
    by_section = collections.defaultdict(list)
    for symbol in symbols:
        if symbol["func"] and symbol["sec"] > 0 and symbol["cls"] in (2, 3):
            by_section[symbol["sec"]].append(symbol)
    for sec, records in by_section.items():
        starts = sorted({s["value"] for s in records})
        for symbol in records:
            end = next((v for v in starts if v > symbol["value"]), len(sections[sec - 1]["data"]))
            functions[symbol["name"]] = Function(symbol["name"], sec, symbol["value"], end, symbol["cls"])
    return Unit(src, obj, parsed, syms, functions, list(errors), cached, fingerprint)


def build_units(sources, jobs=8, output_dir=DEFAULT_OUTPUT, progress=None, *,
                flags=FLAGS, header_signature=None):
    """Return absolute source path -> Unit; cache is isolated from build/match/."""
    if jobs < 1:
        raise ValueError("jobs must be positive")
    output_dir = Path(output_dir).resolve()
    output_dir.mkdir(parents=True, exist_ok=True)
    headers = header_signature if header_signature is not None else header_fingerprint()
    sources = sorted({os.path.abspath(s) for s in sources})
    # Initialize the shared include path before compiler worker threads start.
    match.include_dirs()

    def one(src):
        name = os.path.splitext(os.path.relpath(src, ROOT).replace(os.sep, "_").lower())[0]
        obj, meta = output_dir / (name + ".obj"), output_dir / (name + ".json")
        signature = hashlib.sha256((headers + flags).encode() + Path(src).read_bytes()).hexdigest()
        try:
            valid = json.loads(meta.read_text()).get("fingerprint") == signature and obj.stat().st_size > 0
        except (OSError, ValueError):
            valid = False
        errors = []
        if not valid:
            parsed, errors = match.compile_unit(src, flags, obj=str(obj))
            if parsed is None:
                return Unit(src, str(obj), None, errors=errors, fingerprint=signature)
            meta.write_text(json.dumps({"fingerprint": signature, "source": src, "flags": flags,
                                        "header_fingerprint": headers}, indent=2) + "\n")
        return load_unit(src, obj, cached=valid, fingerprint=signature, errors=errors)

    units = {}
    with ThreadPoolExecutor(max_workers=min(jobs, 8)) as pool:
        for unit in pool.map(one, sources):
            units[unit.src] = unit
            if progress:
                progress(len(units), len(sources), unit)
    return units


class AddressResolver:
    """Exact annotated symbols first; never select an overload using the original caller."""
    def __init__(self, units=None, exe=None):
        self.exe = exe or R.Exe(match.EXE)
        self.global_symbols = collections.defaultdict(set)
        self.local_symbols = collections.defaultdict(set)
        self.provenance = {}
        units = units or {}
        loaded = {}
        for addr, src, target, prefix in match.annotations():
            if src not in loaded:
                if src in units and units[src].parsed:
                    loaded[src] = units[src]
                else:
                    rel = os.path.splitext(os.path.relpath(src, ROOT).replace(os.sep, "_").lower())[0]
                    loaded[src] = load_unit(src, ROOT / "build" / "match" / (rel + ".obj"))
            unit = loaded[src]
            hits = [f for f in unit.functions.values()
                    if (target and f.name == target) or (not target and prefix and f.name.startswith(prefix))]
            if len(hits) == 1:
                fn = hits[0]
                if fn.cls == 3:
                    self.local_symbols[(src, fn.name)].add(addr)
                else:
                    self.global_symbols[fn.name].add(addr)
        lo = min(va for _, va, _, _ in self.exe.secs)
        hi = max(va + size for _, va, size, _ in self.exe.secs)
        self.decl = R.decl_addresses(lo, hi)
        self.lib = R.load_libcmt()
        self.import_names = collections.defaultdict(set)
        self.import_slots = collections.defaultdict(set)
        for slot, (dll, name) in self.exe.iat.items():
            self.import_names[name].add((dll, name))
            self.import_slots[name].add(slot)
        self._archive_addresses = {}
        self._archive_patterns = None
        self._archive_data_patterns = None

    def resolve(self, name, src=None):
        if src is not None and (src, name) in self.local_symbols:
            return set(self.local_symbols[src, name])
        if name in self.global_symbols:
            return set(self.global_symbols[name])
        if name in CRT:
            return {CRT[name]}
        key = R.name_key(name)
        if key in self.decl:
            return set(self.decl[key])
        if self._archive_patterns is None:
            self._archive_patterns = _archive_function_patterns()
        spellings = _crt_symbol_spellings(name)
        if any(spelling in self._archive_patterns for spelling in spellings):
            # The precomputed byte-hit list can assign one of two relocation-
            # identical CRT routines to the wrong symbol. Prefer a symbol-aware
            # archive match whenever the real COFF symbol is available.
            return self._resolve_archive_symbol(name)
        # A masked byte hit is only a candidate, not an address binding. The
        # archive resolver above is the only library path that validates the
        # exact symbol and its relocation edges.
        return set()

    def _resolve_archive_symbol(self, name, active=()):
        """Resolve an otherwise unknown exact archive symbol by its PE body.

        libcmt_hits.txt records one name for a unique byte hit, so identical
        CRT implementations can leave aliases (notably __strnicmp) unnamed.
        Match the requested archive symbol's relocation-masked body against
        the PE instead. C++ symbols use their exact mangled name. Multiple
        distinct PE hits remain ambiguous.
        """
        if name in active:
            return set()
        if self._archive_patterns is None:
            self._archive_patterns = _archive_function_patterns()
        addresses = set()
        for spelling in _crt_symbol_spellings(name):
            for entry in self._archive_patterns.get(spelling, ()):
                body, mask = entry[:2]
                relocs = entry[2] if len(entry) > 2 else ()
                cache_key = (body, mask, relocs)
                if cache_key not in self._archive_addresses:
                    hits = _find_masked_body(self.exe, body, mask)
                    self._archive_addresses[cache_key] = frozenset(
                        address for address in hits
                        if self._archive_relocations_match(address, body, relocs, active + (name,)))
                addresses.update(self._archive_addresses[cache_key])
        return addresses

    def _archive_relocations_match(self, address, body, relocs, active):
        for relocation in relocs:
            offset, typ, target = relocation[:3]
            is_func = relocation[3] if len(relocation) > 3 else typ == R.REL32
            if typ == R.REL32:
                if offset == 0 or body[offset - 1] not in (0xE8, 0xE9) or not is_func:
                    return False
                encoded = self.exe.read(address + offset, 4)
                if not encoded or len(encoded) != 4:
                    return False
                actual = address + offset + 4 + struct.unpack("<i", encoded)[0]
                expected = self._archive_target_addresses(target, is_func=True, active=active)
                if not expected or actual not in expected:
                    return False
            elif typ == R.DIR32:
                encoded = self.exe.read(address + offset, 4)
                if not encoded or len(encoded) != 4:
                    return False
                actual = struct.unpack("<I", encoded)[0]
                expected = self._archive_target_addresses(target, is_func=is_func, active=active)
                # Absolute code/data references are masked too. Without a
                # symbol-address proof, accepting the byte pattern would guess
                # which of several relocation-distinct functions was linked.
                if not expected or actual not in expected:
                    return False
            else:
                # Unsupported relocation encodings are not safe to wildcard.
                return False
        return True

    def _archive_target_addresses(self, target, *, is_func, active):
        if target in CRT:
            return {CRT[target]}
        if is_func:
            if self._archive_patterns is None:
                self._archive_patterns = _archive_function_patterns()
            if any(name in self._archive_patterns for name in _crt_symbol_spellings(target)):
                # Validate archive bodies/relocations before consulting the
                # byte-only hit list, whose aliases can share masked bytes.
                return self._resolve_archive_symbol(target, active)
            return set()
        key = R.name_key(target)
        if key in self.decl:
            return set(self.decl[key])
        if target.startswith("__imp_"):
            api = R.undecorate_c(target[6:])
            return set(self.import_slots.get(api, ()))
        if self._archive_data_patterns is None:
            self._archive_data_patterns = _archive_data_symbol_patterns()
        return self._resolve_archive_data_symbol(target)

    def _resolve_archive_data_symbol(self, name):
        if self._archive_data_patterns is None:
            self._archive_data_patterns = _archive_data_symbol_patterns()
        addresses = set()
        for spelling in _crt_symbol_spellings(name):
            for entry in self._archive_data_patterns.get(spelling, ()):
                body, mask = entry[:2]
                addresses.update(_find_masked_data(self.exe, body, mask))
        # A repeated scalar value or zero-filled BSS placeholder is not enough
        # to identify a data symbol. Only unique initialized data is usable.
        return addresses if len(addresses) == 1 else set()

    def endpoint(self, name, src=None):
        values = self.resolve(name, src)
        if len(values) == 1:
            address = next(iter(values))
            imported = self.exe.import_at(address)
            return import_endpoint(*imported) if imported else hex(address)
        if len(values) > 1:
            return None
        clean = name
        if clean.startswith("__imp_"):
            clean = clean[6:]
        clean = R.undecorate_c(clean)
        imports = self.import_names.get(clean, set())
        if len(imports) == 1:
            return import_endpoint(*next(iter(imports)))
        return None


def import_endpoint(dll, name):
    return "import:" + dll.lower() + "!" + name


def _crt_symbol_spellings(name):
    """Return only conventional COFF spellings of a C runtime symbol."""
    if name.startswith("__imp_"):
        name = name[6:]
    name = re.sub(r"@\d+$", "", name)
    spellings = {name}
    plain = R.undecorate_c(name)
    spellings.add(plain)
    # MSVC x86 adds one leading underscore to C identifiers. Accept both the
    # source-level API spelling and the COFF spelling, without fuzzy suffix or
    # substring matching (which could merge distinct CRT functions).
    if name.startswith("__") and not name.startswith("___"):
        spellings.add(name[1:])
        spellings.add(name[2:])
    elif name.startswith("_") and not name.startswith("__"):
        spellings.add("_" + name)
        spellings.add(name[1:])
    elif not name.startswith("_"):
        spellings.add("_" + name)
        spellings.add("__" + name)
    return tuple(sorted(s for s in spellings if s))


@lru_cache(maxsize=1)
def _archive_function_patterns():
    """Index CRT archive function bodies by their actual COFF symbol names."""
    import match as M

    patterns = collections.defaultdict(list)
    libraries = (ROOT / "msvc" / "lib" / "libcmt.lib",)
    for library in libraries:
        try:
            data = library.read_bytes()
        except OSError:
            continue
        if not data.startswith(b"!<arch>\n"):
            continue
        off = 8
        while off + 60 <= len(data):
            header = data[off:off + 60]
            try:
                size = int(header[48:58].decode().strip())
            except (UnicodeDecodeError, ValueError):
                break
            obj = data[off + 60:off + 60 + size]
            member_name = header[:16].decode(errors="replace").strip()
            if member_name not in ("/", "//") and obj[:2] == b"\x4c\x01":
                try:
                    sections, symbols = M.coff(obj)
                    raw_symbols = R.obj_symbols(obj)
                except (ValueError, struct.error, IndexError):
                    sections, symbols, raw_symbols = (), (), {}
                by_section = collections.defaultdict(list)
                for sym in symbols:
                    if (sym["func"] and sym["sec"] > 0 and sym["cls"] == 2
                            and sections[sym["sec"] - 1]["name"].startswith(".text")):
                        by_section[sym["sec"]].append(sym)
                for sec_no, records in by_section.items():
                    sec = sections[sec_no - 1]
                    ordered = sorted((s["value"], s["name"]) for s in records)
                    for start, sym_name in ordered:
                        end = next((value for value, _ in ordered if value > start), len(sec["data"]))
                        if end - start < 8:
                            continue
                        body = sec["data"][start:end]
                        mask = frozenset(i for rel, _, _ in sec["rels"]
                                         if start <= rel < end
                                         for i in range(rel - start, min(rel - start + 4, end - start)))
                        if len(body) - len(mask) < 8:
                            continue
                        relocs = tuple((rel - start, typ, raw_symbols[si]["name"],
                                        bool(raw_symbols[si]["func"]))
                                       for rel, si, typ in sec["rels"]
                                       if start <= rel < end and si in raw_symbols)
                        patterns[sym_name].append((body, mask, relocs))
            off += 60 + size + (size & 1)
    return {name: tuple(dict.fromkeys(entries)) for name, entries in patterns.items()}


@lru_cache(maxsize=1)
def _archive_data_symbol_patterns():
    """Index initialized CRT data symbols whose contents can identify them."""
    import match as M

    patterns = collections.defaultdict(list)
    library = ROOT / "msvc" / "lib" / "libcmt.lib"
    try:
        data = library.read_bytes()
    except OSError:
        return {}
    if not data.startswith(b"!<arch>\n"):
        return {}
    off = 8
    while off + 60 <= len(data):
        header = data[off:off + 60]
        try:
            size = int(header[48:58].decode().strip())
        except (UnicodeDecodeError, ValueError):
            break
        obj = data[off + 60:off + 60 + size]
        member_name = header[:16].decode(errors="replace").strip()
        if member_name not in ("/", "//") and obj[:2] == b"\x4c\x01":
            try:
                sections, symbols = M.coff(obj)
                raw_symbols = R.obj_symbols(obj)
            except (ValueError, struct.error, IndexError):
                sections, symbols, raw_symbols = (), (), {}
            by_section = collections.defaultdict(list)
            for sym in symbols:
                if (not sym["func"] and sym["sec"] > 0 and sym["cls"] == 2
                        and sections[sym["sec"] - 1]["name"].startswith((".data", ".rdata"))):
                    by_section[sym["sec"]].append(sym)
            for sec_no, records in by_section.items():
                sec = sections[sec_no - 1]
                ordered = sorted((s["value"], s["name"]) for s in records)
                for start, sym_name in ordered:
                    end = next((value for value, _ in ordered if value > start), len(sec["data"]))
                    if end <= start or end > len(sec["data"]):
                        continue
                    body = sec["data"][start:end]
                    mask = frozenset(i for rel, _, _ in sec["rels"]
                                     if start <= rel < end
                                     for i in range(rel - start, min(rel - start + 4, end - start)))
                    if len(body) - len(mask) < 4:
                        continue
                    relocs = tuple((rel - start, typ, raw_symbols[si]["name"],
                                    bool(raw_symbols[si]["func"]))
                                   for rel, si, typ in sec["rels"]
                                   if start <= rel < end and si in raw_symbols)
                    if relocs:
                        continue
                    if relocs:
                        continue
                    # Restrict to initialized nonzero data. Zero scalars and
                    # sparse payloads are too common to bind without a map.
                    if not any(byte not in (0, 0xCC) and i not in mask for i, byte in enumerate(body)):
                        continue
                    patterns[sym_name].append((body, mask, relocs))
        off += 60 + size + (size & 1)
    return {name: tuple(dict.fromkeys(entries)) for name, entries in patterns.items()}


def _find_masked_data(exe, body, mask):
    pattern = re.compile(b"".join(b"." if i in mask else re.escape(body[i:i + 1])
                                  for i in range(len(body))), re.S)
    found = set()
    for section, va, size, raw in exe.secs:
        if section == ".text":
            continue
        # Search only file-backed bytes; zero-fill has no byte identity.
        text = exe.data[raw:raw + size]
        found.update(va + m.start() for m in pattern.finditer(text))
    return frozenset(found)


def _find_masked_body(exe, body, mask):
    """Find all PE text addresses matching a function body outside relocations."""
    pattern = re.compile(b"".join(b"." if i in mask else re.escape(body[i:i + 1])
                                  for i in range(len(body))), re.S)
    found = set()
    for section, va, size, raw in exe.secs:
        if section != ".text":
            continue
        text = exe.data[raw:raw + size]
        found.update(va + m.start() for m in pattern.finditer(text))
    return frozenset(found)


def section_base(sec):
    return IMAGE_BASE + sec * SECTION_STRIDE


def _noreturn_name(name):
    return name in {"_abort", "_exit", "__exit", "_terminate", "?terminate@@YAXXZ"}


def invocation_inventory(unit, root_name, resolver, *, max_depth=32, max_expansions=10000,
                         expand_addressed_unless=None):
    """Expand unaddressed defined helpers and return reachable invocation sites.

    counts keys are original hexadecimal addresses or import:dll!name. Unknown
    external symbols use external:<mangled> and make complete false. Every
    helper occurrence contributes independently; recursion is reported, not
    silently deduplicated. Virtual calls remain unresolved indirect effects.

    With expand_addressed_unless set, addressed callees absent from that
    original direct-call frontier are retained as endpoints AND expanded when
    their bodies exist in this object. This exposes operations hidden by an
    original inline decision, without assuming the outer call is equivalent.
    """
    from callops_cfg import walk_cfg
    result = {"root": root_name, "counts": {}, "evidence": {}, "complete": True,
              "reasons": [], "expanded_helpers": 0, "functions": {},
              "addressed_expansions": []}
    if not unit.parsed or root_name not in unit.functions:
        result.update(complete=False, reasons=["Root function not present in diagnostic object"])
        return result
    images = [bytearray(s["data"]) for s in unit.parsed[0]]
    # COFF table pointers and entries contain section-relative addends. Relocate
    # local DIR32 symbols into this unit's private synthetic address space.
    for index, section in enumerate(unit.parsed[0], 1):
        for va, si, typ in section["rels"]:
            sym = unit.syms[si]
            if typ == R.DIR32 and sym["sec"] > 0 and va + 4 <= len(images[index - 1]):
                addend = struct.unpack_from("<I", images[index - 1], va)[0]
                value = section_base(sym["sec"]) + sym["value"] + addend
                struct.pack_into("<I", images[index - 1], va, value & 0xffffffff)

    def read(address, n):
        sec, off = divmod(address - IMAGE_BASE, SECTION_STRIDE)
        if 1 <= sec <= len(images) and 0 <= off < len(images[sec - 1]):
            return bytes(images[sec - 1][off:off + n])
        return None

    cfgs, callsites = {}, {}

    def cfg_for(fn):
        if fn.name in cfgs:
            return cfgs[fn.name], callsites[fn.name]
        base = section_base(fn.sec)
        transfers, tails, noreturn, by_site, indirect_relocations = {}, set(), set(), {}, []
        raw = unit.parsed[0][fn.sec - 1]
        for va, si, typ in raw["rels"]:
            if not fn.start <= va < fn.end:
                continue
            sym = unit.syms[si]
            if typ == R.REL32 and va and raw["data"][va - 1] in (0xE8, 0xE9):
                site = base + va - 1
                by_site[site] = sym["name"]
                transfers[site] = sym["name"]
                if raw["data"][va - 1] == 0xE9:
                    tails.add(site)
                if _noreturn_name(sym["name"]):
                    noreturn.add(site)
            elif typ == R.DIR32:
                indirect_relocations.append((base + va, sym["name"]))
        cfg = walk_cfg(read, base + fn.start, end=base + fn.end,
                       transfer_targets=transfers, external_jumps=tails, noreturn_calls=noreturn)
        # A same-section relative call may require no COFF relocation. Resolve
        # it only when its decoded destination is another exact function entry.
        entries = {section_base(f.sec) + f.start: f.name for f in unit.functions.values()}
        for transfer in cfg.direct_calls:
            if transfer.address not in by_site and isinstance(transfer.target, int) and transfer.target in entries:
                by_site[transfer.address] = entries[transfer.target]
        # Import functions can be called indirectly via a relocated IAT slot.
        for ins in cfg.instructions.values():
            if ins.flow in ("indirect_call", "indirect_jmp"):
                hits = [(va, name) for va, name in indirect_relocations
                        if ins.address <= va < ins.address + ins.size and name.startswith("__imp_")]
                if len(hits) == 1:
                    by_site[ins.address] = hits[0][1]
        cfgs[fn.name], callsites[fn.name] = cfg, by_site
        return cfg, by_site

    counts, evidence = collections.Counter(), collections.defaultdict(list)
    expansions = 0

    def reason(message):
        result["complete"] = False
        if message not in result["reasons"]:
            result["reasons"].append(message)

    def expand(fn, chain, active):
        nonlocal expansions
        expansions += 1
        if expansions > max_expansions:
            reason("Transparent-helper expansion limit exceeded")
            return
        if fn.name in active:
            reason("Transparent-helper recursion: " + fn.name)
            return
        if len(active) >= max_depth:
            reason("Transparent-helper depth limit exceeded")
            return
        cfg, by_site = cfg_for(fn)
        # The CFG records unknown indirect dispatch. Resolved import calls are
        # removed from that unknown set below; virtual/other dispatch remains.
        unresolved_indirect = [site for site in cfg.indirect_calls if (site[0] if isinstance(site, tuple) else getattr(site, "address", site)) not in by_site]
        if not cfg.complete:
            for why in cfg.reasons:
                reason(fn.name + ": " + why)
        if unresolved_indirect:
            reason(fn.name + ": unresolved indirect call sites")
        if any(transfer.address not in by_site for transfer in cfg.direct_calls):
            reason(fn.name + ": direct transfer without resolved COFF symbol")
        result["functions"][fn.name] = {"reachable_instructions": len(cfg.instructions), "cfg_complete": cfg.complete,
                                          "cfg_reasons": cfg.reasons}
        reached = {site: name for site, name in by_site.items() if site in cfg.instructions}
        for site, name in sorted(reached.items()):
            step = {"function": fn.name, "section": fn.sec, "offset": site - section_base(fn.sec),
                    "callee": name, "instruction": cfg.instructions[site].mnemonic + " " + cfg.instructions[site].op_str}
            current_chain = chain + [step]
            endpoint = resolver.endpoint(name, unit.src)
            addresses = resolver.resolve(name, unit.src)
            if endpoint is not None:
                counts[endpoint] += 1
                evidence[endpoint].append(current_chain)
                if (expand_addressed_unless is not None
                        and endpoint not in expand_addressed_unless
                        and name in unit.functions):
                    result["addressed_expansions"].append({
                        "site": hex(site), "callee": name, "endpoint": endpoint,
                        "chain": current_chain,
                        "reason": "Addressed callee absent from original direct-call frontier; retain endpoint and inspect same-object body, without asserting inline equivalence",
                    })
                    expand(unit.functions[name], current_chain, active + (fn.name,))
            elif len(addresses) > 1:
                endpoint = "ambiguous:" + name
                counts[endpoint] += 1
                evidence[endpoint].append(current_chain)
                reason("Ambiguous addressed symbol: " + name)
            elif name in unit.functions:
                result["expanded_helpers"] += 1
                expand(unit.functions[name], current_chain, active + (fn.name,))
            else:
                endpoint = "external:" + name
                counts[endpoint] += 1
                evidence[endpoint].append(current_chain)
                reason("Unresolved external symbol: " + name)

    expand(unit.functions[root_name], [], ())
    result["counts"], result["evidence"] = dict(counts), dict(evidence)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", default="build/calldiff.tsv")
    parser.add_argument("--output-dir", default=str(DEFAULT_OUTPUT))
    parser.add_argument("--jobs", type=int, default=8)
    args = parser.parse_args()
    rows = list(csv.DictReader(open(args.input), delimiter="\t"))
    sources = {str(ROOT / r["src"]) for r in rows}

    def progress(done, total, unit):
        if done % 25 == 0 or done == total or not unit.parsed:
            print(f"{done}/{total}: {'FAILED' if not unit.parsed else 'cached' if unit.cached else 'compiled'} {os.path.relpath(unit.src, ROOT)}", flush=True)

    units = build_units(sources, args.jobs, args.output_dir, progress)
    manifest = {src: {"object": u.obj, "cached": u.cached, "fingerprint": u.fingerprint,
                      "functions": len(u.functions), "errors": u.errors, "ok": bool(u.parsed)} for src, u in units.items()}
    Path(args.output_dir, "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    failed = sum(not u.parsed for u in units.values())
    print(f"{len(units)} units, {failed} failed, flags: {FLAGS}")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
