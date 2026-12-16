"""Reproduce FollowPed and PlaneCam allocation failures from the matched unit."""
import json
import os
from pathlib import Path
import re
import sys
import tempfile
import unittest
from unittest.mock import patch
import warnings


ADDR = 0x530790


def near_miss(text, command):
    start = text.index("void CCam::Process_FollowPed_SA(")
    end = text.index("\n}", start)
    body = text[start:end]
    if command == "try-regs":
        body = body.replace("    CVector& front = m_vecFront;\n", "")
        body = re.sub(r"\bfront\b", "m_vecFront", body)
    elif command == "try-constants":
        body = body.replace("    static const float unitScale = 1.0f;\n", "")
        body = body.replace("unitScale", "1.0f")
    elif command == "try-lifetimes":
        body = body.replace("CVector lookAtPos = *playerForward;",
                            "CVector facing = *playerForward;\n        CVector lookAtPos;")
        body = body.replace("DotProduct(lookAtPos, cameraForward)", "DotProduct(facing, cameraForward)")
    elif command == "try-x87":
        # Recreate the grouping from the 2,061/2,063 instruction checkpoint.
        body = body.replace("((((CPlaceable*)ped)->GetHeading()) - HALF_PI)",
                            "((CPlaceable*)ped)->GetHeading() - HALF_PI")
        body = body.replace("= (targetBeta + PI);", "= targetBeta + PI;")
        body = body.replace("(k * platform->m_vecMoveSpeed.x)", "k * platform->m_vecMoveSpeed.x")
        for rhs in ("alpha - (PI / 9.0f)", "atan2(-front.x, front.y) - HALF_PI",
                    "headingBeta - TWO_PI", "headingBeta + TWO_PI"):
            body = body.replace(f"= {rhs};", f"= ({rhs});")
    else:
        raise ValueError(command)
    # Strip hints while preserving line numbers for the compiler trace.
    body = re.sub(r"^ +//.*$", "", body, flags=re.MULTILINE)
    return text[:start] + body + text[end:]


