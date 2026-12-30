#!/usr/bin/env python3
"""signatures.py: how many arguments each function takes and whether it returns something, read
from the ORIGINAL machine code. The bytes of a matching C file cannot show a lost argument or a
lost result; this can.

    python tools/signatures.py eur                     # a summary
    python tools/signatures.py eur func_02001234 ...   # the facts of some functions, with their reasons
    python tools/signatures.py eur --write FILE        # the table of all functions
    python tools/signatures.py eur --write             # the same as config/eur/signatures.tsv
    python tools/signatures.py eur --write FILE --why --root DIR   # with reasons, and the names of another working copy
    python tools/signatures.py eur --check             # is the committed table up to date?

Columns: func, args, returns, confidence, note.
  args     "2" at least two words of arguments; "2..3" the third is likely; "?" nothing is known.
           A word is r0, r1, r2, r3, then the stack: a 64-bit argument is two, and so is the hidden
           address through which a function returns a structure (one word, the first).
  returns  value (r0), value64 (r0 and r1), void, or "?"
  confidence  of the arguments, then of the result: strong, likely or unknown (see below)
  note     p1, p2 .. "pointer arguments"; rp "the result is a pointer"; max=n "a caller leaves
           the register of argument n+1 undefined, so there are at most n"; dots "a variable list follows these
           arguments"; continuation "it is returned to through lr, not called: its registers are no arguments"

How it is known. Every register carries, along every path, the place that wrote it last, separately
for each state of the flags, so `moveq`/`movne` pairs count as one assignment. Then:
  * an argument is what the function reads before it writes it, or what reaches the same register of
    a call whose target needs it (repeated until nothing changes). Pushing a register is no read;
  * a value that a caller puts into r0-r3 and that nothing but the call can use speaks for an argument
    too, also if the function ignores it: the compiler never leaves a dead assignment behind;
  * a result is what a caller reads from r0 after the call, gives to a call that needs it, or returns
    to a caller that does; also what a function puts into r0 when nothing but the return can use it;
  * "void" is only ever likely: nobody uses r0 and one path leaves it as it came.

What "strong" rests on. It is no proof, for machine code does not hold the declaration:
  * arguments: the function itself, or one it calls, reads them; or two functions that call it each
    compute one (not load it) for this call alone;
  * result: a caller uses it and the function sets r0 on every path; or the function computes it (no
    load) for nothing but the return;
  * 64 bits: a caller uses r1 as well, and the function sets it on every path.
Everything else is likely. What can still fool "strong": assembly written by hand, which obeys no
calling convention; a function that reads a register it was never given (the original has a mistake
in it); a call whose target was read wrongly. What is never called strong because it looks the same
as something else: a load that nothing uses (a discarded read of a volatile object), the address one
past a local array (the same as that of the first stack argument), a number such as 0x04000000.
Calls through pointers have no known target: what reaches them says nothing for certain.
"""
from __future__ import annotations

import argparse
import collections
import functools
import re
import struct
import sys
from pathlib import Path
from typing import NamedTuple

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
HEADER = "func\targs\treturns\tconfidence\tnote"
ALL = 0xFFFF  # one bit for each of the 16 states of N, Z, C, V
R0, R1, JUNK = 1, 2, 3  # who wrote a register: 4 * offset of the instruction + 0, or + one of these after a call
DATA, HARDWARE, NUMBER = -99, -98, -97  # the address of something the game names or of a local; of a hardware register; no address


def _conditions() -> list[int]:
    tests = [lambda n, z, c, v: z, lambda n, z, c, v: c, lambda n, z, c, v: n, lambda n, z, c, v: v,
             lambda n, z, c, v: c and not z, lambda n, z, c, v: n == v, lambda n, z, c, v: not z and n == v, lambda n, z, c, v: True]
    out = []
    for t in tests:
        yes = sum(1 << i for i in range(16) if t(i >> 3 & 1, i >> 2 & 1, i >> 1 & 1, i & 1))
        out += [yes, ALL & ~yes]
    return out[:15] + [ALL]


COND = _conditions()  # by the four condition bits of an ARM instruction


class Op(NamedTuple):
    """One instruction, as far as registers go."""
    kind: str  # plain, mov, add, round (bic #3), load, store, push, call, icall, jump, table, end, sp, const, frame
    size: int
    cond: int
    reads: tuple[int, ...] = ()
    writes: tuple[int, ...] = ()
    flags: bool = False
    a: int = -1  # mov, add: the source; load, store: the base; jump, call: the target
    b: int = 0  # add, const: the number; frame: 1 or -1 times the register `a`; load, store: the offset; push, sp: how far sp moves
    sure: bool = False  # load, store: `a` is certainly the address
    index: int = -1  # a register that is multiplied by an element's size and added to an address


class Site(NamedTuple):
    at: int
    callee: str | None  # None: through a pointer
    tail: bool
    args: tuple[dict, dict, dict, dict]  # what r0-r3 hold: (writer, root) pairs


class Body(NamedTuple):
    """What the code of one function shows by itself."""
    reads: frozenset[int]  # arguments 0-3 it reads
    stack: int  # words of stack arguments it reads
    beyond: int  # the same with the addresses it only forms: that one may be the end of a local array
    dots: int  # arguments before the `...`; 0: it takes no variable list
    sites: tuple[Site, ...]
    returns: tuple[tuple[dict, dict], ...]  # r0 and r1 at each return
    used: frozenset[int]  # call results (4 * offset + R0 or R1) it reads
    lone: dict[int, str]  # assignments that only one call or a return can use: writer -> "return" or "<offset>.<register>"
    deref: frozenset[int]  # roots used as an address: -1..-4 arguments, call results
    odd: str = ""
    index: frozenset[int] = frozenset()  # roots used as the number of an element: no address, or not always one
    loaded: frozenset[int] = frozenset()  # those of `lone` that are loads: perhaps a volatile read whose value is thrown away
    resumes: frozenset[str] = frozenset()  # functions that it puts into lr for somebody to return to


