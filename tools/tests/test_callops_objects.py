"""Regression tests for compiler-call graph expansion and noreturn boundaries."""
import collections
import json
import os
from pathlib import Path
import tempfile
from types import SimpleNamespace
import struct
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import callops_objects as O


class Resolver:
    def __init__(self, values):
        self.values = values

    def resolve(self, name, src=None):
        value = self.values.get(name, set())
        return {value} if isinstance(value, int) else value

    def endpoint(self, name, src=None):
        values = self.resolve(name, src)
        return hex(next(iter(values))) if len(values) == 1 else None


def unit(records):
    sections, syms, functions = [], {}, {}
    names = {name: index for index, (name, _, _) in enumerate(records)}
    for index, (name, data, relocs) in enumerate(records, 1):
        sections.append({"name": ".text", "data": bytes(data),
                         "rels": [(off, names[target], O.R.REL32) for off, target in relocs]})
        syms[index - 1] = {"name": name, "sec": index, "value": 0, "func": True, "cls": 2}
        functions[name] = O.Function(name, index, 0, len(data))
    return O.Unit("/test.cpp", "/test.obj", (sections, list(syms.values())), syms, functions)


class InventoryTests(unittest.TestCase):
    def test_helper_occurrences_preserve_multiplicity(self):
        u = unit([
            ("root", b"\xe8\0\0\0\0\xe8\0\0\0\0\xc3", [(1, "helper"), (6, "helper")]),
            ("helper", b"\xe8\0\0\0\0\xe8\0\0\0\0\xc3", [(1, "target"), (6, "target")]),
            ("target", b"\xc3", []),
        ])
        got = O.invocation_inventory(u, "root", Resolver({"target": 0x401000}))
        self.assertEqual(got["counts"], {"0x401000": 4})
        self.assertTrue(got["complete"], got["reasons"])
        self.assertEqual(len(got["evidence"]["0x401000"]), 4)
        self.assertEqual([x["callee"] for x in got["evidence"]["0x401000"][0]], ["helper", "target"])

    def test_addressed_helper_is_an_endpoint(self):
        u = unit([
            ("root", b"\xe8\0\0\0\0\xc3", [(1, "helper")]),
            ("helper", b"\xe8\0\0\0\0\xc3", [(1, "target")]),
            ("target", b"\xc3", []),
        ])
        got = O.invocation_inventory(u, "root", Resolver({"helper": 0x401100, "target": 0x401000}))
        self.assertEqual(got["counts"], {"0x401100": 1})
        self.assertEqual(got["expanded_helpers"], 0)

    def test_addressed_callee_absent_original_frontier_retained_and_expanded(self):
        u = unit([
            ("root", b"\xe8\0\0\0\0\xe8\0\0\0\0\xc3", [(1, "ctorA"), (6, "ctorA")]),
            ("ctorA", b"\xe8\0\0\0\0\xc3", [(1, "baseB")]),
            ("baseB", b"\xc3", []),
        ])
        got = O.invocation_inventory(u, "root", Resolver({"ctorA": 0x401100, "baseB": 0x401200}),
                                     expand_addressed_unless={"0x401200"})
        self.assertEqual(got["counts"], {"0x401100": 2, "0x401200": 2})
        self.assertEqual(len(got["addressed_expansions"]), 2)
        self.assertEqual([x["callee"] for x in got["evidence"]["0x401200"][0]], ["ctorA", "baseB"])

    def test_addressed_callee_present_original_frontier_stays_opaque(self):
        u = unit([
            ("root", b"\xe8\0\0\0\0\xc3", [(1, "ctorA")]),
            ("ctorA", b"\xe8\0\0\0\0\xc3", [(1, "baseB")]),
            ("baseB", b"\xc3", []),
        ])
        got = O.invocation_inventory(u, "root", Resolver({"ctorA": 0x401100, "baseB": 0x401200}),
                                     expand_addressed_unless={"0x401100"})
        self.assertEqual(got["counts"], {"0x401100": 1})
        self.assertEqual(got["addressed_expansions"], [])

    def test_unaddressed_recursion_is_incomplete_not_silently_removed(self):
        u = unit([("root", b"\xe8\0\0\0\0\xc3", [(1, "root")])])
        got = O.invocation_inventory(u, "root", Resolver({}))
        self.assertFalse(got["complete"])
        self.assertTrue(any("recursion" in reason for reason in got["reasons"]))

    def test_ambiguous_address_never_picks_original_preferred_target(self):
        u = unit([
            ("root", b"\xe8\0\0\0\0\xc3", [(1, "target")]),
            ("target", b"\xc3", []),
        ])
        got = O.invocation_inventory(u, "root", Resolver({"target": {0x401000, 0x401100}}))
        self.assertEqual(got["counts"], {"ambiguous:target": 1})
        self.assertFalse(got["complete"])

    def test_tail_helper_expands_without_decoding_placeholder_zero_branch(self):
        u = unit([
            ("root", b"\xe9\0\0\0\0", [(1, "helper")]),
            ("helper", b"\xe8\0\0\0\0\xc3", [(1, "target")]),
            ("target", b"\xc3", []),
        ])
        got = O.invocation_inventory(u, "root", Resolver({"target": 0x401000}))
        self.assertEqual(got["counts"], {"0x401000": 1})
        self.assertTrue(got["complete"], got["reasons"])

    def test_import_iat_relocation_is_a_resolved_indirect_endpoint(self):
        sections = [{"name": ".text", "data": b"\xff\x15\0\0\0\0\xc3", "rels": [(2, 1, O.R.DIR32)]}]
        symbols = {
            0: {"name": "root", "sec": 1, "value": 0, "func": True, "cls": 2},
            1: {"name": "__imp__GetTickCount@0", "sec": 0, "value": 0, "func": False, "cls": 2},
        }
        u = O.Unit("/test.cpp", "/test.obj", (sections, list(symbols.values())), symbols,
                   {"root": O.Function("root", 1, 0, 7)})

        class Imports(Resolver):
            def endpoint(self, name, src=None):
                return "import:kernel32.dll!GetTickCount" if name == "__imp__GetTickCount@0" else None

        got = O.invocation_inventory(u, "root", Imports({}))
        self.assertEqual(got["counts"], {"import:kernel32.dll!GetTickCount": 1})
        self.assertTrue(got["complete"], got["reasons"])


