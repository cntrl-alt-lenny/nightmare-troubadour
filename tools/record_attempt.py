#!/usr/bin/env python3
"""Add one row to docs/ledger/attempts.tsv: a try that did not match.

    python tools/record_attempt.py ov003:0x02260000 --result parked --pct 96.4 \\
        --why reg-alloc --shape loop --tries 12 --brief round-1

A match needs no row: its source file and its range in delinks.txt say it. `--result shipped`
is only for correcting an earlier row, and is refused unless both are there.

The function is a name from config/eur, or module:address. Address, module and size come from
symbols.txt; the compiler is the default of tools/compilers.py for ARM or Thumb unless --cc
says otherwise. The row is checked with validate_attempts.py first; a wrong one is refused
(exit 1) and the ledger stays as it was.
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from compilers import COMPILERS  # noqa: E402
from parsers import Symbol, parse_symbols_file  # noqa: E402
from validate_attempts import (  # noqa: E402
    FIELDS,
    LEDGER,
    RESULTS,
    ROOT,
    UNKNOWN,
    matched_functions,
    row_errors,
)


def find_function(root: Path, name: str) -> Symbol:
    """The function with this name, or at module:address, in config/eur."""
    arm9 = root / "config/eur/arm9"
    module, _, address = name.partition(":")
    found = []
    for path in sorted(arm9.rglob("symbols.txt")):
        folder = "main" if path.parent == arm9 else path.parent.name
        for symbol in parse_symbols_file(path, folder):
            here = folder == module and symbol.addr == int(address, 16) if address else symbol.name == name
            if symbol.is_function and here:
                found.append(symbol)
    if len(found) != 1:
        raise ValueError(f"{name}: {len(found)} functions in config/eur")
    return found[0]


def record(root: Path, name: str, *, result: str, percent: str | None = None, compiler: str | None = None,
           shape: str = "", why: str = "", family: str = "", brief: str = "", tries: str = "") -> dict[str, str]:
    """Check the row and add it. ValueError when something is wrong with it."""
    symbol = find_function(root, name)
    row = dict(zip(FIELDS, (
        f"0x{symbol.addr:08x}", symbol.module, str(symbol.size),
        compiler or COMPILERS[".thumb.c" if symbol.mode == "thumb" else ".c"], shape, result,
        percent or ("100" if result == "shipped" else UNKNOWN), why, family, brief, tries,
    ), strict=True))
    if any(set(value) & set('\t\r\n') for value in row.values()):
        raise ValueError("a tab or a line break in a field")
    matched = matched_functions(root) if result == "shipped" else set()
    if errors := row_errors(row, {(symbol.module, row["addr"]): symbol.size}, matched=matched):
        raise ValueError("; ".join(errors))
    path = root / LEDGER
    if path.read_text(encoding="utf-8").splitlines()[:1] != ["\t".join(FIELDS)]:
        raise ValueError(f"{LEDGER.as_posix()} does not start with the known header")
    with path.open("a", encoding="utf-8", newline="\n") as stream:
        stream.write("\t".join(row.values()) + "\n")
    return row


def main(argv: list[str] | None = None, root: Path = ROOT) -> int:
    parser = argparse.ArgumentParser(description="Add one row to the attempts ledger.")
    parser.add_argument("function", help="a name from config/eur, or module:address")
    parser.add_argument("--result", required=True, choices=RESULTS)
    parser.add_argument("--pct", help="best match in per cent (shipped: 100)")
    parser.add_argument("--cc", help="the compiler that came closest, such as 1.2/sp4")
    parser.add_argument("--shape", default="", help="what kind of code it is")
    parser.add_argument("--why", default="", help="what kept it from matching")
    parser.add_argument("--family", default="", help="a wider group for --why")
    parser.add_argument("--brief", default="", help="the round or batch")
    parser.add_argument("--tries", default="", help="how many drafts were compiled")
    args = parser.parse_args(argv)
    try:
        row = record(root, args.function, result=args.result, percent=args.pct, compiler=args.cc, shape=args.shape,
                     why=args.why, family=args.family, brief=args.brief, tries=args.tries)
    except (OSError, ValueError) as exc:
        print(f"record_attempt: {exc}", file=sys.stderr)
        return 1
    print("record_attempt: added " + " ".join(value for value in row.values() if value))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
