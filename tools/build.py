#!/usr/bin/env python3
"""Build a native pack from pinned upstream tools. No user firmware required."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
FIELD = "0b68742684577bb3079f52a936a1e540cb945b2f"
XY = "f10f6bdc397b2766bb02ee68041687fcc478bdd1"
BASE = "a95ad93653e0a1dea9bf3b1130c9e07613d703a0ab2d59231e6a1d799fb68a70"
NAME = "MIDI STUDIO FIELD.pack"


def require(condition, message):
    if not condition:
        raise SystemExit(message)


def check_git(path, expected):
    def git(*args):
        return subprocess.check_output(
            ["git", "-c", f"safe.directory={path.as_posix()}", "-C", str(path), *args],
            text=True).strip()
    require(git("rev-parse", "HEAD") == expected, f"Wrong revision in {path}")
    require(not git("status", "--porcelain", "--untracked-files=no"), f"Modified upstream: {path}")


def tool(sdk, script, *args):
    subprocess.run([sys.executable, "-I", sdk / "tools" / script, *args], cwd=sdk, check=True)


def build(sdk, target, recipe):
    target.mkdir(parents=True, exist_ok=True)
    spec = dict(recipe)
    spec["sources"] = [((target if src in ("card.s", "usb_table.s") else ROOT) / src).as_posix() for src in spec["sources"]]
    config = target / "recipe.json"
    config.write_text(json.dumps(spec), encoding="utf-8")
    tool(sdk, "pack_build.py", "card", "--recipe", config, "--out", target / "card.s")
    profile = json.loads((ROOT / "profile.json").read_text(encoding="utf-8"))
    profile["tables"][0]["file"] = (target / "usb_table.s").as_posix()
    profile_path = target / "profile.json"
    profile_path.write_text(json.dumps(profile), encoding="utf-8")
    tool(sdk, "table_build.py", "--profile", profile_path, "--all")
    result = target / NAME
    tool(sdk, "pack_build.py", "build3", "--recipe", config,
         "--profile", profile_path,
         "--build-dir", target / "obj", "--out", result)
    tool(sdk, "pack_build.py", "check", "--pack", result)
    return result.read_bytes()


def verify(sdk, data, recipe):
    sys.path.insert(0, str(sdk / "tools"))
    import pack_build
    meta, _, _ = pack_build.parse3(data)
    base = (sdk / "builder" / "base.pack").read_bytes()
    require(hashlib.sha256(base).hexdigest() == BASE, "Wrong base.pack")
    base_meta = pack_build.parse3(base)[0]
    exports = dict(base_meta["lists"]["exports"])
    missing = [n for n, needed in meta["lists"]["imports"] if needed and n not in exports]
    require(not missing, f"Unsatisfied imports on released base: {missing}")
    require(meta["name"] == recipe["name"] and meta["version"] == recipe["version"], "Wrong product")
    require(meta["os_id"] == base_meta["os_id"] and meta["card_place"], "Wrong target")
    profile = json.loads((ROOT / "profile.json").read_text(encoding="utf-8"))
    sites = [item["address"] for item in profile["tables"][0]["entries"]]
    partners = [(p["name"], p["interface"], p["needed"]) for p in recipe["works_with"]]
    names = [name for name, _, _ in partners]
    marks = [(sites.index(m["site"]), names.index(m["away"])) for m in recipe["marks"]]
    require(meta["entries"] == len(sites) and sorted(meta["lists"]["marks"]) == sorted(marks)
            and meta["lists"]["works"] == partners, "Unexpected patch table or conditional sites")
    require(all(a["kind"] not in ("sequencer", "engine", "effect") for a in recipe["card"]["asks"]),
            "Unexpected registration")
    require(not any("note_on" in n or "note_off" in n for n, _ in meta["lists"]["imports"]),
            "Internal sound generator is forbidden")
    print("Validated against released base", base_meta["version"], "RAM body + BSS",
          meta["body_bytes"] + meta["bss_bytes"])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--open-field", type=Path, default=ROOT.parent / "open-field")
    parser.add_argument("--out", type=Path, default=ROOT / "build")
    parser.add_argument("--twice", action="store_true")
    args = parser.parse_args()
    sdk = args.open_field.resolve()
    check_git(sdk, FIELD)
    check_git(sdk / "open-xy", XY)
    recipe = json.loads((ROOT / "recipe.json").read_text(encoding="utf-8"))
    args.out.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="msf-", dir=args.out) as tmp:
        data = build(sdk, Path(tmp).resolve() / "a", recipe)
        verify(sdk, data, recipe)
        if args.twice:
            second = build(sdk, Path(tmp).resolve() / "b", recipe)
            require(data == second, "Two independent builds differ")
            print("Two clean builds are byte-identical")
    digest = hashlib.sha256(data).hexdigest()
    (args.out / NAME).write_bytes(data)
    (args.out / "SHA256SUMS").write_bytes(f"{digest}  {NAME}\n".encode("ascii"))
    print(digest, NAME, len(data), "bytes")


if __name__ == "__main__":
    main()
