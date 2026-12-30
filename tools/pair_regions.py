#!/usr/bin/env python3
"""pair_regions.py: which function and data object in USA and JPN is which European one.

    python tools/pair_regions.py            # writes config/pairs.tsv, then checks it
    python tools/pair_regions.py --check    # exit 1 when config/pairs.tsv is out of date
    python tools/pair_regions.py --audit    # only recount the votes and list every contradiction

Writing and --audit exit 1 when a contradiction touches a `proven` row.

Reads extract/<region> (bytes) and config/<region> (names, sizes, references). Functions pair first by
order inside their module and by likeness. Then what two paired objects reach at the same place votes:
in identical code the place is the exact offset, elsewhere the instruction that loads or calls. Every
round counts all votes before it decides, and data pairs are decided anew each time.

Columns: name module kind addr size, then per region (usa, jpn) name addr size state conf. States:
  same    identical once calls and addresses are masked, and every reference reaches the pair of what
          the European one reaches; data and bss also need an agreeing reference to them
          (bss has no bytes: the same size)
  bytes   data that occurs once on both sides, but nothing paired refers to it
  refs    identical words, but a reference reaches something else, or something without a pair
  differs paired, but the code, data or size differs
  only    (first name `-`) no European counterpart; USA and JPN on one row are each other's pair
  -       no counterpart
Confidence (take only `proven` rows for automatic work):
  proven  `same`, and the identity follows from code or data that occurs once on both sides, or from
          exact offsets in rows that are `proven` themselves; nothing votes against it
  callers what reaches it, or what it reaches, supports the pair, with at most one vote in four against
  weak    order or likeness only, or the votes disagree
For data and bss `-` and `only` mean that no paired code or data leads there: a counterpart may still exist.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import difflib
import re
import struct
import sys
from pathlib import Path
from typing import NamedTuple

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "config" / "pairs.tsv"
OTHERS = ("usa", "jpn")
HEAD = ["eur", "module", "kind", "addr", "size", *(f"{r}_{c}" for r in OTHERS for c in ("name", "addr", "size", "state", "conf"))]
Key = tuple[str, int]  # module, address
BIOS_END = 0x02000800


class Sym(NamedTuple):
    name: str
    module: str
    addr: int
    size: int
    kind: str  # function, data or bss
    thumb: bool = False


class Ref(NamedTuple):
    kind: str
    to: int
    modules: tuple[str, ...]


class Region:
    """One region: module images, symbols with sizes, references and masked code."""

    def __init__(self, region: str, root: Path = ROOT):
        self.name = region
        arm9, ovs = root / "extract" / region / "arm9", root / "extract" / region / "arm9_overlays"
        self.image: dict[str, tuple[int, bytes]] = {"main": (0x02000000, (arm9 / "arm9.bin").read_bytes())}
        for tcm in ("itcm", "dtcm"):
            y = (arm9 / f"{tcm}.yaml").read_text()
            self.image[tcm] = (int(re.search(r"base_address: (\d+)", y)[1]), (arm9 / f"{tcm}.bin").read_bytes())
        for part in re.split(r"(?m)^\s*- (?=id:)", (ovs / "overlays.yaml").read_text())[1:]:
            i, base = int(re.search(r"id: (\d+)", part)[1]), int(re.search(r"base_address: (\d+)", part)[1])
            self.image[f"ov{i:03d}"] = (base, (ovs / f"ov{i:03d}.bin").read_bytes())
        self.syms: dict[str, list[Sym]] = {}
        self.by: dict[Key, Sym] = {}
        self.refs: dict[Key, Ref] = {}
        self.consts: dict[str, dict[int, str]] = {}
        cfg = root / "config" / region / "arm9"
        for mod in self.image:
            d = cfg if mod == "main" else cfg / mod if mod.endswith("tcm") else cfg / "overlays" / mod
            self._symbols(mod, d)
            self.consts[mod] = {}
            for line in (d / "relocs.txt").read_text(encoding="utf-8").splitlines():
                if word := re.match(r"from:(0x[0-9a-f]+) kind:link_time_const\((\w+)\)", line):
                    self.consts[mod][int(word[1], 16)] = word[2]
                    continue
                m = re.match(r"from:(0x[0-9a-f]+) kind:(\S+) to:(0x[0-9a-f]+)(?: add:(-?0x[0-9a-f]+))? module:(\S+)", line)
                if m:
                    o = re.match(r"overlays?\(([\d,]+)\)", m[5])
                    mods = tuple(f"ov{int(x):03d}" for x in o[1].split(",")) if o else (m[5],)
                    self.refs[mod, int(m[1], 16)] = Ref(m[2], int(m[3], 16) + int(m[4] or "0", 16), mods)
        self.starts = {mod: [s.addr for s in ss] for mod, ss in self.syms.items()}
        self._masked: dict[Key, tuple] = {}
        self._items: dict[Key, list] = {}
        self.froms = {mod: sorted(a for m, a in self.refs if m == mod) for mod in self.image}

    def _symbols(self, mod: str, d: Path) -> None:
        ends = [(int(a, 16), int(b, 16)) for a, b in re.findall(r"start:(0x[0-9a-f]+) end:(0x[0-9a-f]+)",
                                                             (d / "delinks.txt").read_text().split("\n\n")[0])]
        raw = []
        for line in (d / "symbols.txt").read_text(encoding="utf-8").splitlines():
            m = re.match(r"(\S+) kind:(function|data|bss)(?:\(([^)]*)\))? addr:(0x[0-9a-f]+)", line)
            if m:
                s = re.search(r"size=(0x[0-9a-f]+)", m[3] or "")
                raw.append((int(m[4], 16), m[1], m[2], int(s[1], 16) if s else 0, (m[3] or "").startswith("thumb")))
        raw.sort(key=lambda x: (x[0], x[2] != "function"))
        out = []
        for i, (a, name, kind, size, thumb) in enumerate(raw):
            if out and out[-1].addr == a:
                continue
            if not size:  # up to the next symbol or the end of its section
                stop = next((e for b, e in ends if b <= a < e), a)
                size = max(0, min([stop, *(x[0] for x in raw[i + 1:i + 9] if x[0] > a)]) - a)
            out.append(Sym(name, mod, a, size, kind, thumb))
        self.syms[mod] = out
        self.by.update({(mod, s.addr): s for s in out})

    def bytes(self, s: Sym) -> bytes:
        base, data = self.image[s.module]
        return data[s.addr - base:s.addr - base + s.size]

    def refs_in(self, s: Sym) -> list[tuple[int, Ref]]:
        f = self.froms[s.module]
        return [(a - s.addr, self.refs[s.module, a])
                for a in f[bisect.bisect_left(f, s.addr):bisect.bisect_left(f, s.addr + s.size)]]

    def find(self, ref: Ref) -> list[tuple[Sym, int]]:
        """The symbols a reference may reach, with the offset into them."""
        out = []
        for mod in ref.modules:
            st = self.starts.get(mod)
            i = bisect.bisect_right(st, ref.to) - 1 if st else -1
            if i >= 0 and ref.to - st[i] < max(self.syms[mod][i].size, 1):
                out.append((self.syms[mod][i], ref.to - st[i]))
        return out

    def masked(self, s: Sym) -> tuple:
        """The words of a symbol, with every reference replaced by its kind."""
        key = (s.module, s.addr)
        if key not in self._masked:
            self._masked[key] = self._mask(s)
        return self._masked[key]

    def _mask(self, s: Sym) -> tuple:
        code, refs = self.bytes(s), dict(self.refs_in(s))
        words = {a - s.addr: name for a, name in self.consts.get(s.module, {}).items()
                 if s.addr <= a < s.addr + s.size}
        if s.thumb or s.kind != "function":
            b = bytearray(code)
            for o in (*refs, *words):
                b[o:o + 4] = b"\xff\xff\xff\xff"
            return (bytes(b), tuple(refs), tuple(sorted(words.items())))
        return tuple(("link", words[4 * i]) if 4 * i in words else ("ref", w >> 24 if w >> 25 & 7 == 5 else 0) if 4 * i in refs else w
                     for i, w in enumerate(struct.unpack(f"<{len(code) // 4}I", code[:len(code) // 4 * 4])))

    def items(self, s: Sym) -> list[tuple]:
        """(token, the same without the choice of saved registers, reference or None) per instruction. A literal belongs to the instruction that loads it:
        the constant pool itself is left out, for its order and place say nothing about which is which."""
        key = (s.module, s.addr)
        if key not in self._items:
            self._items[key] = instructions(self.bytes(s), dict(self.refs_in(s)), s.thumb)
        return self._items[key]


def shape(w: int) -> int:
    """An instruction without the choice among r4 to r11 (all read as r4 here), which a small change in a
    function reshuffles. Argument registers stay: they tell the arguments of a call apart."""
    kind = w >> 25 & 7
    if kind == 5:
        return w & 0xFF000000  # a branch, without its distance
    if kind == 4:
        return w & 0xFFFFF00F if w >> 16 & 15 == 13 else w & 0xFFF0F00F  # register lists
    if kind > 5:
        return w
    fields = [16, 12]
    if kind in (0, 3):  # the second operand is a register, perhaps shifted by another
        fields += [0] if kind == 3 or w >> 4 & 0xF not in (0xB, 0xD, 0xF) or not w >> 22 & 1 else []
        if kind == 0 and w >> 4 & 1:
            fields += [8] if w >> 7 & 1 == 0 or w >> 4 & 0xF == 9 else []
    for f in fields:
        if 4 <= w >> f & 15 <= 11:
            w = w & ~(15 << f) | 4 << f
    return w


def instructions(code: bytes, refs: dict[int, Ref], thumb: bool = False) -> list[tuple]:
    if thumb:
        return [(code[i:i + 2], code[i:i + 2], refs.get(i)) for i in range(0, len(code), 2)]
    words = struct.unpack(f"<{len(code) // 4}I", code[:len(code) // 4 * 4])
    pool = {}
    for i, w in enumerate(words):
        if w & 0x0F7F0000 == 0x051F0000 and i not in pool.values():  # ldr rX, [pc, #n]
            to = i + 2 + ((w & 0xFFF) // 4 if w >> 23 & 1 else -((w & 0xFFF) // 4))
            if 0 <= to < len(words):
                pool[i] = to
    skip, out = set(pool.values()), []
    for i, w in enumerate(words):
        if i in skip:
            continue
        ref = refs.get(4 * i)
        if i in pool:
            ref = refs.get(4 * pool[i])
            value = "ref" if ref else words[pool[i]]
            out.append(((w & 0xF000, value), (shape(w) & 0xF000, value), ref))
        elif ref:
            out.append((("ref", w >> 24), ("ref", w >> 24), ref))
        else:
            out.append((w & 0xFF000000 if w >> 25 & 7 == 5 else w, shape(w), None))
    return out


def alike(a: list, b: list) -> float:
    if not a or not b or min(len(a), len(b)) * 3 < max(len(a), len(b)):
        return 0.0
    m = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return m.ratio() if m.quick_ratio() > 0.45 else 0.0


def tokens(g: Region, s: Sym) -> list:
    return [t for _, t, _ in g.items(s)]


def align(xs: list, ys: list, score) -> list[tuple[int, int]]:
    """The order-preserving pairing with the highest total score."""
    n, m = len(xs), len(ys)
    if not n or not m:
        return []
    sc = [[score(x, y) for y in ys] for x in xs]
    best = [[0.0] * (m + 1) for _ in range(n + 1)]
    for i in range(n - 1, -1, -1):
        for j in range(m - 1, -1, -1):
            take = best[i + 1][j + 1] + sc[i][j] if sc[i][j] else -1.0
            best[i][j] = max(take, best[i + 1][j], best[i][j + 1])
    out, i, j = [], 0, 0
    while i < n and j < m:
        if sc[i][j] and best[i][j] == best[i + 1][j + 1] + sc[i][j]:
            out.append((i, j))
            i, j = i + 1, j + 1
        elif best[i][j] == best[i + 1][j]:
            i += 1
        else:
            j += 1
    return out


def pair_functions(e: Region, o: Region) -> dict[Key, Key]:
    pairs: dict[Key, Key] = {}
    for mod in e.image:
        a = [s for s in e.syms[mod] if s.kind == "function"]
        b = [s for s in o.syms[mod] if s.kind == "function"]
        blocks = difflib.SequenceMatcher(None, [e.masked(s) for s in a], [o.masked(s) for s in b], autojunk=False)
        for op, i1, i2, j1, j2 in blocks.get_opcodes():
            if op == "equal":
                hit = [(i1 + k, j1 + k) for k in range(i2 - i1)]
            else:
                la, lb = [tokens(e, s) for s in a[i1:i2]], [tokens(o, s) for s in b[j1:j2]]
                hit = [(i1 + i, j1 + j) for i, j in align(la, lb, lambda x, y: max(0.0, alike(x, y) - 0.5))]
                # a single one between two paired neighbours on both sides: likely the same, never more than weak by itself
                if not hit and i2 - i1 == j2 - j1 == 1 and min(len(la[0]), len(lb[0])) * 3 >= max(len(la[0]), len(lb[0])):
                    hit = [(i1, j1)]
            pairs.update({(mod, a[i].addr): (mod, b[j].addr) for i, j in hit})
        leftovers(e, o, a, b, pairs)
    return pairs


def leftovers(e: Region, o: Region, a: list[Sym], b: list[Sym], pairs: dict[Key, Key]) -> None:
    """Second look at what order and likeness left over in one module: the BIOS calls by
    name (they stand in another order in every region, among random filler), then the nearest neighbour or a function
    that moved, when it is clearly alike and nothing else is."""
    names = {s.name: s for s in b if s.module == "main" and s.addr < BIOS_END}
    for s in a:
        t = names.get(s.name) if s.module == "main" and s.addr < BIOS_END else None
        if t and pairs.get((s.module, s.addr)) != (t.module, t.addr):
            old = next((k for k, v in pairs.items() if v == (t.module, t.addr)), None)
            if old:
                del pairs[old]
            pairs[s.module, s.addr] = (t.module, t.addr)
    taken = set(pairs.values())
    la = [s for s in a if (s.module, s.addr) not in pairs]
    lb = [s for s in b if (s.module, s.addr) not in taken]
    lob = [tokens(o, s) for s in lb]
    order = {(s.module, s.addr): i for i, s in enumerate(b)}
    ia = {(s.module, s.addr): i for i, s in enumerate(a)}
    cand = []
    for s in la:
        i, ls = ia[s.module, s.addr], tokens(e, s)
        prev = next((order[pairs[k]] for j in range(i - 1, -1, -1) if (k := (s.module, a[j].addr)) in pairs), -1)
        for t, lt in zip(lb, lob, strict=True):
            near = abs(order[t.module, t.addr] - prev - 1) <= 2
            r = alike(ls, lt)
            if len(ls) >= 6 and r >= (0.5 if near else 0.7):
                cand.append((r + near, s, t))
    used: set[Key] = set()
    for _, s, t in sorted(cand, key=lambda c: -c[0]):
        if (s.module, s.addr) not in pairs and (t.module, t.addr) not in used:
            pairs[s.module, s.addr] = (t.module, t.addr)
            used.add((t.module, t.addr))


def identical(e: Region, o: Region, x: Sym, y: Sym) -> bool:
    return x.kind == y.kind != "bss" and x.size == y.size and e.masked(x) == o.masked(y)


def lined_up(e: Region, o: Region, x: Sym, y: Sym) -> list[tuple[Ref, Ref]]:
    """References at the same place in two paired symbols: the exact offset in identical ones and in data
    of the same size, else the instruction with at least two like neighbours."""
    if "bss" in (x.kind, y.kind) or x.kind != y.kind:
        return []
    if identical(e, o, x, y) or (x.kind == "data" and x.size == y.size):
        dy = dict(o.refs_in(y))
        return [(r, dy[k]) for k, r in e.refs_in(x) if k in dy]
    if x.kind == "data":
        return []
    ix, iy = e.items(x), o.items(y)
    hits = runs([t[0] for t in ix], [t[0] for t in iy])
    # between runs of equal instructions, once more without the choice of saved registers
    i0 = j0 = 0
    for i, j in [*hits, (len(ix), len(iy))]:
        if i > i0 and j > j0:
            hits = hits + [(i0 + a, j0 + b) for a, b in runs([t[1] for t in ix[i0:i]], [t[1] for t in iy[j0:j]])]
        i0, j0 = i + 1, j + 1
    return [(ix[i][2], iy[j][2]) for i, j in hits if ix[i][2] and iy[j][2]]


def runs(a: list, b: list) -> list[tuple[int, int]]:
    """The places of runs of three or more equal tokens, in order."""
    blocks = difflib.SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks()
    return [(i + k, j + k) for i, j, n in blocks if n >= 3 for k in range(n)]


class Votes(NamedTuple):
    exact: collections.Counter  # from identical pairs, at the exact offset
    near: collections.Counter  # from pairs that differ, by instruction

    def total(self, v: Key) -> int:
        return self.exact[v] + self.near[v]

    def weight(self, v: Key) -> int:
        return 4 * self.exact[v] + self.near[v]

    def places(self) -> set[Key]:
        return set(self.exact) | set(self.near)


class Matcher:
    """Pairs of two regions, the votes for them, and how sure each one is."""

    def __init__(self, e: Region, o: Region):
        self.e, self.o = e, o
        self._lines: dict[tuple[Key, Key], tuple[bool, list[tuple[Key, Key]]]] = {}
        self.order = pair_functions(e, o)
        self.pairs = dict(self.order)
        self._settle()
        self.proven = self.prove()

    def targets(self, k: Key, v: Key) -> tuple[bool, list[tuple[Key, Key]]]:
        """Whether two symbols are identical, and which (European, other) symbols they reach at like places."""
        if (k, v) not in self._lines:
            x, y, out = self.e.by[k], self.o.by[v], []
            for p, q in lined_up(self.e, self.o, x, y):
                hits = {s.module: (s, d) for s, d in self.o.find(q)}
                for s, d in self.e.find(p):
                    t = hits.get(s.module)
                    if t and t[1] == d and t[0].kind == s.kind:
                        out.append(((s.module, s.addr), (t[0].module, t[0].addr)))
            self._lines[k, v] = identical(self.e, self.o, x, y), out
        return self._lines[k, v]

    def count(self, among: set[Key] | None = None) -> dict[Key, Votes]:
        votes: dict[Key, Votes] = collections.defaultdict(lambda: Votes(collections.Counter(), collections.Counter()))
        for k, v in self.pairs.items():
            if among is None or k in among:
                same, hits = self.targets(k, v)
                for a, b in hits:
                    votes[a].exact[b] += same
                    votes[a].near[b] += not same
        return votes

    def _settle(self) -> None:
        seen = []
        while True:
            votes = self.count()
            new = self._functions(votes)
            new.update(self._data(votes))
            if new == self.pairs or new in seen:  # settled, or going round in a circle
                self.pairs = new
                break
            seen = [*seen[-3:], self.pairs]
            self.pairs = new

    def _functions(self, votes: dict[Key, Votes]) -> dict[Key, Key]:
        """Keep order's choice unless the votes prefer a function that is no less alike."""
        out = {k: v for k, v in self.pairs.items() if self.e.by[k].kind == "function"}
        back = {v: k for k, v in out.items()}
        wishes = []
        for k, c in votes.items():
            if self.e.by[k].kind == "function":
                for v in c.places():
                    now = out.get(k)
                    if v != now and c.weight(v) > (c.weight(now) if now else 0):
                        wishes.append((c.weight(v), k, v))
        for n, k, v in sorted(wishes, key=lambda w: (-w[0], w[1], w[2])):
            now, holder = out.get(k), back.get(v)
            if holder and votes[holder].weight(v) >= n:
                continue
            fit = self.fit(k, v)
            free = not now and not holder and (votes[k].exact[v] or n >= 2)  # nothing else wants either of them
            if (not free and fit < (self.fit(k, now) if now else 0.5)) or (holder and fit < self.fit(holder, v)):
                continue
            if holder:
                del out[holder]
            if now:
                del back[now]
            out[k], back[v] = v, k
            if holder and now and self.fit(holder, now) >= 0.8:
                out[holder], back[now] = now, holder
        return out

    def fit(self, k: Key, v: Key) -> float:
        x, y = self.e.by[k], self.o.by[v]
        return 1.0 if self.targets(k, v)[0] else 0.99 * alike(tokens(self.e, x), tokens(self.o, y))

    def _data(self, votes: dict[Key, Votes]) -> dict[Key, Key]:
        """The strongest votes first; two places with equally many votes leave an object open. Code that differs
        may load two objects in another order, so its votes alone never beat bytes that occur once on both sides."""
        twins = dict(unique_twins(self.e, self.o, "data"))
        owner = {v: k for k, v in twins.items()}
        for k, c in votes.items():
            for v in c.places():
                if c.exact[v] and self.e.by[k].kind != "function":
                    if twins.get(k, v) != v:
                        owner.pop(twins.pop(k), None)
                    if owner.get(v, k) != k:
                        twins.pop(owner.pop(v), None)
        wishes = []
        for k, c in votes.items():
            if self.e.by[k].kind != "function":
                rank = {v: c.weight(v) * (4 if self._telling(k, v) else 1) for v in c.places()
                        if twins.get(k, v) == v and owner.get(v, k) == k}
                if not rank:
                    continue
                best = max(rank.values())
                if sum(n == best for n in rank.values()) == 1:
                    wishes.append((best, k, max(rank, key=lambda v: rank[v])))
        out: dict[Key, Key] = {}
        taken = set()
        for _, k, v in sorted(wishes, key=lambda w: (-w[0], w[1], w[2])):
            if v not in taken:
                out[k] = v
                taken.add(v)
        for k, v in twins.items():
            if k not in out and v not in taken:
                out[k] = v
                taken.add(v)
        return out

    def _telling(self, k: Key, v: Key) -> bool:
        """Identical data that is more than a few zeros or pointers."""
        return self.targets(k, v)[0] and telling(self.e.masked(self.e.by[k])[0])

    def _reach(self, g: Region, k: Key, known: dict[Key, Key]) -> tuple | None:
        """What a symbol reaches, in European terms, or None while a target is not proven."""
        out = []
        for _, r in g.refs_in(g.by[k]):
            hit = g.find(r)
            if not hit or any((s.module, s.addr) not in known for s, _ in hit):
                return None
            out.append(tuple((known[s.module, s.addr], d) for s, d in hit))
        return tuple(out)

    def sound(self, k: Key, votes: dict[Key, Votes]) -> bool:
        """What `proven` asks of a row by itself: nothing votes against it, and every reference agrees."""
        c = votes[k]
        return self.state(k, votes) == "same" and not any(c.total(t) for t in c.places() if t != self.pairs[k])

    def prove(self, barred: set[Key] | None = None) -> set[Key]:
        """Start from code and data that occur once on both sides, go on along exact offsets; a twin is also
        proven when it alone reaches what it reaches. Only sound rows get in, so no proof rests on a row that
        is not `proven` itself. `barred`: rows that another region speaks against."""
        proven: set[Key] = set()
        votes = self.count()
        against = contrary(votes, self.pairs)
        fit = {k for k in self.pairs if self.sound(k, votes) and not against.get(k) and k not in (barred or ())}
        todo = [k for kind in ("function", "data") for k, v in unique_twins(self.e, self.o, kind, 16 if kind == "function" else 8)
                if self.pairs.get(k) == v and (kind == "function" or votes[k].total(v))]
        todo += [k for k in self.pairs if k[0] == "main" and k[1] < BIOS_END]
        groups = []
        for g in (self.e, self.o):
            by = collections.defaultdict(list)
            for mod, syms in g.syms.items():
                for s in syms:
                    if s.kind != "bss" and g.refs_in(s):
                        by[mod, s.kind, g.masked(s)].append((mod, s.addr))
            groups.append(by)
        while todo:
            while todo:
                k = todo.pop()
                if k in proven or k not in fit:
                    continue
                proven.add(k)
                todo += [a for a, b in self.targets(k, self.pairs[k])[1] if self.pairs.get(a) == b and a not in proven]
            mine = {k: k for k in proven}
            theirs = {self.pairs[k]: k for k in proven}
            for k, v in self.pairs.items():
                x = self.e.by[k]
                if k in proven or k not in fit or x.kind == "bss":
                    continue
                here = self._reach(self.e, k, mine)
                if not here or here != self._reach(self.o, v, theirs):
                    continue
                like = (k[0], x.kind, self.e.masked(x))
                if (all(t == k or self._reach(self.e, t, mine) not in (None, here) for t in groups[0].get(like, []))
                        and all(t == v or self._reach(self.o, t, theirs) not in (None, here) for t in groups[1].get(like, []))):
                    todo.append(k)
        return proven

    def state(self, k: Key, votes: dict[Key, Votes]) -> str:
        x, y = self.e.by[k], self.o.by[self.pairs[k]]
        if x.kind == "bss":
            return "same" if x.size == y.size and votes[k].total(self.pairs[k]) else "differs"
        if not self.targets(k, self.pairs[k])[0]:
            return "differs"
        if x.kind == "data" and not votes[k].total(self.pairs[k]):
            return "bytes"
        for (_, p), (_, q) in zip(self.e.refs_in(x), self.o.refs_in(y), strict=True):
            there = {(s.module, s.addr, d) for s, d in self.o.find(q)}
            if not any((*self.pairs.get((s.module, s.addr), ("", 0)), d) in there for s, d in self.e.find(p)):
                return "refs"
        return "same"

    def confidence(self, k: Key, votes: dict[Key, Votes]) -> str:
        v, c = self.pairs[k], votes[k]
        yes = c.total(v)
        no = sum(c.total(t) for t in c.places()) - yes
        if not no and k in self.proven:
            return "proven"
        # what a function reaches speaks for it as well as what reaches it
        same, hits = self.targets(k, v)
        good = sum(self.pairs.get(a) == b for a, b in hits)
        clear = c.exact[v] or yes >= 2 or (good >= 3 and good * 5 >= len(hits) * 4)
        return "callers" if clear and no * 3 <= yes else "weak"


