#!/usr/bin/env python3
"""Native tests of production code, including the actual pack callbacks."""
from pathlib import Path
import argparse
import os
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--sanitize", action="store_true")
args = parser.parse_args()
flags = ["-std=c++11", "-O1", "-g", "-Wall", "-Wextra", "-Werror", "-fno-omit-frame-pointer",
         "-I", str(root / "tests"), "-I", str(root / "src")]
if args.sanitize:
    flags += ["-fsanitize=address,undefined", "-fno-sanitize-recover=all", "-no-pie"]
tests = sorted((root / "tests").glob("*.cpp"))
if not tests:
    raise SystemExit("No tests discovered")
with tempfile.TemporaryDirectory() as tmp:
    for source in tests:
        exe = Path(tmp) / (source.stem + (".exe" if os.name == "nt" else ""))
        subprocess.run([os.environ.get("CXX", "g++"), *flags, source, "-o", exe], check=True)
        subprocess.run([exe], cwd=root, check=True)
print("PASS", len(tests), "native test programs")
