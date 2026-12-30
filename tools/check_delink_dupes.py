#!/usr/bin/env python3
"""
check_delink_dupes.py — catch the duplicate-delink footgun before it burns a gate.

Failure mode (real incidents: PR #948, #198): a sweep PR carves a function at an
address some *other* file on `main` already delinks. After the merge the region's
`delinks.txt` lists that `.text start:ADDR` under two different source files, and
`dsd lcf` aborts with "overlaps with previous file" AT MERGE — while the PR's own
branch `ninja sha1` was green, so no agent self-catches it. The brain then spends
a full wine lane discovering it. This static scan finds it in milliseconds, with a
clear message naming the address + the two files, so the brain (running it on the
merged integration tree, e.g. as a gate3 preflight) fails fast instead.

Every range of every section of every `src/...:` or `libs/...:` block counts, and two of
them may not share a single byte. An address belongs to one section of a module only, so
ranges are compared over all sections. The module's own section headers at the top of the
file are no claims, and a legitimate move from one file to another leaves one block only.

Usage:
    python tools/check_delink_dupes.py                 # scan all config/**/delinks.txt
    python tools/check_delink_dupes.py path/to/delinks.txt ...   # specific files

Exit codes:
    0   no two ranges overlap
    1   overlapping, empty or backward ranges (the message names them and their files)
    2   usage / IO error, or no source-block claims were available to check
"""
from __future__ import annotations

import re
import sys
from pathlib import Path
from typing import NamedTuple

sys.path.insert(0, str(Path(__file__).resolve().parent))
from parsers import no_source_yet  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
_FILE_RE = re.compile(r"^((?:src|libs)/\S+):\s*$")
_RANGE_RE = re.compile(r"^\s+(\.\S+)\s+start:(0x[0-9a-fA-F]+)\s+end:(0x[0-9a-fA-F]+)")


class Claim(NamedTuple):
    start: int
    end: int
    section: str
    file: str

    def __str__(self) -> str:
        return f"{self.section} {self.start:#010x}-{self.end:#010x} {self.file}"


def claims_of(text: str) -> list[Claim]:
    """Every range that a source block claims."""
    claims = []
    file = None
    for line in text.splitlines():
        if line and not line[0].isspace():
            block = _FILE_RE.match(line)
            file = block.group(1) if block else None
        elif file and (found := _RANGE_RE.match(line)):
            claims.append(Claim(int(found[2], 16), int(found[3], 16), found[1], file))
    return claims


def find_overlaps(text: str) -> list[tuple[Claim, Claim]]:
    """Each pair of neighbouring claims that share a byte; a claim without a byte is paired with itself."""
    claims = sorted(claims_of(text))
    bad = [(claim, claim) for claim in claims if claim.end <= claim.start]
    widest = None
    for claim in claims:
        if widest and claim.start < widest.end:
            bad.append((widest, claim))
        if widest is None or claim.end > widest.end:
            widest = claim
    return bad


def main(argv: list[str]) -> int:
    args = argv[1:]
    if args:
        paths = [Path(a) for a in args]
    else:
        paths = sorted((ROOT / "config").rglob("delinks.txt"))
    if not paths:
        print("check_delink_dupes: no delinks.txt found", file=sys.stderr)
        return 2

    total = 0
    claims = 0
    for p in paths:
        try:
            text = p.read_text(encoding="utf-8")
            claims += len(claims_of(text))
            overlaps = find_overlaps(text)
        except OSError as e:
            print(f"check_delink_dupes: {p}: {e}", file=sys.stderr)
            return 2
        rel = p.relative_to(ROOT) if p.is_absolute() and ROOT in p.parents else p
        for first, second in overlaps:
            total += 1
            print(f"{'EMPTY RANGE' if first == second else 'OVERLAP'} in {rel}:")
            for claim in dict.fromkeys((first, second)):
                print(f"    {claim}")
    if not claims and not args and all(no_source_yet(ROOT, region) for region in ("eur", "usa", "jpn")):
        print(f"check_delink_dupes: OK ({len(paths)} delinks.txt, no source yet)")
        return 0
    if not claims:
        print(
            "check_delink_dupes: no source-block claims found — "
            "refusing a vacuous clean result.",
            file=sys.stderr,
        )
        return 2
    if total:
        print(f"\ncheck_delink_dupes: {total} overlapping or empty range(s)")
        return 1
    print(f"check_delink_dupes: OK ({len(paths)} delinks.txt, {claims} ranges, no overlap)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
