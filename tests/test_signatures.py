"""tools/signatures.py on small pieces of machine code, and tools/check_signatures.py on small pieces of C."""
import struct
import sys
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import check_call_mismatches as calls  # noqa: E402
import check_signatures as check  # noqa: E402
import match  # noqa: E402
import signatures  # noqa: E402

PUSH, POP, RET = 0xE92D4010, 0xE8BD4010, 0xE12FFF1E  # push {r4, lr}; pop {r4, lr}; bx lr
BASE = 0x02000000


def mov(to, source):
    return 0xE1A00000 | to << 12 | source


def number(to, value, condition=14):
    return condition << 28 | 0x03A00000 | to << 12 | value


def load(to, address, offset=0):
    return 0xE5900000 | address << 16 | to << 12 | offset


def store(register, address, offset=0):
    return 0xE5800000 | address << 16 | register << 12 | offset


def compare(register, value=0):
    return 0xE3500000 | register << 16 | value


def solve(**functions):
    """Each function is a list of words; the name of another function stands for a call of it."""
    pytest.importorskip("capstone")
    at, image, refs, places = BASE, b"", {}, {}
    for name, words in functions.items():
        places[name] = at
        at += 4 * len(words)
    for name, words in functions.items():
        for i, w in enumerate(words):
            here = places[name] + 4 * i
            if isinstance(w, tuple):  # ("address of", name) in a pool
                refs["main", here] = match.Ref("load", places[w[1]], ("main",), places[w[1]])
                w = places[w[1]]
            elif isinstance(w, str):
                refs["main", here] = match.Ref("arm_call", places[w], ("main",), places[w])
                w = 0xEB000000 | (places[w] - here - 8) >> 2 & 0xFFFFFF
            image += struct.pack("<I", w)
    funcs = {n: match.Func(n, "main", places[n], 4 * len(w), False) for n, w in functions.items()}
    g = SimpleNamespace(funcs=funcs, refs=refs, consts={}, at={("main", a): n for n, a in places.items()},
                        code=lambda f: image[f.addr - BASE:f.addr - BASE + f.size])
    d = signatures.Decoder()
    return signatures.solve({n: signatures.analyse(g, f, d) for n, f in funcs.items()})[0]


def test_a_wrapper_inherits_arguments_and_result():
    f = solve(leaf=[load(0, 1), 0xE0800002, RET],  # ldr r0, [r1]; add r0, r0, r2
              wrapper=[PUSH, "leaf", POP, RET],
              caller=[PUSH, number(0, 1), number(1, 0), number(2, 3), "wrapper", compare(0), number(0, 1, 0), number(0, 0, 1), POP, RET])
    assert (f["wrapper"].args, f["wrapper"].sure_args) == (3, "strong")
    assert (f["wrapper"].returns, f["wrapper"].sure_returns) == ("value", "strong")
    assert f["leaf"].pointers == f["wrapper"].pointers == {2}


def test_saving_a_register_is_no_read_and_nobody_uses_the_result():
    f = solve(callee=[0xE92D400F, 0xE8BD400F, RET],  # push {r0-r3, lr}; pop {r0-r3, lr}
              caller=[PUSH, "callee", number(0, 0), POP, RET])
    assert f["callee"].args == 0
    assert f["callee"].returns != "value"
    assert (f["caller"].returns, f["caller"].sure_returns) == ("value", "strong")


def test_moveq_and_movne_are_one_assignment():
    f = solve(callee=[load(0, 0), RET],
              caller=[PUSH, load(4, 1), compare(4), number(0, 1, 0), number(0, 0, 1), "callee", POP, RET])
    assert f["caller"].args == 2  # r1 is read, and r0 only below it
    assert "reads r0" not in str(f["caller"])
    one_sided = solve(callee=[load(0, 0), RET],
                      caller=[PUSH, load(4, 1), compare(4), number(0, 0, 0), "callee", POP, RET])
    assert one_sided["caller"].pointers == {1, 2}