class Fact(NamedTuple):
    args: int  # strong, if sure_args is
    likely_args: int
    most: int | None  # no more than these, because some caller leaves the next register undefined
    returns: str  # value, value64, void or ?
    sure_args: str
    sure_returns: str
    pointers: frozenset[int]  # 1-based
    pointer_result: bool
    dots: bool
    note: str = ""  # what is odd about the code; fewer-given and not-always-set: the facts do not agree

    def count(self) -> str:
        return "?" if self.sure_args == "unknown" else str(self.args) if self.args == self.likely_args else f"{self.args}..{self.likely_args}"

    def row(self, name: str, why: str = "") -> str:
        args = self.count()
        notes = [f"p{i}" for i in sorted(self.pointers)] + ["rp"] * self.pointer_result + ["dots"] * self.dots
        notes += [f"max={self.most}"] * (self.most is not None) + [self.note] * bool(self.note)
        return "\t".join((name, args, self.returns, f"{self.sure_args} {self.sure_returns}", " ".join(notes) + (f" | {why}" if why else "")))

    def words(self) -> str:
        """For people and for the agents that write drafts."""
        n = self.count()
        out = ["arguments unknown" if n == "?" else "no arguments" if n == "0" else f"{n} argument{'s' * (n != '1')}" + ", then a variable list" * self.dots]
        if self.sure_args != "strong" and n != "?":
            out[0] = "probably " + out[0]
        if self.pointers:
            out.append(f"argument{'s' * (len(self.pointers) > 1)} {', '.join(map(str, sorted(self.pointers)))} {'are addresses' if len(self.pointers) > 1 else 'is an address'}")
        result = {"value": "returns an address" if self.pointer_result else "returns a value", "value64": "returns 64 bits", "void": "returns nothing", "?": "result: not known"}[self.returns]
        out.append(result if self.sure_returns == "strong" or self.returns == "?" else "probably " + result)
        return "; ".join(x for x in out if x != "arguments unknown" or self.returns == "?")


def short(reasons: list[str]) -> str:
    """The reasons that matter when a declaration is wrong: the last argument, the addresses, the result."""
    first = [x for x in reasons if x.startswith("argument") and ": " in x and " is an address" not in x and not x.endswith("(likely)")][-1:]
    return "; ".join(first + [x.split("; r0 set")[0].split("; r0 not set")[0] for x in reasons if " is an address: " in x or x.startswith("result: ") and not x.startswith("result: r0") and "a call through" not in x])


CONFIDENCE = {"strong", "likely", "unknown"}
NOTES = {"continuation", "fewer-given", "not-always-set", "runs_on_past_its_end",
         "code_that_cannot_be_read", "calls_something_without_a_name"}


def parse_row(line: str) -> tuple[str, Fact]:
    name, args, returns, sure, note = line.rstrip("\r\n").split("\t")
    a, r = sure.split()
    if not name or a not in CONFIDENCE or r not in CONFIDENCE:
        raise ValueError("invalid name or confidence")
    if returns not in {"?", "void", "value", "value64"} or (returns == "?" and r != "unknown"):
        raise ValueError(f"invalid result {returns} ({r})")
    if (args == "?") != (a == "unknown") or not re.fullmatch(r"\?|[0-9]+(?:\.\.[0-9]+)?", args):
        raise ValueError(f"invalid argument count {args} ({a})")
    lo, _, hi = args.partition("..")
    low = 0 if lo == "?" else int(lo)
    high = int(hi) if hi else low
    if hi and high <= low:
        raise ValueError(f"invalid argument range {args}")
    words = note.partition(" | ")[0].split()
    pointers, other, most = set(), [], None
    for word in words:
        if re.fullmatch(r"p[1-9][0-9]*", word) and int(word[1:]) <= min(4, high):
            pointers.add(int(word[1:]))
        elif re.fullmatch(r"max=[0-3]", word) and most is None:
            most = int(word[4:])
        elif word in NOTES:
            other.append(word)
        elif word != "dots" and not (word == "rp" and returns == "value"):
            raise ValueError(f"invalid note {word}")
    if len(set(words)) != len(words):
        raise ValueError("repeated note")
    return name, Fact(low, high, most, returns, a, r, frozenset(pointers),
                      "rp" in words, "dots" in words, " ".join(other))


def read_table(path: Path) -> dict[str, Fact]:
    head, *lines = path.read_text(encoding="utf-8").splitlines()
    if head != HEADER:
        raise ValueError(f"{path.name}: the first line is not the header that signatures.py writes")
    facts = {}
    for number, line in enumerate(lines, 2):
        try:
            name, fact = parse_row(line)
            if name in facts:
                raise ValueError(f"duplicate function {name}")
        except ValueError as e:
            raise ValueError(f"{path.name}:{number}: {e}") from e
        facts[name] = fact
    return facts


def read_reasons(path: Path) -> dict[str, str]:
    """What --why adds to the notes."""
    return {line.split("\t")[0]: line.partition(" | ")[2] for line in path.read_text(encoding="utf-8").splitlines()[1:]}


