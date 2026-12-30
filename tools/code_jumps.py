"""Where the machine code of one object file can go (for check_fake_matches.py).

A data word in a code section is honest only while nothing runs it. This does not try to follow
every trick: it knows the few ways in which the project's compilers change the program counter,
follows those, and calls everything else strange. ARMv5TE, ARM and Thumb state.

Known are:

  * b, bl, blx and conditional branches to a place in the code, or to a function by relocation;
  * bx and blx with a register that was loaded from memory, returned by a call, copied from such a
    register, set to 0, or not set at all (an argument, or lr on the way out). A word of the literal pool
    counts only with a relocation;
  * returns through the stack: `ldm sp!, {.., pc}`, `ldr pc, [sp], #4`, Thumb `pop {.., pc}`;
  * the dense switch of ARM, `addCC pc, pc, rN, lsl #2`, where comparisons on every way to it prove
    the highest rN: after `cmp rN, K` with LS, after `cmp rN, #0` with GE, or after
    `subs` or `adds rN, rM, base` with PL. It goes to the instruction behind it and to one for each value of rN;
  * the dense switch of Thumb: `cmp`, `bhi`, `add pc, rN` with a table of K + 1 halfwords.

Strange is thus every other use of pc as an operand, every other instruction that sets pc, and a
relocation to a place in this object's code that is no function.
Limits: a value that comes from memory or back from a call is trusted, and so is an argument. So an
address that code computes is not seen when it is stored and loaded again, returned by a function, or
passed to one in another object. A person who reads the C sees such a thing; these are the ways of
compiled code, not a proof against every trick.
"""
from __future__ import annotations

import struct
from collections.abc import Iterable
from typing import NamedTuple

PC, LR, SP = 15, 14, 13
OUTSIDE = -1
SLOT = 16
CLOBBERED = frozenset({0, 1, 2, 3, 12, LR})  # what a call may change


class Step(NamedTuple):
    """What one instruction does, as far as jumps are concerned."""

    size: int = 4
    goes_on: bool = True
    targets: tuple[int, ...] = ()
    loads: frozenset[int] = frozenset()     # registers set from memory or by a call
    computes: frozenset[int] = frozenset()  # registers set in any other way
    copy: tuple[int, int] | None = None     # (to, from)
    pool: tuple[int, int] | None = None     # (register, offset of the word)
    through: int | None = None              # the register that bx or blx jumps to
    strange: bool = False
    stack: bool = False                     # it moves sp
    condition: int = 14                     # 14: always
    flags: bool = False                     # it changes the flags


def _registers(mask: int) -> frozenset[int]:
    return frozenset(r for r in range(16) if mask >> r & 1)


def _signed(value: int, bits: int) -> int:
    return (value ^ 1 << bits - 1) - (1 << bits - 1)


def _word(data: bytes, off: int) -> int:
    return struct.unpack_from("<I", data, off)[0]


def _half(data: bytes, off: int) -> int:
    return struct.unpack_from("<H", data, off)[0]