def test_an_unused_argument_that_a_caller_sets_counts():
    f = solve(stub=[number(0, 1), RET],
              caller=[PUSH, number(0, 5), number(1, 6), "stub", POP, RET])
    assert (f["stub"].args, f["stub"].likely_args, f["stub"].sure_args) == (0, 2, "likely")


def test_what_a_call_leaves_undefined_is_an_upper_limit():
    f = solve(stub=[RET], other=[RET],
              caller=[PUSH, "other", number(0, 5), "stub", POP, RET])
    assert (f["stub"].likely_args, f["stub"].most) == (1, 1)


def test_a_result_left_over_by_accident_is_no_result():
    f = solve(nothing=[store(1, 0), RET],
              caller=[PUSH, mov(4, 1), "nothing", mov(0, 4), POP, RET])
    assert f["nothing"].returns == "void"


def test_stack_arguments_are_counted_above_the_frame():
    f = solve(five=[PUSH, load(0, 13, 8), POP, RET], own=[PUSH, load(0, 13, 4), POP, RET])
    assert f["five"].args == 5
    assert f["own"].args == 0


def test_a_register_read_after_the_waiting_reads_of_hardware_is_not_a_result():
    f = solve(wait=[0xE3A00301, load(0, 0, 0xB0), RET])  # mov r0, #0x4000000; ldr r0, [r0, #0xb0]
    assert f["wait"].sure_returns != "strong"


def test_an_address_for_one_caller_and_a_number_for_another_is_not_called_an_address():
    callers = {"one": [PUSH, 0xE28D0004, "either", POP, RET], "two": [PUSH, number(0, 7), "either", POP, RET]}  # add r0, sp, #4
    assert solve(either=[load(0, 0), RET], one=callers["one"])["either"].pointers == {1}
    assert solve(either=[load(0, 0), RET], **callers)["either"].pointers == frozenset()


def test_moving_an_address_on_is_no_result():
    f = solve(copy=[0xE8B0100C, 0xE2800004, RET])  # ldm r0!, {r2, r3, ip}; add r0, r0, #4
    assert f["copy"].sure_returns != "strong"


def test_the_table_reads_back(tmp_path):
    f = solve(leaf=[load(0, 1), RET], user=[PUSH, "leaf", load(0, 0), POP, RET])
    p = tmp_path / "t.tsv"
    p.write_text(signatures.table(f), encoding="utf-8")
    assert signatures.read_table(p) == f


# ---- the check ----
def fact(args=0, returns="?", pointers=(), most=None, sure="strong", likely=None, rp=False):
    return signatures.Fact(args, args if likely is None else likely, most, returns, sure, sure, frozenset(pointers), rp, False)


def kinds(c, facts, **more):
    sources = calls.prepare({"src/main/a.c": c.encode(), **{k.replace("_h", ".h"): v.encode() for k, v in more.items()}})
    return sorted((f.function, f.kind, f.role) for f in check.findings(sources, facts, {"src/main/a.c"}))


def test_a_lost_result_and_lost_arguments_are_found():
    facts = {"f": fact(2, "value"), "g": fact(2, "value")}
    assert kinds("extern void g(void);\nvoid f(void) { g(); }\n", facts) == [
        ("f", "arguments", "definition"), ("f", "result", "definition"), ("g", "arguments", "declaration"), ("g", "result", "declaration")]
    assert kinds("extern int g(int a, int b);\nint f(int a, int b) { return g(a, b); }\n", facts) == []


def test_what_is_honest_is_left_alone():
    facts = {"f": fact(1, "void", sure="likely"), "g": fact(1, "value")}
    assert kinds("extern int g(int a);\nint f(int a, int unused) { g(a); return 0; }\n", facts) == []


def test_a_64_bit_argument_is_two_words_and_a_half_result_is_found():
    facts = {"f": fact(3, "value64")}
    assert kinds("long long f(long long a, int b) { return a + b; }\n", facts) == []
    assert kinds("int f(long long a, int b) { return a + b; }\n", facts) == [("f", "half", "definition")]


