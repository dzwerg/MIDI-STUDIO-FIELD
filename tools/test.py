#!/usr/bin/env python3
"""Native tests of production code, including the actual pack callbacks."""
from pathlib import Path
import argparse
import os
import subprocess
import tempfile
import sys
import runpy

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--sanitize", action="store_true")
parser.add_argument("--midi-deps", type=Path, help="directory with the pinned test dependencies")
args = parser.parse_args()
flags = ["-std=c++11", "-O1", "-g", "-Wall", "-Wextra", "-Werror", "-fno-omit-frame-pointer",
         "-I", str(root / "tests"), "-I", str(root / "src")]
if args.sanitize:
    flags += ["-fsanitize=address,undefined", "-fno-sanitize-recover=all", "-no-pie"]
tests = sorted((root / "tests").glob("*.cpp"))
if not tests:
    raise SystemExit("No tests discovered")
with tempfile.TemporaryDirectory() as tmp:
    env = os.environ.copy()
    env.pop("MSF_INTEROP", None)
    if args.midi_deps:
        sys.path.insert(0, str(args.midi_deps.resolve()))
        interop = runpy.run_path(str(root / "tools" / "interop.py"))
        interop["prepare"](Path(tmp))
        env["MSF_INTEROP"] = tmp
    for source in tests:
        exe = Path(tmp) / (source.stem + (".exe" if os.name == "nt" else ""))
        subprocess.run([os.environ.get("CXX", "g++"), *flags, source, "-o", exe], check=True)
        subprocess.run([exe], cwd=root, check=True, env=env)
    if args.midi_deps:
        interop["verify"](Path(tmp))
print("PASS", len(tests), "native test programs")
