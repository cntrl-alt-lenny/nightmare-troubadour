"""Canonical repository parsers shared by tooling scripts.

Parser ownership is deliberately explicit so a new consumer does not grow a
slightly different copy of an existing grammar:

* ``progress.py`` owns ``parse_delinks_file`` and the C-source helpers
  ``_strip_c_comments_and_literals`` and ``_is_primitive_type_clause``.
* ``analyze_symbols.py`` owns the ``symbols.txt`` grammar and
  ``parse_symbols_file``.
* ``routing_suffixes.py`` owns the per-TU routing suffix vocabulary and
  ``split_routing_suffix``.
* This module is the public facade for the reusable parsers above.  New
  consumers should import from the owner or this facade; they must not copy a
  parser, regex, or comment/literal scrubber locally.

The relocation readers in ``analyze_symbols.py`` and ``find_region_siblings.py``
stay apart: their output types and error handling are caller-specific.

``no_source_yet`` says whether a region is still built from original pieces alone.
Checks that refuse to pass on empty input ask it first.

``baseline_renames.py`` is separate on purpose: it is a guard, so it refuses
every line of ``symbols.txt`` and ``delinks.txt`` that is not in the exact known
form, where the parsers here skip it.

The facade does not change the direct-script build.ninja entry points.
"""

from __future__ import annotations

from pathlib import Path

try:  # package import: ``from tools.parsers import ...``
    from .analyze_symbols import Symbol, parse_symbols_file
    from .progress import CODE_SECTIONS, DATA_SECTIONS, parse_delinks_file
except ImportError:  # direct script import: ``python tools/foo.py``
    from analyze_symbols import Symbol, parse_symbols_file
    from progress import CODE_SECTIONS, DATA_SECTIONS, parse_delinks_file

__all__ = [
    "CODE_SECTIONS",
    "DATA_SECTIONS",
    "Symbol",
    "no_source_yet",
    "parse_delinks_file",
    "parse_symbols_file",
]

SOURCE_SUFFIXES = (".c", ".cpp", ".s")


def no_source_yet(root: Path, region: str) -> bool:
    """True when the region is built from original pieces alone: its delinks.txt files name
    no source file, and there is none on disk either (libs/ counts for EUR).

    False when there is no delinks.txt at all, or when only one of the two is there: then
    something is wrong or half done, and the check that asks must look.
    """
    delinks = list((root / "config" / region).rglob("delinks.txt"))
    if not delinks:
        return False
    for path in delinks:
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
        if any(line.startswith(("src/", "libs/")) for line in lines):
            return False
    ports = [root / "src" / name for name in ("usa", "jpn")]
    if region == "eur":
        folders, skip = [root / "src", root / "libs"], ports
    else:
        folders, skip = [root / "src" / region], []
    return not any(
        path.suffix in SOURCE_SUFFIXES and not any(port in path.parents for port in skip)
        for folder in folders if folder.is_dir()
        for path in folder.rglob("*")
    )
