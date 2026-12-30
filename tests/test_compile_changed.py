from __future__ import annotations

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import compile_changed as cc  # noqa: E402

FILES = ["libs/nitro/src/mi.c", "src/main/a.c", "src/main/b.thumb.c", "src/usa/main/a.c"]


class TestCompileChanged(unittest.TestCase):
    def test_only_the_changed_files_that_still_exist(self) -> None:
        self.assertEqual(cc.choose(["src/main/a.c", "src/main/deleted.c", "docs/state.md", ""], FILES), ["src/main/a.c"])
        self.assertEqual(cc.choose(["docs/state.md"], FILES), [])

    def test_a_shared_file_means_all(self) -> None:
        for shared in ("include/game/types.h", "tools/compilers.py", "tools/tool_hashes.json"):
            with self.subTest(shared):
                self.assertEqual(cc.choose([shared], FILES), FILES)

    def test_regions(self) -> None:
        self.assertEqual([cc.regions_of(path) for path in FILES],
                         [("eur", "usa", "jpn"), ("eur",), ("eur",), ("usa",)])


if __name__ == "__main__":
    unittest.main()