def test_an_address_declared_as_a_number_also_through_a_typedef():
    facts = {"f": fact(2, "value", pointers=[2], rp=True)}
    more = {"include/t_h": "typedef unsigned int u32;\ntypedef struct Node { int x; } Node;\ntypedef Node *NodePtr;\n"}
    assert kinds("u32 f(int a, u32 b) { return a; }\n", facts, **more) == [("f", "number", "definition")] * 2
    assert kinds("Node *f(int a, NodePtr b) { return b; }\n", facts, **more) == []


def test_an_open_list_is_found_and_unknown_sizes_are_not_judged():
    facts = {"f": fact(3)}
    assert kinds("extern void f();\n", facts) == [("f", "open list", "declaration")]
    assert kinds("struct S { int a, b; };\nextern void f(struct S s, int c);\n", facts) == []


def test_likely_facts_are_marked():
    s = check.shape("void", [], {})
    assert [sure for *_, sure in check.compare(s, fact(1, "value", sure="likely"))] == [False, False]


def test_the_committed_table_can_be_read():
    root = Path(__file__).resolve().parents[1]
    facts = check.region_table(root / "config/eur/signatures.tsv")
    assert len(facts) > 6000
    assert facts["memcpy"].args == 3


# ---- what can fool a reading of machine code: none of these is a strong fact ----
def certain(c, facts):
    sources = calls.prepare({"src/main/a.c": c.encode()})
    return [f.kind for f in check.findings(sources, facts, {"src/main/a.c"}) if f.sure]


def test_a_word_cannot_hold_a_wide_result():
    facts = {"f": fact(returns="value64")}
    for result in ("int", "Word", "union Byte"):
        types = "typedef struct { int x; } Word;\nunion Byte { char x; };\n"
        assert certain(types + f"extern {result} f(void);\n", facts) == ["half"], result
    for body in ("Unknown x;", "int x, y;"):
        assert kinds(f"struct S {{ {body} }};\nextern struct S f(void);\n", facts) == []


def test_half_result_through_typedefs():
    facts = {"f": fact(returns="value64")}
    for body, expected in (("int x;", ["half"]), ("int x, y;", []), ("Unknown x;", [])):
        types = f"typedef struct {{ {body} }} W;\ntypedef W W2;\ntypedef W2 W3;\n"
        for alias in ("W2", "W3"):
            assert certain(types + f"extern {alias} f(void);\n", facts) == expected


ROW = "f\t1\tvalue64\tstrong strong\tp1"
BAD_TABLES = {
    "duplicate": [ROW, "f\t?\t?\tunknown unknown\t"],
    "missing": [],
    "unexpected": [ROW, ROW.replace("f\t", "data\t")],
    "wrong name": [ROW.replace("f\t", "g\t")],
    "arguments": [ROW.replace("1\t", "-1\t")],
    "range": [ROW.replace("1\t", "2..1\t")],
    "result": [ROW.replace("value64", "value32")],
    "argument confidence": [ROW.replace("strong strong", "sure strong")],
    "result confidence": [ROW.replace("strong strong", "strong sure")],
    "unknown count": [ROW.replace("1\t", "?\t").replace("p1", "")],
    "unknown result": [ROW.replace("value64", "?")],
    "note": [ROW.replace("p1", "typo")],
    "pointer": [ROW.replace("p1", "p2")],
    "maximum": [ROW.replace("p1", "max=-1")],
}


