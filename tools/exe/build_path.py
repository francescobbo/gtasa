"""Locate executable products without mixing objects from different worktrees."""

import hashlib
import os


def executable_build_dir(root):
    override = os.environ.get("GTA_EXE_BUILD_DIR")
    if override is not None:
        return os.path.abspath(override)

    root = os.path.realpath(root)
    default = os.path.join(root, "build", "exe")
    shared = os.path.realpath(default)
    if shared == default:
        return default

    # A linked build directory may share metadata and pending sources.
    # Executables, maps and object files must come from this worktree.
    worktree = hashlib.sha256(os.fsencode(root)).hexdigest()[:16]
    return os.path.join(shared, "worktrees", worktree)
