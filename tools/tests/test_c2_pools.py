"""Reproduce the four extra bytes in Process_AimWeapon and solve them in one proposal."""
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]


def near_miss(source):
    start = source.index("void CCam::Process_AimWeapon(")
    end = source.index("\n}", start)
    body = source[start:end]
    for name in ("defaultFOV", "halfTurnDegrees", "half", "stickStillThreshold", "maxIdleAngle", "minHeading"):
        decl = re.search(r"    static const float " + name + r" = (.+);\n", body)
        body = re.sub(r"\b" + name + r"\b", decl[1], body.replace(decl[0], ""))
    return source[:start] + body + source[end:]


@unittest.skipUnless(os.environ.get("C2_LIVE") == "1", "requires c2scope, MSVC and the game")
class PoolTests(unittest.TestCase):
    def test_one_proposal(self):
        work = Path(self.enterContext(tempfile.TemporaryDirectory(dir=ROOT / "build")))
        cache = Path(os.environ.get("C2_POOLS_DIR", work)).resolve()
        cache.mkdir(parents=True, exist_ok=True)
        src = cache / "near.cpp"
        data = near_miss((ROOT / "src/Camera/Camera.cpp").read_text()).encode()
        if src.exists():
            self.assertTrue(src.read_bytes() == data, "stale source, choose a fresh C2_POOLS_DIR")
        else:
            src.write_bytes(data)
        report = work / "result.json"
        subprocess.run([sys.executable, "-I", "tools/c2.py", "52ed00", "realize", "try-x87",
                        "--pools", "--top", "1", "--src", src, "--bundle", cache / "nearfull.json",
                        "--out", work / "variants", "--json", report], cwd=ROOT, check=True)
        result = json.loads(report.read_text())
        self.assertGreater(result["baseline"]["bdiff"], 0)
        candidate, = result["variants"]
        self.assertEqual(candidate["kind"], "pool-constants")
        self.assertEqual(candidate["predicted_losses"], [])
        self.assertEqual(candidate["regressions"], [])
        self.assertTrue(candidate["hit"])
        self.assertEqual(candidate["bdiff"], 0)
        self.assertEqual(candidate["rdiff"], 0)
        output = subprocess.check_output([sys.executable, "-I", "tools/score.py", "52ed00",
                                          "--relocs", candidate["path"]], cwd=ROOT, text=True)
        self.assertEqual(output.splitlines()[-1], "0 relocation(s) differ", output)
        self.assertTrue(src.read_bytes() == data)
