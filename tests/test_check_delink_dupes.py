"""Unit tests for tools/check_delink_dupes.py — the duplicate-delink scanner.

Pins the two behaviours that matter: it catches a genuine two-files-one-address
duplicate, and it does NOT false-positive on a legitimate .s->.c conversion (which
keeps exactly one entry at the address) or on the module's top-of-file .text
section header.
"""
import sys
import tempfile
import unittest
from contextlib import redirect_stderr, redirect_stdout
from io import StringIO
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))

from check_delink_dupes import find_overlaps, main  # noqa: E402

# Top-of-file section headers, exactly as dsd emits them (no src/ block above).
HEADER = (
    "    .text       start:0x021aa3c0 end:0x022bdeb4 kind:code align:32\n"
    "    .rodata     start:0x022bdeb4 end:0x022ca6d8 kind:rodata align:4\n\n"
)


def _block(path: str, start: str, end: str) -> str:
    return f"{path}:\n    complete\n    .text start:{start} end:{end}\n\n"


def pairs(text: str) -> list[tuple[str, str]]:
    return [(first.file, second.file) for first, second in find_overlaps(text)]


class TestFindOverlaps(unittest.TestCase):
    def test_empty_delinks_fails_closed(self):
        with tempfile.TemporaryDirectory() as td:
            path = Path(td) / "empty-delinks.txt"
            path.write_text("", encoding="utf-8")
            err = StringIO()
            with redirect_stderr(err):
                result = main(["check_delink_dupes.py", str(path)])
        self.assertEqual(result, 2)
        self.assertIn("vacuous", err.getvalue())

    def test_clean_no_dupes(self):
        body = HEADER + _block("src/usa/overlay002/func_ov002_021ab784.c", "0x021ab784", "0x021ab794") \
                      + _block("src/usa/overlay002/func_ov002_021ab794.s", "0x021ab794", "0x021ab980")
        self.assertEqual(find_overlaps(body), [])

    def test_real_duplicate_two_files_one_address(self):
        # The bug: a .s and a differently-named file both claim 0x021ae310.
        body = HEADER + _block("src/usa/overlay002/func_ov002_021ae310.s", "0x021ae310", "0x021ae320") \
                      + _block("src/usa/overlay002/func_ov002_021ae310.c", "0x021ae310", "0x021ae320")
        self.assertEqual(pairs(body), [("src/usa/overlay002/func_ov002_021ae310.c",
                                        "src/usa/overlay002/func_ov002_021ae310.s")])

    def test_conversion_is_not_a_dupe(self):
        # A real .s->.c conversion removes the .s and adds the .c: one entry remains.
        body = HEADER + _block("src/usa/overlay002/func_ov002_021ae320.c", "0x021ae320", "0x021ae350")
        self.assertEqual(find_overlaps(body), [])

    def test_section_header_not_counted_against_a_func(self):
        # A func whose .text start happens to equal the module .text section start
        # must NOT be flagged — the header line is not inside a src/ block.
        body = HEADER + _block("src/usa/overlay002/func_ov002_021aa3c0.s", "0x021aa3c0", "0x021aa3d0")
        self.assertEqual(find_overlaps(body), [])

    def test_case_insensitive_address_match(self):
        body = _block("src/main/func_A.s", "0x0208DF40", "0x0208df60") \
             + _block("src/main/func_B.s", "0x0208df40", "0x0208df60")
        self.assertEqual(len(pairs(body)), 1)

    def test_libs_duplicate_two_files_one_address(self):
        body = HEADER + _block("libs/nitro/func_a.c", "0x02001000", "0x02001010") \
                      + _block("libs/runtime/func_b.s", "0x02001000", "0x02001010")
        self.assertEqual(pairs(body), [("libs/nitro/func_a.c", "libs/runtime/func_b.s")])

    def test_ranges_that_share_only_a_part(self):
        first = _block("src/main/a.c", "0x02000000", "0x02000020")
        for start, end, expected in (("0x02000010", "0x02000030", 1), ("0x02000004", "0x02000008", 1),
                                     ("0x0200001f", "0x02000030", 1), ("0x02000020", "0x02000030", 0)):
            for text in (first + _block("src/main/b.c", start, end), _block("src/main/b.c", start, end) + first):
                with self.subTest(start=start, end=end):
                    self.assertEqual(len(pairs(text)), expected)
        behind = first + _block("src/main/b.c", "0x02000004", "0x02000008") \
            + _block("src/main/c.c", "0x02000010", "0x02000014")
        self.assertEqual(pairs(behind), [("src/main/a.c", "src/main/b.c"), ("src/main/a.c", "src/main/c.c")])

    def test_every_range_of_a_block_counts(self):
        text = ("src/main/a.c:\n    complete\n    .text start:0x100 end:0x110\n    .rodata start:0x200 end:0x210\n"
                "    .data start:0x300 end:0x310\nsrc/main/b.c:\n    .text start:0x110 end:0x120\n"
                "    .rodata start:0x20c end:0x220\n    .init start:0x304 end:0x308\n")
        self.assertEqual([(a.section, b.section) for a, b in find_overlaps(text)],
                         [(".rodata", ".rodata"), (".data", ".init")])

    def test_a_file_that_claims_a_byte_twice(self):
        self.assertEqual(len(pairs("src/a.c:\n    .text start:0x100 end:0x110\n    .text start:0x108 end:0x118\n")), 1)

    def test_a_range_without_a_byte(self):
        for end in ("0x100", "0xf0"):
            with tempfile.TemporaryDirectory() as folder, redirect_stdout(StringIO()) as output:
                path = Path(folder) / "delinks.txt"
                path.write_text(f"src/a.c:\n    .text start:0x100 end:{end}\n", encoding="utf-8")
                self.assertEqual(main(["check_delink_dupes.py", str(path)]), 1)
            self.assertIn("EMPTY RANGE", output.getvalue())


if __name__ == "__main__":
    unittest.main()
