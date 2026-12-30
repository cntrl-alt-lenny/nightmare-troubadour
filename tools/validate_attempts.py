#!/usr/bin/env python3
"""Check docs/ledger/attempts.tsv, the append-only record of the tries that did not match.

Tools and people read the ledger to choose what to try next, so a bad row can hide a
function or repeat a failed try. Checked here, for each row, against config/eur:

  * the eleven columns, a known result, a percentage from 0 to 100 or "unknown";
  * "parked" means less than 100, "not-attempted" has no percentage;
  * "shipped" means 100, and the function lies in a complete range of a source file that
    is there, by delinks.txt. A match needs no row: such a row only corrects an earlier one;
  * the address is a function of that module, and the size is the one in symbols.txt.
    A parked row may keep the old size of a function whose boundary was corrected
    later, when docs/ledger/merged-functions.tsv lists the piece.

    python tools/validate_attempts.py [--ledger PATH] [--base REF] [--json]

`--base REF` also checks that the ledger only grew: every row of the merge base with REF
is still there, first and in the same order. Exit codes: 0 fine, 1 errors, 2 no ledger or
a git error. Rows are added with tools/record_attempt.py.
"""
from __future__ import annotations

import argparse
import csv
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from parsers import parse_delinks_file, parse_symbols_file  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
LEDGER = Path("docs/ledger/attempts.tsv")
MERGED = Path("docs/ledger/merged-functions.tsv")
MERGED_FIELDS = ("module", "addr", "text_size", "merged_into")
FIELDS = (
    "addr", "module", "text_size", "tier", "shape", "result",
    "match_pct", "park_class", "park_family", "brief", "attempts",
)
RESULTS = ("shipped", "parked", "not-attempted")
UNKNOWN = "unknown"
Key = tuple[str, str]  # module, address
Piece = tuple[str, str, int]


def matched_functions(root: Path) -> set[Key]:
    """(module, address) of every function of config/eur that a complete source file covers."""
    covered = set()
    arm9 = root / "config/eur/arm9"
    for path in sorted(arm9.rglob("delinks.txt")):
        module = "main" if path.parent == arm9 else path.parent.name
        ranges = [
            (start, end)
            for unit in parse_delinks_file(path)[1]
            if unit["status"] == "complete" and unit["source"].startswith(("src/", "libs/"))
            and (root / unit["source"]).is_file()
            for _section, start, end in unit["sections"]
        ]
        if ranges:
            covered |= {
                (module, f"0x{symbol.addr:08x}") for symbol in parse_symbols_file(path.with_name("symbols.txt"), module)
                if symbol.is_function
                and any(start <= symbol.addr and symbol.addr + symbol.size <= end for start, end in ranges)
            }
    return covered


def function_sizes(root: Path) -> dict[Key, int]:
    """(module, address) to size, for every function that config/eur names."""
    arm9 = root / "config/eur/arm9"
    files = {"main": arm9 / "symbols.txt"}
    for folder in sorted([*arm9.glob("overlays/*"), arm9 / "itcm", arm9 / "dtcm"]):
        files[folder.name] = folder / "symbols.txt"
    return {
        (module, f"0x{symbol.addr:08x}"): symbol.size
        for module, path in files.items()
        for symbol in parse_symbols_file(path, module)
        if symbol.is_function
    }


def merged_pieces(root: Path, sizes: dict[Key, int]) -> set[Piece]:
    """(module, address, size) of each piece that a corrected boundary retired.

    The pieces of a function must tile it exactly: two or more, end to end from its
    first byte to its last.
    """
    path = root / MERGED
    if not path.is_file():
        return set()
    with path.open(newline="", encoding="utf-8") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        if tuple(reader.fieldnames or ()) != MERGED_FIELDS:
            raise ValueError(f"{MERGED.as_posix()}: expected header {MERGED_FIELDS!r}")
        entries = list(reader)
    pieces: set[Piece] = set()
    by_function: dict[Key, list[tuple[int, int]]] = {}
    for entry in entries:
        start, size = int(entry["addr"], 16), int(entry["text_size"])
        by_function.setdefault((entry["module"], entry["merged_into"]), []).append((start, size))
        pieces.add((entry["module"], entry["addr"], size))
    for (module, merged_into), parts in by_function.items():
        whole = sizes.get((module, merged_into))
        if whole is None:
            raise ValueError(f"{MERGED.as_posix()}: {module} {merged_into} is not a known function")
        position = int(merged_into, 16)
        end = position + whole
        tiled = len(parts) > 1
        for start, size in sorted(parts):
            tiled = tiled and start == position and size > 0
            position += size
        if not tiled or position != end:
            raise ValueError(f"{MERGED.as_posix()}: the pieces of {module} {merged_into} do not tile it")
    return pieces