@pytest.mark.parametrize("case", BAD_TABLES)
def test_offline_check_rejects_bad_tables(tmp_path, case):
    region = tmp_path / "config/eur"
    overlay = region / "arm9/overlays/ov001"
    overlay.mkdir(parents=True)
    (region / "arm9/symbols.txt").write_text("data kind:bss addr:0x02000000\n")
    (overlay / "symbols.txt").write_text("f kind:function(arm,size=0x4) addr:0x02100000\n")
    path = region / "signatures.tsv"
    with patch.object(check, "ROOT", tmp_path), patch.object(calls, "read_sources", return_value={}), \
            patch.object(sys, "argv", ["check_signatures.py", "--version", "eur"]):
        path.write_text(signatures.HEADER + "\n" + ROW + "\n")
        assert check.main() == 0
        path.write_text("\n".join([signatures.HEADER, *BAD_TABLES[case]]) + "\n")
        assert check.main() == 2, case


def test_a_discarded_volatile_read_is_neither_a_result_nor_an_argument():
    f = solve(f=[load(0, 1), RET])
    assert certain("void f(int x, volatile int *p) { (void)*p; }\n", f) == []
    assert (f["f"].returns, f["f"].sure_returns) == ("value", "likely")
    f = solve(f=[RET], caller=[PUSH, load(3, 0), "f", POP, RET])
    assert certain("void f(void) {}\n", f) == []
    assert (f["f"].args, f["f"].likely_args, f["f"].sure_args) == (0, 4, "likely")


def test_a_loaded_result_that_a_caller_uses_is_strong():
    f = solve(f=[load(0, 0), RET], caller=[PUSH, "f", store(0, 0), POP, RET])
    assert (f["f"].returns, f["f"].sure_returns) == ("value", "strong")
    assert certain("void f(int *p) { *p; }\n", f) == ["result"]


def test_two_functions_that_set_an_ignored_argument_agree():
    one = [PUSH, number(0, 5), "stub", POP, RET]
    assert solve(stub=[RET], a=one)["stub"].sure_args == "likely"
    f = solve(stub=[RET], a=one, b=one)["stub"]
    assert (f.args, f.sure_args) == (1, "strong")


def test_the_end_of_a_local_array_is_no_stack_argument():
    f = solve(f=[0xE24DD008, 0xE28D1008, 0xE1510000, number(0, 1, 0), number(0, 0, 1), 0xE28DD008, RET])  # sub sp, #8; add r1, sp, #8; cmp r1, r0
    assert certain("int f(char *p) { char a[8]; return a + 8 == p; }\n", f) == []
    assert f["f"].args == 1
    read = solve(f=[0xE28D1000, load(0, 1), RET])  # add r1, sp, #0; ldr r0, [r1]
    assert read["f"].args == 5


def test_a_padding_register_on_the_stack_is_no_argument():
    f = solve(leaf=[store(1, 0), RET], f=[0xE92D4008, 0xE28D0000, "leaf", load(0, 13), 0xE8BD4008, RET])  # push {r3, lr}; add r0, sp, #0
    assert f["f"].likely_args < 4


def test_a_number_that_looks_like_a_hardware_address_is_no_address():
    f = solve(f=[0xE3A00301, RET])  # mov r0, #0x4000000
    assert certain("unsigned f(void) { return 1u << 26; }\n", f) == []
    assert (f["f"].returns, f["f"].sure_returns, f["f"].pointer_result) == ("value", "strong", False)


# add r1, r1, #0x04000000 and so on: registers, palettes, video memory, sprites
@pytest.mark.parametrize("bank, add", [(4, 0xE2811301), (5, 0xE2811405), (6, 0xE2811406), (7, 0xE2811407)])
def test_an_offset_added_to_hardware_memory_is_no_address(bank, add):
    f = solve(leaf=[load(0, 1), RET], f=[PUSH, add, "leaf", POP, RET])
    assert certain(f"int f(int unused, int offset) {{ return leaf(unused, (void *)(({bank} << 24) + offset)); }}\n", f) == []


