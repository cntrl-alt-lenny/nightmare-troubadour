"""tools/match.py must never call a wrong draft a match. The cases come from an independent review of its
first version, which accepted several of them. They need the unpacked game and the compilers, so GitHub skips them."""
from __future__ import annotations

import struct
import sys
import tempfile
import types
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match  # noqa: E402

READY = (ROOT / "extract/eur/arm9/arm9.bin").exists() and (ROOT / "tools/mwccarm/1.2/sp2p3/mwccarm.exe").exists()


def asm(f: match.Func, g: match.Game, changes: dict[int, str], extra: str = "") -> str:
    """The original function as assembly, some words replaced."""
    code = g.code(f)
    words, names = [], set()
    for i in range(0, f.size, 4):
        w, ref = struct.unpack_from("<I", code, i)[0], g.refs.get((f.module, f.addr + i))
        text = f"dcd {w:#010x}"
        if ref:
            name = g.at[ref.modules[0], ref.base]
            names.add(name)
            text = f"dcd {name}" if ref.kind == "load" else f"bl {name}"
        words.append(changes.get(i, text))
    decl = "".join(f"extern void {n}(void);\n" for n in sorted(names) if f"{n}(void)" not in extra)
    return f"{decl}{extra}\nasm void {f.name}(void) {{\n" + "\n".join(words) + "\n}\n"