def row_errors(row: dict[str, str], sizes: dict[Key, int], merged: set[Piece] | frozenset = frozenset(),
               matched: set[Key] | frozenset = frozenset()) -> list[str]:
    """What is wrong with one row; an empty list when nothing is."""
    if None in row or None in row.values():
        return [f"expected {len(FIELDS)} columns"]
    errors = []
    result, percent, size = row["result"], row["match_pct"], row["text_size"]
    if result not in RESULTS:
        errors.append(f"result {result!r} is not one of {', '.join(RESULTS)}")
    if percent != UNKNOWN:
        value = float(percent) if re.fullmatch(r"\d+(\.\d+)?", percent) else -1.0
        if not 0 <= value <= 100:
            errors.append(f"match_pct {percent!r} is no number from 0 to 100 and not {UNKNOWN!r}")
        elif result == "not-attempted":
            errors.append("not-attempted, but with a percentage")
        elif result == "shipped" and value != 100:
            errors.append(f"shipped at {percent}%")
        elif result == "parked" and value == 100:
            errors.append("parked at 100%")
    elif result == "shipped":
        errors.append("shipped without a percentage")
    if row["attempts"] and not row["attempts"].isdecimal():
        errors.append(f"attempts {row['attempts']!r} is no whole number")
    key = (row["module"], row["addr"])
    if result == "parked" and size.isdecimal() and (*key, int(size)) in merged:
        return errors
    if result == "shipped" and key not in matched:
        errors.append("shipped, but no complete source file covers it in delinks.txt")
    if key not in sizes:
        errors.append(f"config/eur has no function at {row['module']} {row['addr']}")
    elif size != str(sizes[key]):
        errors.append(f"text_size {size}, but symbols.txt says {sizes[key]}")
    return errors


def read_rows(path: Path) -> list[dict[str, str]]:
    with path.open(newline="", encoding="utf-8") as stream:
        reader = csv.DictReader(stream, delimiter="\t", quoting=csv.QUOTE_NONE)
        if tuple(reader.fieldnames or ()) != FIELDS:
            raise ValueError(f"expected header {FIELDS!r}, got {reader.fieldnames!r}")
        return list(reader)


def audit(path: Path, root: Path = ROOT) -> tuple[int, list[str]]:
    """The number of rows and the errors, each with its line number."""
    try:
        rows = read_rows(path)
        sizes = function_sizes(root)
        merged = merged_pieces(root, sizes)
        matched = matched_functions(root) if any(row["result"] == "shipped" for row in rows) else set()
    except ValueError as exc:
        return 0, [str(exc)]
    return len(rows), [
        f"line {number}: {error}"
        for number, row in enumerate(rows, 2)
        for error in row_errors(row, sizes, merged, matched)
    ]


def lost_rows(path: Path, base: str, root: Path = ROOT) -> list[str]:
    """Errors when the ledger is no longer the ledger at the merge base plus new rows at the end."""
    def git(*args: str) -> str:
        return subprocess.run(["git", *args], cwd=root, capture_output=True, check=True).stdout.decode("utf-8")

    commit = git("merge-base", base, "HEAD").strip()
    if not git("ls-tree", commit, "--", LEDGER.as_posix()).strip():
        return []
    old = git("show", f"{commit}:{LEDGER.as_posix()}").splitlines()
    new = path.read_text(encoding="utf-8").splitlines()
    for number, line in enumerate(old, 1):
        if number > len(new) or new[number - 1] != line:
            return [f"line {number} of {commit[:12]} was changed or removed; the ledger only grows"]
    return []


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Check the attempts ledger.")
    parser.add_argument("--ledger", type=Path, default=ROOT / LEDGER)
    parser.add_argument("--base", help="also check that no row of the merge base with this commit was lost")
    parser.add_argument("--json", action="store_true", dest="as_json")
    args = parser.parse_args(argv)
    try:
        count, errors = audit(args.ledger)
        if args.base:
            errors += lost_rows(args.ledger, args.base)
    except (OSError, subprocess.CalledProcessError) as exc:
        print(f"validate_attempts: {exc}", file=sys.stderr)
        return 2
    if args.as_json:
        print(json.dumps({"rows": count, "errors": errors}, indent=2))
    else:
        for error in errors:
            print(f"  {error}")
        print(f"validate_attempts: {f'FAIL ({len(errors)})' if errors else 'OK'}, {count} rows")
    return 1 if errors else 0


if __name__ == "__main__":
    raise SystemExit(main())
