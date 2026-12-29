#!/usr/bin/env python3
"""pair_regions.py: which function and data object in USA and JPN is which European one.

    python tools/pair_regions.py            # writes config/pairs.tsv
    python tools/pair_regions.py --check    # exit 1 when config/pairs.tsv is out of date

Reads extract/<region> (bytes) and config/<region> (names, sizes, references). Every function is turned
into words with calls and addresses masked. Functions pair by order inside their module (equal code
first, then the most alike between two equal neighbours). What sits at the same place in two paired
functions pairs too: that finds the data objects and corrects functions whose code is not unique.

Columns: name module kind addr size, then per region (usa, jpn) name addr size state. States:
  same    the same words once calls and addresses are masked, and every reference reaches the pair
          of what the European one reaches
  refs    the same words, but at least one reference reaches something else (or something unpaired)
  differs paired, but the code or data differs
  -       no counterpart
  only    (first name `-`) no European counterpart; USA and JPN on one row are each other's pair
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
HEAD = ["eur", "module", "kind", "addr", "size", *(f"{r}_{c}" for r in OTHERS for c in ("name", "addr", "size", "state"))]
Key = tuple[str, int]  # module, address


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
        cfg = root / "config" / region / "arm9"
        for mod in self.image:
            d = cfg if mod == "main" else cfg / mod if mod.endswith("tcm") else cfg / "overlays" / mod
            self._symbols(mod, d)
            for line in (d / "relocs.txt").read_text(encoding="utf-8").splitlines():
                m = re.match(r"from:(0x[0-9a-f]+) kind:(\S+) to:(0x[0-9a-f]+)(?: add:(-?0x[0-9a-f]+))? module:(\S+)", line)
                if m:
                    o = re.match(r"overlays?\(([\d,]+)\)", m[5])
                    mods = tuple(f"ov{int(x):03d}" for x in o[1].split(",")) if o else (m[5],)
                    self.refs[mod, int(m[1], 16)] = Ref(m[2], int(m[3], 16) + int(m[4] or "0", 16), mods)
        self.starts = {mod: [s.addr for s in ss] for mod, ss in self.syms.items()}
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
            if i >= 0 and ref.to - st[i] <= max(self.syms[mod][i].size, 0):
                out.append((self.syms[mod][i], ref.to - st[i]))
        return out

    def masked(self, s: Sym) -> tuple:
        """The words of a symbol, with every reference replaced by its kind."""
        code, refs = self.bytes(s), dict(self.refs_in(s))
        if s.thumb or s.kind != "function":
            b = bytearray(code)
            for o in refs:
                b[o:o + 4] = b"\xff\xff\xff\xff"
            return (bytes(b), tuple(refs))
        return tuple(("ref", w >> 24 if w >> 25 & 7 == 5 else 0) if 4 * i in refs else w
                     for i, w in enumerate(struct.unpack(f"<{len(code) // 4}I", code[:len(code) // 4 * 4])))

    def loose(self, s: Sym) -> list:
        """Like masked, with branch distances and literal offsets masked as well: for likeness."""
        if s.thumb:
            c = self.bytes(s)
            return [c[i:i + 2] for i in range(0, len(c), 2)]
        return [w if isinstance(w, tuple) else w & 0xFF000000 if w >> 25 & 7 == 5
                else w & 0xFFFFF000 if w & 0x0F7F0000 == 0x051F0000 else w for w in self.masked(s)]


def alike(a: list, b: list) -> float:
    if not a or not b or min(len(a), len(b)) * 3 < max(len(a), len(b)):
        return 0.0
    m = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return m.ratio() if m.quick_ratio() > 0.45 else 0.0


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
                la, lb = [e.loose(s) for s in a[i1:i2]], [o.loose(s) for s in b[j1:j2]]
                hit = [(i1 + i, j1 + j) for i, j in align(la, lb, lambda x, y: max(0.0, alike(x, y) - 0.5))]
                # one function between two paired neighbours on both sides is the same one, however changed
                if not hit and i2 - i1 == j2 - j1 == 1:
                    hit = [(i1, j1)]
            pairs.update({(mod, a[i].addr): (mod, b[j].addr) for i, j in hit})
        leftovers(e, o, a, b, pairs)
    return pairs


def leftovers(e: Region, o: Region, a: list[Sym], b: list[Sym], pairs: dict[Key, Key]) -> None:
    """Second look at what order and likeness left over in one module: a real name both sides have
    (the BIOS calls stand in another order in every region), then the nearest neighbour or a function
    that moved, when it is clearly alike and nothing else is."""
    names = {s.name: s for s in b if not s.name.startswith("func_")}
    for s in a:
        t = names.get(s.name)
        if t and pairs.get((s.module, s.addr)) != (t.module, t.addr):
            old = next((k for k, v in pairs.items() if v == (t.module, t.addr)), None)
            if old:
                del pairs[old]
            pairs[s.module, s.addr] = (t.module, t.addr)
    taken = set(pairs.values())
    la = [s for s in a if (s.module, s.addr) not in pairs]
    lb = [s for s in b if (s.module, s.addr) not in taken]
    lob = [o.loose(s) for s in lb]
    order = {(s.module, s.addr): i for i, s in enumerate(b)}
    ia = {(s.module, s.addr): i for i, s in enumerate(a)}
    cand = []
    for s in la:
        i, ls = ia[s.module, s.addr], e.loose(s)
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


def lined_up(e: Region, o: Region, x: Sym, y: Sym) -> list[tuple[Ref, Ref]]:
    """References at the same place in two paired symbols."""
    rx, ry = e.refs_in(x), o.refs_in(y)
    if x.kind != "function" or x.thumb:
        dy = dict(ry)
        return [(r, dy[k]) for k, r in rx if k in dy] if x.size == y.size else []
    if x.size == y.size and [k for k, _ in rx] == [k for k, _ in ry]:
        return [(p, q) for (_, p), (_, q) in zip(rx, ry, strict=True)]
    dx, dy, out = dict(rx), dict(ry), []
    for i, j, n in difflib.SequenceMatcher(None, e.loose(x), o.loose(y), autojunk=False).get_matching_blocks():
        if n >= 3:
            out += [(dx[4 * (i + k)], dy[4 * (j + k)]) for k in range(n) if 4 * (i + k) in dx and 4 * (j + k) in dy]
    return out


def same_content(e: Region, o: Region, pairs: dict[Key, Key]) -> bool:
    """Pair data objects whose bytes occur once among the unpaired ones of the module on both sides."""
    taken, new = set(pairs.values()), {}
    for mod in e.image:
        sides = []
        for g, gone in ((e, pairs), (o, taken)):
            by = collections.defaultdict(list)
            for s in g.syms[mod]:
                if s.kind == "data" and s.size >= 8 and (mod, s.addr) not in gone:
                    body = g.masked(s)
                    if len(set(body[0].replace(b"\xff", b"\0"))) > 2:
                        by[body].append((mod, s.addr))
            sides.append(by)
        for body, ks in sides[0].items():
            vs = sides[1].get(body, [])
            if len(ks) == len(vs) == 1:
                new[ks[0]] = vs[0]
    pairs.update(new)
    return bool(new)


def pair_all(e: Region, o: Region) -> dict[Key, Key]:
    """Functions by order, then everything else by the references of what is already paired."""
    funcs = pair_functions(e, o)
    pairs = dict(funcs)
    done: set[tuple[Key, Key]] = set()
    votes: dict[Key, collections.Counter] = collections.defaultdict(collections.Counter)
    while True:
        todo = [(k, v) for k, v in pairs.items() if (k, v) not in done]
        if not todo:
            if not same_content(e, o, pairs):
                break
            continue
        for k, v in todo:
            done.add((k, v))
            for p, q in lined_up(e, o, e.by[k], o.by[v]):
                hits = {s.module: (s, d) for s, d in o.find(q)}
                for s, d in e.find(p):
                    t = hits.get(s.module)
                    if t and t[1] == d and t[0].kind == s.kind:
                        votes[s.module, s.addr][t[0].module, t[0].addr] += 1
        taken = {v: k for k, v in pairs.items()}
        for k, c in sorted(votes.items(), key=lambda kv: -max(kv[1].values())):
            v = c.most_common(1)[0][0]
            if k not in pairs and v not in taken:
                pairs[k] = v
                taken[v] = k
    # twins with the same code: let the callers decide, when they agree and nobody loses a better partner
    back = {v: k for k, v in pairs.items()}
    for k, c in votes.items():
        v, n = c.most_common(1)[0]
        if k in funcs and pairs[k] != v and c[pairs[k]] == 0 and n >= 2:
            k2 = back.get(v)
            if k2 is None or votes[k2][v] == 0:
                old = pairs[k]
                pairs[k] = v
                back[v] = k
                back.pop(old, None)
                if k2 is not None:
                    pairs.pop(k2)
                    if votes[k2][old] or e.masked(e.by[k2]) == o.masked(o.by[old]):
                        pairs[k2] = old
                        back[old] = k2
    return pairs


def state(e: Region, o: Region, x: Sym, y: Sym, pairs: dict[Key, Key]) -> str:
    if x.kind == "bss":
        return "same" if x.size == y.size else "differs"
    if x.size != y.size or e.masked(x) != o.masked(y):
        return "differs"
    for (_, p), (_, q) in zip(e.refs_in(x), o.refs_in(y), strict=True):
        here, there = e.find(p), {(s.module, s.addr, d) for s, d in o.find(q)}
        if not any((*pairs.get((s.module, s.addr), ("", 0)), d) in there for s, d in here) and (here or there):
            return "refs"
    return "same"


def table(regions: dict[str, Region]) -> list[list[str]]:
    e = regions["eur"]
    maps = {r: pair_all(e, regions[r]) for r in OTHERS}
    # what is clear in one other region only: go on from there to the third
    uj = pair_all(regions["usa"], regions["jpn"])
    for a, b, step in (("usa", "jpn", uj), ("jpn", "usa", {v: k for k, v in uj.items()})):
        free = set(maps[b].values())
        for k, v in list(maps[a].items()):
            to = step.get(v)
            if k not in maps[b] and to and to not in free and regions[b].by[to].kind == e.by[k].kind:
                maps[b][k] = to
                free.add(to)
    rows = []

    def cells(r: str, x: Sym | None, y: Sym | None) -> list[str]:
        if y is None:
            return ["-"] * 4
        return [y.name, f"{y.addr:#010x}", f"{y.size:#x}", state(e, regions[r], x, y, maps[r]) if x else "only"]

    got = {r: set(maps[r].values()) for r in OTHERS}
    for mod in e.image:
        for s in e.syms[mod]:
            row = [s.name, mod, s.kind, f"{s.addr:#010x}", f"{s.size:#x}"]
            for r in OTHERS:
                to = maps[r].get((mod, s.addr))
                row += cells(r, s, regions[r].by[to] if to else None)
            rows.append(row)
        # what Europe has not: pair USA and JPN with each other
        left = {r: [s for s in regions[r].syms[mod] if (mod, s.addr) not in got[r]] for r in OTHERS}
        if any(left.values()):
            seen = set()
            in_jpn = set(left["jpn"])
            for s in left["usa"]:
                j = uj.get((mod, s.addr))
                j = regions["jpn"].by[j] if j and regions["jpn"].by[j] in in_jpn else None
                seen.add(j)
                rows.append(["-", mod, s.kind, "-", "-", *cells("usa", None, s), *cells("jpn", None, j)])
            rows += [["-", mod, s.kind, "-", "-", *["-"] * 4, *cells("jpn", None, s)] for s in left["jpn"] if s not in seen]
    return rows


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true", help="write nothing; fail when the table is out of date")
    a = ap.parse_args()
    rows = table({r: Region(r) for r in ("eur", *OTHERS)})
    text = "\n".join("\t".join(r) for r in [HEAD, *rows]) + "\n"
    if a.check:
        ok = OUT.exists() and OUT.read_text(encoding="utf-8") == text
        print("config/pairs.tsv is up to date" if ok else "config/pairs.tsv is out of date: run tools/pair_regions.py")
        return not ok
    OUT.write_text(text, encoding="utf-8", newline="\n")
    for i, r in enumerate(OTHERS):
        for kind in ("function", "data", "bss"):
            c = collections.Counter(x[8 + 4 * i] for x in rows if x[2] == kind)
            print(f"{r} {kind}: " + ", ".join(f"{k} {n}" for k, n in sorted(c.items())))
    return 0


if __name__ == "__main__":
    sys.exit(main())