@unittest.skipUnless(READY, "needs the unpacked game and the compilers")
class MatchTest(unittest.TestCase):
    def setUp(self):
        self.g = match.game("eur")

    def test_a_call_without_a_prototype_does_not_compile(self):
        with tempfile.TemporaryDirectory() as d:
            for source, good in (("int f(void) { return g(1); }\n", False), ("extern int g(int);\nint f(void) { return g(1); }\n", True)):
                path = Path(d) / "f.c"
                path.write_text(source, encoding="utf-8")
                self.assertEqual(bool(match.compile_c(path, match.compiler_of(path), "eur")[0]), good)

    def result(self, func: str, source: str) -> match.Result:
        with tempfile.TemporaryDirectory() as t:
            c = Path(t) / "d.c"
            c.write_text(source)
            obj, msg = match.compile_c(c)
            self.assertTrue(obj, msg)
            return match.compare(self.g, self.g.funcs[func], match.object_functions(obj)[func])

    def check(self, exact: bool, func: str, changes: dict[int, str], extra: str = ""):
        r = self.result(func, asm(self.g.funcs[func], self.g, changes, extra))
        self.assertEqual(r.exact, exact, r.problems)

    def near(self, module: str, addr: int) -> str:
        return self.g.at[module, addr]

    def test_every_original_reference_links_to_the_original_word(self):
        kinds = {"load": 2, "arm_call": 1, "arm_call_thumb": 1}
        for (m, at), ref in self.g.refs.items():
            base, data = self.g.image[m]
            w = struct.unpack_from("<I", data, at - base)[0]
            name = self.g.at.get((ref.modules[0], ref.base), "")
            thumb = name in self.g.funcs and self.g.funcs[name].thumb
            before = 0xEB000000 if w >> 28 == 0xF else w
            self.assertEqual(match.linked(kinds[ref.kind], before, at, ref.base, ref.add, thumb), w, (m, hex(at)))

    def test_unchanged_original(self):
        self.check(True, self.near("main", 0x020553A0), {})
        self.check(True, self.near("ov011", 0x022662D0), {})

    def test_blx_written_out_is_refused(self):
        self.check(False, self.near("main", 0x020553A0), {0x1C: "blx CpuSet"})

    def test_callee_defined_in_the_draft_in_the_wrong_state(self):
        f = self.g.funcs[self.near("main", 0x02049AE4)]
        callee = next(self.g.at["main", self.g.refs["main", f.addr + i].base] for i in range(0, f.size, 4) if ("main", f.addr + i) in self.g.refs)
        self.check(False, f.name, {}, f"#pragma thumb on\nstatic void {callee}(void) {{}}\n#pragma thumb off")

    def test_callee_of_another_overlay_defined_in_the_draft(self):
        self.check(False, self.near("ov011", 0x022662D0), {}, f"static void {self.near('ov000', 0x021B6458)}(void) {{}}")

    def test_neighbour_plus_offset_is_refused(self):
        f, n = self.near("main", 0x02019A88), self.near("main", 0x02096FA9)
        self.assertFalse(self.result(f, f"extern char {n}[]; char *{f}(void) {{ return {n} + 7; }}").exact)
        n = self.near("main", 0x02096FB0)
        self.assertTrue(self.result(f, f"extern char {n}[]; char *{f}(void) {{ return {n}; }}").exact)

    def test_word_only_the_linker_knows(self):
        f = self.near("main", 0x020608D0)
        self.check(False, f, {0x34: "dcd 0x02067bec"})
        self.check(True, f, {0x34: "dcd ARM9_CTOR_START"}, "extern void ARM9_CTOR_START(void);")

    def test_linker_word_defined_in_the_draft(self):
        self.check(False, self.near("main", 0x020608D0), {0x34: "dcd ARM9_CTOR_START"}, "static int ARM9_CTOR_START[1];")

    def test_function_in_place_of_data(self):
        f, n = self.near("main", 0x02019A88), self.near("main", 0x02096FB0)
        self.assertFalse(self.result(f, f"static void {n}(void) {{}} void *{f}(void) {{ return {n}; }}").exact)

    def test_arm_function_with_thumb_bytes(self):
        code = struct.unpack("<I", self.g.code(self.g.funcs["BitUnPack"]))[0]
        self.assertFalse(self.result("BitUnPack", f"asm void BitUnPack(void) {{\ndcd {code:#010x}\n}}").exact)

    def test_string_is_compared_and_reported(self):
        g, f = self.g, None
        for f in g.funcs.values():  # a small function that loads a string
            hits = [(i, g.refs[f.module, f.addr + i]) for i in range(0, f.size, 4) if (f.module, f.addr + i) in g.refs]
            hits = [(i, r) for i, r in hits if r.kind == "load" and r.add == 0 and len(r.modules) == 1 and r.modules[0] in g.image]
            for i, ref in hits:
                base, image = g.image[ref.modules[0]]
                text = image[ref.to - base:].split(b"\0")[0] if 0 <= ref.to - base < len(image) else b""
                if f.size < 400 and not f.thumb and 6 < len(text) < 40 and all(32 < c < 127 and c not in b'"\\%' for c in text):
                    for word, exact in ((text.decode(), True), ("X" + text.decode()[1:], False)):
                        r = self.result(f.name, asm(f, g, {i: "dcd msg"}, f'static const char msg_[] = "{word}";').replace("dcd msg", "dcd msg_"))
                        self.assertFalse(r.exact)  # a chosen name still has to be the original's
                        o = match.ObjFunc(f.name, g.code(f), {i: (2, "@5", 0)}, False, {"@5": "data"}, {"@5": word.encode() + b"\0"})
                        found: dict = {}
                        self.assertEqual(match._reference(g, f, o, i, {}, found) == "", exact)
                        self.assertEqual(found, {"@5": (ref.modules[0], ref.to, len(text) + 1)} if exact else {})
                    return
        self.fail("no function with a string found")

    def test_data_defined_in_the_draft_must_hold_the_original_bytes(self):
        f, n = self.near("main", 0x02019A88), self.near("main", 0x02096FB0)  # n is in .bss: nothing to compare with
        for kind in ("static int", "int"):
            for value in ("", " = 123"):
                r = self.result(f, f"{kind} {n}{value}; void *{f}(void) {{ return &{n}; }}")
                self.assertFalse(r.exact, (kind, value))

    def test_one_object_cannot_lie_at_two_places(self):
        g = types.SimpleNamespace(image={"m": (0, b"abc\0abc\0")}, at={})
        o = match.ObjFunc("f", b"", {}, False, {}, {"@5": b"abc\0", "@7": b"abc\0"})
        owned: dict = {}  # shared by the functions of one file
        self.assertEqual(match._own(g, o, "@5", "m", 0, owned), "")
        self.assertEqual(match._own(g, o, "@5", "m", 0, owned), "")
        self.assertIn("one object", match._own(g, o, "@5", "m", 4, owned))
        self.assertIn("two objects", match._own(g, o, "@7", "m", 0, owned))
        self.assertEqual(match._own(g, o, "@7", "m", 4, owned), "")
        self.assertEqual(owned, {"@5": ("m", 0, 4), "@7": ("m", 4, 4)})

    def test_the_flags_are_those_of_the_build(self):
        self.assertEqual(sorted([*match.FLAGS, "-sym", "on"]), sorted(f for x in match.CC_FLAGS for f in x.split()))

    def test_raw_address_for_a_name(self):
        self.check(False, self.near("main", 0x020553A0), {0x38: "dcd 0x021b6320"})


class LinkedTest(unittest.TestCase):
    def test_thumb_pointer_has_its_low_bit_set(self):
        self.assertEqual(match.linked(2, 0, 0x02000000, 0x0200000C, 0, True), 0x0200000D)

    def test_unknown_types_are_refused(self):
        self.assertIsNone(match.linked(1, 0xFA000000, 0x02000000, 0x02000010, 0, True))
        self.assertIsNone(match.linked(3, 0, 0, 0, 0, False))


if __name__ == "__main__":
    unittest.main()
