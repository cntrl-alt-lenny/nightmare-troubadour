#!/usr/bin/env python3
"""Compile the C and C++ files that differ from another commit, for the regions they belong to.

    python tools/compile_changed.py --base origin/main

GitHub runs this without a ROM, so it proves only that the files compile. A change to a
header, to the compiler table or to the build itself can break any file: then all are
compiled. Exit codes: 0 all compiled (or there was nothing to do), 1 one did not.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from compilers import suffix_of  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
REGIONS = ("eur", "usa", "jpn")
FOR_ALL = ("tools/compilers.py", "tools/configure.py", "tools/download_tool.py",
           "tools/tool_hashes.json", "tools/transform_dep.py")
BATCH = 200  # Windows refuses very long command lines


def regions_of(path: str) -> tuple[str, ...]:
    """The regions whose build has this source: src/usa/ and src/jpn/ their own, the rest of src/
    EUR, and libs/ all three."""
    if path.startswith("libs/"):
        return REGIONS
    parts = path.split("/")
    return (parts[1],) if parts[1] in ("usa", "jpn") else ("eur",)


def choose(changed: list[str], existing: list[str]) -> list[str]:
    """The files to compile out of `existing`, all of them when a shared file changed."""
    if any(path.endswith((".h", ".hpp", ".inc")) or path in FOR_ALL for path in changed):
        return existing
    return [path for path in existing if path in set(changed)]


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Compile the C files that differ from another commit.")
    parser.add_argument("--base", required=True, help="compare with the merge base with this commit")
    args = parser.parse_args(argv)

    listed = subprocess.run(["git", "diff", "--name-only", "-z", f"{args.base}...HEAD"], cwd=ROOT,
                            capture_output=True, text=True, encoding="utf-8", check=True).stdout
    existing = sorted(
        path.relative_to(ROOT).as_posix()
        for folder in (ROOT / "src", ROOT / "libs") if folder.is_dir()
        for path in folder.rglob("*") if suffix_of(path)
    )
    files = choose(listed.split("\0"), existing)
    if not files:
        print("compile_changed: no C or C++ file to compile")
        return 0
    failed = False
    for region in REGIONS:
        targets = [f"build/{region}/{Path(path).with_suffix('.o').as_posix()}"
                   for path in files if region in regions_of(path)]
        if not targets:
            continue
        subprocess.run([sys.executable, "tools/configure.py", region, "--skip-sha1", "--only-region-file"],
                       cwd=ROOT, check=True)
        for start in range(0, len(targets), BATCH):
            command = ["ninja", "-k", "0", "-f", f"build/{region}/build.ninja", *targets[start:start + BATCH]]
            failed |= subprocess.run(command, cwd=ROOT, check=False).returncode != 0
        print(f"compile_changed: {region}: {len(targets)} files", flush=True)
    print("compile_changed: " + ("FAIL" if failed else "OK"))
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