def arm_step(data: bytes, off: int, relocated: bool) -> Step:
    """The step of the ARM instruction at `off`; the switch is not known here and comes out strange."""
    w = _word(data, off)
    always = w >> 28 == 0xE
    rn, rd, rs, rm = w >> 16 & 15, w >> 12 & 15, w >> 8 & 15, w & 15
    group = w >> 25 & 7
    if w >> 28 == 0xF:
        if group == 5:  # blx to Thumb
            target = off + 8 + _signed(w & 0xFFFFFF, 24) * 4 + (w >> 24 & 1) * 2
            return Step(targets=() if relocated else (target,), loads=CLOBBERED)
        return Step(strange=w & 0x0D70F000 != 0x0550F000)  # pld
    if group == 5:  # b, bl
        target = () if relocated else (off + 8 + _signed(w & 0xFFFFFF, 24) * 4,)
        if w >> 24 & 1:
            return Step(targets=target, loads=CLOBBERED)
        return Step(goes_on=not always, targets=target)
    if w & 0x0FFFFFD0 == 0x012FFF10:  # bx, blx
        call = bool(w & 0x20)
        return Step(goes_on=call or not always, through=rm, strange=rm == PC, loads=CLOBBERED if call else frozenset())
    if group == 0 and w & 0x90 == 0x90:
        if w & 0x60 == 0:
            if w >> 24 & 1:  # swp
                return Step(loads=frozenset({rd}), strange=PC in (rn, rd, rm))
            long = w >> 23 & 1  # mul, mla, and the long ones
            return Step(computes=frozenset({rn, rd} if long else {rn}), strange=PC in (rn, rs, rm))
        load = bool(w >> 20 & 1)
        double = not load and w & 0x60 == 0x40
        back = not w >> 24 & 1 or w >> 21 & 1
        register = not w >> 22 & 1 and rm == PC
        return Step(loads=frozenset({rd, rd + 1} if double else {rd} if load else ()),
                    computes=frozenset({rn} if back else ()),
                    strange=rd == PC or register or (rn == PC and (bool(back) or not (load or double)))
                    or (double and rd == LR))
    if w & 0x0F900000 == 0x01000000:  # the holes in the comparisons: mrs, msr, clz, saturated and halfword products
        if w & 0x0FBF0FFF == 0x010F0000:
            return Step(computes=frozenset({rd}), strange=rd == PC)
        if w & 0x0FB0FFF0 == 0x0120F000:
            return Step(strange=rm == PC)
        if w & 0x0FFF0FF0 == 0x016F0F10 or w & 0x0F900FF0 == 0x01000050:
            return Step(computes=frozenset({rd}), strange=PC in (rd, rm) or (w & 0xF0 == 0x50 and rn == PC))
        if w & 0x90 == 0x80:
            return Step(computes=frozenset({rn, rd}), strange=PC in (rn, rs, rm))
        return Step(strange=True)
    if w & 0x0FB0F000 == 0x0320F000:  # msr with a number
        return Step()
    if group in (0, 1):
        operation = w >> 21 & 15
        compares, moves = operation in (8, 9, 10, 11), operation in (13, 15)
        reads = [] if moves else [rn]
        if group == 0:
            reads += [rm, rs] if w & 0x10 else [rm]
        strange = PC in [*reads, rd]
        if compares:
            return Step(strange=strange)
        if operation == 13 and group == 0 and w & 0xFF0 == 0:
            return Step(copy=(rd, rm), strange=strange)
        if operation == 13 and group == 1 and w & 0xFFF == 0:  # the null pointer, which leads nowhere in this code
            return Step(loads=frozenset({rd}), strange=strange)
        return Step(computes=frozenset({rd}), strange=strange)
    if group in (2, 3):
        if group == 3 and w & 0x10:
            return Step(strange=True)
        load, back = bool(w >> 20 & 1), not w >> 24 & 1 or bool(w >> 21 & 1)
        if w & 0x0FFFFFFF == 0x049DF004:  # ldr pc, [sp], #4
            return Step(goes_on=not always)
        if load and rn == PC and group == 2 and not back and rd != PC:
            place = off + 8 + ((w & 0xFFF) if w >> 23 & 1 else -(w & 0xFFF))
            return Step(loads=frozenset({rd}), pool=(rd, place))
        return Step(loads=frozenset({rd} if load else ()), computes=frozenset({rn} if back else ()),
                    strange=PC in (rd, rn) or (group == 3 and rm == PC))
    if group == 4:
        load, listed = bool(w >> 20 & 1), _registers(w & 0xFFFF)
        if PC in listed:
            returns = w & 0x0FFF0000 == 0x08BD0000  # ldm sp!, {.., pc}
            return Step(goes_on=not (always and returns), loads=listed - {PC} if load else frozenset(), strange=not returns)
        return Step(loads=listed if load else frozenset(), computes=frozenset({rn} if w >> 21 & 1 else ()) - listed,
                    strange=rn == PC)
    if w >> 24 & 15 == 15:  # swi
        return Step(loads=frozenset({0, 1, 2, 3}))
    if w >> 24 & 15 == 14:  # cdp, mcr, mrc; mrc to pc sets the flags only
        return Step(computes=frozenset({rd} if w & 0x100010 == 0x100010 else ()) - {PC},
                    strange=rd == PC and w & 0x100010 == 0x10)
    if w & 0x0FE00000 == 0x0C400000:  # mcrr, mrrc
        return Step(computes=frozenset({rd, rn} if w >> 20 & 1 else ()), strange=PC in (rd, rn))
    return Step(strange=True)  # ldc, stc: the DS has no use for them


