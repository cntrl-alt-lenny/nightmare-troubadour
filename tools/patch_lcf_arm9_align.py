#!/usr/bin/env python3

"""
patch_lcf_arm9_align.py: ALIGNALL(4) becomes ALIGNALL(2) for the main program in arm9.lcf.

`dsd lcf` writes ALIGNALL(4) for every module. The main program holds Thumb functions
that start on a 2-byte boundary; with 4 the linker would move them, whatever
tools/patch_section_align.py did to the object files. The overlays hold no Thumb code
and stay at 4. Part of the `lcf` rule of tools/configure.py; a second run changes nothing.

    python tools/patch_lcf_arm9_align.py build/eur/arm9.lcf
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path


# dsd-generated LCF structure (empirical; re-verify if dsd >=0.12
# changes template):
#
#   SECTIONS {
#       .arm9 {
#           ALIGNALL(4);
#           ... section definitions ...
#       }
#       .itcm {
#           ALIGNALL(4);
#           ...
#       }
#       .overlay_000 {
#           ALIGNALL(4);
#           ...
#       }
#       ...
#   }
#
# We find the `.arm9 {` block via a tight regex and rewrite the
# ALIGNALL value inside it. Don't be clever about nested blocks —
# dsd doesn't emit any.

_ARM9_BLOCK_START_RE = re.compile(
    # dsd emits either `.arm9 {` or `.arm9 : {` depending on version.
    # Both are valid LCF; accept either. PR #115 second-round found
    # the colon form was missed by the bare-brace-only regex,
    # silently no-op'ing this patcher and leaving ALIGNALL(4) intact.
    r"(^\s*\.arm9\s*:?\s*\{\s*$)",
    re.MULTILINE,
)
_ALIGNALL_RE = re.compile(r"\bALIGNALL\s*\(\s*\d+\s*\)\s*;")


def _block_start_re_for(segment: str) -> re.Pattern[str]:
    """Build the same `<segment> {` / `<segment> : {` block-start
    regex used for `.arm9`, but parameterised on the segment name.
    Caller passes the raw LCF identifier including its leading dot
    (e.g. ``.ov004``, ``.arm9``)."""
    # Escape any regex meta in the segment name (only `.` matters
    # for LCF identifiers in practice).
    pattern = (
        r"(^\s*" + re.escape(segment) + r"\s*:?\s*\{\s*$)"
    )
    return re.compile(pattern, re.MULTILINE)


def patch_lcf_text(
    text: str, *,
    target_alignall: int = 2,
    segments: tuple[str, ...] = (".arm9",),
) -> tuple[str, list[str]]:
    """Return (patched_text, segments_changed).

    For each segment name in `segments`, find the `<segment> {` block
    in `text`, locate the first ALIGNALL inside it, and rewrite the
    value to `target_alignall`. Returns `(text, [])` unchanged for
    any segment whose block or ALIGNALL isn't found, or whose value
    is already at the target.

    `segments` defaults to the main program alone.
    """
    changed: list[str] = []
    for segment in segments:
        block_re = _block_start_re_for(segment)
        m = block_re.search(text)
        if m is None:
            continue

        # Scan forward from the `{` character to find the matching `}`,
        # tracking brace depth. That's where the segment block ends.
        open_brace = text.index("{", m.end() - 1)
        depth = 1
        i = open_brace + 1
        while i < len(text) and depth > 0:
            c = text[i]
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        if depth != 0:
            # Unbalanced — don't guess; skip this segment.
            continue
        block_end = i

        block = text[open_brace:block_end + 1]
        new_block, n = _ALIGNALL_RE.subn(
            f"ALIGNALL({target_alignall});", block, count=1,
        )
        if n == 0 or new_block == block:
            continue
        text = text[:open_brace] + new_block + text[block_end + 1:]
        changed.append(segment)
    return text, changed


def patch_file(
    path: Path, *,
    target_alignall: int = 2,
    segments: tuple[str, ...] = (".arm9",),
) -> int:
    try:
        original = path.read_text(encoding="utf-8")
    except OSError as e:
        print(f"error: could not read {path}: {e}", file=sys.stderr)
        return 1

    new_text, changed_segments = patch_lcf_text(
        original,
        target_alignall=target_alignall,
        segments=segments,
    )
    if not changed_segments:
        # Not an error — either the requested segment(s) aren't present
        # in this LCF (e.g. a dev-only delink), the ALIGNALL is already
        # at target, or the file doesn't match the expected dsd
        # template. Silent success; the wider build will fail loudly
        # if the LCF is actually malformed.
        return 0

    try:
        path.write_text(new_text, encoding="utf-8")
    except OSError as e:
        print(f"error: could not write {path}: {e}", file=sys.stderr)
        return 1
    print(
        f"patched {path}: "
        f"ALIGNALL set to {target_alignall} in "
        f"{', '.join(changed_segments)}",
        file=sys.stderr,
    )
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Rewrite ALIGNALL(N) inside the .arm9 segment "
                    "of a dsd-generated arm9.lcf. Idempotent.",
    )
    ap.add_argument("path", type=Path, help="Path to arm9.lcf")
    ap.add_argument(
        "--target-alignall", type=int, default=2,
        help="ALIGNALL value to set inside the targeted segments "
             "(default: 2). Raising it would revert to the pre-patch "
             "state.",
    )
    args = ap.parse_args()
    return patch_file(
        args.path,
        target_alignall=args.target_alignall,
    )


if __name__ == "__main__":
    sys.exit(main())
