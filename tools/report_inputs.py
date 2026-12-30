#!/usr/bin/env python3
"""report_inputs.py: is build/<region>/report.json about the files that are here now?

`ninja report` ends with this tool. By then ninja has renewed every object and the report itself
where an input had a newer time, so the tool writes `report.json.inputs` beside it: one SHA-256 over all
files that the report depends on, and one of the report. progress.py and generate_heatmap.py use
the report only when both are still the same.

The inputs are all files under src/, libs/, include/ and config/ (tracked or not), and the tools
that choose the compilers and change the objects. 
Limits: a file edited while `ninja report` runs is not noticed. Nor is one that changed but kept its old
time, because ninja then does not compile again; `gate3.py --clean` builds everything anew.

    python tools/report_inputs.py build/eur/report.json     (exit 0 written, 2 no report)
"""
from __future__ import annotations

import hashlib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FOLDERS = ("src", "libs", "include", "config")
TOOLS = ("compilers.py", "configure.py", "objdiff_filter_panic_units.py", "objdiff_resolve_relocs.py",
         "patch_arm_mapping_symbols.py")


def fingerprint(root: Path, report: Path) -> str:
    """The text of report.json.inputs for the files as they are now."""
    files = [path for folder in FOLDERS for path in (root / folder).rglob("*") if path.is_file()]
    files += [path for name in TOOLS if (path := root / "tools" / name).is_file()]
    total = hashlib.sha256()
    for name, path in sorted((path.relative_to(root).as_posix(), path) for path in files):
        total.update(f"{name}\0{hashlib.sha256(path.read_bytes()).hexdigest()}\n".encode())
    return f"inputs {total.hexdigest()}\nreport {hashlib.sha256(report.read_bytes()).hexdigest()}\n"


def beside(report: Path) -> Path:
    return report.with_name(f"{report.name}.inputs")


def why_not(report: Path, root: Path = ROOT) -> str | None:
    """Why this report does not count, or None when it does."""
    if not beside(report).is_file():
        return "has no fingerprint of its inputs"
    if beside(report).read_text(encoding="utf-8") != fingerprint(root, report):
        return "was made from other files than those here now"
    return None


def main(argv: list[str]) -> int:
    if len(argv) != 1 or not Path(argv[0]).is_file():
        print("usage: report_inputs.py build/<region>/report.json (which must exist)", file=sys.stderr)
        return 2
    report = Path(argv[0])
    beside(report).write_text(fingerprint(ROOT, report), encoding="utf-8", newline="\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