def thumb_step(data: bytes, off: int, relocated: bool) -> Step:
    """The step of the Thumb instruction at `off`; the switch comes out strange."""
    h = _half(data, off)
    low, mid, high = h & 7, h >> 3 & 7, h >> 8 & 7
    one = frozenset
    if h >> 11 == 0x1E and off + 4 <= len(data) and _half(data, off + 2) >> 11 in (0x1D, 0x1F):  # bl, blx
        second = _half(data, off + 2)
        target = off + 4 + (_signed(h & 0x7FF, 11) << 12) + (second & 0x7FF) * 2
        if second >> 11 == 0x1D:
            target &= ~3
        return Step(4, targets=() if relocated else (target,), loads=CLOBBERED)
    if h >> 11 >= 0x1D:
        return Step(2, strange=True)
    if h >> 11 == 0x1C:
        return Step(2, goes_on=False, targets=() if relocated else (off + 4 + _signed(h & 0x7FF, 11) * 2,))
    if h >> 12 == 0xD:
        condition = h >> 8 & 15
        if condition == 15:  # swi
            return Step(2, loads=one({0, 1, 2, 3}))
        return Step(2, targets=(off + 4 + _signed(h & 0xFF, 8) * 2,), strange=condition == 14)
    if h >> 12 == 0xC:
        listed = _registers(h & 0xFF)
        return Step(2, loads=listed if h >> 11 & 1 else one(), computes=one({high}) - listed)
    if h >> 12 == 0xB:
        if h & 0x0F00 == 0:
            return Step(2)  # sp and a number
        if h & 0x0600 == 0x0400:
            if h & 0x0800:
                return Step(2, goes_on=not h & 0x100, loads=_registers(h & 0xFF))
            return Step(2)
        return Step(2, strange=True)
    if h >> 12 == 0xA:
        return Step(2, computes=one({high}), strange=not h & 0x800)  # add rN, pc or sp
    if h >> 12 == 9:
        return Step(2, loads=one({high} if h >> 11 & 1 else ()))
    if h >> 13 == 3 or h >> 12 == 8:
        return Step(2, loads=one({low} if h >> 11 & 1 else ()))
    if h >> 12 == 5:
        return Step(2, loads=one({low} if h >> 9 & 7 >= 3 else ()))
    if h >> 11 == 9:
        return Step(2, loads=one({high}), pool=(high, (off + 4 & ~3) + (h & 0xFF) * 4))
    if h >> 10 == 0x11:
        to, source = low | h >> 4 & 8, h >> 3 & 15
        operation = h >> 8 & 3
        if operation == 3:
            call = bool(h & 0x80)
            return Step(2, goes_on=call, through=source, strange=source == PC, loads=CLOBBERED if call else one())
        strange = PC in (to, source)
        if operation == 2:
            return Step(2, copy=(to, source), strange=strange)
        return Step(2, computes=one({to} if operation == 0 else ()), strange=strange)
    if h >> 10 == 0x10:
        return Step(2, computes=one({low} if h >> 6 & 15 not in (8, 10, 11) else ()))
    if h >> 13 == 1:
        return Step(2, computes=one({high} if h >> 11 & 3 != 1 else ()))
    if h & 0xFFC0 == 0x1C00:  # add rA, rB, #0 is the copy of low registers
        return Step(2, copy=(low, mid))
    return Step(2, computes=one({low}))


def _sets_flags(w: int) -> bool:
    if w >> 28 == 0xF:
        return w >> 25 & 7 == 5
    group = w >> 25 & 7
    if group in (0, 1):
        return bool(w >> 20 & 1) and not (group == 0 and w & 0x90 == 0x90 and w & 0x60) or w & 0x0FB00000 == 0x03200000 \
            or w & 0x0FB000F0 == 0x01200000 or w & 0x0FFFFFF0 == 0x012FFF30
    return w & 0x0F000000 in (0x0B000000, 0x0F000000) or w & 0x0F10F010 == 0x0E10F010