def telling(body: bytes) -> bool:
    return len(body) >= 8 and len(set(body.replace(b"\xff", b"\0"))) > 2


def unique_twins(e: Region, o: Region, kind: str, least: int = 8) -> list[tuple[Key, Key]]:
    """Objects whose masked bytes occur exactly once in the module on both sides."""
    out = []
    for mod in e.image:
        sides = []
        for g in (e, o):
            by = collections.defaultdict(list)
            for s in g.syms[mod]:
                if s.kind == kind and s.size >= least:
                    body = g.masked(s)
                    if kind == "function" or telling(body[0]):
                        by[body].append((mod, s.addr))
            sides.append(by)
        out += [(ks[0], sides[1][body][0]) for body, ks in sides[0].items() if len(ks) == 1 and len(sides[1].get(body, [])) == 1]
    return out


def table(regions: dict[str, Region]) -> list[list[str]]:
    e = regions["eur"]
    m = {r: Matcher(e, regions[r]) for r in OTHERS}
    uj = Matcher(regions["usa"], regions["jpn"])
    # what is clear in one other region only: go on from there to the third
    ways = {"jpn": ("usa", uj.pairs), "usa": ("jpn", {v: k for k, v in uj.pairs.items()})}
    for b, (a, step) in ways.items():
        free = set(m[b].pairs.values())
        for k, v in list(m[a].pairs.items()):
            to = step.get(v)
            if k not in m[b].pairs and to and to not in free and regions[b].by[to].kind == e.by[k].kind:
                m[b].pairs[k] = to
                free.add(to)
    votes = {r: m[r].count() for r in OTHERS}
    against = {r: contrary(votes[r], m[r].pairs) for r in OTHERS}
    # EUR -> USA -> JPN must not end elsewhere than EUR -> JPN
    astray = {r: {k for k, v in m[r].pairs.items() if ways[r][1].get(m[ways[r][0]].pairs.get(k)) not in (None, v)} for r in OTHERS}
    for r in OTHERS:
        m[r].proven = m[r].prove(astray[r])
    rows = []

    def sure(r: str, k: Key) -> str:
        # votes that lead another European object to this partner count against the row as well
        crowded = against[r].get(k, 0) * 3 > votes[r][k].total(m[r].pairs[k])
        return "weak" if k in astray[r] or crowded else m[r].confidence(k, votes[r])

    def cells(r: str, y: Sym | None, k: Key | None = None) -> list[str]:
        if y is None:
            return ["-"] * 5
        return [y.name, f"{y.addr:#010x}", f"{y.size:#x}", *((m[r].state(k, votes[r]), sure(r, k)) if k else ("only", "-"))]

    got = {r: set(m[r].pairs.values()) for r in OTHERS}
    for mod in e.image:
        for s in e.syms[mod]:
            row, k = [s.name, mod, s.kind, f"{s.addr:#010x}", f"{s.size:#x}"], (mod, s.addr)
            for r in OTHERS:
                to = m[r].pairs.get(k)
                row += cells(r, regions[r].by[to] if to else None, k)
            rows.append(row)
        # what Europe has not: pair USA and JPN with each other
        left = {r: [s for s in regions[r].syms[mod] if (mod, s.addr) not in got[r]] for r in OTHERS}
        seen, in_jpn = set(), set(left["jpn"])
        for s in left["usa"]:
            j = uj.pairs.get((mod, s.addr))
            j = regions["jpn"].by[j] if j and regions["jpn"].by[j] in in_jpn else None
            seen.add(j)
            rows.append(["-", mod, s.kind, "-", "-", *cells("usa", s), *cells("jpn", j)])
        rows += [["-", mod, s.kind, "-", "-", *cells("usa", None), *cells("jpn", s)] for s in left["jpn"] if s not in seen]
    return rows


