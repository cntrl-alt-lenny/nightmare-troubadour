"""The compiler table is used by everything that compiles, so its rules are checked here."""
from __future__ import annotations

import json
import sys
import unittest
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import compilers  # noqa: E402


class TestTable(unittest.TestCase):
    TABLE = {".c": "default", ".cpp": "plus", ".legacy.c": "old", ".legacy_sp3.c": "older"}

    def test_the_longest_suffix_wins(self) -> None:
        with mock.patch.object(compilers, "COMPILERS", self.TABLE):
            for name, version in {
                "src/main/func_X.c": "default",
                "src/main/func_X.legacy.c": "old",
                "src/main/func_X.legacy_sp3.c": "older",
                "src/main/func_X.cpp": "plus",
                "src/main/func_X.legacy.cpp": "plus",
                "src/main/func_X.legacy.extra.c": "default",
                "src/main/legacy_helpers.c": "default",
                "src/main/func_X_legacy.c": "default",
            }.items():
                with self.subTest(name):
                    self.assertEqual(compilers.compiler_of(Path(name)), version)

    def test_other_files_have_no_compiler(self) -> None:
        for name in ("src/main/func_X.s", "include/a.h", "src/main/func_X.legacy.c.bak"):
            with self.subTest(name):
                self.assertIsNone(compilers.suffix_of(name))
                with self.assertRaises(ValueError):
                    compilers.compiler_of(name)

    def test_every_suffix_is_well_formed(self) -> None:
        for suffix in compilers.COMPILERS:
            self.assertRegex(suffix, r"^(\.[a-z0-9_]+)?\.(c|cpp)$")
        self.assertIn(".c", compilers.COMPILERS)

    def test_a_call_without_a_prototype_is_an_error(self) -> None:
        self.assertIn("-requireprotos", compilers.CC_FLAGS)

    def test_every_compiler_has_its_checksum(self) -> None:
        known = json.loads((ROOT / "tools/tool_hashes.json").read_text(encoding="utf-8"))["mwccarm"]
        for version in {*compilers.COMPILERS.values(), compilers.LINKER}:
            for file in ("mwccarm.exe", "lmgr8c.dll"):
                self.assertIn(f"mwccarm/{version}/{file}", known)
        for file in ("mwldarm.exe", "mwasmarm.exe"):
            self.assertIn(f"mwccarm/{compilers.LINKER}/{file}", known)


if __name__ == "__main__":
    unittest.main()
