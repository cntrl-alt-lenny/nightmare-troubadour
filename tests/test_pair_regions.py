"""tools/pair_regions.py on made-up data: the game's files are not needed."""
import collections
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import pair_regions as pr

BL, RET = 0xEB000000, 0xE12FFF1E


def region(name, funcs, others):
    """funcs: [(address, words, {offset: target})], others: [(address, kind, size)], all in one module."""
    g = object.__new__(pr.Region)
    code = bytearray(0x4000)
    syms = []
    g.consts = {}
    g.name, g.refs, g._masked, g._items = name, {}, {}, {}
    for a, words, refs in funcs:
        code[a:a + 4 * len(words)] = struct.pack(f"<{len(words)}I", *words)
        syms.append(pr.Sym(f"func_{a:08x}", "ov000", a, 4 * len(words), "function"))
        g.refs.update({("ov000", a + o): pr.Ref("x", t, ("ov000",)) for o, t in refs.items()})
    syms += [pr.Sym(f"data_{a:08x}", "ov000", a, n, kind) for a, kind, n in others]
    syms.sort(key=lambda s: s.addr)
    g.image, g.syms = {"ov000": (0, bytes(code))}, {"ov000": syms}
    g.by = {("ov000", s.addr): s for s in syms}
    g.starts = {"ov000": [s.addr for s in syms]}
    g.froms = {"ov000": sorted(a for _, a in g.refs)}
    return g


def loads(*regs):
    """ldr rX, [pc, #n] for each register, a unique instruction, a return and the pool."""
    n = len(regs)
    return [0xE59F0000 | r << 12 | 4 * n for r in regs] + [0xE3A03063, RET] + [0] * n