# ---- instructions ----
class Decoder:
    """capstone, asked once for each different instruction word."""

    def __init__(self):
        import capstone
        self.cs, self.known = capstone, {}
        self.md = {t: capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if t else capstone.CS_MODE_ARM) for t in (False, True)}
        for md in self.md.values():
            md.detail = True
        from capstone import arm
        self.arm = arm
        self.num = {getattr(arm, f"ARM_REG_R{i}"): i for i in range(13)} | {arm.ARM_REG_SP: 13, arm.ARM_REG_LR: 14, arm.ARM_REG_PC: 15}

    def op(self, code: bytes, at: int, thumb: bool) -> Op | None:
        """Jumps and calls get their distance from the instruction in `a`, not the target."""
        key = (thumb, code[at:at + 4])
        if key not in self.known:
            self.known[key] = self._op(key[1], thumb)
        return self.known[key]

    def _op(self, raw: bytes, thumb: bool) -> Op | None:
        ins = next(self.md[thumb].disasm(raw, 0x1000000, 1), None)
        if ins is None:
            return None
        arm, num, o = self.arm, self.num, ins.operands
        cc = COND[ins.cc - 1] if 1 <= ins.cc <= 15 else ALL
        got, put = ins.regs_access()
        got = [*got, *(x.shift.value for x in o if x.type == arm.ARM_OP_REG and x.shift.type >= arm.ARM_SFT_ASR_REG)]  # capstone forgets `lsl r0`
        reads = tuple(dict.fromkeys(num[r] for r in got if r in num))
        writes = tuple(dict.fromkeys(num[r] for r in put if r in num))
        if ins.writeback and o:  # capstone forgets the base of `stmdb sp!, {lr}`
            moved = next((num.get(x.mem.base, 99) for x in o if x.type == arm.ARM_OP_MEM), num.get(o[0].reg, 99) if ins.mnemonic[2:3] == "m" else 99)
            writes += (moved,) if moved < 15 and moved not in writes else ()
        flags = ins.update_flags or arm.ARM_REG_CPSR in put
        base = dict(size=ins.size, cond=cc)
        i, m = ins.id, ins.mnemonic
        if i in (arm.ARM_INS_B, arm.ARM_INS_BL, arm.ARM_INS_BLX) and o and o[0].type == arm.ARM_OP_IMM:
            return Op("jump" if i == arm.ARM_INS_B else "call", a=o[0].imm - 0x1000000, **base)
        if i == arm.ARM_INS_BLX:
            return Op("icall", reads=(num[o[0].reg],), **base)
        if i == arm.ARM_INS_BX:
            return Op("end", a=num[o[0].reg], **base)
        if i == arm.ARM_INS_SVC:
            return Op("icall", **base)
        regs = [num.get(x.reg, 99) for x in o if x.type == arm.ARM_OP_REG]
        if 15 in writes:
            if i == arm.ARM_INS_ADD and len(o) == 3 and regs[1:2] == [15] and o[2].shift.value == 2:
                return Op("table", reads=(regs[2],), **base)
            if i in (arm.ARM_INS_POP, arm.ARM_INS_LDM):
                return Op("end", a=14, **base)
            if i == arm.ARM_INS_MOV and regs == [15, 14]:
                return Op("end", a=14, **base)
            return Op("end", reads=tuple(r for r in reads if r < 13), a=99, **base)
        if i in (arm.ARM_INS_PUSH, arm.ARM_INS_STMDB) and (i == arm.ARM_INS_PUSH or regs[0] == 13) and 13 in writes:
            saved = tuple(regs if i == arm.ARM_INS_PUSH else regs[1:])
            return Op("push", reads=saved, b=-4 * len(saved), **base)
        if i == arm.ARM_INS_POP or i == arm.ARM_INS_LDM and regs[0] == 13 and 13 in writes:
            back = tuple(regs if i == arm.ARM_INS_POP else regs[1:])
            return Op("sp", writes=back, b=4 * len(back), **base)
        if m[:3] in ("ldm", "stm") and regs[0] == 13 and 13 in writes:  # `ldmib sp!`: only hand-written code moves the stack like that
            return Op("frame", writes=tuple(regs[1:]) if m[0] == "l" else (), a=15, **base)
        mem = next((x.mem for x in o if x.type == arm.ARM_OP_MEM), None)
        if mem is not None and m[:2] in ("ld", "st"):
            b = num.get(mem.base, 99)
            sure = not mem.index or bool(o[-1].shift.value)
            off = mem.disp if not mem.index else 0
            if b == 13 and 13 in writes:  # str lr, [sp, #-4]!  and  ldr lr, [sp], #4
                step = off or next((x.imm * (-1 if x.subtracted else 1) for x in o if x.type == arm.ARM_OP_IMM), 0)
                if m[0] == "s":
                    return Op("push", reads=(regs[0],), b=step, **base)
                return Op("sp", writes=(regs[0],), b=step, **base)
            size = 8 if ins.mnemonic.startswith(("ldrd", "strd")) else 4
            if b == 13 and size == 4 and not mem.index:
                return Op("load" if m[0] == "l" else "store", reads=reads, writes=writes, a=13, b=off, **base)
            return Op("load" if m[0] == "l" else "store", reads=reads, writes=writes, a=b, b=off, sure=sure, index=num[mem.index] if mem.index and o[-1].shift.value else -1, **base)
        if m[:3] in ("ldm", "stm"):
            return Op("load" if m[0] == "l" else "store", reads=reads, writes=writes, a=regs[0], b={"ib": 4, "da": 4 - 4 * len(regs[1:]), "db": -4 * len(regs[1:])}.get(m[3:5], 0), sure=True, **base)
        if i in (arm.ARM_INS_ADD, arm.ARM_INS_SUB) and not (flags and not thumb) and o[-1].type == arm.ARM_OP_IMM:
            src = regs[1] if len(regs) > 1 else regs[0]
            n = o[-1].imm if i == arm.ARM_INS_ADD else -o[-1].imm
            if regs[0] == 13 == src:
                return Op("sp", b=n, **base)
            return Op("add", reads=(src,), writes=(regs[0],), flags=flags, a=src, b=n, **base)
        if i in (arm.ARM_INS_ADD, arm.ARM_INS_SUB) and regs[:2] == [13, 13] and len(regs) == 3:
            return Op("frame", a=regs[2], b=1 if i == arm.ARM_INS_ADD else -1, **base)
        if i in (arm.ARM_INS_MOV, arm.ARM_INS_MVN) and len(o) == 2 and o[1].type == arm.ARM_OP_IMM:
            return Op("const", writes=(regs[0],), flags=flags, b=(o[1].imm if i == arm.ARM_INS_MOV else ~o[1].imm) & 0xFFFFFFFF, **base)
        if i == arm.ARM_INS_ADD and len(o) == 3 and o[2].type == arm.ARM_OP_REG and 0 < o[2].shift.type < arm.ARM_SFT_ASR_REG and not flags:
            return Op("add", reads=reads, writes=writes, a=regs[1], b=1 << 20, index=regs[2], **base)  # base + (index << n)
        if i == arm.ARM_INS_MOV and len(o) == 2 and o[1].type == arm.ARM_OP_REG and not o[1].shift.type:
            return Op("mov", reads=(regs[1],), writes=(regs[0],), flags=flags, a=regs[1], **base)
        if i == arm.ARM_INS_MRC:  # capstone calls its register read
            return Op("plain", writes=tuple(regs[:1]), **base)
        if i == arm.ARM_INS_BIC and o[-1].type == arm.ARM_OP_IMM and o[-1].imm == 3 and not flags:
            return Op("round", reads=reads, writes=writes, **base)
        if i == arm.ARM_INS_EOR and len(regs) == 3 and regs[1] == regs[2] and not o[2].shift.type:
            reads = ()
        return Op("plain", reads=reads, writes=writes, flags=flags, **base)


