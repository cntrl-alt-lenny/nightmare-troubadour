from __future__ import annotations

import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import record_attempt  # noqa: E402
import validate_attempts as va  # noqa: E402

SIZES = {("main", "0x02000010"): 24}
SYMBOLS = (
    "func_02000010 kind:function(arm,size=0x18) addr:0x02000010\n"
    "Named_Second kind:function(thumb,size=0x28) addr:0x02000028\n"
    "data_02000100 kind:bss addr:0x02000100\n"
)
OVERLAY = "func_ov003_02260000 kind:function(arm,size=0x8) addr:0x02260000\n"


def row(**changes: str) -> dict[str, str]:
    values = ("0x02000010", "main", "24", "1.2/sp2p3", "loop", "parked", "75", "reg-alloc", "", "test", "3")
    return {**dict(zip(va.FIELDS, values, strict=True)), **changes}


class Tree(unittest.TestCase):
    """A small config/eur and an empty ledger."""

    def setUp(self) -> None:
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        arm9 = self.root / "config/eur/arm9"
        (arm9 / "overlays/ov003").mkdir(parents=True)
        (arm9 / "symbols.txt").write_text(SYMBOLS, encoding="utf-8")
        (arm9 / "overlays/ov003/symbols.txt").write_text(OVERLAY, encoding="utf-8")
        self.ledger = self.root / va.LEDGER
        self.ledger.parent.mkdir(parents=True)
        self.write()

    def write(self, *rows: dict[str, str]) -> None:
        lines = ["\t".join(va.FIELDS), *("\t".join(r.values()) for r in rows)]
        self.ledger.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")


class TestRows(unittest.TestCase):
    def errors(self, merged=frozenset(), **changes: str) -> str:
        return "; ".join(va.row_errors(row(**changes), SIZES, merged, {("main", "0x02000010")}))

    def test_good_rows(self) -> None:
        for changes in ({}, {"result": "shipped", "match_pct": "100", "park_class": ""}, {"attempts": ""},
                        {"match_pct": "unknown"}, {"match_pct": "99.98"},
                        {"result": "not-attempted", "match_pct": "unknown"}):
            with self.subTest(changes):
                self.assertEqual(self.errors(**changes), "")

    def test_bad_rows(self) -> None:
        for changes, message in (
            ({"result": "not-attempted", "match_pct": "0"}, "with a percentage"),
            ({"result": "shipped", "match_pct": "99"}, "shipped at 99%"),
            ({"result": "shipped", "match_pct": "unknown"}, "without a percentage"),
            ({"result": "parked", "match_pct": "100"}, "parked at 100%"),
            ({"result": "done"}, "result 'done'"),
            ({"match_pct": "101"}, "match_pct"),
            ({"match_pct": "nan"}, "match_pct"),
            ({"match_pct": ""}, "match_pct"),
            ({"attempts": "-1"}, "attempts"),
            ({"attempts": "many"}, "attempts"),
            ({"module": "ov999"}, "no function"),
            ({"addr": "0x02000014"}, "no function"),
            ({"text_size": "28"}, "symbols.txt says 24"),
            ({"text_size": "unknown"}, "symbols.txt says 24"),
        ):
            with self.subTest(changes):
                self.assertIn(message, self.errors(**changes))

    def test_a_parked_row_keeps_the_size_of_a_listed_piece(self) -> None:
        merged = {("main", "0x02000010", 20), ("main", "0x02000024", 4)}
        tail = {"addr": "0x02000024", "text_size": "4"}
        for piece in ({"text_size": "20"}, tail):
            self.assertTrue(self.errors(**piece))
            self.assertEqual(self.errors(merged, **piece), "")
        self.assertTrue(self.errors(merged, text_size="16"))
        self.assertTrue(self.errors(merged, text_size="20", result="shipped", match_pct="100"))