def _number(w: int) -> int:
    """The number that is the second operand of an ARM data instruction."""
    turn = (w >> 8 & 15) * 2
    return ((w & 0xFF) >> turn | (w & 0xFF) << 32 - turn) & 0xFFFFFFFF


SWITCH = 0x008FF100       # add pc, pc, rN, lsl #2
MOST_CASES = 0x1000
LS, GE, PL = 9, 10, 5


class _Bounds:
    """Proves the highest index of the ARM switches in one section, or that there is no proof."""

    def __init__(self, data: bytes, steps: dict[int, Step], before: dict[int, list[int]], relocated: set[int]):
        self.data, self.steps, self.before, self.relocated = data, steps, before, relocated

    def highest(self, off: int) -> int | None:
        w = _word(self.data, off)
        index, condition = w & 15, w >> 28
        setter = self._flags_for(off, index)
        if setter is None:
            return None
        c = _word(self.data, setter)
        if condition == LS and self._compares(c, index):
            return self._operand(c, setter)
        if condition == GE and c & 0x0FFFFFFF == 0x03500000 | index << 16:
            return self._upper(off, index)
        if condition == PL and c >> 28 == 14 and c & 0x0DF00000 in (0x00500000, 0x00900000) and c >> 12 & 15 == index:
            base, top = self._operand(c, setter), self._upper(setter, c >> 16 & 15)  # subs, or adds of a negative base
            if base is not None and top is not None:
                return top + _signed(base, 32) * (-1 if c & 0x00500000 == 0x00500000 else 1)
        return None

    @staticmethod
    def _compares(w: int, register: int) -> bool:
        return w >> 28 == 14 and w & 0x0DF0F000 == 0x01500000 and w >> 16 & 15 == register

    def _flags_for(self, off: int, keep: int) -> int | None:
        """The instruction whose flags the one at `off` reads, when only one way leads from there
        to here and `keep` does not change on it."""
        while self.before.get(off) == [off - 4]:
            off -= 4
            step = self.steps[off]
            if step.flags:
                return off
            if keep in step.loads | step.computes or (step.copy and step.copy[0] == keep):
                return None
        return None

    def _operand(self, w: int, off: int) -> int | None:
        """The value of the second operand of the instruction w at `off`."""
        if w >> 25 & 1:
            return _number(w)
        if w & 0xFF0:
            return None
        return self._value(off, w & 15)

    def _value(self, off: int, register: int) -> int | None:
        """The number in `register` before the instruction at `off`, when it is the same on every way."""
        found = set()
        seen = set()
        # (where, which register, or SLOT + n for the word at sp + n, what is added to it afterwards)
        ways = [(place, register, 0) for place in self.before.get(off, [])]
        while ways:
            way = ways.pop()
            if way in seen:
                continue
            seen.add(way)
            place, wanted, more = way
            if place == OUTSIDE or len(seen) > 20_000 or len(found) > 1:
                return None
            step, w = self.steps[place], _word(self.data, place)
            always = step.condition == 14
            if wanted >= SLOT:
                if step.stack:
                    return None
                if w & 0x0FFF0000 == 0x058D0000 and w & 0xFFF == wanted - SLOT:  # str rN, [sp, #n]
                    if not always:
                        return None
                    wanted = w >> 12 & 15
            elif step.pool and step.pool[0] == wanted:
                word = step.pool[1]
                if not always or word in self.relocated or not 0 <= word <= len(self.data) - 4:
                    return None
                found.add(_word(self.data, word) + more & 0xFFFFFFFF)
                continue
            elif w & 0x0FFF0000 == 0x059D0000 and w >> 12 & 15 == wanted and always:  # ldr rN, [sp, #n]
                wanted = SLOT + (w & 0xFFF)
            elif step.copy and step.copy[0] == wanted and always:
                wanted = step.copy[1]
            elif wanted in step.loads | step.computes or (step.copy and step.copy[0] == wanted):
                if not always or w >> 25 & 7 != 1:
                    return None
                operation, number = w >> 21 & 15, _number(w)
                if operation in (13, 15):  # mov, mvn
                    found.add((number if operation == 13 else ~number) + more & 0xFFFFFFFF)
                    continue
                if operation not in (2, 4):  # sub, add
                    return None
                wanted, more = w >> 16 & 15, more + (number if operation == 4 else -number) & 0xFFFFFFFF
            ways += [(earlier, wanted, more) for earlier in self.before.get(place, [])]
        return found.pop() if len(found) == 1 else None

    def _upper(self, off: int, register: int) -> int | None:
        """The highest signed value of `register` before `off`, by a comparison on every way there."""
        highest = None
        seen = set()
        ways = [(place, off, register) for place in self.before.get(off, [])]
        if not ways:
            return None
        while ways:
            place, following, wanted = ways.pop()
            if (place, following, wanted) in seen:
                continue
            seen.add((place, following, wanted))
            if place == OUTSIDE:
                return None
            step = self.steps[place]
            bound = self._bound(place, following, wanted) if step.targets else None
            if bound is not None:
                highest = bound if highest is None else max(highest, bound)
                continue
            if wanted in step.loads | step.computes:
                return None
            if step.copy and step.copy[0] == wanted:
                if step.condition != 14:
                    return None
                wanted = step.copy[1]
            ways += [(earlier, place, wanted) for earlier in self.before.get(place, [])]
        return highest

    def _bound(self, branch: int, following: int, register: int) -> int | None:
        """What the conditional branch at `branch` says about `register` when `following` comes next."""
        w = _word(self.data, branch)
        if w & 0x0F000000 != 0x0A000000 or following in self.steps[branch].targets and following == branch + 4:
            return None
        taken = following != branch + 4
        # (condition, taken): what to take off the number. First signed: gt ge le lt, eq ne; then unsigned: hi hs ls lo.
        signed = {(12, False): 0, (10, False): 1, (13, True): 0, (11, True): 1, (0, True): 0, (1, False): 0}
        unsigned = {(8, False): 0, (2, False): 1, (9, True): 0, (3, True): 1}
        way = (w >> 28, taken)
        less = signed.get(way, unsigned.get(way))
        setter = self._flags_for(branch, register)
        if less is None or setter is None or not self._compares(_word(self.data, setter), register):
            return None
        value = self._operand(_word(self.data, setter), setter)
        if value is None or (way in unsigned and value >> 31):
            return None
        return _signed(value, 32) - less


