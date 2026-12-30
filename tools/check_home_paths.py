"""Reject absolute paths into home folders in tracked files."""
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


# Windows drives, shell mounts, WSL shares and local paths (including -I flags).
HOME = re.compile(
    rb"(?:[a-z]:|/(?:mnt/|cygdrive/)?[a-z]|[/\\]{2,}wsl(?:\$|\.localhost)[/\\]+[^/\\\s]+"
    rb"|(?<![\w./])(?:-I)?)"
    rb"[/\\]+(?:users|home|root)[/\\]+(?!<[^/\\\s>]+>)[^/\\\s]+",
    re.I,
)


def main() -> int:
    names = subprocess.check_output(["git", "ls-files", "-z"], cwd=ROOT)
    bad = False
    for raw in names.split(b"\0"):
        if not raw:
            continue
        name = os.fsdecode(raw)
        try:
            data = (ROOT / name).read_bytes()
        except FileNotFoundError:
            continue  # deleted locally but still in the index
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