class TestShippedNeedsASource(Tree):
    """Nobody can claim a match that is not in the build."""

    def unit(self, source: str, start: int, end: int, status: str = "    complete\n", on_disk: bool = True) -> None:
        (self.root / "config/eur/arm9/delinks.txt").write_text(
            "    .text start:0x02000000 end:0x02000100 kind:code align:32\n\n"
            f"{source}:\n{status}    .text start:{start:#x} end:{end:#x}\n", encoding="utf-8")
        if on_disk:
            (self.root / source).parent.mkdir(parents=True, exist_ok=True)
            (self.root / source).write_text("int f;\n", encoding="utf-8")

    def errors(self) -> list[str]:
        self.write(row(result="shipped", match_pct="100", park_class=""))
        return va.audit(self.ledger, self.root)[1]

    def test_no_range_no_source_or_not_all_of_it(self) -> None:
        self.assertIn("no complete source file", self.errors()[0])
        for unit in (("libs/gone.c", 0x02000010, 0x02000028, "    complete\n", False),
                     ("src/main/a.c", 0x02000010, 0x02000028, ""),
                     ("src/main/a.c", 0x02000010, 0x02000020),
                     ("src/main/a.c", 0x02000028, 0x02000050)):
            with self.subTest(unit):
                self.unit(*unit)
                self.assertIn("no complete source file", self.errors()[0])
                with self.assertRaisesRegex(ValueError, "no complete source file"):
                    record_attempt.record(self.root, "func_02000010", result="shipped")

    def test_a_covered_function(self) -> None:
        self.unit("src/main/a.c", 0x02000000, 0x02000028)
        self.assertEqual(self.errors(), [])
        record_attempt.record(self.root, "func_02000010", result="shipped", brief="r1")
        self.assertEqual(va.audit(self.ledger, self.root), (2, []))


class TestMergedPieces(Tree):
    def pieces(self, *parts: tuple[int, int], into: str = "0x02000010") -> set[va.Piece]:
        rows = "".join(f"main\t{a:#010x}\t{n}\t{into}\n" for a, n in parts)
        (self.root / va.MERGED).write_text("\t".join(va.MERGED_FIELDS) + "\n" + rows, encoding="utf-8")
        return va.merged_pieces(self.root, SIZES)

    def test_no_table(self) -> None:
        self.assertEqual(va.merged_pieces(self.root, SIZES), set())

    def test_pieces_must_tile_their_function(self) -> None:
        head, tail = (0x02000010, 20), (0x02000024, 4)
        expected = {("main", "0x02000010", 20), ("main", "0x02000024", 4)}
        self.assertEqual(self.pieces(head, tail), expected)
        self.assertEqual(self.pieces(tail, head), expected)
        for name, parts in {
            "tail missing": [head],
            "head missing": [tail],
            "whole function": [(0x02000010, 24)],
            "gap": [(0x02000010, 16), tail],
            "overlap": [head, (0x02000020, 8)],
            "past the end": [head, (0x02000024, 8)],
            "before the start": [(0x0200000C, 4), head, tail],
            "extra piece inside": [head, tail, (0x02000014, 8)],
            "empty piece": [head, (0x02000024, 0), tail],
        }.items():
            with self.subTest(name), self.assertRaises(ValueError):
                self.pieces(*parts)
        with self.assertRaises(ValueError):
            self.pieces(head, tail, into="0x02000030")