# ---- one function ----
def _spread(state: list[dict], cond: int) -> list[dict]:
    """After an instruction that sets the flags where `cond` holds: any flags may follow there."""
    if cond == ALL:
        return [{k: ALL for k in r} for r in state]
    return [{k: (m & ~cond) | (ALL if m & cond else 0) for k, m in r.items()} for r in state]


def _merge(old: list[dict], new: list[dict]) -> bool:
    changed = False
    for o, n in zip(old, new, strict=True):
        for k, m in n.items():
            if m & ~o.get(k, 0):
                o[k] = o.get(k, 0) | m
                changed = True
    return changed


def analyse(g: match.Game, f: match.Func, d: Decoder) -> Body:
    code, refs, base = g.code(f), g.refs, f.addr
    mod = f.module
    start = [{(-1 - r, -1 - r): ALL} for r in range(16)]
    states: dict[int, list[dict]] = {0: start}
    depth: dict[int, int | None] = {0: 0}
    homes: dict[int, int] = {}  # stack slot below the entry -> argument register that was pushed there
    todo, odd = [0], set()
    sites: dict[int, Site] = {}
    returns: dict[int, tuple[dict, dict]] = {}
    seen_reads: dict[int, set[int]] = collections.defaultdict(set)  # writer -> where it is read
    local, deref, index, stack, beyond, dots = set(), set(), set(), 0, 0, 0
    above: dict[int, int] = {}  # writer -> the word above the entry whose address it forms
    loads, resumes = set(), set()
    singles: dict[int, int] = {}  # writer -> its register, for assignments of one register
    numbers: dict[int, int] = {}  # writer -> the constant it writes
    walked: set[int] = set()  # writers that only move an address on
    lr_set: dict[int, int] = {}

    def name_of(at: int, distance: int) -> str | None:
        r = refs.get((mod, base + at))
        if r and r.kind != "load":
            for m in r.modules:
                if (m, r.to) in g.at and g.at[m, r.to] in g.funcs:
                    return g.at[m, r.to]
        n = g.at.get((mod, base + at + distance))
        return n if n in g.funcs else inside(base + at + distance)

    def inside(address: int) -> str | None:  # the runtime's own assembly runs on into the next function
        if 0 <= address - base < len(code):
            return None
        return next((x.name for x in g.funcs.values() if x.module == mod and x.addr <= address < x.addr + x.size), None)

    def pool_at(at: int, op: Op) -> int:
        return ((base + at + (4 if f.thumb else 8)) & ~3) + op.b - base

    def pool(at: int, op: Op) -> match.Ref | None:
        return refs.get((mod, base + pool_at(at, op))) if op.a == 15 else None

    def named(writer: int) -> str | None:
        """The function whose address this instruction loads."""
        r = pool(writer // 4, op) if writer >= 0 and not writer % 4 and (op := d.op(code, writer // 4, f.thumb)) and op.kind == "load" else None
        return next((g.at[m, r.to] for m in r.modules if g.at.get((m, r.to)) in g.funcs), None) if r else None

    def variable_list(at: int, register: int) -> bool:  # va_start rounds the address of the last named argument down, then adds 4
        for _ in range(12):
            op = d.op(code, at, f.thumb) if at < len(code) else None
            if op is None or op.kind == "round" and op.reads == (register,):
                return op is not None
            if register in op.writes:
                return False
            at += op.size
        return False

    def read(state: list[dict], c: int, at: int, r: int, as_address: bool = False) -> None:
        nonlocal stack
        for (w, root), m in state[r].items():
            if m & c:
                seen_reads[w].add(at)
                if -4 <= w < 0:
                    local.add(-1 - w)
                if as_address and w in above:
                    stack = max(stack, above[w])
                if as_address and root is not None:
                    deref.add(root)

    def write(state: list[dict], c: int, r: int, w: int, roots: dict | None = None) -> None:
        new = {k: m & ~c for k, m in state[r].items() if m & ~c}
        for root, m in (roots or {None: c}).items():
            new[w, root] = new.get((w, root), 0) | m
        state[r] = new

    def roots(state: list[dict], c: int, r: int) -> dict:
        out: dict = {}
        for (_, root), m in state[r].items():
            if m & c:
                out[root] = out.get(root, 0) | m & c
        return out or {None: c}

    while todo:
        at = todo.pop()
        state, sp = [dict(r) for r in states[at]], depth[at]

        def flow(to: int, new: list[dict], d_sp: int | None) -> None:
            if not 0 <= to < len(code):
                odd.add("runs on past its end")
                sites[to] = Site(to, inside(base + to), True, tuple({x: m for x, m in r.items()} for r in new[:4]))
                return
            if to not in states:
                states[to], depth[to] = [dict(r) for r in new], d_sp
                todo.append(to)
                return
            if depth[to] != d_sp and depth[to] is not None:
                depth[to] = None
                todo.append(to)
            if _merge(states[to], new) and to not in todo:
                todo.append(to)

        while True:
            op = d.op(code, at, f.thumb) if at < len(code) else None
            if op is None:
                if at < len(code):
                    odd.add("code that cannot be read")
                else:
                    flow(at, state, sp)
                break
            c, me, nxt = op.cond, 4 * at, at + op.size

            k = op.kind
            if k == "end" and op.a < 13 and at not in lr_set and (names := {named(w) for (w, _), m in state[14].items() if m & c}) and None not in names:
                resumes |= names  # `ldr lr, =f; bx r0`: a call that returns to f, as the interrupt handler does
                read(state, c, at, op.a)
                sites[at] = Site(at, None, True, tuple({x: m & c for x, m in state[r].items() if m & c} for r in range(4)))
                break
            if k in ("call", "icall") or k == "end" and at in lr_set or k == "jump" and name_of(at, op.a) and (not 0 <= at + op.a < len(code) or at + op.a == 0 and (mod, base + at) in refs):
                tail = k == "jump"
                callee = name_of(at, op.a) if k in ("call", "jump") else None
                if k == "icall":
                    for r in op.reads:
                        read(state, c, at, r)
                if k == "end":
                    for r in (op.a,) if op.a < 14 else op.reads:
                        read(state, c, at, r)
                if k == "call" and callee is None:
                    odd.add("calls something without a name")
                sites[at] = Site(at, callee, tail, tuple({x: m & c for x, m in state[r].items() if m & c} for r in range(4)))
                if tail:
                    state = [{x: m & ~c for x, m in r.items() if m & ~c} for r in state]
                    if c == ALL:
                        break
                else:
                    write(state, c, 0, me + R0, {me + R0: c})
                    write(state, c, 1, me + R1, {me + R1: c})
                    for r in (2, 3, 12, 14):
                        write(state, c, r, me + JUNK)
                    state = _spread(state, c)
                at = nxt
                if at in states:
                    flow(at, state, sp)
                    break
                continue
            if k == "end":
                target = None
                if op.a not in (14, 99):  # bx r12 with an address out of the pool
                    names = {g.at.get((r.modules[0], r.to)) for (w, _), m in state[op.a].items() if m & c and w >= 0 for r in [pool(w // 4, d.op(code, w // 4, f.thumb))] if r}
                    target = names.pop() if len(names) == 1 else None
                    read(state, c, at, op.a)
                    if op.a < 13 and all(w == -15 for (w, _), m in state[op.a].items() if m & c):
                        target = ""  # the return address, popped into another register
                for r in op.reads:
                    read(state, c, at, r)
                if op.a == 14 or target == "" or op.a != 99 and target is None and all(root == -15 for root in roots(state, c, op.a)):
                    returns[at] = tuple({x: m & c for x, m in state[r].items() if m & c} for r in (0, 1))
                else:
                    sites[at] = Site(at, target if target in g.funcs else None, True, tuple({x: m & c for x, m in state[r].items() if m & c} for r in range(4)))
                state = [{x: m & ~c for x, m in r.items() if m & ~c} for r in state]
                if c == ALL:
                    break
                at = nxt
                if at in states:
                    flow(at, state, sp)
                    break
                continue
            if k == "jump":
                flow(at + op.a, [{x: m & c for x, m in r.items() if m & c} for r in state], sp)
                if c == ALL:
                    break
                state = [{x: m & ~c for x, m in r.items() if m & ~c} for r in state]
                flow(nxt, state, sp)
                break
            if k == "table":
                read(state, c, at, op.reads[0])
                taken = [{x: m & c for x, m in r.items() if m & c} for r in state]
                to = at + 8
                while to < len(code) and (j := d.op(code, to, f.thumb)) and j.kind == "jump" and j.cond == ALL and (mod, base + to) not in refs:
                    flow(to, taken, sp)
                    to += 4
                if to == at + 8:  # unrolled code, as in the division routines
                    flow(to, taken, sp)
                if c == ALL:
                    break
                state = [{x: m & ~c for x, m in r.items() if m & ~c} for r in state]
                at = nxt
                continue
            if k == "push":
                if sp is not None and c == ALL:
                    sp += op.b
                    for i, r in enumerate(sorted(op.reads) if max(op.reads) < 4 else ()):  # `push {r3, lr}`: r3 only fills up
                        if r < 4 and all(w == -1 - r for w, _ in state[r]):
                            homes[sp + 4 * i] = r
                at = nxt
            elif k == "frame":
                held = {numbers.get(w) for w, _ in state[op.a]} if op.a != 15 else ()
                n = held.pop() if len(held) == 1 else None
                sp = None if sp is None or n is None or c != ALL else sp + op.b * n
                for r in op.writes:
                    write(state, c, r, me)
                at = nxt
            elif k == "sp":
                if c == ALL:
                    sp = None if sp is None else sp + op.b
                for r in op.writes:
                    write(state, c, r, -1 - r if r > 3 else me, {-1 - r if r > 3 else -15 if f.thumb else None: c})
                at = nxt
            else:
                if op.index >= 0:
                    index.update(x for x in roots(state, c, op.index) if x is not None)
                address = op.a if k in ("load", "store") else -1
                for r in op.reads:
                    if r != 15 and not (r == 13 or r == address and op.sure):
                        read(state, c, at, r)
                if address in range(13) and op.sure:
                    read(state, c, at, address, True)
                if address == 13 and sp is not None:
                    for slot in range(sp + op.b, sp + op.b + 4 * max(1, len(op.writes) if k == "load" else len(op.reads) - 1), 4):
                        if k == "load" and 0 <= slot < 0x100:
                            stack = max(stack, slot // 4 + 1)
                        if k == "load" and slot in homes:
                            local.add(homes[slot])
                        if k == "store" and slot in homes:
                            del homes[slot]
                if k == "mov":
                    new = roots(state, c, op.a)
                    if op.a == 15 and op.writes == (14,):
                        lr_set[nxt] = at
                elif k == "add" and op.a < 13:
                    new = roots(state, c, op.a) if op.b >> 24 not in (4, 5, 6, 7) else {HARDWARE: c}
                elif k == "add" and op.a == 13 and sp is not None and op.b < 1 << 20:
                    slot, new = sp + op.b, {DATA: c}
                    if slot & ~3 in homes and variable_list(nxt, op.writes[0]):
                        dots = homes[slot & ~3] + 1
                    elif slot & ~3 in homes:
                        local.add(homes[slot & ~3])
                    elif slot >= 0:
                        above[me] = slot // 4 + 1
                        beyond = max(beyond, slot // 4 + 1)
                elif k == "load" and (r := pool(at, op)) is not None:
                    new = {DATA: c} if not any((m, r.to) in g.at and g.at[m, r.to] in g.funcs for m in r.modules) else {None: c}
                elif k == "const" or k == "load" and op.a == 15 and 0 <= pool_at(at, op) <= len(code) - 4:
                    numbers[me] = op.b if k == "const" else struct.unpack_from("<I", code, pool_at(at, op))[0]
                    new = {HARDWARE if numbers[me] >> 24 in (4, 5, 6, 7) else NUMBER if 0 < numbers[me] < 0x1000000 else None: c}
                else:
                    new = {None: c}
                walks = k == "add" and any(w in walked for w, _ in state[op.a])  # the library's own assembly steps on after `ldm r0!`
                if address in op.writes:
                    walked.add(me)
                elif len(op.writes) == 1 and not op.flags and not walks:
                    singles[me] = op.writes[0]
                    if k == "load" and op.a != 15:
                        loads.add(me)
                for r in op.writes:
                    if r < 15:
                        write(state, c, r, me, roots(state, c, r) if r == address and len(op.writes) > 1 else new if len(op.writes) == 1 else None)
                if op.flags:
                    state = _spread(state, c)
                at = nxt
            if at in states:
                flow(at, state, sp)
                break
            if at not in states and at % 64 == 0 and at < len(code):  # so that long stretches are not walked twice
                states[at], depth[at] = [dict(r) for r in state], sp

    reach: dict[int, set[str]] = collections.defaultdict(set)
    for s in sites.values():
        for r, held in enumerate(s.args):
            for w, _ in held:
                reach[w].add(f"{s.at}.{r}")
    for held, _ in returns.values():
        for w, _ in held:
            reach[w].add("return")
    lone = {w: next(iter(reach[w])) for w, r in singles.items() if w in reach and not seen_reads.get(w) and len(reach[w]) == 1 and r < 4}
    if dots:
        local, stack, beyond = {r for r in local if r < dots}, 0, 0
    return Body(frozenset(local), stack, max(stack, beyond), dots, tuple(sites[a] for a in sorted(sites)), tuple(returns.values()),
                frozenset(w for w in seen_reads if w >= 0 and w % 4 in (R0, R1)), lone, frozenset(deref), "; ".join(sorted(odd)), frozenset(index),
                frozenset(loads & set(lone)), frozenset(resumes))


# ---- all functions together ----
class Links(NamedTuple):
    """What follows from what, over the whole call graph."""
    needs: dict[str, dict[int, str]]  # function -> argument register -> why
    used: dict[str, dict[int, str]]  # function -> 0 or 1 (r0, r1) -> why


def _solve(bodies: dict[str, Body], extra: dict[str, dict[int, str]], fill: bool) -> Links:
    """`extra`: arguments known from elsewhere. `fill`: a function that takes r2 takes r0 and r1 as well."""
    needs: dict[str, dict[int, str]] = {n: {} for n in bodies}
    used: dict[str, dict[int, str]] = {n: {} for n in bodies}
    callers: dict[str, list[tuple[str, Site]]] = collections.defaultdict(list)
    at_site = {(n, s.at): s for n, b in bodies.items() for s in b.sites}
    for n, b in bodies.items():
        for s in b.sites:
            if s.callee in bodies:
                callers[s.callee].append((n, s))
    todo: list[tuple[str, str, int, str]] = []
    for n, b in bodies.items():
        todo += [("need", n, r, f"reads r{r}") for r in sorted(b.reads)]
        todo += [("need", n, r, "reads the stack above") for r in range(4) if b.stack]
        for w in sorted(b.used):
            if (s := at_site.get((n, w // 4))) and s.callee in bodies:
                todo.append(("use", s.callee, w % 4 - 1, f"{n} reads r{w % 4 - 1} after the call"))
        todo += [("need", n, r, why) for r, why in extra.get(n, {}).items()]

    def came(n: str, held: dict, r: int, why: str) -> None:
        for w, _ in held:
            if w == -1 - r:
                todo.append(("need", n, r, why))
            elif w >= 0 and w % 4 in (R0, R1) and (s := at_site.get((n, w // 4))) and s.callee in bodies:
                todo.append(("use", s.callee, w % 4 - 1, f"{n} gives it on: {why}"))

    while todo:
        kind, n, r, why = todo.pop()
        table = needs if kind == "need" else used
        if r in table[n]:
            continue
        table[n][r] = why
        if kind == "need":
            if fill and r:
                todo.append(("need", n, r - 1, f"takes r{r}"))
            for caller, s in callers[n]:
                came(caller, s.args[r], r, f"r{r} reaches {n}, which needs it")
        else:
            untouched = not r and (fill or all(w == -1 for held in bodies[n].returns for w, _ in held[0]))
            for held in bodies[n].returns:  # r1 as it came is no upper half of anything, and r0 only if every way out leaves it
                came(n, {k: m for k, m in held[r].items() if k[0] >= 0 or untouched}, r, f"returns r{r}, which a caller uses")
            for s in bodies[n].sites:
                if s.tail and s.callee in bodies:
                    todo.append(("use", s.callee, r, f"{n} ends in it"))
    return Links(needs, used)


def _sets_result(bodies: dict[str, Body], r: int) -> dict[str, bool | None]:
    """True: r0 (r1) has a value of the function's own at every return. None: a call through a pointer decides."""
    state: dict[str, bool | None] = {n: True for n in bodies}
    changed = True
    while changed:
        changed = False
        for n, b in bodies.items():
            by_at = {s.at: s for s in b.sites}
            got: bool | None = True
            ends = [state.get(s.callee) if s.callee else None for s in b.sites if s.tail]
            for held in b.returns:
                for w, _ in held[r]:
                    if w < 0 or w % 4 == JUNK:
                        ends.append(False)
                    elif w % 4:
                        s = by_at.get(w // 4)
                        ends.append(state.get(s.callee) if s and s.callee and w % 4 == R0 + r else None if s and not s.callee else False)
            if False in ends:
                got = False
            elif None in ends:
                got = None
            if state[n] is not got and state[n] is not False:
                state[n], changed = got, True
    return state


def solve(bodies: dict[str, Body]) -> tuple[dict[str, Fact], dict[str, list[str]]]:
    """(the facts, the reasons)"""
    resumed = set().union(*(b.resumes for b in bodies.values())) & set(bodies)
    bodies = {n: b._replace(reads=frozenset(), stack=0, beyond=0, returns=(), lone={}, deref=frozenset()) if n in resumed else b for n, b in bodies.items()}
    given: dict[str, dict[int, str]] = collections.defaultdict(dict)  # what callers put there for nothing else
    agree: dict[tuple[str, int], set[str]] = collections.defaultdict(set)  # the callers that compute it, not load it
    gives: dict[str, str] = {}  # functions that assign r0 for the return alone
    computed: set[str] = set()  # those that do not only load it
    callers: dict[str, list[tuple[str, Site]]] = collections.defaultdict(list)
    for n, b in bodies.items():
        by_at = {s.at: s for s in b.sites}
        for s in b.sites:
            if s.callee in bodies:
                callers[s.callee].append((n, s))
        for w, where in b.lone.items():
            if where == "return":
                if any(w == x for held in b.returns for x, _ in held[0]):
                    gives[n] = f"{'loads' if w in b.loaded else 'sets'} r0 at +{w // 4:#x} for the return"
                    if w not in b.loaded:
                        computed.add(n)
                continue
            at, r = map(int, where.split("."))
            s = by_at[at]
            if s.callee in bodies and not (bodies[s.callee].dots and r >= bodies[s.callee].dots):
                given[s.callee].setdefault(r, f"{n} sets r{r} at +{w // 4:#x} for the call")
                if w not in b.loaded:
                    agree[s.callee, r].add(n)
    first = _solve(bodies, {}, False)
    most: dict[str, int | None] = {}
    for n, b in bodies.items():
        most[n] = None
        for caller, s in callers[n]:
            wide = {4 * x.at + R1 for x in bodies[caller].sites if x.callee not in bodies or 1 in first.used[x.callee]}
            junk = [r for r in range(b.dots, 4) if s.args[r] and all(w >= 0 and w % 4 in (JUNK, R1) and w not in wide for w, _ in s.args[r])]
            if junk and (most[n] is None or junk[0] < most[n]):
                most[n] = junk[0]
    given = {n: {r: why for r, why in x.items() if most[n] is None or r < most[n]} for n, x in given.items()}
    hard = _solve(bodies, {n: {r: f"{why}, and {len(agree[n, r]) - 1} more" for r, why in x.items() if len(agree[n, r]) > 1} for n, x in given.items()}, False)
    soft = _solve(bodies, given, True)
    sets, sets_high = _sets_result(bodies, 0), _sets_result(bodies, 1)
    facts, reasons = {}, {}
    for n, b in bodies.items():
        need, like = hard.needs[n], soft.needs[n]
        args = b.dots or (4 + b.stack if b.stack else max(need, default=-1) + 1)
        likely = max(args, max(like, default=-1) + 1, 4 + b.beyond if b.beyond else 0)
        top = most[n]
        if top is not None and args <= top and not b.stack:
            likely = min(likely, top)
        why = [f"argument {r + 1}: {need.get(r) or like[r]}" + ("" if r in need else " (likely)") for r in sorted(like)]
        if b.stack:
            why.append(f"{b.stack} words of stack arguments read")
        elif b.beyond:
            why.append("forms the address of the first stack argument, or of the end of a local array (likely)")
        note = b.odd.replace(" ", "_").replace(";_", " ")
        blind = any(s.callee not in bodies for s in b.sites if any(w == -1 - r for r in range(4) for w, _ in s.args[r]))
        sure = "strong" if args else "likely" if likely or callers[n] and not blind else "unknown"
        if top is not None and top < args and not b.stack:
            note = (note + " fewer-given").strip()
            why.append(f"but a caller leaves r{top} undefined")
            sure = "likely"
        use, use_soft = hard.used[n], soft.used[n]
        if 0 in use or n in gives:
            returns, sure_r = "value", "strong" if 0 in use and sets[n] or n in computed else "likely"
            if sets[n] is False and n not in gives:
                note = (note + " not-always-set").strip()
        elif 0 in use_soft:
            returns, sure_r = "value", "likely" if sets[n] is not False else "unknown"
        elif sets[n] is False:
            returns, sure_r = "void", "likely"
        else:
            returns, sure_r = "?", "unknown"
        if returns == "value" and 1 in use:  # nobody reads an r1 that means nothing
            returns, sure_r = "value64", sure_r if sets_high[n] else "likely"
        why.append("result: " + "; ".join(x for x in (use.get(0) or (use_soft.get(0, "") and use_soft[0] + " (likely)"), gives.get(n), {True: "r0 set on every path", False: "r0 not set on every path", None: "a call through a pointer decides about r0"}[sets[n]], use.get(1)) if x))
        facts[n] = Fact(args, likely, top, returns, sure, sure_r, frozenset(), False, b.dots > 0, note)
        if n in resumed:
            facts[n], why = Fact(0, 0, None, "?", "unknown", "unknown", frozenset(), False, False, "continuation"), ["somebody puts its address into lr and returns to it: what its registers hold is no argument"]
        reasons[n] = why
    pointers, results = _pointers(bodies, facts)
    for n, fact in facts.items():
        reasons[n] += [f"argument {r + 1} is an address: {why}" for r, why in sorted(pointers[n].items()) if r < fact.likely_args]
        reasons[n] += [f"the result is an address: {results[n]}"] if n in results and fact.returns == "value" else []
        facts[n] = fact._replace(pointers=frozenset(r + 1 for r in pointers[n] if r < fact.likely_args), pointer_result=n in results and fact.returns == "value")
    return facts, reasons


def _pointers(bodies: dict[str, Body], facts: dict[str, Fact]) -> tuple[dict[str, dict[int, str]], dict[str, str]]:
    """Arguments and results that somebody uses as an address, passed on unchanged or with a number added; with the reason."""
    args: dict[str, dict[int, str]] = {n: {-1 - x: "is an address here" for x in b.deref - b.index if -4 <= x < 0} for n, b in bodies.items()}
    given: dict[tuple[str, int], dict[int, str]] = collections.defaultdict(dict)
    for n, b in bodies.items():
        for s in b.sites:
            for r in range(min(4, facts[s.callee].args) if s.callee in bodies else 0):
                for _, root in s.args[r]:
                    given[s.callee, r].setdefault(root, n)
    for (n, r), by in given.items():  # some arguments are an address for one caller and a number for another
        passed_on = any(root == -1 - r for s in bodies[n].sites for q in range(min(4, facts[s.callee].args) if s.callee in facts else 0) for _, root in s.args[q])  # then the next function shows it
        if NUMBER in by:
            args[n].pop(r, None)
        elif DATA in by and -1 - r not in bodies[n].index and not passed_on:
            args[n].setdefault(r, f"{by[DATA]} gives it an address")
    results: dict[str, str] = {}
    both = {key for key, by in given.items() if NUMBER in by}
    changed = True
    while changed:
        changed = False
        for n, b in bodies.items():
            by_at = {s.at: s for s in b.sites}
            back = {root for held in b.returns for _, root in held[0]}
            roots = {root: f"{n} uses it as an address" for root in b.deref}
            for s in b.sites:
                for r in args.get(s.callee or "", ()):
                    if r < facts[s.callee].args:
                        for _, root in s.args[r]:
                            roots.setdefault(root, f"{n} gives it to {s.callee}, argument {r + 1}")
                if s.tail and s.callee in bodies and n in results and s.callee not in results:
                    results[s.callee], changed = f"{n} returns it", True
            if n in results:
                for root in back if len(back) == 1 else back - {-1}:  # an argument left in r0 on one way out may be an accident
                    roots.setdefault(root, f"{n} returns it")
            if n not in results and back == {DATA}:  # a number such as 1 << 26 looks like the address of a hardware register
                results[n], changed = "the address of something named", True
            for root, why in roots.items():
                if root in (None, DATA, HARDWARE, NUMBER) or root in b.index:
                    continue
                if -4 <= root < 0:
                    if -1 - root not in args[n] and (n, -1 - root) not in both:
                        args[n][-1 - root], changed = why, True
                elif root >= 0 and root % 4 == R0 and (s := by_at.get(root // 4)) and s.callee in bodies and s.callee not in results:
                    results[s.callee], changed = why, True
    return args, results


@functools.lru_cache(None)
def of(region: str, root: Path = ROOT) -> tuple[dict[str, Fact], dict[str, list[str]]]:
    g, d = match.Game(region, root), Decoder()
    return solve({n: analyse(g, f, d) for n, f in g.funcs.items()})


def table(facts: dict[str, Fact], reasons: dict[str, list[str]] | None = None) -> str:
    return HEADER + "\n" + "".join(facts[n].row(n, short(reasons[n]) if reasons else "") + "\n" for n in sorted(facts))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("region", choices=("eur", "usa", "jpn"))
    ap.add_argument("funcs", nargs="*")
    ap.add_argument("--write", nargs="?", const="", metavar="FILE")
    ap.add_argument("--why", action="store_true", help="with --write: the reasons too, after the notes")
    ap.add_argument("--root", type=Path, default=ROOT, help="another working copy, for its names")
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    try:
        facts, reasons = of(a.region, a.root.resolve())
    except (OSError, ValueError) as e:
        print(e)
        return 2
    committed = ROOT / "config" / a.region / "signatures.tsv"
    if a.write is not None:
        (Path(a.write) if a.write else committed).write_text(table(facts, reasons if a.why else None), encoding="utf-8", newline="\n")
    if a.check:
        old = committed.read_text(encoding="utf-8") if committed.exists() else ""
        if old != table(facts):
            print(f"{committed.relative_to(ROOT).as_posix()} is out of date: python tools/signatures.py {a.region} --write")
            return 1
        print("the table is up to date")
    for n in a.funcs:
        if n not in facts:
            print(f"no function {n}")
            return 2
        print(facts[n].row(n).replace("\t", "  ") + f"\n    {facts[n].words()}")
        print("".join(f"    {x}\n" for x in reasons[n]), end="")
    if not a.funcs and not a.check:
        print(f"{len(facts)} functions")
        for what, key in (("arguments", lambda f: f.sure_args), ("result", lambda f: f"{f.returns} {f.sure_returns}")):
            print(f"  {what}: " + ", ".join(f"{k} {v}" for k, v in collections.Counter(map(key, facts.values())).most_common()))
        print("  odd: " + ", ".join(f"{k} {v}" for k, v in collections.Counter(w for f in facts.values() for w in f.note.split()).most_common()))
    return 0


if __name__ == "__main__":
    sys.exit(main())
