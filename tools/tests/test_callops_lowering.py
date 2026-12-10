"""Conservative tests for compiler-operation lowering recognition."""
from pathlib import Path
import sys
from types import SimpleNamespace
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import callops_lowering as L


def chopped_conversion(width="qword"):
    return [
        "fnstcw word ptr [ebp+10]",
        "mov ax, word ptr [ebp+10]",
        "or ah, 0xc",
        "mov word ptr [ebp-4], ax",
        "fldcw word ptr [ebp-4]",
        "fld dword ptr [ebp+8]",
        f"fistp {width} ptr [ebp-4]",
        "fldcw word ptr [ebp+10]",
        "mov eax, dword ptr [ebp-4]",
    ]


class NumericConversionTests(unittest.TestCase):
    def test_ftol_call_matches_explicit_x87_chop_conversion(self):
        source = ["fld dword ptr [ebp+8]", "call unknown:__ftol2_sse", "ret"]
        result = L.recognize_lowering(chopped_conversion(), source,
                                      kind="numeric_conversion")
        self.assertEqual(result["verdict"], "RECOGNIZED", result)
        self.assertEqual(result["evidence"]["original"]["count"], 1)
        self.assertEqual(result["evidence"]["source"]["count"], 1)

    def test_movzx_or_eax_dword_temp_is_a_proven_chop_sequence(self):
        original = ["fnstcw word ptr [ebp+10]",
                    "movzx eax, word ptr [ebp+10]", "or eax, 0xc00",
                    "mov dword ptr [ebp-4], eax", "fldcw word ptr [ebp-4]",
                    "fistp qword ptr [ebp-12]", "fldcw word ptr [ebp+10]"]
        source = ["call unknown:__ftol2_sse", "ret"]
        result = L.recognize_lowering(original, source, kind="numeric_conversion")
        self.assertEqual(result["verdict"], "RECOGNIZED", result)

    def test_float_only_arithmetic_does_not_match_conversion(self):
        source = ["fld dword ptr [ebp+8]", "fmul dword ptr [ebp+12]",
                  "fstp dword ptr [ebp-4]", "ret"]
        result = L.recognize_lowering(chopped_conversion(), source,
                                      kind="numeric_conversion")
        self.assertEqual(result["verdict"], "UNKNOWN")

    def test_plain_fistp_without_explicit_chop_and_restore_is_unknown(self):
        original = ["fnstcw word ptr [ebp+10]", "fld dword ptr [ebp+8]",
                    "fistp dword ptr [ebp-4]", "fldcw word ptr [ebp+10]"]
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")

    def test_unrelated_or_and_unknown_control_word_do_not_prove_chop(self):
        original = ["fnstcw word ptr [ebp+10]", "or ax, 0xc00",
                    "fldcw word ptr [ebp-4]", "fistp qword ptr [ebp-8]",
                    "fldcw word ptr [ebp+10]"]
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")

    def test_unknown_restore_slot_invalidates_conversion(self):
        original = chopped_conversion()
        original[-2] = "fldcw word ptr [ebp-8]"
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")

    def test_overwritten_saved_cw_slot_invalidates_restore(self):
        original = chopped_conversion()
        original.insert(-2, "mov word ptr [ebp+10], 0")
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")

    def test_call_interrupting_cw_region_is_unknown(self):
        original = chopped_conversion()
        original.insert(6, "call unrelated")
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")

    def test_partial_byte_copy_does_not_preserve_saved_cw_identity(self):
        original = ["fnstcw word ptr [ebp+10]", "mov al, byte ptr [ebp+10]",
                    "or ah, 0xc", "mov word ptr [ebp-4], ax",
                    "fldcw word ptr [ebp-4]", "fistp qword ptr [ebp-8]",
                    "fldcw word ptr [ebp+10]"]
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")

    def test_overlapping_qword_conversion_store_invalidates_saved_word(self):
        original = [line.replace("[ebp+10]", "[ebp-2]").replace(
                        "fistp qword ptr [ebp-4]", "fistp qword ptr [ebp-8]")
                    for line in chopped_conversion()]
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")

    def test_unknown_pointer_store_invalidates_cw_provenance(self):
        original = chopped_conversion()
        original.insert(-2, "mov dword ptr [edx], eax")
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")

    def test_stack_rebase_invalidates_control_word_slot_addresses(self):
        original = chopped_conversion()
        original.insert(1, "sub esp, 4")
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")

    def test_dword_fistp_does_not_match_64_bit_ftol_result(self):
        source = ["fld dword ptr [ebp+8]", "call unknown:__ftol2_sse", "ret"]
        result = L.recognize_lowering(chopped_conversion("dword"), source,
                                      kind="numeric_conversion")
        self.assertEqual(result["verdict"], "UNKNOWN")

    def test_different_conversion_counts_remain_unknown(self):
        original = chopped_conversion() + ["fnstcw word ptr [ebp+10]",
                    "mov ax, word ptr [ebp+10]", "or ah, 0xc",
                    "mov word ptr [ebp-4], ax", "fldcw word ptr [ebp-4]",
                    "fld dword ptr [ebp+8]", "fistp dword ptr [ebp-4]",
                    "fldcw word ptr [ebp+10]"]
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")

    def test_candidate_address_alone_does_not_claim_ftol(self):
        original = [{"mnemonic": "call", "op_str": "0x1234", "target": 0x1234}]
        source = ["call unknown:__ftol2_sse", "ret"]
        result = L.recognize_lowering(original, source, kind="numeric_conversion",
                                      candidate_target=0x1234)
        self.assertEqual(result["verdict"], "UNKNOWN")

    def test_resolved_helper_target_can_match_inline_conversion(self):
        original = [{"mnemonic": "call", "op_str": "0x1234", "target": 0x1234}, "ret"]
        source = chopped_conversion()
        result = L.recognize_lowering(original, source, kind="numeric_conversion",
                                      helper_targets={"numeric_conversion": {0x1234}})
        self.assertEqual(result["verdict"], "RECOGNIZED", result)

    def test_decoded_call_symbol_precedes_numeric_operand(self):
        source = [SimpleNamespace(mnemonic="call", op_str="0x1234",
                                  target="unknown:__ftol2_sse", address=0x1000,
                                  size=5, flow="call"),
                  SimpleNamespace(mnemonic="ret", op_str="", address=0x1005,
                                  size=1, flow="return")]
        result = L.recognize_lowering(chopped_conversion(), source,
                                      kind="numeric_conversion")
        self.assertEqual(result["verdict"], "RECOGNIZED", result)
        self.assertEqual(result["evidence"]["source"]["helper_calls"][0]["name"],
                         "ftol2_sse")

    def test_decoded_symbol_field_is_used_for_helper_call(self):
        source = [{"mnemonic": "call", "op_str": "0x1234", "target": None,
                   "symbol": "_ftol2_sse", "address": 0x2000, "size": 5,
                   "flow": "call"}]
        result = L.recognize_lowering(chopped_conversion(), source,
                                      kind="numeric_conversion")
        self.assertEqual(result["verdict"], "RECOGNIZED", result)

    def test_float_math_without_conversion_does_not_match_ftol(self):
        original = ["fld dword ptr [ebp+8]", "fstp dword ptr [ebp-4]"]
        source = ["call unknown:__ftol2_sse", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="numeric_conversion")["verdict"], "UNKNOWN")


