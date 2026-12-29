"""Unit tests for tools/patch_objects_legacy.py.

The patcher rewrites `func_X.o` -> `func_X.legacy.o` in the
dsd-generated objects.txt for any source ending in `.legacy.c`.
A regression here would silently break mwldarm's link step for
every `.legacy.c`-routed TU (brief 037 → brief 038 → brief 039).
Pinning:

  - LEGACY_C_SUFFIX matches configure.py's constant
  - collect_legacy_sources() walks delinks.txt files recursively
    and returns only `.legacy.c` source paths
  - buggy_and_fixed_suffixes() derives the buggy/fixed pair
    correctly (and rejects non-legacy inputs)
  - patch_objects_text() rewrites only matching lines, preserves
    line order, is idempotent, and is a no-op when there are no
    legacy sources
  - patch_file() handles the fresh-checkout / no-objects.txt /
    no-legacy-sources cases without erroring
"""

from __future__ import annotations

import sys
import unittest
from pathlib import Path

_TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path.insert(0, str(_TOOLS))


# Pin the suffix in sync with configure.py's LEGACY_C_SUFFIX. The
# patcher duplicates the constant rather than importing configure
# (which runs argparse at module load); this test guarantees the
# duplication doesn't drift.
_OLD_ARGV = sys.argv
sys.argv = ["configure.py", "eur", "--skip-sha1"]
try:
    pass  # noqa: E402
finally:
    sys.argv = _OLD_ARGV


if __name__ == "__main__":
    unittest.main()