class TestLedger(Tree):
    def test_sizes_come_from_every_module(self) -> None:
        self.assertEqual(va.function_sizes(self.root), {
            ("main", "0x02000010"): 0x18, ("main", "0x02000028"): 0x28, ("ov003", "0x02260000"): 8})

    def test_errors_name_their_line(self) -> None:
        self.write(row(), row(text_size="28"))
        count, errors = va.audit(self.ledger, self.root)
        self.assertEqual((count, errors), (2, ["line 3: text_size 28, but symbols.txt says 24"]))

    def test_wrong_columns(self) -> None:
        self.ledger.write_text("\t".join(va.FIELDS) + "\n0x02000010\tmain\n", encoding="utf-8")
        self.assertIn("columns", va.audit(self.ledger, self.root)[1][0])
        self.write({**row(), "extra": "x"})
        self.assertIn("columns", va.audit(self.ledger, self.root)[1][0])
        self.ledger.write_text("addr\tmodule\n", encoding="utf-8")
        self.assertIn("header", va.audit(self.ledger, self.root)[1][0])

    def test_rows_may_only_be_added(self) -> None:
        def git(*args: str) -> None:
            subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.invalid",
                            "-c", "core.autocrlf=false", *args], cwd=self.root, check=True, capture_output=True)

        git("init", "-q")
        git("commit", "-q", "--allow-empty", "-m", "no ledger yet")
        self.assertEqual(va.lost_rows(self.ledger, "HEAD", self.root), [])
        first, second = row(), row(match_pct="80")
        self.write(first, second)
        git("add", ".")
        git("commit", "-q", "-m", "two rows")
        self.assertEqual(va.lost_rows(self.ledger, "HEAD", self.root), [])
        self.write(first, second, row(match_pct="90"))
        self.assertEqual(va.lost_rows(self.ledger, "HEAD", self.root), [])
        for rows in ([first], [second, first], [first, row(match_pct="81")]):
            self.write(*rows)
            self.assertTrue(va.lost_rows(self.ledger, "HEAD", self.root))

    def test_committed_ledger(self) -> None:
        self.assertEqual(va.audit(ROOT / va.LEDGER)[1], [])


class TestRecordAttempt(Tree):
    def test_rows_are_filled_from_symbols_and_valid(self) -> None:
        record_attempt.record(self.root, "func_02000010", result="parked", percent="75", brief="r1")
        record_attempt.record(self.root, "Named_Second", result="parked", percent="96.4", why="reg-alloc", tries="7")
        record_attempt.record(self.root, "ov003:0x02260000", result="parked", compiler="1.2/sp4")
        self.assertEqual(va.audit(self.ledger, self.root), (3, []))
        first, second, third = va.read_rows(self.ledger)
        self.assertEqual((first["addr"], first["text_size"], first["match_pct"]), ("0x02000010", "24", "75"))
        self.assertEqual(first["tier"], record_attempt.COMPILERS[".c"])
        self.assertEqual(second["tier"], record_attempt.COMPILERS[".thumb.c"])
        self.assertEqual((third["module"], third["tier"], third["match_pct"]), ("ov003", "1.2/sp4", "unknown"))

    def test_wrong_rows_leave_the_ledger_alone(self) -> None:
        before = self.ledger.read_bytes()
        for name, options in (
            ("func_02000010", {"result": "parked", "percent": "100"}),
            ("func_02000010", {"result": "shipped", "percent": "99"}),
            ("func_02000010", {"result": "parked", "why": "a\tb"}),
            ("func_02000010", {"result": "parked", "tries": "x"}),
            ("data_02000100", {"result": "parked"}),
            ("ov003:0x02000010", {"result": "parked"}),
            ("missing", {"result": "parked"}),
        ):
            with self.subTest(name, **options), self.assertRaises(ValueError):
                record_attempt.record(self.root, name, **options)
        self.ledger.write_text("other\n", encoding="utf-8")
        with self.assertRaises(ValueError):
            record_attempt.record(self.root, "func_02000010", result="parked")
        self.assertNotEqual(before, b"")
        self.assertEqual(self.ledger.read_text(encoding="utf-8"), "other\n")

    def test_command_line(self) -> None:
        self.assertEqual(record_attempt.main(["func_02000010", "--result", "parked", "--pct", "50"], self.root), 0)
        before = self.ledger.read_bytes()
        self.assertEqual(record_attempt.main(["func_02000010", "--result", "parked", "--pct", "100"], self.root), 1)
        self.assertEqual(self.ledger.read_bytes(), before)


if __name__ == "__main__":
    unittest.main()
