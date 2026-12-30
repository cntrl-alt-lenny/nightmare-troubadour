#!/usr/bin/env python3

"""
patch_objects_legacy.py: put the compiler suffix back into dsd's objects.txt.

`src/main/func_X.thumb.c` compiles to `func_X.thumb.o`, and `dsd lcf` says so in
arm9.lcf, but in objects.txt it writes `func_X.o`. The linker looks up the names
of arm9.lcf in objects.txt and would not find the file. For every source in
delinks.txt whose suffix is in tools/compilers.py this puts the suffix back.
Plain `.c`, `.cpp` and `.s` lines stay as they are, and a second run changes
nothing. Part of the `lcf` rule of tools/configure.py.

    python tools/patch_objects_legacy.py --config-dir config/eur --objects build/eur/objects.txt
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

# Use the existing delinks parser from progress.py — same source-of-
# truth as collect_matched_ranges() / parse_delinks_file callers.
sys.path.insert(0, str(Path(__file__).resolve().parent))
from parsers import parse_delinks_file  # noqa: E402
from routing_suffixes import ROUTING_SUFFIXES  # noqa: E402


# Longest first, so that a suffix that ends like a shorter one is found.
LEGACY_SUFFIXES: tuple[str, ...] = tuple(f"{infix}.c" for infix in ROUTING_SUFFIXES)


def _matching_legacy_suffix(name: str) -> str | None:
    """The LEGACY_SUFFIXES entry that `name` ends with, or None."""
    for suf in LEGACY_SUFFIXES:
        if name.endswith(suf):
            return suf
    return None


def collect_legacy_sources(config_dir: Path) -> list[Path]:
    """Walk every delinks.txt under `config_dir` and return the
    source-paths ending in any LEGACY_SUFFIXES entry.

    Each TU's `source` is the literal string from delinks.txt,
    e.g. `"src/main/func_0207cbbc.legacy.c"` or
    `"src/main/func_020467f4.legacy_sp3.c"`.
    """
    out: list[Path] = []
    if not config_dir.is_dir():
        return out
    for delinks in sorted(config_dir.rglob("delinks.txt")):
        _module_sections, tus = parse_delinks_file(delinks)
        for tu in tus:
            source = tu.get("source", "")
            if _matching_legacy_suffix(source) is not None:
                out.append(Path(source))
    return out


def shared_with_plain(config_dir: Path, routed: list[Path]) -> str | None:
    """What is wrong when a plain source has the object name of a routed one, or None."""
    names = {buggy_and_fixed_suffixes(source)[0]: source for source in routed}
    for delinks in sorted(config_dir.rglob("delinks.txt")):
        for tu in parse_delinks_file(delinks)[1]:
            source = Path(tu["source"])
            if source.suffix not in (".c", ".cpp", ".s") or _matching_legacy_suffix(source.name):
                continue
            if other := names.get(source.with_suffix(".o").as_posix()):
                return (f"dsd calls both {source.as_posix()} and {other.as_posix()} "
                        f"{source.with_suffix('.o').as_posix()}: give one of them another name")
    return None


def buggy_and_fixed_suffixes(source: Path) -> tuple[str, str]:
    """For a legacy-routed source, return (buggy_suffix,
    fixed_suffix) — the path-tails that appear in the dsd-emitted
    objects.txt and the form mwldarm expects (matching arm9.lcf).

    Concretely:

      `src/main/func_0207cbbc.legacy.c` →
        buggy_suffix  = "src/main/func_0207cbbc.o"
        fixed_suffix  = "src/main/func_0207cbbc.legacy.o"

      `src/main/func_020467f4.legacy_sp3.c` →
        buggy_suffix  = "src/main/func_020467f4.o"
        fixed_suffix  = "src/main/func_020467f4.legacy_sp3.o"

    Suffixes are POSIX-style (forward-slash) regardless of host OS,
    matching the dsd / ninja output format. Both forms preserve the
    `src/main/` directory part — that's how we disambiguate same-
    stem files in different modules during the rewrite below.
    """
    name = source.name
    suf = _matching_legacy_suffix(name)
    if suf is None:
        raise ValueError(f"not a legacy-routed source: {source}")
    stem_no_legacy = name[: -len(suf)]                  # "func_X"
    # Strip trailing ".c" from the suffix to get the qualifier
    # to splice into the .o filename: ".legacy" or ".legacy_sp3".
    legacy_qualifier = suf[: -len(".c")]
    stem_with_legacy = stem_no_legacy + legacy_qualifier
    parent = source.parent.as_posix()
    return (
        f"{parent}/{stem_no_legacy}.o",                 # buggy
        f"{parent}/{stem_with_legacy}.o",               # fixed
    )


def patch_objects_text(text: str, sources: list[Path]) -> tuple[str, int]:
    """Apply the suffix rewrite to the contents of objects.txt.

    Each line of objects.txt is a single .o path. We scan for any
    line ending in a buggy-suffix and replace its trailing basename
    with the corresponding fixed-suffix's basename. Returns
    (new_text, count_changed).

    A line that already ends in the fixed-suffix is left alone —
    that's the idempotent path; rerunning is safe.

    Path-separator handling (brief 059): `buggy_and_fixed_suffixes`
    returns POSIX-form suffixes (forward-slash) regardless of host
    because `dsd` on Linux/macOS emits POSIX paths. On Windows
    `dsd` emits backslash paths, so a literal `line.endswith(buggy)`
    misses every legacy entry — the symptom that brought down
    `ninja rom` at the final mwldarm step. The fix:

      1. Match on a POSIX-normalized copy of the line so the
         directory portion (`src/main/`) still disambiguates
         same-stem files in different modules — preserved from
         before this fix.
      2. Rewrite only the trailing basename, not the whole
         suffix. The buggy / fixed pair differs ONLY in the
         basename (`func_X.o` → `func_X.legacy.o`); the
         directory part is identical. So the directory and its
         native separator style stay verbatim in the output
         line. A Windows line stays all-backslash; a POSIX line
         stays all-forward-slash.

    This is Approach A from brief 059 — minimal change,
    separator-preserving. See tests for the platform matrix.
    """
    if not sources:
        return text, 0

    rewrite_map: dict[str, str] = {}
    origin: dict[str, Path] = {}
    for src in sources:
        buggy, fixed = buggy_and_fixed_suffixes(src)
        if rewrite_map.setdefault(buggy, fixed) != fixed:
            raise ValueError(f"dsd calls both {origin[buggy].as_posix()} and {src.as_posix()} {buggy}: "
                             "give one of them another name")
        origin[buggy] = src

    out_lines: list[str] = []
    changed = 0
    for raw in text.splitlines(keepends=True):
        line = raw.rstrip("\n").rstrip("\r")
        line_norm = line.replace("\\", "/")
        for buggy, fixed in rewrite_map.items():
            if line_norm.endswith(buggy) and not line_norm.endswith(fixed):
                # Swap only the basename ("func_X.o" →
                # "func_X.legacy.o"). The directory portion stays
                # exactly as dsd emitted it — backslashes on
                # Windows, forward slashes on POSIX, mixed if
                # something upstream produced a mixed line.
                buggy_basename = buggy.rsplit("/", 1)[-1]
                fixed_basename = fixed.rsplit("/", 1)[-1]
                head = line[: -len(buggy_basename)]
                line = head + fixed_basename
                changed += 1
                break
        out_lines.append(line + "\n")
    return "".join(out_lines), changed


def patch_file(config_dir: Path, objects_path: Path) -> int:
    if not objects_path.is_file():
        # Not an error — some build configurations may not produce
        # an objects.txt yet (e.g. partial-tree builds). Silent
        # success; mwldarm will fail loudly downstream if it's
        # actually missing.
        return 0

    sources = collect_legacy_sources(config_dir)
    if not sources:
        return 0  # no .legacy.c files, no-op

    try:
        original = objects_path.read_text(encoding="utf-8")
    except OSError as e:
        print(f"error: could not read {objects_path}: {e}", file=sys.stderr)
        return 1

    try:
        if clash := shared_with_plain(config_dir, sources):
            raise ValueError(clash)
        new_text, changed = patch_objects_text(original, sources)
    except ValueError as e:
        print(f"error: {e}", file=sys.stderr)
        return 1
    if changed == 0:
        return 0

    try:
        objects_path.write_text(new_text, encoding="utf-8")
    except OSError as e:
        print(f"error: could not write {objects_path}: {e}", file=sys.stderr)
        return 1

    print(
        f"patched {objects_path}: {changed} legacy `.o` "
        f"entr{'y' if changed == 1 else 'ies'} rewritten",
        file=sys.stderr,
    )
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Rewrite objects.txt entries for `.legacy.c` "
                    "sources so mwldarm finds the `.legacy.o` files "
                    "produced by the mwcc_legacy ninja rule. "
                    "Idempotent.",
    )
    ap.add_argument(
        "--config-dir", type=Path, required=True,
        help="Path to config/<version>/. Walked recursively for "
             "delinks.txt files.",
    )
    ap.add_argument(
        "--objects", type=Path, required=True,
        help="Path to build/<version>/objects.txt to patch in place.",
    )
    args = ap.parse_args()
    return patch_file(args.config_dir, args.objects)


if __name__ == "__main__":
    sys.exit(main())