class PairRegionsTest(unittest.TestCase):
    def test_identical_requires_the_same_linker_words(self):
        e, o = [region(name, [(0x100, [RET, 0], {})], []) for name in ("eur", "usa")]
        e.consts = {"ov000": {0x104: "CTOR_START"}}
        o.consts = {"ov000": {0x104: "CTOR_END"}}
        self.assertFalse(pr.identical(e, o, e.syms["ov000"][0], o.syms["ov000"][0]))

    def test_align_keeps_the_order_and_skips_what_has_no_partner(self):
        def score(a, b):
            return 1.0 if a == b else 0.0
        assert pr.align(list("abcd"), list("xacd"), score) == [(0, 1), (2, 2), (3, 3)]
        assert pr.align([], ["a"], score) == []

    def test_alike_needs_a_comparable_length(self):
        assert pr.alike([1, 2, 3, 4], [1, 2, 3, 4]) == 1.0
        assert pr.alike([1], [1, 2, 3, 4]) == 0.0
        assert pr.alike([], []) == 0.0

    def test_the_end_of_a_symbol_is_not_part_of_it(self):
        g = region("x", [], [(0x100, "data", 4)])
        assert g.find(pr.Ref("x", 0x103, ("ov000",)))
        assert not g.find(pr.Ref("x", 0x104, ("ov000",)))

    def test_a_literal_belongs_to_the_register_it_loads(self):
        # the same three loads, with the constant pool in another order
        a = [0xE59F0008, 0xE59F1008, 0xE59F2008, RET, 0, 0, 0]
        b = [0xE59F0008, 0xE59F100C, 0xE59F2004, RET, 0, 0, 0]
        refs = [{16: pr.Ref("x", 1, ()), 20: pr.Ref("x", 2, ()), 24: pr.Ref("x", 3, ())},
                {16: pr.Ref("x", 1, ()), 24: pr.Ref("x", 2, ()), 20: pr.Ref("x", 3, ())}]
        got = [[(t, r and r.to) for t, _, r in pr.instructions(struct.pack("<7I", *w), x)] for w, x in zip((a, b), refs, strict=True)]
        assert got[0] == got[1]

    def test_shape_forgets_saved_registers_but_not_arguments(self):
        assert pr.shape(0xE1A00006) == pr.shape(0xE1A00008)  # mov r0, r6 / r8
        assert pr.shape(0xE1A00006) != pr.shape(0xE1A01006)  # mov r0 / r1
        assert pr.shape(0xE3A00006) != pr.shape(0xE3A00008)  # mov r0, #6 / #8

    def test_exact_offsets_pair_bss_that_changed_places(self):
        e = region("eur", [(0x100, loads(0, 1), {16: 0x1000, 20: 0x1004})], [(0x1000, "bss", 4), (0x1004, "bss", 4)])
        o = region("usa", [(0x200, loads(0, 1), {16: 0x2004, 20: 0x2000})], [(0x2000, "bss", 4), (0x2004, "bss", 4)])
        m = pr.Matcher(e, o)
        votes = m.count()
        assert m.pairs["ov000", 0x1000] == ("ov000", 0x2004)
        assert m.pairs["ov000", 0x1004] == ("ov000", 0x2000)
        assert m.state(("ov000", 0x1000), votes) == "same"
        assert m.confidence(("ov000", 0x1000), votes) == "proven"

    def test_callers_choose_between_twins(self):
        twin = [0xE3A00001, 0xE3A01002, 0xE3A02003, 0xE3A03004, RET]
        call = [0xE3A00063, BL, RET, 0xE1A00000]
        e = region("eur", [(0x100, twin, {}), (0x200, call, {4: 0x100})], [])
        o = region("usa", [(0x100, twin, {}), (0x180, twin, {}), (0x200, call, {4: 0x180})], [])
        m = pr.Matcher(e, o)
        assert m.pairs["ov000", 0x100] == ("ov000", 0x180)

    def test_data_nothing_refers_to_is_never_same(self):
        e, o = region("eur", [], [(0x1000, "data", 8)]), region("usa", [], [(0x2000, "data", 8)])
        for g, a in ((e, 0x1000), (o, 0x2000)):
            base, code = g.image["ov000"]
            g.image["ov000"] = base, code[:a] + b"unique!!" + code[a + 8:]
        m = pr.Matcher(e, o)
        k = ("ov000", 0x1000)
        assert m.pairs[k] == ("ov000", 0x2000)
        assert m.state(k, m.count()) == "bytes"
        assert m.confidence(k, m.count()) != "proven"

    def test_a_vote_against_takes_the_proof_away(self):
        e = region("eur", [(0x100, loads(0), {12: 0x1000})], [(0x1000, "bss", 4)])
        o = region("usa", [(0x100, loads(0), {12: 0x2000})], [(0x2000, "bss", 4), (0x2004, "bss", 4)])
        m = pr.Matcher(e, o)
        k, v = ("ov000", 0x1000), ("ov000", 0x2000)
        assert m.confidence(k, m.count()) == "proven"
        votes = {k: pr.Votes(collections.Counter({v: 1, ("ov000", 0x2004): 1}), collections.Counter())}
        assert m.confidence(k, votes) == "weak"

    def test_audit_finds_a_wrong_row_and_a_reference_that_leads_elsewhere(self):
        e = region("eur", [(0x100, loads(0), {12: 0x1000})], [(0x1000, "bss", 4), (0x1004, "bss", 4)])
        o = region("usa", [(0x100, loads(0), {12: 0x2000})], [(0x2000, "bss", 4), (0x2004, "bss", 4)])
        gs = {"eur": e, "usa": o, "jpn": o}

        def row(name, kind, a, b):
            return [name, "ov000", kind, hex(a), "0x4", *["n", hex(b), "0x4", "same", "proven"] * 2]
        good = [row("f", "function", 0x100, 0x100), row("d", "bss", 0x1000, 0x2000)]
        assert pr.audit(gs, good) == []
        wrong = pr.audit(gs, [good[0], row("d", "bss", 0x1000, 0x2004)])
        assert len(wrong) == 2 and "proven" in wrong[0]
        o.refs["ov000", 0x10c] = pr.Ref("x", 0x2002, ("ov000",))
        assert any("reaches" in x for x in pr.audit(gs, good))

    def test_proof_does_not_spread_from_a_row_that_is_not_proven(self):
        # one table: its first pointer reaches one of two like objects, its second something else in USA
        table = [0, 0, 0x11111111, 0x22222222]
        like = [(0x1000, "data", 8), (0x1010, "data", 8), (0x1020, "bss", 4), (0x1024, "bss", 4)]
        caller = (0x300, loads(0), {12: 0x1020})  # says that 1020 is 1020, against the table
        e = region("eur", [(0x100, loads(0), {12: 0x2000}), caller], [*like, (0x2000, "data", 16)])
        o = region("usa", [(0x100, loads(0), {12: 0x2000}), (0x300, *caller[1:])], [*like, (0x2000, "data", 16)])
        for g, second in ((e, 0x1020), (o, 0x1024)):
            code = bytearray(g.image["ov000"][1])
            code[0x2000:0x2010] = struct.pack("<4I", *table)
            g.image["ov000"] = 0, bytes(code)
            for at, to in ((0x2000, 0x1000), (0x2004, second)):
                g.refs["ov000", at] = pr.Ref("x", to, ("ov000",))
            g.froms["ov000"] = sorted(a for _, a in g.refs)
        m = pr.Matcher(e, o)
        votes = m.count()
        self.assertNotEqual(m.confidence(("ov000", 0x2000), votes), "proven")
        self.assertEqual(m.pairs["ov000", 0x1000], ("ov000", 0x1000))
        self.assertNotEqual(m.confidence(("ov000", 0x1000), votes), "proven")

    def test_like_pointers_of_four_bytes_are_competitors(self):
        # two pointers to the same proven place; only a function that differs says which is which
        e, o = (region(n, [(0x100, loads(0), {12: 0x2000}), (0x200, [0xE59F000C, 0xE3A01001, 0xE3A02002, 0xE3A03003, *extra, RET, 0], {pool: 0x1000})],
                       [(0x1000, "data", 4), (0x1010, "data", 4), (0x2000, "bss", 4)])
                for n, extra, pool in (("eur", [], 20), ("usa", [0xE3A0C00C], 20)))
        for g in (e, o):
            for at in (0x1000, 0x1010):
                g.refs["ov000", at] = pr.Ref("x", 0x2000, ("ov000",))
            g.froms["ov000"] = sorted(a for _, a in g.refs)
        m = pr.Matcher(e, o)
        votes = m.count()
        self.assertEqual(m.confidence(("ov000", 0x2000), votes), "proven")
        self.assertEqual(m.pairs["ov000", 0x1000], ("ov000", 0x1000))
        self.assertNotEqual(m.confidence(("ov000", 0x1000), votes), "proven")

    def test_audit_lists_references_that_reach_nothing_on_both_sides(self):
        e, o = (region(n, [(0x100, loads(0), {12: 0x3000})], []) for n in ("eur", "usa"))
        row = ["f", "ov000", "function", "0x100", "0x18", *["n", "0x100", "0x18", "refs", "callers"] * 2]
        found = pr.audit({"eur": e, "usa": o, "jpn": o}, [row])
        self.assertEqual(len(found), 2)
        self.assertIn("nothing known", found[0])

    def test_a_vote_from_changed_code_does_not_beat_unique_bytes(self):
        # two tables; a function that differs loads the first in Europe and the second in USA
        body = [0xE59F0010, 0xE3A01001, 0xE3A02002, 0xE3A03003]
        e = region("eur", [(0x100, [*body, RET, RET, 0], {24: 0x1000})], [(0x1000, "data", 8), (0x1008, "data", 8)])
        o = region("usa", [(0x100, [*body, 0xE3A0C00C, RET, 0], {24: 0x1008})], [(0x1000, "data", 8), (0x1008, "data", 8)])
        for g in (e, o):
            code = bytearray(g.image["ov000"][1])
            code[0x1000:0x1010] = b"heights!widths!!"
            g.image["ov000"] = 0, bytes(code)
        m = pr.Matcher(e, o)
        self.assertTrue(m.count()["ov000", 0x1000].near["ov000", 0x1008])  # the vote is there, and wrong
        self.assertEqual(m.pairs["ov000", 0x1000], ("ov000", 0x1000))
        self.assertEqual(m.pairs["ov000", 0x1008], ("ov000", 0x1008))
        self.assertNotEqual(m.confidence(("ov000", 0x1000), m.count()), "proven")


if __name__ == "__main__":
    unittest.main()