def thumb_switch(data: bytes, off: int, start: int) -> tuple[tuple[int, ...], int] | None:
    """(the places a dense Thumb switch at `off` goes to, the end of its table), or None."""
    register = _half(data, off) >> 3 & 15
    if _half(data, off) & 0xFF87 != 0x4487 or register > 7 or off - 14 < start:
        return None
    compare, above, *rest = struct.unpack_from("<7H", data, off - 14)
    r = register
    if rest != [0x1800 | r << 6 | r << 3 | r, 0x4478 | r, 0x88C0 | r << 3 | r, 0x0400 | r << 3 | r, 0x1400 | r << 3 | r] \
            or compare & 0xFF00 != 0x2800 | r << 8 or above & 0xFF00 != 0xD800:
        return None
    end = off + 2 + ((compare & 0xFF) + 1) * 2
    if end > len(data):
        return None
    return tuple(off + 4 + _signed(_half(data, place), 16) for place in range(off + 2, end, 2)), end


class Flow(NamedTuple):
    reached: set[int]    # word-aligned places that code goes to
    strange: list[int]   # instructions that are none of the known ways


def follow(data: bytes, spans: Iterable[tuple[int, int, str]], relocated: set[int], entries: Iterable[int] = ()) -> Flow:
    """Read all the code of one section. `spans` are (start, end, "$a" | "$t" | "$d"), `relocated` the
    offsets with a relocation, `entries` those where functions begin."""
    steps: dict[int, Step] = {}
    strange: set[int] = set()
    switches = []
    for start, end, kind in spans:
        off = start
        while kind != "$d" and off < end:
            size = 4 if kind == "$a" else 2
            if off + size > end:
                strange.add(off)
                break
            if kind == "$a":
                step = arm_step(data, off, off in relocated)
                step = step._replace(condition=min(_word(data, off) >> 28, 14), flags=_sets_flags(_word(data, off)),
                                     stack=SP in step.loads | step.computes or bool(step.copy and step.copy[0] == SP))
            else:
                step = thumb_step(data, off, off in relocated)
            following = off + step.size
            if kind == "$a" and _word(data, off) & 0x0FFFFFF0 == SWITCH and _word(data, off) & 15 != PC:
                switches.append(off)
                step = step._replace(strange=False, computes=frozenset())
            elif step.strange and kind == "$t" and (found := thumb_switch(data, off, start)):
                step = Step(2, goes_on=False, targets=found[0])
                following = found[1]
                strange.discard(off - 8)  # its `add rN, pc`
            if step.strange:
                strange.add(off)
            steps[off] = step
            off = following

    # A halfword that fills up to the pool is no instruction: the code before it has left, and nothing goes to it.
    aims = {target for step in steps.values() for target in step.targets}
    for start, end, kind in spans:
        last = end - 2
        if kind == "$t" and last > start and last in steps and _half(data, last) in (0, 0x46C0) and last not in aims:
            previous = steps.get(last - 2) or steps.get(last - 4)
            if previous and not previous.goes_on:
                del steps[last]

    outside = {*entries} or set(list(steps)[:1])
    before = _ways(steps, outside)
    changed = False
    # A switch adds ways, which may lead to another switch: the proofs must hold with all of them.
    for _round in range(len(switches) + 2):
        bounds = _Bounds(data, steps, before, relocated)
        changed = False
        for off in switches:
            most = bounds.highest(off)
            proven = most is not None and 0 <= most <= MOST_CASES
            places = tuple(range(off + 8, off + 12 + most * 4, 4)) if proven else ()
            if places != steps[off].targets:
                steps[off] = steps[off]._replace(targets=places)
                changed = True
        if not changed:
            break
        before = _ways(steps, outside)
    strange |= {off for off in switches if changed or not steps[off].targets}
    reached = {place & ~3 for place in before}

    for off, step in steps.items():
        if step.through is not None and not step.strange and not _known(off, step.through, steps, before, relocated):
            strange.add(off)
    return Flow(reached, sorted(strange))


