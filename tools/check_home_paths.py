"""Reject absolute paths into home folders in tracked files."""
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


# Match literal and escaped separators, including Windows drives mounted under WSL.
HOME = re.compile(rb"(?:[a-z]:|/mnt/[a-z]|(?<![\w./]))[/\\]+(?:users|home|root)[/\\]+[^/\\\s]+", re.I)


def main() -> int:
    names = subprocess.check_output(["git", "ls-files", "-z"], cwd=ROOT)
    bad = False
    for raw in names.split(b"\0"):
        if not raw:
            continue
        name = os.fsdecode(raw)
        data = (ROOT / name).read_bytes()
        # Also catch paths in wide strings.
        if b"\0" in data:
            data = data.replace(b"\0", b"")
        if match := HOME.search(data):
            line = data.count(b"\n", 0, match.start()) + 1
            print(f"{name}:{line}: absolute path into a home folder")
            bad = True
    return int(bad)


if __name__ == "__main__":
    sys.exit(main())
