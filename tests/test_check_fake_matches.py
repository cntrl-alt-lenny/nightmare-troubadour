"""Tests for tools/check_fake_matches.py: every rule fails on a known-bad
input, honest asm-C and ordinary C stay clean, and the baseline ratchets."""

from __future__ import annotations

import contextlib
import io
import struct
import sys
import tempfile
import unittest
from pathlib import Path

_TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path[:0] = [str(_TOOLS), str(_TOOLS.parent)]

import check_fake_matches as cfm  # noqa: E402
from tests.test_check_references import make_elf  # noqa: E402

BAD = {
    "raw-data-directive": (
        "asm void func_02000000(void) {\n"
        "    nofralloc\n"
        "    dcd 0xe92d4010\n"
        "    .word 0xe8bd8010\n"
        "}\n"
    ),
    "section-override": (
        "__declspec(section \".text\") const unsigned int func_02000000[] = {0xe12fff1e};\n"
    ),
    "data-in-pragma-section": (
        "#pragma define_section INIT \".init\" abs32 RX\n"
        "#pragma section INIT begin\n"
        "const unsigned int fake_words[2] = { 0xe92d4010, 0xe8bd8010 };\n"
        "#pragma section INIT end\n"
    ),
    "register-pin": (
        "int f(int a) {\n"
        "    register int x asm(\"r4\") = a;\n"
        "    return x;\n"
        "}\n"
    ),
    "do-while-zero": (
        "void f(int *p) {\n"
        "    do { p[0] = 1; p[1] = 2; } while (0);\n"
        "}\n"
    ),
    "volatile-local": (
        "void f(int *p) {\n"
        "    volatile int spill;\n"
        "    spill = *p;\n"
        "}\n"
    ),
}

CLEAN = (
    "/* A comment may say dcd 0x1234 or asm void fake() or do {} while (0). */\n"
    "#define SAFE(x) do { (x) = 0; } while (0)\n"
    "typedef struct { volatile unsigned short ctrl; } Hw;\n"
    "extern void g(void);\n"
    "asm void func_02000000(register unsigned int a) {\n"
    "    nofralloc\n"
    "    stmdb sp!, {r4, lr}\n"
    "    ldmia sp!, {r4, pc}\n"
    "}\n"
    "#pragma define_section INIT \".init\" abs32 RX\n"
    "#pragma section INIT begin\n"
    "void __sinit_x(void) { g(); }\n"
    "#pragma section INIT end\n"
    "int f(volatile int *reg, int n) {\n"
    "    struct { volatile int raw; } u;\n"
    "    volatile unsigned short *hw = (volatile unsigned short *)0x04000000;\n"
    "    const char *s = \".word 1\";\n"
    "    u.raw = n;\n"
    "    SAFE(n);\n"
    "    *hw = (unsigned short)*reg;\n"
    "    return s[0] + u.raw;\n"
    "}\n"
    "struct P { int word; } q = { .word = 1 };\n"
)


class TestRules(unittest.TestCase):
    def test_each_rule_fails_its_known_bad_input(self):
        for rule, source in BAD.items():
            with self.subTest(rule=rule):
                rules = {f.rule for f in cfm.scan_source("x.c", source)}
                self.assertIn(rule, rules)

    def test_honest_asm_c_and_ordinary_c_are_clean(self):
        self.assertEqual(cfm.scan_source("x.c", CLEAN), [])

    def test_findings_carry_the_source_line(self):
        [finding] = [f for f in cfm.scan_source("x.c", BAD["volatile-local"])]
        self.assertEqual((finding.line, finding.text), (2, "volatile int spill;"))


class TestDataThatRuns(unittest.TestCase):
    """A `$d` word may be loaded, but the code around it may not run it."""

    def words(self, words, marks, kind="I", **options):
        text = struct.pack(f"<{len(words)}{kind}", *words)
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "a.o"
            path.write_bytes(make_elf(options.pop("relocs", []), text=text, marks=marks, **options))
            return [offset for _section, offset in cfm.data_words_in_code(path)]

    LOAD = 0xE59F0000     # ldr r0, [pc, #0]: the word two further on
    RETURN = 0xE12FFF1E   # bx lr

    def test_a_loaded_word_that_is_the_next_instruction(self):
        # ldr r0, [pc, #-4] loads the word behind it, which is a `bx lr` written as a number.
        self.assertEqual(self.words([0xE51F0004, self.RETURN], [(0, "$a"), (4, "$d")]), [4])

    def test_honest_pools(self):
        for last in (self.RETURN, 0xE8BD8010, 0xEA000000, 0xE49DF004):
            with self.subTest(hex(last)):
                self.assertEqual(self.words([self.LOAD, last, 7], [(0, "$a"), (8, "$d")]), [])

    def test_code_that_goes_on_into_its_pool(self):
        # a conditional return, a call, a compare, msr cpsr
        for last in (0x012FFF1E, 0xEB000000, 0xE3500000, 0xE129F000):
            with self.subTest(hex(last)):
                self.assertEqual(self.words([self.LOAD, last, self.RETURN], [(0, "$a"), (8, "$d")]), [8])

    def test_a_branch_into_the_pool(self):
        load = 0xE59F0004  # of the word at 12
        marks = [(0, "$a"), (12, "$d")]
        self.assertEqual(self.words([load, 0x0AFFFFFF, self.RETURN, self.RETURN], marks), [])    # beq to 8
        self.assertEqual(self.words([load, 0x0A000000, self.RETURN, self.RETURN], marks), [12])  # beq to 12
        self.assertEqual(self.words([load, 0x0A000000, self.RETURN, 7], marks, relocs=[(4, 1, "g")]), [])

    def test_a_function_that_begins_in_data(self):
        self.assertEqual(self.words([self.LOAD, self.RETURN, self.RETURN], [(0, "$a"), (8, "$d")],
                                    functions=[("f", 0, 8), ("g", 8, 4)]), [8])

    def test_thumb(self):
        load, back, nop = 0x4800, 0x4770, 0x46C0  # ldr r0, [pc, #0] / bx lr / padding
        marks = [(0, "$t"), (4, "$d")]
        self.assertEqual(self.words([load, back, 7, 0], marks, "H"), [])
        self.assertEqual(self.words([load, nop, back, nop], marks, "H"), [4])
        self.assertEqual(self.words([load, 0xD000, back, nop], marks, "H"), [4])
        self.assertEqual(self.words([0x4800, nop, back, nop, 7, 0], [(0, "$t"), (8, "$d")], "H"), [8])
        self.assertEqual(self.words([0x4801, nop, back, nop, 7, 0], [(0, "$t"), (8, "$d")], "H"), [])