class CRTResolverTests(unittest.TestCase):
    def resolver(self, text, patterns):
        def read(address, size):
            off = address - 0x400000
            return text[off:off + size] if 0 <= off < len(text) else None
        resolver = O.AddressResolver.__new__(O.AddressResolver)
        resolver.exe = SimpleNamespace(secs=[(".text", 0x400000, len(text), 0)], data=text,
                                       import_at=lambda _address: None, read=read)
        resolver._archive_patterns = patterns
        resolver._archive_data_patterns = {}
        resolver._archive_addresses = {}
        resolver.local_symbols = {}
        resolver.global_symbols = {}
        resolver.decl = {}
        resolver.lib = {}
        resolver.import_names = collections.defaultdict(set)
        resolver.import_slots = collections.defaultdict(set)
        return resolver

    def test_x86_c_alias_spellings_are_exact_not_suffix_matches(self):
        self.assertIn("__strnicmp", O._crt_symbol_spellings("_strnicmp"))
        self.assertIn("_strnicmp", O._crt_symbol_spellings("__strnicmp"))
        self.assertIn("__strnicmp", O._crt_symbol_spellings("strnicmp"))
        self.assertNotIn("__strnicmp", O._crt_symbol_spellings("__stricmp"))

    def test_archive_body_resolves_unique_executable_alias(self):
        body = b"\x55\x8b\xec\x83\xec\x10\x53\x56"
        text = b"\xcc" * 12 + body + b"\xcc" * 12
        resolver = self.resolver(text, {"__strnicmp": ((body, frozenset()),)})
        self.assertEqual(resolver.resolve("_strnicmp"), {0x40000c})

    def test_archive_alias_with_multiple_pe_hits_stays_ambiguous(self):
        body = b"\x55\x8b\xec\x83\xec\x10\x53\x56"
        text = b"\xcc" * 8 + body + b"\xcc" * 9 + body + b"\xcc" * 8
        resolver = self.resolver(text, {"__strnicmp": ((body, frozenset()),)})
        self.assertEqual(resolver.resolve("_strnicmp"), {0x400008, 0x400019})
        self.assertIsNone(resolver.endpoint("_strnicmp"))

    def test_archive_body_with_wrong_relocated_callee_is_rejected(self):
        base, site, actual_target = 0x400000, 0x400008, 0x400020
        body = b"\xe8" + struct.pack("<i", actual_target - (site + 5)) + b"\x90\x90\xc3"
        text = b"\xcc" * 8 + body + b"\xcc" * 8
        resolver = self.resolver(text, {"_runtime_fn": ((body, frozenset(range(1, 5)),
                                                           ((1, O.R.REL32, "runtime_fn_impl"),)),)})
        resolver.lib["runtime_fn_impl"] = {actual_target + 1}
        self.assertEqual(resolver.resolve("_runtime_fn"), set())

    def test_exact_mangled_archive_function_resolves(self):
        name = "?RuntimeHelper@@YAXXZ"
        body = b"\x55\x8b\xec\x83\xec\x10\x53\x56"
        resolver = self.resolver(b"\xcc" * 8 + body + b"\xcc" * 8,
                                 {name: ((body, frozenset()),)})
        self.assertEqual(resolver.resolve(name), {0x400008})

    def test_wrong_relocated_callee_rejects_mangled_archive_function(self):
        name = "?RuntimeRoot@@YAXXZ"
        site, expected = 0x400008, 0x400020
        body = b"\xe8" + struct.pack("<i", expected - (site + 5)) + b"\x90\x90\xc3"
        resolver = self.resolver(b"\xcc" * 8 + body + b"\xcc" * 8,
                                 {name: ((body, frozenset(range(1, 5)),
                                          ((1, O.R.REL32, "?OtherHelper@@YAXXZ", True),)),)})
        resolver.lib["?OtherHelper@@YAXXZ"] = {expected + 1}
        self.assertEqual(resolver.resolve(name), set())

    def test_byte_only_library_hit_is_not_a_symbol_binding(self):
        body = b"\x55\x8b\xec\x83\xec\x10\x53\x56"
        resolver = self.resolver(b"\xcc" * 8 + body + b"\xcc" * 8, {})
        resolver.lib["?MangledAlias@@YAXXZ"] = {0x400008}
        resolver.lib["_runtime_alias"] = {0x400008}
        self.assertEqual(resolver.resolve("?MangledAlias@@YAXXZ"), set())
        self.assertEqual(resolver.resolve("_runtime_alias"), set())

    def test_archive_symbol_variants_union_to_ambiguous_addresses(self):
        body_a = b"\x55\x8b\xec\x83\xec\x10\x53\x56"
        body_b = b"\x56\x57\x8b\xf1\x83\xec\x10\x53"
        text = b"\xcc" * 8 + body_a + b"\xcc" * 9 + body_b + b"\xcc" * 8
        resolver = self.resolver(text, {
            "__variant": ((body_a, frozenset()),),
            "_variant": ((body_b, frozenset()),),
        })
        self.assertEqual(resolver.resolve("_variant"), {0x400008, 0x400019})
        self.assertIsNone(resolver.endpoint("_variant"))

    def test_archive_callee_identity_precedes_masked_library_alias(self):
        child = b"\x55\x8b\xec\x83\xec\x10\x53\x56"
        base, root_site, child_site = 0x400000, 0x400008, 0x400020
        root = b"\xe8" + struct.pack("<i", child_site - (root_site + 5)) + b"\x90\x90\xc3"
        text = b"\xcc" * 8 + root + b"\xcc" * 16 + child + b"\xcc" * 8
        resolver = self.resolver(text, {
            "_root": ((root, frozenset(range(1, 5)), ((1, O.R.REL32, "_child", True),)),),
            "_child": ((child, frozenset()),),
        })
        resolver.lib["_child"] = {child_site + 1}  # stale/mislabelled masked hit
        self.assertEqual(resolver.resolve("_root"), {root_site})

    def test_unknown_direct_callee_is_not_treated_as_a_wildcard(self):
        body = b"\xe8\x00\x00\x00\x00\x90\x90\xc3"
        resolver = self.resolver(b"\xcc" * 8 + body + b"\xcc" * 8, {
            "_runtime_fn": ((body, frozenset(range(1, 5)),
                             ((1, O.R.REL32, "_unknown_runtime_callee", True),)),)
        })
        self.assertEqual(resolver.resolve("_runtime_fn"), set())

    def test_unknown_absolute_data_reference_is_not_a_wildcard(self):
        body = b"\xa1\x00\x00\x00\x00\x90\x90\xc3"
        resolver = self.resolver(b"\xcc" * 8 + body + b"\xcc" * 8, {
            "_runtime_fn": ((body, frozenset(range(1, 5)),
                             ((1, O.R.DIR32, "_unknown_runtime_data", False),)),)
        })
        self.assertEqual(resolver.resolve("_runtime_fn"), set())

    def test_initialized_data_target_requires_a_unique_byte_hit(self):
        value = bytes.fromhex("4ee640bb")
        resolver = self.resolver(value + b"\0" * 4, {})
        resolver.exe.secs = [(".data", 0x900000, 8, 0)]
        resolver._archive_data_patterns = {"___security_cookie": ((value, frozenset(), ()),)}
        self.assertEqual(resolver._resolve_archive_data_symbol("___security_cookie"), {0x900000})

        resolver.exe.data = value + value
        resolver.exe.secs = [(".data", 0x900000, 8, 0)]
        self.assertEqual(resolver._resolve_archive_data_symbol("___security_cookie"), set())


