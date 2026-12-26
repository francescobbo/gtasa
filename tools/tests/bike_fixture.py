"""Recreate the pre-recovery BikeControl source in a test's private directory."""
from pathlib import Path
import shutil
import subprocess


def restore_bike(work):
    source = work / "BikeControl.cpp"
    tests = Path(__file__).resolve().parent
    shutil.copyfile(tests.parents[1] / "src/Entity/Vehicle/BikeControl.cpp", source)
    # The patch omits indentation-only changes from the worldUp scope.
    subprocess.run(["patch", "-l", "-s", "-f", str(source), str(tests / "bike_joint.patch")],
                   cwd=work, check=True)
    return source
