"""tools/signatures.py on small pieces of machine code, and tools/check_signatures.py on small pieces of C."""
import struct
import sys
from pathlib import Path
from types import SimpleNamespace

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
            if isinstance(w, str):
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
    assert (f["wrapper"].args, f["wrapper"].sure_args) == (3, "proven")
    assert (f["wrapper"].returns, f["wrapper"].sure_returns) == ("value", "proven")
    assert f["leaf"].pointers == f["wrapper"].pointers == {2}


def test_saving_a_register_is_no_read_and_nobody_uses_the_result():
    f = solve(callee=[0xE92D400F, 0xE8BD400F, RET],  # push {r0-r3, lr}; pop {r0-r3, lr}
              caller=[PUSH, "callee", number(0, 0), POP, RET])
    assert f["callee"].args == 0
    assert f["callee"].returns != "value"
    assert (f["caller"].returns, f["caller"].sure_returns) == ("value", "proven")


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
    assert (f["stub"].args, f["stub"].sure_args) == (2, "proven")


def test_what_a_call_leaves_undefined_is_an_upper_limit():
    f = solve(stub=[RET], other=[RET],
              caller=[PUSH, "other", number(0, 5), "stub", POP, RET])
    assert (f["stub"].args, f["stub"].most) == (1, 1)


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
    assert f["wait"].sure_returns != "proven"


def test_an_address_for_one_caller_and_a_number_for_another_is_not_called_an_address():
    callers = {"one": [PUSH, 0xE28D0004, "either", POP, RET], "two": [PUSH, number(0, 7), "either", POP, RET]}  # add r0, sp, #4
    assert solve(either=[load(0, 0), RET], one=callers["one"])["either"].pointers == {1}
    assert solve(either=[load(0, 0), RET], **callers)["either"].pointers == frozenset()


def test_moving_an_address_on_is_no_result():
    f = solve(copy=[0xE8B0100C, 0xE2800004, RET])  # ldm r0!, {r2, r3, ip}; add r0, r0, #4
    assert f["copy"].sure_returns != "proven"


def test_the_table_reads_back(tmp_path):
    f = solve(leaf=[load(0, 1), RET], user=[PUSH, "leaf", load(0, 0), POP, RET])
    p = tmp_path / "t.tsv"
    p.write_text(signatures.table(f), encoding="utf-8")
    assert signatures.read_table(p) == f


# ---- the check ----
def fact(args=0, returns="?", pointers=(), most=None, sure="proven", likely=None, rp=False):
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
    facts = signatures.read_table(root / "config/eur/signatures.tsv")
    assert len(facts) > 6000
    assert facts["memcpy"].args == 3