def test_a_small_structure_comes_back_in_r0():
    word = "typedef struct { int x; } Word;\n"
    assert certain(word + "Word f(int *p) { Word a = {*p}; return a; }\n", solve(f=[load(0, 0), RET])) == []
    assert certain(word + "Word f(int x, int *p) { Word a = {*p}; return a; }\n", solve(f=[load(0, 1), RET])) == []
    facts = {"f": fact(3, "value", pointers=[2])}
    for body, wrong in (("char a; short b;", ["arguments", "number"]), ("char a; short b; char c;", []), ("short a[2];", ["arguments", "number"]), ("Unknown a;", [])):
        assert certain(f"struct S {{ {body} }};\nstruct S f(int *p, int b);\n", facts) == wrong, body


def test_a_variable_list_can_supply_the_missing_arguments():
    f = solve(f=[0xE0810000, RET])  # add r0, r1, r0
    assert certain("extern int f(int x, ...);\n", f) == []
    assert certain("extern int f(int x);\n", f) == ["arguments"]


def test_the_shift_count_is_read():
    f = solve(f=[load(1, 0, 0), 0xE1130012, 0x15812000, RET])["f"]  # tst r3, r2, lsl r0
    assert f.args == 4
    assert solve(f=[0xE1A00211, RET])["f"].args == 3  # mov r0, r1, lsl r2
    f = solve(f=[number(1, 0), 0xE1130011, number(0, 1, 0), number(0, 2, 1), RET])["f"]  # tst r3, r1, lsl r0
    assert (f.args, f.sure_args) == (4, "strong")
    only = signatures.Decoder().op(struct.pack("<I", 0xE1130011), 0, False)
    assert set(only.reads) == {0, 1, 3}


def test_only_an_unshifted_eor_with_itself_reads_nothing():
    assert solve(f=[0xE0200080, RET])["f"].args == 1  # eor r0, r0, r0, lsl #1
    assert solve(f=[0xE0200000, RET])["f"].args == 0


def test_a_continuation_in_lr_takes_no_arguments():
    funcs = dict(go=[load(14, 15, 0), 0xE12FFF10, ("address of", "after")], after=[load(1, 13, 4), store(1, 2), 0xE99D000F, RET])  # ldr lr, =after; bx r0
    f = solve(**funcs)
    assert f["after"].sure_args == f["after"].sure_returns == "unknown"
    assert (f["after"].args, f["after"].note) == (0, "continuation")
    assert f["go"].args == 1


def test_ldmib_and_ldm_read_the_words_that_they_name():
    assert solve(f=[0xE99D0003, RET])["f"].args == 7  # ldmib sp, {r0, r1}: the second and third word
    assert solve(f=[0xE89D0003, RET])["f"].args == 6  # ldm sp, {r0, r1}


def test_both_result_registers_that_a_caller_reads_are_reported():
    user = [PUSH, "wrapper", store(0, 4), store(1, 4, 4), POP, RET]
    f = solve(wrapper=["inner", RET], inner=[0xE12FFF13], user=user)  # bx r3: nothing shows what sets r1
    assert f["wrapper"].returns == "value64"
    assert kinds("extern int wrapper(int a, int b, int c, int d);\n", f) == [("wrapper", "half", "declaration")]


def test_a_likely_fact_gives_no_certain_finding():
    _, f = signatures.parse_row("f\t2\t?\tlikely unknown\tmax=1 fewer-given")
    assert [x for x in check.compare(check.Shape("number", (), True), f) if x[2]] == []
    f = fact(1, pointers=[2], likely=2)
    assert [x[2] for x in check.compare(check.Shape("void", ("number", "number")), f)] == [False]


def test_two_members_in_one_declaration_are_two_members():
    names = calls.typedefs("")
    sizes = check.structure_sizes("typedef struct { int x, y; } Point; struct Small { short a, b; }; struct Ends { char *from, *to; }; struct Mixed { char a, b[3]; };", names, {})
    assert sizes == {"Point": 8, "Small": 4, "Ends": 8, "Mixed": 4}


def test_a_callback_with_a_comma_in_its_list_has_no_guessed_size():
    assert check.structure_sizes("struct A { int (*f)(int, int); };", {}, {}) == {"A": None}