class StackProbeTests(unittest.TestCase):
    def test_matching_large_frame_probe_is_recognized(self):
        original = ["push ebp", "mov ebp, esp", "mov eax, 0x2020",
                    {"mnemonic": "call", "op_str": "0x8549b0", "target": 0x8549b0},
                    "fld dword ptr [ebp+8]", "ret"]
        source = ["push ebp", "mov ebp, esp", "mov eax, 0x2020",
                  "call unknown:__chkstk", "fld dword ptr [ebp+8]", "ret"]
        result = L.recognize_lowering(original, source, kind="stack_probe",
                                      candidate_target=0x8549b0,
                                      helper_targets={"stack_probe": {0x8549b0}})
        self.assertEqual(result["verdict"], "RECOGNIZED", result)
        self.assertEqual(result["evidence"]["original"]["stack_probes"][0]["size"], 0x2020)

    def test_probe_size_mismatch_is_unknown(self):
        original = ["mov eax, 0x2020", {"mnemonic": "call", "op_str": "0x8549b0",
                    "target": 0x8549b0}]
        source = ["mov eax, 0x3020", "call unknown:__chkstk"]
        self.assertEqual(L.recognize_lowering(original, source, kind="stack_probe",
                                              candidate_target=0x8549b0,
                                              helper_targets={"stack_probe": {0x8549b0}})["verdict"], "UNKNOWN")

    def test_small_allocation_is_not_a_stack_probe(self):
        original = ["mov eax, 0x800", {"mnemonic": "call", "op_str": "0x8549b0",
                    "target": 0x8549b0}]
        source = ["mov eax, 0x800", "call unknown:__chkstk"]
        self.assertEqual(L.recognize_lowering(original, source, kind="stack_probe",
                                              candidate_target=0x8549b0,
                                              helper_targets={"stack_probe": {0x8549b0}})["verdict"], "UNKNOWN")

    def test_unrelated_call_and_float_math_are_unknown(self):
        original = ["mov eax, 0x2020", {"mnemonic": "call", "op_str": "0x1234",
                    "target": 0x1234}]
        source = ["mov eax, 0x2020", "call unknown:__chkstk"]
        self.assertEqual(L.recognize_lowering(original, source, kind="stack_probe",
                                              candidate_target=0x1234)["verdict"], "UNKNOWN")

    def test_candidate_target_alone_does_not_identify_probe(self):
        original = ["mov eax, 0x2020", {"mnemonic": "call", "op_str": "0x1234",
                    "target": 0x1234}]
        source = ["mov eax, 0x2020", "call unknown:__chkstk"]
        self.assertEqual(L.recognize_lowering(original, source, kind="stack_probe",
                                              candidate_target=0x1234)["verdict"], "UNKNOWN")