def contrary(votes: dict[Key, Votes], pairs: dict[Key, Key]) -> dict[Key, int]:
    """Per European symbol: votes that lead another symbol to its partner."""
    owner = {v: k for k, v in pairs.items()}
    out: dict[Key, int] = collections.Counter()
    for k, c in votes.items():
        for v in c.places():
            if pairs.get(k) != v and v in owner:
                out[owner[v]] += c.total(v)
    return out


def audit(regions: dict[str, Region], rows: list[list[str]]) -> list[str]:
    """Read the pairs from the finished table, count the votes of all places anew, list every one that
    disagrees, and compare the three regions with each other. Trusts nothing the pairing worked out."""
    e, out = regions["eur"], []
    maps = {}
    for i, r in enumerate(OTHERS):
        at = 5 + 5 * i
        rs = [x for x in rows if x[0] != "-" and x[at] != "-"]
        maps[r] = {(x[1], int(x[3], 16)): (x[1], int(x[at + 1], 16)) for x in rs}
        conf = {(x[1], int(x[3], 16)): x[at + 4] for x in rs}
        if len(set(maps[r].values())) != len(maps[r]):
            out.append(f"{r}\ttwo European objects share a partner")
        o, votes = regions[r], collections.defaultdict(collections.Counter)
        for k, v in maps[r].items():
            for p, q in lined_up(e, o, e.by[k], o.by[v]):
                there = {s.module: (s, d) for s, d in o.find(q)}
                here = e.find(p)
                if not any(s.module in there and there[s.module][0].kind == s.kind and there[s.module][1] == d
                                               for s, d in here):
                    a, b = (f"{x[0].name}+{x[1]:#x}" if x else "nothing known" for x in (next(iter(here), None), next(iter(there.values()), None)))
                    out.append(f"{r}\t{e.by[k].name}\treaches {a}\t{o.by[v].name} ({conf[k]}) reaches {b}")
                for s, d in here:
                    t, off = there.get(s.module, (None, 0))
                    if t and t.kind == s.kind and off == d:
                        votes[s.module, s.addr][t.module, t.addr] += 1
        for k, c in sorted(votes.items()):
            v = maps[r].get(k)
            for t, n in c.most_common():
                if t != v:
                    has = f"{o.by[v].name} ({c[v]} votes, {conf[k]})" if v else "no partner"
                    out.append(f"{r}\t{e.by[k].name}\thas {has}\t{n} for {o.by[t].name}")
    for x in rows:
        if x[9] == "proven" and x[14] == "proven" and x[2] != "bss":
            u, j = (regions[r].by[x[1], int(x[at], 16)] for r, at in (("usa", 6), ("jpn", 11)))
            if not identical(regions["usa"], regions["jpn"], u, j):
                out.append(f"both\t{x[0]}\tproven twice, but USA and JPN differ")
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true", help="write nothing; fail when the table is out of date")
    ap.add_argument("--audit", action="store_true", help="write nothing; list the contradictions in the table on disk")
    a = ap.parse_args()
    regions = {r: Region(r) for r in ("eur", *OTHERS)}
    if a.audit:
        rows = [x.split("\t") for x in OUT.read_text(encoding="utf-8").splitlines()[1:]]
    else:
        rows = table(regions)
        text = "\n".join("\t".join(r) for r in [HEAD, *rows]) + "\n"
        if a.check:
            ok = OUT.exists() and OUT.read_text(encoding="utf-8") == text
            print("config/pairs.tsv is up to date" if ok else "config/pairs.tsv is out of date: run tools/pair_regions.py")
            return not ok
        OUT.write_text(text, encoding="utf-8", newline="\n")
    for i, r in enumerate(OTHERS):
        for kind in ("function", "data", "bss"):
            c = collections.Counter(x[8 + 5 * i] + ("/" + x[9 + 5 * i] if x[9 + 5 * i] != "-" else "") for x in rows if x[2] == kind)
            print(f"{r} {kind}: " + ", ".join(f"{k} {n}" for k, n in sorted(c.items())))
    found = audit(regions, rows)
    proven = [x for x in found if ", proven)" in x or "(proven) reaches" in x or x.startswith("both") or "share a partner" in x]
    print(f"votes against the table: {len(found)} lines, {len(proven)} of them against a proven row")
    print("\n".join(found if a.audit else proven))
    return bool(proven)


if __name__ == "__main__":
    sys.exit(main())