class TestTree(unittest.TestCase):
    def test_inline_headers_only_allow_the_three_mi_fill_temporaries(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            mi = root / "libs/nitro/include/nitro/mi.h"
            mi.parent.mkdir(parents=True)
            fills = "".join(
                f"static inline void MI_CpuFill{name}(void *dest, unsigned {width} value, unsigned int size) {{\n"
                f"    volatile unsigned {width} data = value;\n"
                f"    MIi_CpuClear{name}(data, dest, {count});\n}}\n"
                for name, width, count in (("16", "short", "(int)size"), ("32", "int", "size"),
                                           ("Fast", "int", "size"))
            )
            mi.write_text(fills + "static inline void Other(void) { volatile int v; }\n")
            header = root / "include/game/test.hpp"
            header.parent.mkdir(parents=True)
            header.write_text(fills + "inline void test(void) { do { } while (0); }\n")
            other = root / "src/extra.h"
            other.parent.mkdir()
            other.write_text("inline void f(void) { volatile int x; }\n")
            findings = cfm.scan_tree(root)
            self.assertCountEqual([f.rule for f in findings], ["volatile-local"] * 5 + ["do-while-zero"])
            self.assertEqual([f.line for f in findings if f.path == mi.relative_to(root).as_posix()], [13])
            mi.write_text(fills.replace("data = value;", "data = value; volatile int extra;"))
            self.assertTrue(any(f.path == mi.relative_to(root).as_posix() and f.line == 2
                                and f.rule == "volatile-local" for f in cfm.scan_tree(root)))

    def _tree(self, files: dict[str, str]) -> Path:
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        for rel, text in files.items():
            path = root / rel
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, encoding="utf-8")
        return root

    def _main(self, *args: str) -> tuple[int, str]:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = cfm.main(list(args))
        return code, out.getvalue()

    def test_text_unit_without_function_fails(self):
        root = self._tree({
            "src/main/func_02000000.c": "const unsigned int words[] = { 0xe12fff1e };\n",
            "config/eur/arm9/delinks.txt": (
                ".text start:0x02000000 end:0x02100000 kind:code align:32\n\n"
                "src/main/func_02000000.c:\n"
                "    complete\n"
                "    .text start:0x02000000 end:0x02000004\n"
            ),
        })
        rules = {f.rule for f in cfm.scan_tree(root)}
        self.assertEqual(rules, {"text-unit-without-function"})

    def test_baseline_tolerates_then_ratchets(self):
        root = self._tree({"src/a.c": BAD["do-while-zero"], "src/b.c": CLEAN})
        code, out = self._main("--root", str(root))
        self.assertEqual(code, 1)
        self.assertIn("NEW: do-while-zero src/a.c", out)

        code, _ = self._main("--root", str(root), "--write-baseline")
        self.assertEqual(code, 0)
        code, out = self._main("--root", str(root))
        self.assertEqual(code, 0, out)

        (root / "src/b.c").write_text(BAD["volatile-local"], encoding="utf-8")
        code, out = self._main("--root", str(root))
        self.assertEqual(code, 1)
        self.assertIn("NEW: volatile-local src/b.c", out)

        (root / "src/b.c").write_text(CLEAN, encoding="utf-8")
        (root / "src/a.c").write_text(CLEAN, encoding="utf-8")
        code, out = self._main("--root", str(root))
        self.assertEqual(code, 1)
        self.assertIn("STALE: do-while-zero src/a.c", out)

    def test_missing_tree_is_an_input_error(self):
        root = self._tree({"README": "x"})
        with contextlib.redirect_stderr(io.StringIO()):
            code, _ = self._main("--root", str(root))
        self.assertEqual(code, 2)


if __name__ == "__main__":
    unittest.main()