@unittest.skipUnless(os.environ.get("C2_LIVE") == "1", "requires c2scope, MSVC and the game")
class FollowPedTests(unittest.TestCase):
    def replay(self, command, size, offset, before, after, *, addr=ADDR, relocations=255):
        self.enterContext(patch.object(sys, "path", [str(Path(__file__).resolve().parents[1]), *sys.path]))
        self.enterContext(warnings.catch_warnings())
        warnings.filterwarnings("ignore", category=ResourceWarning, module="^(match|stackmap)$")
        import c2
        import relocs
        import stackmap as sm

        src, target, prefix = sm.find(addr)
        root = Path(self.enterContext(tempfile.TemporaryDirectory(dir=Path(c2.M.ROOT, "build"))))
        self.enterContext(patch.object(c2, "OUT", str(root)))
        source = root / "Camera.cpp"
        text = Path(src).read_text()
        if addr == ADDR:
            original = near_miss(text, command)
        else:
            start = text.index(f"// 0x{addr:x}\n")
            end = text.index("\n}", start)
            body = text[start:end].replace("        CEntity* firstHit;\n", "").replace("&firstHit", "&vehicle")
            original = text[:start] + body + text[end:]
        source.write_text(original)

        def stock(path):
            obj = root / "stock.obj"
            parsed, messages = c2.M.compile_unit(str(path), c2.M.DEFAULT_FLAGS, obj=str(obj))
            self.assertIsNotNone(parsed, messages)
            result = c2.M.extract(addr, parsed, target, prefix, sm.EXE)
            self.assertNotIsInstance(result, str)
            ours, theirs, _, fn = result
            # The byte matcher masks relocations. Check the original object records separately.
            syms = relocs.obj_symbols(obj.read_bytes())
            sec = parsed[0][fn["sec"] - 1]
            refs = [(off - fn["value"], kind, syms[idx]["name"], sec["data"][off:off+4])
                    for off, idx, kind in sec["rels"] if fn["value"] <= off < fn["value"] + len(ours)]
            return ours, theirs, sorted(refs)

        ours, theirs, _ = stock(source)
        self.assertEqual(len(ours), size)
        self.assertEqual(ours[offset:offset+len(before)], before)
        self.assertEqual(theirs[offset:offset+len(after)], after)
        report, out = root / "result.json", root / "candidates"
        options = ["--protect"] if command == "try-x87" else []
        rc = c2.one(addr, "realize", [command, *options, "--src", str(source), "--top", "1",
                                     "--out", str(out), "--json", str(report)])
        self.assertEqual(rc, 0)
        self.assertEqual(source.read_text(), original)
        result = json.loads(report.read_text())
        self.assertEqual(len(result["variants"]), 1, result.get("reason"))
        self.assertGreater(result["baseline"]["bdiff"], 0)
        best = result["variants"][0]
        site = result["site"]
        if addr != ADDR:
            self.assertEqual(best["kind"], "split-output")
            self.assertEqual((best["local"], best["argument"]), ("vehicle", 4))
            self.assertEqual((site["frame"], best["frame"]), (240, 240))
            self.assertFalse(result["baseline"]["hit"])
        elif command == "try-regs":
            self.assertEqual((site["have"], site["want"]), ("esi", "edi"))
            self.assertGreater(site["priority"], site["rival_priority"])
            self.assertEqual(best["member"], "m_vecFront")
            self.assertLess(best["line"], best["first_use"])
            self.assertEqual(best["remaining_swaps"], 0)
            self.assertEqual(best["aligned_hits"], len(site["addresses"]))
        elif command == "try-x87":
            self.assertEqual(site["sites"][0]["addresses"][0], ADDR + offset)
            self.assertIn(0x530db8, site["protected"])
            self.assertEqual(best["regressions"], [])
            self.assertEqual(len(best["edits"]), 2)
        elif command == "try-lifetimes":
            self.assertEqual((site["frame"], best["frame"]), (120, 108))
            self.assertEqual((best["donor"], best["output"]), ("facing", "lookAtPos"))
            self.assertLess(best["last_read"], best["overwrite"])
        else:
            self.assertEqual((site["addresses"][0], site["mnemonic"]), (ADDR + offset, "fld1"))
            self.assertEqual(site["reloads"], 2)
        self.assertTrue(best["hit"])
        self.assertEqual((best["bdiff"], best["rdiff"]), (0, 0))
        candidate = Path(best["path"])
        self.assertTrue(candidate.resolve().is_relative_to(out.resolve()))
        ours, theirs, refs = stock(candidate)
        self.assertEqual(len(ours), 6700 if addr == ADDR else size)
        self.assertEqual(ours, theirs)
        self.assertEqual(len(refs), relocations)
        self.assertEqual(stock(src), (ours, theirs, refs))

    def test_member_reference(self):
        # push esi / mov esi,ecx -> push edi / mov edi,ecx
        self.replay("try-regs", 6702, 6, b"\x56\x8b\xf1", b"\x57\x8b\xf9")

    def test_shared_constant(self):
        # test ah,41h -> fld1 before the test
        self.replay("try-constants", 6698, 0x531321 - ADDR, b"\xf6\xc4\x41", b"\xd9\xe8")

    def test_protected_sorts(self):
        self.replay("try-x87", 6700, 0x530b41 - ADDR, b"\xd9\x45\xc0", b"\xd9\x87\xe4\x01")

    def test_vector_reuse(self):
        self.replay("try-lifetimes", 6700, 3, b"\x83\xec\x78", b"\x83\xec\x6c")

    def test_split_outputs(self):
        # The saved this pointer and vehicle swap offsets in opposite directions.
        self.replay("try-lifetimes", 1196, 0x1a, b"\x98", b"\x9c", addr=0x529e00, relocations=59)
        self.replay("try-lifetimes", 1171, 0x1a, b"\x9c", b"\x98", addr=0x52a2b0, relocations=58)


if __name__ == "__main__":
    unittest.main()
