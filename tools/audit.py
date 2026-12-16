#!/usr/bin/env python3
"""Fail closed on unexpected files, common secrets, personal paths and raw images."""
import argparse
import re
import struct
import subprocess
from pathlib import Path
import zlib

ROOT = Path(__file__).resolve().parents[1]
SECRET = re.compile(
    rb"gh[pousr]_[A-Za-z0-9]{30,}|github_pat_[A-Za-z0-9_]{40,}|"
    rb"(?:AKIA|ASIA)[A-Z0-9]{16}|sk-[A-Za-z0-9_-]{32,}|"
    rb"-----BEGIN (?:OPENSSH |RSA |EC )?PRIVATE KEY-----|"
    rb"(?i:https?://[^\s/:]+:[^\s/@]+@|(?:password|token|secret|api_key)\s*[:=]\s*['\"]?[a-z0-9+/_.=-]{12,})|"
    rb"(?i:[A-Z]:[\\/]+Users[\\/]|/(?:home|Users)/[a-z0-9_.-]+/)|"
    rb"\b(?:[a-fA-F0-9]{2}:){5}[a-fA-F0-9]{2}\b")
ALLOWED = {".cpp", ".hpp", ".inc", ".s", ".md", ".py", ".yml", ".txt", ".json", ".sh"}
SPECIAL = {".gitignore", ".gitattributes", "LICENSE"}


def git(*args):
    return subprocess.check_output(["git", "-c", f"safe.directory={ROOT.as_posix()}",
                                    "-C", str(ROOT), *args])


def content(name, data, binary=False):
    if SECRET.search(data):
        raise SystemExit(f"Review credential-like string, device ID or local path in {name}")
    if not binary:
        if b"\x00" in data or len(data) > 1024 * 1024:
            raise SystemExit(f"Unexpected data in {name}")
        data.decode("utf-8")
        if re.search(rb"(?:0x[a-fA-F0-9]{2},\s*){24}", data):
            raise SystemExit(f"Review hexadecimal block in {name}")


def check(name, data):
    if name not in SPECIAL and Path(name).suffix not in ALLOWED:
        raise SystemExit(f"Review unexpected file type: {name}")
    content(name, data)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--history", action="store_true")
    parser.add_argument("--pack", type=Path)
    args = parser.parse_args()
    files = git("ls-files", "-z", "--cached", "--others", "--exclude-standard").decode().split("\0")
    count = 0
    for name in set(filter(None, files)):
        path = ROOT / name
        if path.is_symlink() or not path.is_file():
            raise SystemExit(f"Missing file or symlink: {name}")
        check(name, path.read_bytes())
        count += 1
    for filename in ["LICENSE", "licenses/RUN4-FIELD-MIT.txt", "licenses/Open-Field-MIT.txt",
                     "licenses/Open-XY-MIT.txt", "licenses/MIDItracks-MIT.txt"]:
        if b"Permission is hereby granted" not in (ROOT / filename).read_bytes():
            raise SystemExit(f"Missing license in {filename}")
    print(f"PASS {count} source and documentation files and license notices")
    if args.history:
        inspected = set()
        for rev in git("rev-list", "--all").decode().splitlines():
            content("commit message",git("log","-1","--format=%B",rev))
            for row in git("ls-tree","-r","-z",rev).decode().split("\0"):
                if not row:
                    continue
                meta, name = row.split("\t",1)
                mode, kind, oid = meta.split()
                if kind != "blob" or mode not in ("100644", "100755"):
                    raise SystemExit(f"Unexpected Git entry: {name}")
                if (oid,name) not in inspected:
                    check(name,git("cat-file","blob",oid))
                    inspected.add((oid,name))
        print(f"PASS {len(inspected)} distinct historical file revisions")
    if args.pack:
        data = args.pack.read_bytes()
        content("product pack", data, True)
        fmt, size, _, _, body, _, _, crc = struct.unpack_from("<8I", data, 8)
        lists, extra = struct.unpack_from("<II", data, 64)
        if (fmt != 3 or size != 96 or data[40:56].rstrip(b"\0") != b"MIDI STUDIO"
                or extra or len(data) != body + lists + size or zlib.crc32(data[size:]) != crc):
            raise SystemExit("Pack not a self-contained MSF build without extra payloads")
        print("PASS product identity, CRC and absence of bundled resources")


if __name__ == "__main__":
    main()
