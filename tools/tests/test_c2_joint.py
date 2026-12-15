"""Reproduce the Bike joint allocation experiment without touching production headers."""
import json
import os
from pathlib import Path
import shutil
import sys
import tempfile
import unittest
import warnings
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]


@unittest.skipUnless(os.environ.get("C2_LIVE") == "1", "requires c2scope, MSVC and the game")
class JointTests(unittest.TestCase):
    def setUp(self):
        self.enterContext(patch.object(sys, "path", [str(ROOT / "tools"), str(ROOT / "tools/tests"), *sys.path]))
        self.enterContext(warnings.catch_warnings())
        warnings.filterwarnings("ignore", category=ResourceWarning, module="^(match|stackmap)$")

    def test_damping_copy(self):
        from bike_fixture import restore_bike
        import c2
        work = Path(self.enterContext(tempfile.TemporaryDirectory(dir=ROOT / "build")))
        src = restore_bike(work)
        report = work / "copies.json"
        self.enterContext(patch.object(c2, "OUT", str(work)))
        args = ["--src", str(src), "--name", "gBikeAngular", "--at", "6e7ca8", "--json", str(report)]
        self.assertEqual(c2.one(0x6e7b10, "copies", args), 0)
        copy, = json.loads(report.read_text())
        self.assertEqual(copy["lower"], [0, 4, 8])
        for stage in ("peeps", "schedule", "emit"):
            self.assertEqual(copy[stage], dict(loads=[0, 4, 8], stores=[0, 4, 8]))
        self.assertEqual(copy["target"], dict(base=0x94a578, loads=[8, 0, 4], stores=[8, 0, 4]))

    def test_bike_frame_replay(self):
        from bike_fixture import restore_bike
        import c2
        work = Path(self.enterContext(tempfile.TemporaryDirectory(dir=ROOT / "build")))
        # Restore the 4,283-instruction near miss in a private copy. The three
        # operand orders this test asks the planner to fix now match in src/.
        src = restore_bike(work)
        # Expose two levels of inline reference accessors in this fixture only.
        # Avoid shadowing CPlaceable::GetMatrix, which allocates on first use.
        inc = work / "include"
        shutil.copytree(ROOT / "include", inc)
        matrix = inc / "Matrix.h"
        physical = inc / "Physical.h"
        matrix.write_text(matrix.read_text().replace("public:", """public:
    CVector& GetForward() { return up; }
    CVector& GetUp() { return at; }""", 1))
        physical.write_text((ROOT / "src/Entity/Physical.h").read_text().replace("public:", """public:
    CMatrix& GetMatrixRef() { return *m_matrix; }""", 1))
        self.enterContext(patch.object(c2, "FLAGS", ["/I" + str(inc), *c2.FLAGS]))
        self.enterContext(patch.object(c2, "OUT", str(work)))
        report = work / "result.json"
        args = ["try-x87", "--joint", "--top", "1", "--src", str(src), "--getters", str(matrix),
                "--getters", str(physical), "--bundle", str(work / "full.json.gz"),
                "--json", str(report), "--out", str(work / "variants")]
        self.assertEqual(c2.one(0x6e7b10, "realize", args), 0)
        data = json.loads(report.read_text())
        self.assertEqual([s["shifts"] for s in data["site"]["sites"]], [[3], [5, 6], [3]])
        candidate, = data["variants"]
        targets = [0x6e83ad, 0x6e92ae, 0x6eb354]
        self.assertEqual(candidate["predicted_hits"], targets)
        self.assertEqual(candidate["aligned_hits"], targets)
        self.assertEqual(len(candidate["hits"]), 2)
        for site in data["site"]["sites"]:
            for pair in site["siblings"]:
                self.assertFalse(set(pair).intersection(candidate["aligned_regressions"]))
        self.assertGreater(candidate["bdiff"], data["baseline"]["bdiff"])
        self.assertTrue(candidate["regressions"])
        self.assertFalse(candidate["hit"])