class DiagnosticCacheTests(unittest.TestCase):
    def test_toolchain_content_invalidates_with_preserved_mtime(self):
        for changed in ("msvc/bin/c2.dll", "msvc/winsdk/Include/windows.h"):
            with self.subTest(changed=changed), tempfile.TemporaryDirectory() as temp:
                root = Path(temp)
                files = {
                    "cl": b"driver",
                    "tools/match.py": b"match script",
                    "include/project.h": b"project header",
                    "src/project.cpp": b"source",
                    "msvc/include/stdio.h": b"vc header",
                    "msvc/winsdk/Include/windows.h": b"sdk header",
                    "msvc/bin/cl.exe": b"compiler driver",
                    "msvc/bin/c1.dll": b"front end",
                    "msvc/bin/c1xx.dll": b"cxx front end",
                    "msvc/bin/c2.dll": b"backend",
                }
                target = root / changed
                for rel, data in files.items():
                    path = root / rel
                    path.parent.mkdir(parents=True, exist_ok=True)
                    path.write_bytes(data)
                before_mtime = target.stat().st_mtime_ns
                before = O.header_fingerprint(root)
                target.write_bytes(target.read_bytes() + b" changed")
                os.utime(target, ns=(target.stat().st_atime_ns, before_mtime))
                self.assertEqual(target.stat().st_mtime_ns, before_mtime)
                self.assertNotEqual(O.header_fingerprint(root), before)

    def test_build_units_cache_key_includes_requested_flags(self):
        source = str(Path(__file__).resolve())
        with tempfile.TemporaryDirectory() as temp:
            output = Path(temp)
            calls = []

            def compile_unit(src, flags, *, obj):
                calls.append(flags)
                Path(obj).write_bytes(b"diagnostic object")
                return object(), []

            def load_unit(src, obj, **kwargs):
                return O.Unit(src, obj, parsed=([], []), cached=kwargs.get("cached", False),
                              fingerprint=kwargs.get("fingerprint", ""))

            with patch.object(O.match, "compile_unit", side_effect=compile_unit), \
                    patch.object(O, "load_unit", side_effect=load_unit):
                O.build_units([source], jobs=1, output_dir=output, flags="/Ob0", header_signature="fixture")
                O.build_units([source], jobs=1, output_dir=output, flags="/Ob0", header_signature="fixture")
                self.assertEqual(calls, ["/Ob0"])
                O.build_units([source], jobs=1, output_dir=output, flags="/Ob2", header_signature="fixture")
                self.assertEqual(calls, ["/Ob0", "/Ob2"])
            meta = next(output.glob("*.json"))
            self.assertEqual(json.loads(meta.read_text())["flags"], "/Ob2")


if __name__ == "__main__":
    unittest.main()