class MathIntrinsicTests(unittest.TestCase):
    def test_sqrt_helper_and_fsqrt_pair_keeps_semantics_unknown(self):
        original = ["fld qword ptr [ebp+8]", "fsqrt", "fstp qword ptr [ebp-8]"]
        source = ["push dword ptr [ebp+12]", "push dword ptr [ebp+8]",
                  "call unknown:_sqrt", "add esp, 8", "ret"]
        result = L.recognize_lowering(original, source, kind="sqrt_intrinsic")
        self.assertEqual(result["verdict"], "RECOGNIZED", result)
        self.assertEqual(result["semantic_equivalence"], "UNKNOWN")
        self.assertIn("errno", result["evidence"]["semantic_limit"])

    def test_resolved_sqrt_target_can_match_fsqrt(self):
        original = ["fld qword ptr [ebp+8]", "fsqrt", "fstp qword ptr [ebp-8]"]
        source = [SimpleNamespace(mnemonic="call", op_str="0x2345", target=0x2345,
                                  address=0x3000, size=5, flow="call")]
        result = L.recognize_lowering(original, source, kind="sqrt_intrinsic",
                                      helper_targets={"sqrt_intrinsic": {0x2345}})
        self.assertEqual(result["verdict"], "RECOGNIZED", result)
        self.assertEqual(result["semantic_equivalence"], "UNKNOWN")

    def test_both_sides_expand_linear_wrappers_with_static_multiplicity(self):
        original = [
            {"mnemonic": "call", "op_str": "0x1000", "target": 0x1000,
             "address": 0x4000, "size": 5, "flow": "call"},
            {"mnemonic": "call", "op_str": "0x1000", "target": 0x1000,
             "address": 0x4005, "size": 5, "flow": "call"},
        ]
        source = [
            {"mnemonic": "call", "op_str": "Magnitude2D", "target": "Magnitude2D",
             "address": 0x5000, "size": 5, "flow": "call"},
            {"mnemonic": "call", "op_str": "Magnitude2D", "target": "Magnitude2D",
             "address": 0x5005, "size": 5, "flow": "call"},
        ]
        original_bodies = {0x1000: [
            {"mnemonic": "fld", "op_str": "dword ptr [ecx]",
             "address": 0x1008, "size": 2, "flow": "normal"},
            {"mnemonic": "call", "op_str": "0x853d40", "target": 0x853d40,
             "address": 0x1010, "size": 5, "flow": "call"},
            {"mnemonic": "ret", "op_str": "", "address": 0x1015, "size": 1,
             "flow": "return"},
        ]}
        source_bodies = {
            "Magnitude2D": [
                {"mnemonic": "fld", "op_str": "dword ptr [ecx]",
                 "address": 0x2008, "size": 2, "flow": "normal"},
                {"mnemonic": "call", "op_str": "?sqrt@@YAMM@Z",
                 "target": "?sqrt@@YAMM@Z", "address": 0x2010, "size": 5, "flow": "call"},
                {"mnemonic": "ret", "op_str": "", "address": 0x2015, "size": 1,
                 "flow": "return"},
            ],
            "?sqrt@@YAMM@Z": [
                {"mnemonic": "fld", "op_str": "dword ptr [ebp+8]",
                 "address": 0x3008, "size": 2, "flow": "normal"},
                {"mnemonic": "call", "op_str": "_sqrtf", "target": "_sqrtf",
                 "address": 0x3010, "size": 5, "flow": "call"},
                {"mnemonic": "ret", "op_str": "", "address": 0x3015, "size": 1,
                 "flow": "return"},
            ],
            "_sqrtf": [
                {"mnemonic": "fld", "op_str": "dword ptr [ebp+8]",
                 "address": 0x4008, "size": 2, "flow": "normal"},
                {"mnemonic": "call", "op_str": "0x853d40", "target": 0x853d40,
                 "address": 0x4010, "size": 5, "flow": "call"},
                {"mnemonic": "ret", "op_str": "", "address": 0x4015, "size": 1,
                 "flow": "return"},
            ],
        }
        result = L.recognize_lowering(
            original, source, kind="sqrt_intrinsic",
            helper_targets={"sqrt_intrinsic": {0x853d40}},
            resolve_original_body=original_bodies.get,
            resolve_source_body=source_bodies.get)
        self.assertEqual(result["verdict"], "RECOGNIZED", result)
        self.assertEqual(result["evidence"]["original"]["count"], 2)
        self.assertEqual(result["evidence"]["source"]["count"], 2)
        self.assertEqual(len(result["evidence"]["source"]["expanded_chains"]), 6)

    def test_branching_or_missing_wrapper_body_is_unknown(self):
        caller = [{"mnemonic": "call", "op_str": "Magnitude2D", "target": "Magnitude2D",
                   "address": 0x5000, "size": 5, "flow": "call"}]
        branchy = [{"mnemonic": "je", "op_str": "0x2010", "target": 0x2010,
                    "address": 0x2000, "size": 2, "flow": "conditional"},
                   {"mnemonic": "call", "op_str": "0x853d40", "target": 0x853d40,
                    "address": 0x2002, "size": 5, "flow": "call"}]
        result = L.recognize_lowering(
            caller, caller, kind="sqrt_intrinsic",
            helper_targets={"sqrt_intrinsic": {0x853d40}},
            resolve_original_body=lambda _: branchy,
            resolve_source_body=lambda _: None)
        self.assertEqual(result["verdict"], "UNKNOWN")
        self.assertIn("branching", result["evidence"]["expansion_unknown"]["original"])

    def test_recursive_wrapper_fails_closed(self):
        caller = [{"mnemonic": "call", "op_str": "_sqrtf", "target": "_sqrtf",
                   "address": 0x5000, "size": 5, "flow": "call"}]
        body = [{"mnemonic": "fld", "op_str": "dword ptr [ebp+8]",
                 "address": 0x5ff0, "size": 3, "flow": "normal"},
                {"mnemonic": "call", "op_str": "_sqrtf", "target": "_sqrtf",
                 "address": 0x6000, "size": 5, "flow": "call"}]
        result = L.recognize_lowering(
            caller, caller, kind="sqrt_intrinsic",
            resolve_original_body=lambda _: body,
            resolve_source_body=lambda _: body)
        self.assertEqual(result["verdict"], "UNKNOWN")
        self.assertIn("recursive", str(result["evidence"]))

    def test_sqrt_pair_with_missing_operation_is_unknown(self):
        original = ["fld qword ptr [ebp+8]", "fsqrt", "fstp qword ptr [ebp-8]"]
        source = ["fld qword ptr [ebp+8]", "fadd qword ptr [ebp+16]", "ret"]
        self.assertEqual(L.recognize_lowering(original, source,
                                              kind="sqrt_intrinsic")["verdict"], "UNKNOWN")

    def test_sqrt_membership_with_different_counts_is_a_question(self):
        original = ["fsqrt", "fsqrt"]
        source = ["call unknown:__CIsqrt"]
        result = L.recognize_lowering(original, source, kind="sqrt_intrinsic",
                                      helper_targets={"sqrt_intrinsic": {0x1234}})
        self.assertEqual(result["verdict"], "RECOGNIZED_MEMBERSHIP_COUNT_QUESTION", result)
        self.assertEqual((result["original_count"], result["source_count"]), (2, 1))
        self.assertEqual(result["semantic_equivalence"], "UNKNOWN")


if __name__ == "__main__":
    unittest.main()
