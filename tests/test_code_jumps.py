"""Tests for tools/code_jumps.py: known jumps are followed, every other one is strange."""

from __future__ import annotations

import struct
import sys
import tempfile
import unittest
from pathlib import Path

_ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(_ROOT / "tools"), str(_ROOT)]

import check_fake_matches as cfm  # noqa: E402
import code_jumps  # noqa: E402
from tests.test_check_references import make_elf  # noqa: E402

BX_LR = 0xE12FFF1E
B = 0xEA000000


def arm(*words: int, pool: int = 1, relocated=()) -> code_jumps.Flow:
    """Follow ARM words of which the last `pool` are data."""
    code = (len(words) - pool) * 4
    return code_jumps.follow(struct.pack(f"<{len(words)}I", *words), [(0, code, "$a"), (code, len(words) * 4, "$d")],
                             set(relocated))


def thumb(code: str, pool: str = "") -> code_jumps.Flow:
    data = bytes.fromhex(code + pool)
    return code_jumps.follow(data, [(0, len(code) // 2, "$t"), (len(code) // 2, len(data), "$d")], set())


class TestArm(unittest.TestCase):
    def test_every_other_way_to_set_pc(self):
        for word in (0xE28FF000,  # add pc, pc, #0: the reviewer's route into the word behind the next one
                     0xE24FF004, 0xE1A0F00E, 0xE1A0F000, 0xE3A0F008, 0xE08FF000, 0xE08FF001, 0xE08EF000, 0xE28EF004,
                     0xE38EF000, 0xE1B0F00E, 0x028FF000, 0xE59FF000, 0xE590F000, 0xE79FF100, 0xE49DF008, 0xE890A000,
                     0xE8BD8010 ^ 0x00200000, 0xE8B08000, 0xE1DFF0B0, 0xE129F00F, 0xE12FFF1F, 0xE12FFF3F):
            with self.subTest(hex(word)):
                self.assertEqual(arm(0xE59F0004, word, BX_LR, 7).strange, [4])

    def test_pc_as_a_number_to_compute_with(self):
        for word in (0xE28F0000, 0xE24F0008, 0xE1A0000F, 0xE1A0E00F, 0xE58DF000, 0xE92D8000, 0xE50F0004, 0xE0800F0F & 0xFFFFF00F):
            with self.subTest(hex(word)):
                self.assertEqual(arm(word, BX_LR, 7).strange, [0])

    def test_returns_and_calls(self):
        for words in ((BX_LR,), (0xE8BD8010,), (0xE8BD4010, BX_LR), (0xE49DF004,), (0xE5901000, 0xE12FFF31, BX_LR),
                      (0xE12FFF10,), (0xE1A02001, 0xE12FFF12), (0xE3A0C000, 0xE12FFF1C),
                      (0xE3500000, 0x03A00001, 0x08BD4010, 0x012FFF1E, 0xE8BD4010, BX_LR)):
            with self.subTest([hex(word) for word in words]):
                flow = arm(0xE59F3000 | len(words) * 4 - 4, *words, 7)
                self.assertEqual(flow.strange, [])
                self.assertNotIn((len(words) + 1) * 4, flow.reached)

    def test_a_computed_address(self):
        for words in ((0xE28EE004, BX_LR), (0xE2800004, 0xE12FFF10), (0xE3A00008, 0xE12FFF10),
                      (0xE2801004, 0xE1A02001, 0xE12FFF12), (0xE59F1000, 0xE0800001, 0xE12FFF30, BX_LR),
                      (0xE3500000, 0x12800004, 0xE12FFF10), (0xE3500000, 0x12800004, 0x112FFF10, BX_LR)):
            with self.subTest([hex(word) for word in words]):
                self.assertEqual(len(arm(*words, 7).strange), 1)

    def test_a_computed_address_taken_along_into_a_local_call(self):
        # The called code still has the caller's r0; the reviewer calls the very next instruction.
        self.assertEqual(arm(0xE2800018, 0xEBFFFFFF, 0xE12FFF10, 7).strange, [8])
        self.assertEqual(arm(0xE2800018, 0xEB000000, BX_LR, 0xE12FFF10, 7).strange, [12])
        # An address the caller got from memory is fine, and so is the way back.
        self.assertEqual(arm(0xE5900000, 0xEB000000, BX_LR, 0xE12FFF10, 7).strange, [])
        self.assertEqual(arm(0xE92D4000, 0xEB000001, 0xE8BD4000, BX_LR, BX_LR, 7).strange, [])

    def test_a_pool_word_is_an_address_only_with_a_relocation(self):
        words = (0xE59F0000, 0xE12FFF10, 0x02000008)
        self.assertEqual(arm(*words).strange, [4])
        self.assertEqual(arm(*words, relocated=[8]).strange, [])

    def test_the_way_round_a_loop_and_from_outside(self):
        # The first round takes r0 from the caller, the next ones a sum.
        self.assertEqual(arm(0xE12FFF30, 0xE2800004, 0xE3500000, 0x1AFFFFFB, BX_LR, 7).strange, [0])

    def test_a_branch_to_a_word_that_is_loaded(self):
        self.assertIn(12, arm(0xE59F0004, 0x0A000000, BX_LR, BX_LR).reached)
        self.assertNotIn(12, arm(0xE59F0004, 0x0AFFFFFF, BX_LR, BX_LR).reached)

    def switch(self, before: tuple[int, ...], jump: int, entries: int, *tail: int, pool: int = 1):
        """`before`, the switch, the way for other values, `entries` branches to a return, that return."""
        table = [B | entries - 1 - i - 1 & 0xFFFFFF for i in range(entries)]
        first = (len(before) + 1) * 4
        return first, arm(*before, jump, BX_LR, *table, BX_LR, *tail, pool=pool)

    def test_switches_of_the_compilers(self):
        pool = (7,)
        for before, jump in (
            ((0xE3500002,), 0x908FF100),                                      # cmp r0, #2; addls
            ((0xE3500002, 0xE1A01000), 0x908FF100),                           # with a move between them
            ((0xE3500002, 0xCA000000 | 5, 0xE3500000), 0xA08FF100),           # bgt; cmp r0, #0; addge
            ((0xE3500012, 0xCA000000 | 5, 0xE2501010), 0x508FF101),           # bgt; subs r1, r0, #0x10; addpl
            ((0xE3500000, 0xCA000000 | 5, 0xE2901002), 0x508FF101),           # bgt; adds r1, r0, #2; addpl
            ((0xE3500012, 0x8A000000 | 5, 0xE2501010), 0x508FF101),           # the same without a sign
            ((0xE3A02010, 0xE58D2008, 0xE2823002, 0xE1500003, 0xCA000000 | 6, 0xE59D2008, 0xE0501002), 0x508FF101),
        ):
            with self.subTest([hex(word) for word in before]):
                first, flow = self.switch(before, jump, 3, *pool)
                self.assertEqual(flow.strange, [])
                self.assertNotIn(first + 5 * 4, flow.reached)  # the pool

    def test_a_table_that_is_too_short_runs_into_the_pool(self):
        first, flow = self.switch((0xE3500004,), 0x908FF100, 3, 7)
        self.assertIn(first + 5 * 4, flow.reached)
        self.assertEqual(self.switch((0xE35000F0,), 0x908FF100, 3, 7)[1].strange, [])

    def test_a_switch_without_proof(self):
        for before, jump in (
            ((), 0xE08FF100), ((), 0x908FF100),
            ((0xE3500002,), 0xE08FF100),                                      # always, whatever the comparison says
            ((0xE3510002,), 0x908FF100),                                      # another register
            ((0xE3500002, 0xE2800004), 0x908FF100),                           # changed after the comparison
            ((0xE3500000,), 0xA08FF100),                                      # no upper end
            ((0xE3500002, 0xBA000000 | 5, 0xE3500000), 0xA08FF100),           # blt is no upper end
            ((0xE2501010,), 0x508FF101),
            ((0xE1500002,), 0x908FF100),                                      # compared with an argument
            ((0xE3500002,), 0x908FF180),                                      # lsl #3
        ):
            with self.subTest([hex(word) for word in (*before, jump)]):
                self.assertIn(len(before) * 4, self.switch(before, jump, 3, 7)[1].strange)

    def test_a_way_round_the_comparison(self):
        # beq jumps over `cmp r0, #2; bgt`, so r0 has no upper end there.
        before = (0xE3510000, 0x0A000001, 0xE3500002, 0xCA000005, 0xE3500000)
        self.assertEqual(self.switch(before, 0xA08FF100, 3, 7)[1].strange, [20])


class TestThumb(unittest.TestCase):
    # switch (r0) of 1.2/sp2p3: eight cases; with a pool of one word
    SWITCH = ("00b581b007283dd800187844c0880004001487440e001a00260032003e004a0056006200012000f000f801b008bc1847052000f000f8"
              "01b008bc1847092000f000f801b008bc18474d2000f000f801b008bc1847022000f000f801b008bc18470a4800f000f801b008bc1847"
              "422000f000f801b008bc18470c2000f000f801b008bc1847002001b008bc1847")

    def test_the_switch_of_the_compiler(self):
        flow = thumb(self.SWITCH, "40420f00")
        self.assertEqual(flow.strange, [])
        self.assertNotIn(len(self.SWITCH) // 2, flow.reached)

    def test_a_changed_switch(self):
        for old, new in (("7844", "c046"), ("3dd8", "3dd0"), ("0728", "0729"), ("0014", "0010")):
            with self.subTest(old):
                self.assertIn(18, thumb(self.SWITCH.replace(old, new, 1), "40420f00").strange)

    def test_a_table_entry_into_the_pool(self):
        offset = len(self.SWITCH) // 2
        entry = struct.pack("<H", offset - 22).hex()
        self.assertIn(offset, thumb(self.SWITCH.replace("0e001a00", entry + "1a00", 1), "40420f00").reached)

    def test_other_jumps(self):
        for code in ("8746", "f746", "8744", "7847", "7846", "00a0", "0430 0047", "0820 0047"):
            with self.subTest(code):
                self.assertEqual(len(thumb(code.replace(" ", "") + "7047", "07000000").strange), 1)
        for code in ("7047", "08bd", "08bc1847", "014909588847", "01b008bc1847c046"):
            with self.subTest(code):
                flow = thumb(code if code != "014909588847" else code + "7047", "07000000")
                self.assertEqual(flow.strange, [])


class TestObjects(unittest.TestCase):
    def words(self, text: bytes, marks, **options):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "a.o"
            path.write_bytes(make_elf(options.pop("relocs", []), text=text, marks=marks, **options))
            return [offset for _section, offset in cfm.data_words_in_code(path)]

    def test_the_word_reached_by_adding_to_pc(self):
        """asm int f(void) { ldr r0, [pc, #4]; add pc, pc, #0; bx lr; CAT(d,cd) 0xe12fff1e }"""
        text = bytes.fromhex("04009fe500f08fe21eff2fe11eff2fe1")
        self.assertEqual(self.words(text, [(0, "$a"), (12, "$d")]), [4])

    def test_code_without_data_is_left_alone(self):
        self.assertEqual(self.words(struct.pack("<2I", 0xE1A0F00E, BX_LR), [(0, "$a")]), [])

    def test_a_relocation_into_the_middle_of_a_function(self):
        text = struct.pack("<4I", 0xE59F0000, 0xE12FFF10, 0, 7)
        marks = [(0, "$a"), (8, "$d")]
        functions = [("f", 0, 16)]
        found = self.words(text, marks, functions=functions, relocs=[(8, 2, ("f", 0))])
        self.assertEqual(found, [12])  # only the word that nothing loads
        self.assertIn(4, self.words(text, marks, functions=functions, relocs=[(8, 2, ("f", 4))]))


if __name__ == "__main__":
    unittest.main()