def _ways(steps: dict[int, Step], outside: set[int]) -> dict[int, list[int]]:
    """place: the instructions that go there, and OUTSIDE where a caller does"""
    before: dict[int, list[int]] = {place: [OUTSIDE] for place in outside}
    for off, step in steps.items():
        for place in {*step.targets, *([off + step.size] if step.goes_on else [])}:
            before.setdefault(place, []).append(off)
    return before


def _known(jump: int, register: int, steps: dict[int, Step], before: dict[int, list[int]], relocated: set[int]) -> bool:
    """Does every way to `jump` leave an address in `register` that code may go to?"""
    seen = set()
    open_ends = [(place, jump, register, steps[jump].condition) for place in before.get(jump, [])]
    while open_ends:
        place, following, wanted, condition = end = open_ends.pop()
        if end in seen:
            continue
        seen.add(end)
        if place == OUTSIDE:
            continue  # an argument, or lr
        step = steps[place]
        if following in step.targets and step.loads == CLOBBERED:  # inside the called code nothing has changed yet but lr
            step = step._replace(loads=frozenset({LR}))
        if step.flags:
            condition = 14  # what holds after this says nothing about what is before it
        # `popeq {lr}` and then `bxeq lr`: with the same flags the first is always done before the second.
        sure = step.condition in (14, condition)
        if step.condition != 14 and condition != 14 and step.condition ^ 1 == condition:
            follows = {wanted}  # never done on the way to this jump
        elif step.pool and step.pool[0] == wanted and step.pool[1] not in relocated:
            return False
        elif wanted in step.computes:
            return False
        else:
            follows = {wanted}
            if sure and (wanted in step.loads or (step.copy and step.copy[0] == wanted)):
                follows = set()
            if step.copy and step.copy[0] == wanted:
                follows.add(step.copy[1])
        open_ends += [(earlier, place, to, condition) for earlier in before.get(place, []) for to in follows]
    return True
