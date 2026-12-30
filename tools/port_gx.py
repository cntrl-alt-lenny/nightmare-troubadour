#!/usr/bin/env python3
"""port_gx.py: carry functions of GX Spirit Caller over to this game, with their names.

    python tools/port_gx.py compile            # all GX C with this game's compilers, cached in build/
    python tools/port_gx.py find               # look for it here and spread the names
    python tools/port_gx.py write              # write the C files and headers, the names and the units
    python tools/port_gx.py clear              # take an earlier write back; then find and write afresh
    python tools/port_gx.py check              # compile every C unit again and compare it with the original

Run it again after the function list, the names or the GX project changed: it works by address, leaves units
that exist alone and adds to headers only what they lack. Names and evidence: docs/ledger/port-names.tsv.
"""
from __future__ import annotations

import argparse
import collections
import concurrent.futures
import functools
import hashlib
import os
import pickle
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import NamedTuple

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402
import port_gx_cards as cards  # noqa: E402
import port_gx_declarations as declarations  # noqa: E402
import port_gx_headers as heads  # noqa: E402
import proven_objects  # noqa: E402
from port_gx_layout import COMMANDS_ONLY_IN_GX, LAYOUT, NEW, RULES  # noqa: E402

ROOT = match.ROOT
GX = Path(os.environ.get("GX_ROOT", "C:/Users/leona/Dev/gx-spirit-caller/brain"))
OUT = ROOT / "build/port_gx"
COMPILERS = ("1.2/base",)  # docs/compiler-map.tsv


CPLUSPLUS = re.compile(r"(?ms)^#(ifdef|ifndef) __cplusplus\n(.*?)(?:^#else\b[^\n]*\n(.*?))?^#endif[^\n]*\n")


@functools.lru_cache(1)
def card_names() -> tuple[dict[str, str], dict[str, str], dict[str, str]]:
    """What the card list of this game changes: constants, titles in names, titles in comments."""
    return cards.renamed({h: (GX / h).read_text(encoding="utf-8") for h in cards.HEADERS}, GX)


def for_this_game(rel: str, text: str) -> str:
    """A GX file as this game needs it: its own layouts and numbers (port_gx_layout.py), and what 1.2 asks for."""
    if rel in LAYOUT:
        text = LAYOUT[rel](text)
    for folder, rule in RULES.items():
        if rel.startswith(folder):
            text = rule(rel, text)
    text = declarations.plain(rel, text)
    if rel in cards.HEADERS:
        text = cards.header(text)
    if const := card_names()[0]:
        text = re.sub(r"\b[A-Z][A-Z0-9_]+\b", lambda m: const.get(m[0], m[0]), text)
    if rel.startswith("include/game/ov002_"):  # no C++ file here needs its own view of these
        text = CPLUSPLUS.sub(lambda m: (m[3] or "") if m[1] == "ifdef" else m[2], text)
    if rel == "include/game/save_labels.h":  # 1.2 refuses an array without a size inside a struct
        text = text.replace("fields[];", "fields[1];").replace("paths[];", "paths[1];")
    return re.sub(r"(__memcpy\(void \*\w+, )const (?=void)", r"\1", text)  # its own declaration has no const


def include_dirs(root: Path) -> list[Path]:
    return [root / "include", *sorted(p for p in (root / "libs").rglob("include") if p.is_dir())]


TREE = OUT / "gx"  # the GX sources as this game's compiler takes them


def make_tree() -> dict[str, str]:
    """Write that tree; gives each C file's fingerprint, its headers included."""
    texts = {}
    for d in ("include", "libs", "src/main", *(o.relative_to(GX).as_posix() for o in sorted(GX.glob("src/overlay*")))):
        for f in sorted((GX / d).rglob("*")):
            if f.suffix in (".c", ".cpp", ".h"):
                rel = f.relative_to(GX).as_posix()
                texts[rel] = for_this_game(rel, f.read_text(encoding="utf-8"))
    for rel in LAYOUT:
        if rel not in texts:
            raise ValueError(f"port_gx_layout.py: no file {rel}")
    for rel, t in texts.items():
        put(TREE / rel, t)
    roots = ["include", *(p.relative_to(GX).as_posix() for p in include_dirs(GX)[1:])]
    own = {rel: hashlib.sha1(t.encode()).hexdigest() for rel, t in texts.items()}
    names = {rel: re.findall(r'(?m)^\s*#\s*include\s+["<]([^">]+)[">]', t) for rel, t in texts.items()}

    @functools.lru_cache(None)
    def direct(rel: str) -> tuple[str, ...]:
        here = rel.rsplit("/", 1)[0]
        return tuple(q for n in names[rel] if (q := next((q for r in [here, *roots] if (q := os.path.normpath(f"{r}/{n}").replace("\\", "/")) in texts), "")))

    out = {}
    for rel in texts:
        if not rel.endswith(".h"):
            seen, todo = {rel}, [rel]
            while todo:
                for q in direct(todo.pop()):
                    if q not in seen:
                        seen.add(q)
                        todo.append(q)
            out[rel] = hashlib.sha1("".join(sorted(own[q] for q in seen)).encode()).hexdigest()
    return out


def compile_batch(files: list[str], cc: str) -> dict[str, bytes]:
    """Objects of many files of the tree: one process for a batch is much faster than one each."""
    inc = [x for d in include_dirs(TREE) for x in ("-i", d.relative_to(TREE).as_posix())]
    lang = "c++" if files[0].endswith(".cpp") else "c99"
    with tempfile.TemporaryDirectory(prefix="nt_") as t:
        p = subprocess.run([str(ROOT / "tools/mwccarm" / cc / "mwccarm.exe"), *(f for f in match.FLAGS if f != "-requireprotos"), *inc, f"-lang={lang}", "-d", "eur", "-c", *files, "-o", t],
                           cwd=TREE, capture_output=True, text=True, errors="replace", timeout=600)
        if p.returncode == 0:
            return {f: (Path(t) / (Path(f).stem + ".o")).read_bytes() for f in files}
    if len(files) == 1:
        put(OUT / "errors" / (files[0] + ".txt"), p.stdout + p.stderr)
        return {files[0]: b""}
    half = len(files) // 2
    return compile_batch(files[:half], cc) | compile_batch(files[half:], cc)


def cmd_compile(a) -> None:
    marks = make_tree()
    for cc in a.cc:
        store = OUT / f"objects-{cc.replace('/', '-')}.pickle"
        old = pickle.loads(store.read_bytes()) if store.exists() else {}
        out = {f: old[f] for f, m in marks.items() if f in old and old[f][0] == m and old[f][1]}  # a failure is tried again
        todo = [f for f in marks if f not in out]
        batches, stems = [[]], set()
        for f in sorted(todo, key=lambda f: (f.endswith(".cpp"), f)):
            stem = Path(f).stem.lower()
            if len(batches[-1]) >= 40 or stem in stems or batches[-1] and batches[-1][0].endswith(".cpp") != f.endswith(".cpp"):
                batches.append([])
                stems = set()
            batches[-1].append(f)
            stems.add(stem)
        with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
            for done in ex.map(lambda b, cc=cc: compile_batch(b, cc) if b else {}, batches):
                out.update({f: (marks[f], o) for f, o in done.items()})
        store.write_bytes(pickle.dumps(out))
        for f, (_, o) in out.items():
            if o:
                (OUT / "errors" / (f + ".txt")).unlink(missing_ok=True)
        print(f"{cc}: {len(todo)} files compiled; {sum(bool(o) for _, o in out.values())} of {len(out)} are good", flush=True)


Key = tuple[str, int]  # module, address


class Body(NamedTuple):
    key: Key  # place in GX
    name: str
    path: str  # source file in GX
    cc: str
    code: bytes
    relocs: dict[int, tuple[int, str, int]]
    data: dict[str, tuple[bytes, dict]]  # what the same file defines, by name
    thumb: bool


def parse_object(obj: bytes) -> tuple[dict, dict]:
    """(functions, data) of one object: name -> (bytes, relocations, thumb)."""
    sh, = struct.unpack_from("<I", obj, 32)
    n, = struct.unpack_from("<H", obj, 48)
    sec = [struct.unpack_from("<10I", obj, sh + 40 * i) for i in range(n)]
    symtab = next(s for s in sec if s[1] == 2)
    strs = sec[symtab[6]][4]
    syms = []
    for p in range(symtab[4], symtab[4] + symtab[5], 16):
        nm, v, sz, inf, _, ix = struct.unpack_from("<IIIBBH", obj, p)
        syms.append((obj[strs + nm:obj.index(b"\0", strs + nm)].decode("latin1"), v, sz, inf & 15, ix, inf >> 4))
    rel = collections.defaultdict(dict)
    for s in sec:
        if s[1] in (4, 9):
            for p in range(s[4], s[4] + s[5], 12 if s[1] == 4 else 8):
                off, info = struct.unpack_from("<II", obj, p)
                add = struct.unpack_from("<i", obj, p + 8)[0] if s[1] == 4 else 0
                name, v, _, kind, ix, _ = syms[info >> 8]
                if kind == 3 or not name:
                    hit = next((x for x in syms if x[4] == ix and x[3] in (1, 2) and x[1] <= add < x[1] + max(x[2], 1)), None)
                    name, add = (hit[0], add - hit[1]) if hit else (f"<section {ix}>", add)
                rel[s[7]][off] = (info & 255, name, add)
    funcs, data = {}, {}
    for name, v, sz, kind, ix, _ in syms:
        if kind in (1, 2) and 0 < ix < n and sz:
            thumb, v = bool(kind == 2 and v & 1), v & ~1 if kind == 2 else v
            raw = obj[sec[ix][4] + v:sec[ix][4] + v + sz] if sec[ix][1] != 8 else bytes(sz)
            (funcs if kind == 2 else data)[name] = (raw, {a - v: r for a, r in rel[ix].items() if v <= a < v + sz}, thumb)
    return funcs, data


def gx_units() -> dict[str, tuple[str, dict[str, tuple[int, int]]]]:
    """GX source path -> (module, section ranges)."""
    out = {}
    cfg = GX / "config/eur/arm9"
    for d in [cfg, cfg / "itcm", cfg / "dtcm", *sorted((cfg / "overlays").iterdir())]:
        mod, unit = "main" if d == cfg else d.name, None
        for line in (d / "delinks.txt").read_text(encoding="utf-8").splitlines():
            if re.match(r"\S.*:$", line):
                unit = line[:-1]
                out[unit] = (mod, {})
            elif unit and (m := re.match(r"\s+(\.\w+)\s+start:(0x\w+) end:(0x\w+)", line)):
                out[unit][1][m[1]] = (int(m[2], 16), int(m[3], 16))
    return out


NEW_AT = "new"


class GxNames:
    """Which place in GX a name means, seen from one file."""

    def __init__(self):
        self.g = match.Game("eur", GX)
        self.units = gx_units()
        for name in NEW:  # functions that GX lacks, under a place that cannot be real
            self.g.at[NEW_AT, name] = name
            self.g.names[name] = [(NEW_AT, name)]

    def key(self, name: str, path: str) -> Key | None:
        places = self.g.names.get(name, [])
        if len(places) == 1:
            return places[0]
        mod, secs = self.units.get(path, ("", {}))
        own = [p for p in places if p[0] == mod and any(a <= p[1] < b for a, b in secs.values())]
        near = [p for p in places if p[0] == mod]
        return own[0] if len(own) == 1 else near[0] if len(near) == 1 else None


def load_bodies(ccs, gx: GxNames) -> dict[Key, list[Body]]:
    out = collections.defaultdict(list)
    for cc in ccs:
        for rel, (_, obj) in pickle.loads((OUT / f"objects-{cc.replace('/', '-')}.pickle").read_bytes()).items():
            funcs, data = parse_object(obj) if obj else ({}, {})
            for name, (code, relocs, thumb) in funcs.items():
                k = gx.key(name, rel)
                if k and not any(b.code == code and b.relocs == relocs for b in out[k]):
                    out[k].append(Body(k, name, rel, cc, code, relocs, {**data, **funcs}, thumb))
    return out


DISPATCH_COMMAND, LAST_SHARED_COMMAND = 0x21D2F9C, 98  # the commands above it have no function of their own here


class Hit(NamedTuple):
    key: Key  # place here
    body: Body
    refs: list  # (GX name, addend, possible modules here, address here without the addend)


def text_ranges(g: match.Game) -> dict[str, tuple[int, int]]:
    out = {}
    cfg = g.root / "config" / g.region / "arm9"
    for mod in g.image:
        d = cfg if mod == "main" else cfg / mod if mod.endswith("tcm") else cfg / "overlays" / mod
        m = re.search(r"^\s+\.(?:text|itcm)\s+start:(0x\w+) end:(0x\w+)", (d / "delinks.txt").read_text(encoding="utf-8"), re.M)
        if m:
            out[mod] = (int(m[1], 16), int(m[2], 16))
    return out


def bind(g: match.Game, mod: str, addr: int, b: Body) -> list | None:
    """The references of `b` if it lies at this place, None if anything else differs."""
    base, img = g.image[mod]
    code, refs, i, n = img[addr - base:addr - base + len(b.code)], [], 0, len(b.code)
    step = 2 if b.thumb else 4
    while i < n:
        r, at = b.relocs.get(i), (mod, addr + i)
        ref = g.refs.get(at)
        if r is None:
            if code[i:i + step] != b.code[i:i + step] or ref or at in g.consts:
                return None
            i += step
            continue
        kind, name, add = r
        if at in g.consts:
            if (kind, name, add) != (2, g.consts[at], 0):
                return None
            i += 4
            continue
        if not ref or (kind == 2) != (ref.kind == "load"):
            return None
        add = add if kind == 2 else 0
        thumb = bool(struct.unpack_from("<I", code, i)[0] & 1 and ref.to & 1 == 0) if kind == 2 else ref.kind.endswith("thumb") != b.thumb
        if match.linked(kind, struct.unpack_from("<I", b.code, i)[0], addr + i, ref.to - add, add, thumb) != struct.unpack_from("<I", code, i)[0]:
            return None
        mods = ref.modules
        if mods[0] in ("none", "autoload"):
            mods = tuple(m for m in g.image if g.image[m][0] <= ref.to < g.image[m][0] + len(g.image[m][1])) or ("main",)
        refs.append((name, add, mods, (ref.to - add) & 0xFFFFFFFF))
        i += 4
    return refs


def plain_runs(b: Body) -> list[tuple[int, int]]:
    out, at = [], 0
    for r in [*sorted(b.relocs), len(b.code)]:
        if r > at:
            out.append((at, r))
        at = r + 4
    return out


def search(g: match.Game, b: Body, texts: dict, limit: int = 40) -> list[Hit]:
    runs = plain_runs(b)
    if not runs:
        return []
    lo, hi = max(runs, key=lambda r: r[1] - r[0])
    needle, out = b.code[lo:hi], []
    for mod, (start, end) in texts.items():
        base, img = g.image[mod]
        at = img.find(needle, start - base, end - base)
        while at >= 0:
            a = base + at - lo
            if a % (2 if b.thumb else 4) == 0 and a >= start and a + len(b.code) <= end:
                refs = bind(g, mod, a, b)
                if refs is not None:
                    out.append(Hit((mod, a), b, refs))
                    if len(out) > limit:
                        return out
            at = img.find(needle, at + 1, end - base)
    return out


# The duel's tables that lead from a card number to its functions: a card's function in one table and column has
# the same duty in both games. GX name, here (module, address), bytes in a row, rows here.
CARD_TABLES = [
    ("gOv002_Category2EffectRecords", ("ov020", 0x2276788), 24, 94),
    ("gOv002_PlayerStartedEffects", ("ov020", 0x2277058), 24, 107),
    ("gOv002_Category1EffectRecords", ("ov020", 0x2277A60), 24, 226),
    ("gOv002_Category0Effects", ("ov020", 0x2278F90), 24, 574),
    ("gOv002_AreaActions", ("ov020", 0x227C560), 16, 11),
    ("gOv002_AiChainReplyRules", ("ov020", 0x227C78C), 8, 44),
    ("gOv002_AiEventReplyCards", ("ov020", 0x227C8EC), 8, 130),
    ("gOv002_AiBattleCards", ("ov020", 0x227CCFC), 8, 4),
    ("gOv002_AiClosingPlayCards", ("ov020", 0x227CD1C), 8, 43),
    ("gOv002_AiOpeningPlayRules", ("ov020", 0x227CE74), 8, 46),
    ("gOv002_AiCardRules", ("ov020", 0x227CFE4), 8, 97),
    ("gOv002_AiMainPhaseOneCards", ("ov020", 0x227D2EC), 8, 139),
    ("gOv002_CardListHandlers", ("ov020", 0x227E0C4), 8, 186),
]

LABELS = {"gOv002_HandCounts": ("ov020", 0x2281058), "gOv002_MovingCard": ("ov020", 0x2281048)}  # inside the duel, and right before it


def card_table_pairs(g: match.Game, gx: match.Game) -> tuple[dict, dict]:
    """(GX function, function here) -> how many cards say so; GX function -> its cards in GX."""
    pairs, cards = collections.Counter(), collections.defaultdict(set)

    def rows(game, mod, addr, stride, n):
        out = {}
        for i in range(n):
            base, img = game.image[mod]
            card = struct.unpack_from("<I", img, addr + i * stride - base)[0]
            cols = {}
            for c in range(4, stride, 4):
                r = game.refs.get((mod, addr + i * stride + c))
                if r:
                    cols[c] = (r.modules[0], r.to)
            out[card] = None if card in out else cols
        return out

    for name, (mod, addr), stride, n in CARD_TABLES:
        (gmod, gaddr), = gx.names[name]
        later = min(a for m, a in gx.at if m == gmod and a > gaddr and gx.at[m, a].startswith("gOv"))
        here, there = rows(g, mod, addr, stride, n), rows(gx, gmod, gaddr, stride, (later - gaddr) // stride)
        for card, cols in there.items():
            for c, f in (cols or {}).items():
                cards[f].add((name, card, c))
                if here.get(card) and c in here[card]:
                    pairs[f, here[card][c]] += 1
    return pairs, cards


def jump_table(g: match.Game, f: match.Func) -> list[Key | None]:
    """The first function that each case of a function's first big switch calls."""
    code = g.code(f)
    word = [struct.unpack_from("<I", code, i)[0] for i in range(0, len(code) - 3, 4)]
    at = next((i + 2 for i, w in enumerate(word) if w & 0x0FFFFFF0 == 0x008FF100), len(word))  # addls pc, pc, rN, lsl #2
    out = []
    while at < len(word) and word[at] >> 24 == 0xEA:
        v = word[at] & 0xFFFFFF
        case = at + 2 + (v - (1 << 24) if v >> 23 else v)
        calls = [r for i in range(case, min(case + 12, len(word))) if word[i] >> 24 & 15 == 11 and (r := g.refs.get((f.module, f.addr + 4 * i)))]
        out.append((calls[0].modules[0], calls[0].to) if calls else None)
        at += 1
    return out


class Solver:
    """Settle which GX function lies where, from bytes, references and order."""

    LONG = 48  # bytes from which one place alone is proof

    def __init__(self, ccs):
        self.g, self.gx, self.texts = match.game("eur"), GxNames(), None
        self.texts = text_ranges(self.g)
        self.bodies = load_bodies(ccs, self.gx)
        self.hits = {k: h for k, bs in self.bodies.items() if (h := [x for b in bs for x in search(self.g, b, self.texts)])}
        self.rivals = collections.defaultdict(set)
        for k, h in self.hits.items():
            for x in h:
                self.rivals[x.key].add(k)
        self.here = {(f.module, f.addr): f for f in self.g.funcs.values()}
        self.done: dict[Key, Hit] = {}
        self.why: dict[Key, str] = {}
        self.place: dict[Key, Key] = {}  # GX -> here, from references and exact functions
        self.back: dict[Key, Key] = {}
        self.votes: dict[Key, dict[Key, set[Key]]] = {}
        self.conflicts: dict[Key, dict] = {}
        self.order = collections.defaultdict(list)
        for f in self.gx.g.funcs.values():
            self.order[f.module].append((f.addr, f.size, (f.module, f.addr)))
        self.index = {}
        for v in self.order.values():
            v.sort()
            self.index.update({k: (v, i) for i, (_, _, k) in enumerate(v)})

    def named(self, h: Hit):
        """(GX place or None, places it can mean here) for each reference that has a name of its own."""
        for name, _, mods, addr in h.refs:
            if name.startswith(("@", "<", ".")):
                continue
            k = self.gx.key(name, h.body.path)
            if not k and name in h.body.data:  # a variable that only this file knows
                k = (h.body.path, name)
            yield name, k, [(m, addr) for m in mods]

    def clash(self, h: Hit) -> list[str]:
        out = []
        for name, _, mods, addr in h.refs:
            own = h.body.data.get(name)
            if own and not own[1] and any(own[0]) and mods[0] in self.g.image:  # text or a table of the file itself
                base, img = self.g.image[mods[0]]
                if img[addr - base:addr - base + len(own[0])] != own[0]:
                    out.append(f"{name}: other contents")
        for name, k, places in self.named(h):
            if k in self.place and self.place[k] not in places:
                out.append(f"{name} is elsewhere")
            elif k and any(self.back.get(p, k) != k for p in places):
                out.append(f"{name}: that place is {next(self.back[p] for p in places if p in self.back)}")
            elif k and k not in self.place and k in self.hits and len(self.hits[k][0].body.code) >= 32:
                if not any(self.fit(k, p) for p in places):
                    out.append(f"{name}: its code is elsewhere")
        return out

    def agree(self, h: Hit) -> int:
        return len({k for _, k, places in self.named(h) if k in self.place and self.place[k] in places})

    def fit(self, k: Key, p: Key) -> Hit | None:
        for b in self.bodies.get(k, []):
            lo, hi = self.texts.get(p[0], (0, 0))
            if lo <= p[1] and p[1] + len(b.code) <= hi and (r := bind(self.g, *p, b)) is not None:
                return Hit(p, b, r)
        return None

    def alike(self, k: Key, p: Key) -> float:
        """Percentage of equal words between the GX function and what lies here; 0 if one is missing."""
        f, b = self.here.get(p), self.bodies.get(k)
        if f and b:
            return max(match.compare(self.g, f, match.ObjFunc(f.name, x.code, x.relocs)).score for x in b)
        old = self.gx.g.funcs.get(self.gx.g.at.get(k, ""))
        if not f or not old:
            return 0
        a, c = self.g.code(f), self.gx.g.code(old)  # kept as assembly there: compare the original bytes
        same = sum(a[i:i + 4] == c[i:i + 4] for i in range(0, min(len(a), len(c)), 4))
        return 100 * same * 4 / max(len(a), len(c))

    def names(self) -> list[tuple[Key, Key, str, str]]:
        """(GX place, place here, "exact" | "sure" | "doubtful", evidence) for everything that got a name."""
        out = []
        for k, p in sorted(self.place.items()):
            by = self.votes[k][p] - {k}
            table = sum(1 for b in by if b[0] == "table")
            callers = [b for b in by if b[0] != "table"]
            text = ", ".join(filter(None, [f"{table} rows of the card or command tables" if table else "",
                                           f"used by {len(callers)} exact functions" if callers else ""]))
            if k in self.done:
                out.append((k, p, "exact", self.why[k] + (f"; {text}" if text else "")))
            elif self.gx.g.at.get(k) in self.gx.g.funcs:
                alike = self.alike(k, p)
                sure = bool(table) or len(callers) > 1 or alike >= 50
                out.append((k, p, "sure" if sure else "doubtful", f"{text}, {alike:.0f}% alike"))
            else:
                out.append((k, p, "sure", text))
        return out

    def beside(self, k: Key, p: Key) -> int:
        """How many direct neighbours in GX are exact and lie directly beside this place too.

        A file's functions often stand in the opposite order here, so both orders count."""
        if k not in self.index:
            return 0
        v, i = self.index[k]
        size = len(self.bodies[k][0].code)
        near = [self.done.get(v[j][2]) if 0 <= j < len(v) else None for j in (i - 1, i + 1)]
        before = [bool(h and h.key[0] == p[0] and h.key[1] + len(h.body.code) == p[1]) for h in near]
        after = [bool(h and h.key[0] == p[0] and p[1] + size == h.key[1]) for h in near]
        return max(before[0] + after[1], after[0] + before[1])

    def close(self, k: Key, p: Key) -> int:
        """How many of the twenty nearest functions in GX are exact and near this place too."""
        if k not in self.index:
            return 0
        v, i = self.index[k]
        near = [self.done.get(v[j][2]) for j in range(max(0, i - 10), min(len(v), i + 11)) if j != i]
        return sum(1 for h in near if h and h.key[0] == p[0] and abs(h.key[1] - p[1]) < 0x2000)

    def accept(self, k: Key, h: Hit, why: str) -> None:
        self.done[k], self.why[k] = h, why
        self.vote(k, h.key, k)
        for _, r, places in self.named(h):
            if r and len(places) == 1:
                self.vote(r, places[0], k)

    def vote(self, k: Key, p: Key, by: Key) -> None:
        self.votes.setdefault(k, {}).setdefault(p, set()).add(by)
        if k in self.conflicts:
            return
        if len(self.votes[k]) > 1 or self.back.get(p, k) != k:
            self.conflicts[k] = self.votes[k]
            if k not in self.done:
                q = self.place.pop(k, None)
                if q:
                    self.back.pop(q, None)
            return
        self.place[k], self.back[p] = p, k

    def from_card_tables(self) -> None:
        """Names from the tables: one function there, one here, for every card that both games have."""
        pairs, cards = card_table_pairs(self.g, self.gx.g)
        there, here = collections.defaultdict(dict), collections.defaultdict(dict)
        for (a, b), n in pairs.items():
            there[a][b] = here[b][a] = n
        self.tables = there, here, cards
        self.by_table = {}
        for name, place in [*((n, p) for n, p, _, _ in CARD_TABLES), *LABELS.items()]:
            self.vote(self.gx.g.names[name][0], place, ("table", 0))
        for a, to in there.items():
            (b, n), = to.items() if len(to) == 1 else [(None, 0)]
            if n and len(here[b]) == 1:
                self.by_table[a] = b, n, len(cards[a])
                if n > 1 or len(cards[a]) == 1 or self.alike(a, b) >= 50:
                    for i in range(n):
                        self.vote(a, b, ("table", i))

    def from_commands(self) -> None:
        """Names from the switch that runs the duel's commands: the same commands in the same order, less two."""
        there = jump_table(self.gx.g, self.gx.g.funcs["Ov002_DispatchCommand"])
        here = jump_table(self.g, self.here["ov020", DISPATCH_COMMAND])
        for n, k in enumerate(there):
            m = n - sum(x < n for x in COMMANDS_ONLY_IN_GX)
            if n not in COMMANDS_ONLY_IN_GX and k and n < LAST_SHARED_COMMAND and here[m]:
                self.vote(k, here[m], ("table", n))

    def run(self) -> None:
        self.from_commands()
        for name, place in NEW.items():
            self.vote((NEW_AT, name), place, ("table", 0))
        self.from_card_tables()
        for rnd in range(60):
            before = len(self.done)
            for k in sorted(self.bodies):
                if k in self.done:
                    continue
                size = len(self.bodies[k][0].code)
                cand = {h.key: h for h in self.hits.get(k, []) if self.back.get(h.key, k) == k}
                if k in self.place:
                    h = cand.get(self.place[k]) or self.fit(k, self.place[k])
                    if h and not self.clash(h):
                        self.accept(k, h, "named by an exact function")
                    continue
                if k in self.index and size < 2 * self.LONG:  # places beside an exact neighbour
                    v, i = self.index[k]
                    for j in (i - 1, i + 1):
                        if 0 <= j < len(v) and (n := self.done.get(v[j][2])):
                            for at in (n.key[1] + len(n.body.code), n.key[1] - size):
                                p = (n.key[0], at)
                                if p not in cand and p not in self.back and (h := self.fit(k, p)):
                                    cand[p] = h
                good = [h for h in cand.values() if not self.clash(h)]
                if not good:
                    continue
                rank = {h.key: (self.beside(k, h.key), self.agree(h), min(self.close(k, h.key), 2)) for h in good}
                good.sort(key=lambda h: rank[h.key], reverse=True)
                h = good[0]
                near, refs, close = rank[h.key]
                if len(good) > 1 and (rank[good[1].key] == rank[h.key] or not (near or refs and close)):
                    continue
                others = [r for r in self.rivals[h.key] if r != k and r not in self.done and r not in self.place
                          and not self.clash(self.fit(r, h.key)) and self.beside(r, h.key) >= near]
                if others:
                    continue
                if size >= 100 or size >= self.LONG and (refs or close or not h.refs):
                    self.accept(k, h, "only place")
                elif near == 2 or near and size >= 12:
                    self.accept(k, h, f"{near} neighbours")
                elif size >= 24 and (refs and close or close == 2):
                    self.accept(k, h, f"{refs} references, {close} functions near")
            print(f"round {rnd + 1}: {len(self.done)} functions, {len(self.place)} names", flush=True)
            if len(self.done) == before:
                break


# ---- writing C files -------------------------------------------------------------------------------------------

OVERLAYS = {"002": "020", "001": "013", "004": "022"}  # GX overlay -> the one with its work here; ov000 keeps its number
PLACEHOLDER = re.compile(r"(?:func|data)_(?:ov\d{3}_)?[0-9a-f]{8}$")
IDENT = re.compile(r"[A-Za-z_]\w*")


ALIGNMENT = r"\s*\bALIGNED\s*\(\w+\)|\s*__attribute__\s*\(\(\s*aligned.*?\)\)(?=\s*[;=])"


class Chunk(NamedTuple):
    kind: str  # "pre", "comment", "blank", "decl", "function"
    text: str

    @property
    def code(self) -> str:
        return strip_comments(self.text)


def strip_comments(t: str) -> str:
    return re.sub(r'"(?:\\.|[^"\\])*"|/\*.*?\*/|//[^\n]*', lambda m: m[0] if m[0][0] == '"' else " ", t, flags=re.S)


def chunks(text: str) -> list[Chunk]:
    """Top-level pieces of a C file or header; joining their texts gives the file back."""
    out, i, n = [], 0, len(text)
    while i < n:
        start = i
        if m := re.compile(r"[ \t]*\n").match(text, i):
            i = m.end()
            out.append(Chunk("blank", text[start:i]))
        elif m := re.compile(r"[ \t]*#(?:[^\n\\]|\\\r?\n|\\.)*?(?=/\*|\n|$)").match(text, i):
            i = m.end()
            while text.startswith("/*", i):  # a comment that may run over several lines
                i = text.index("*/", i) + 2
                i = re.compile(r"[^\n/]*").match(text, i).end()
            i = min(i + 1, n)
            out.append(Chunk("pre", text[start:i]))
        elif m := re.compile(r"[ \t]*(/\*.*?\*/|//[^\n]*)[ \t]*(\n|$)", re.S).match(text, i):
            i = m.end()
            out.append(Chunk("comment", text[start:i]))
        elif m := re.compile(r'extern "C" \{[ \t]*\n|\}[ \t]*\n').match(text, i):
            i = m.end()
            out.append(Chunk("pre", text[start:i]))
        else:
            depth, body = 0, False
            while i < n:
                c = text[i]
                if text.startswith("/*", i):
                    i = text.index("*/", i) + 2
                    continue
                if text.startswith("//", i):
                    i = text.index("\n", i)
                    continue
                if c in "\"'":
                    i = re.compile(r"(['\"])(?:\\.|(?!\1).)*\1").match(text, i).end()
                    continue
                if c in "({[":
                    if c == "{" and depth == 0:
                        head = strip_comments(text[start:i])
                        body = bool(re.search(r"\)\s*$", head)) and "=" not in head
                    depth += 1
                elif c in ")}]":
                    depth -= 1
                i += 1
                if depth == 0 and (c == ";" or c == "}" and body):
                    break
            tail = re.compile(r"[ \t]*(/\*.*?\*/|//[^\n]*)?[ \t]*(\n|$)", re.S).match(text, i)
            i = tail.end() if tail else i
            out.append(Chunk("function" if body else "decl", text[start:i]))
    return out


def defines(c: Chunk) -> set[str]:
    """Names that a piece makes known: types, tags, enum constants, macros, variables, functions."""
    code = c.code if c.kind == "pre" else re.sub(ALIGNMENT, "", c.code)
    if c.kind == "pre":
        m = re.match(r"\s*#\s*define\s+(\w+)", code)
        return {m[1]} if m else set()
    if c.kind == "function":
        return {re.search(r"(\w+)\s*\([^{]*\{", code, re.S)[1]}
    if c.kind != "decl":
        return set()
    out = set(re.findall(r"\b(?:struct|union|enum)\s+(\w+)\s*\{", code))
    for body in re.findall(r"\benum\b[^{;]*\{([^}]*)\}", code):
        out |= {m[0] for part in body.split(",") if (m := IDENT.search(part))}
    if m := re.match(r"\s*(?:struct|union)\s+(\w+)\s*;", code):
        out.add(m[1])
    flat = code
    while (t := re.sub(r"\{[^{}]*\}", " ", flat)) != flat:
        flat = t
    flat = re.sub(r"=.*?(?=[,;])", "", flat, flags=re.S)
    if m := re.search(r"\(\s*\*\s*(?:const\s+|volatile\s+)?(\w+)", flat):  # pointer to a function
        if "typedef" in flat or not re.match(r"[^(]*\b\w+\s*\(\s*\w", flat):
            out.add(m[1])
    if m := re.match(r"[^(=]*?(\w+)\s*\((?!\s*\*)", flat):
        if m[1] not in ("void", "int"):
            out.add(m[1])
    if "(" not in flat:
        for part in flat.rstrip("; \n").split(","):
            if ids := IDENT.findall(re.sub(r"\[[^\]]*\]|:\s*\d+", "", part)):
                out.add(ids[-1])
    return out - {"enum", "struct", "union"}


class Names:
    """What every GX symbol is called here, and the text changes that follow from it."""

    def __init__(self, s: Solver):
        self.s, self.final, self.rename, self.trouble = s, {}, {}, []
        gxat = s.gx.g.at
        taken = {n: p for p, n in s.g.at.items()}
        self.status, self.local = {}, {}
        for k, p, status, _ in s.names():
            old, here = gxat.get(k), s.g.at.get(p)
            if not old and isinstance(k[1], str):
                self.own_variable(k, p, here, taken)
            if not old:
                continue
            if not here:
                self.trouble.append(f"{old}: no symbol at {p[0]} {p[1]:#010x}")
                continue
            title = cards.in_name(old, card_names()[1])
            if not title:
                self.trouble.append(f"{old}: this game has no such card")
            new = self.words(OWN_NAMES.get(old, title)) or here
            if status == "doubtful" or PLACEHOLDER.match(old) or not PLACEHOLDER.match(here):
                if new != here and not PLACEHOLDER.match(old) and status != "doubtful":
                    self.trouble.append(f"{old}: {here} has a name already")
                new = here
            elif taken.get(new, p) != p:
                self.trouble.append(f"{old}: {new} is taken by {taken[new]}")
                new = here
            taken[new] = p
            self.final[old], self.status[old] = new, status
            if new != here:
                self.rename[p] = here, new
        self.symbols = {n for n in s.gx.g.names if not n.startswith((".", "$"))}

    def own_variable(self, k: Key, p: Key, here: str | None, taken: dict) -> None:
        """A `static` of a GX file: with one file per function here it needs a name of its own."""
        subject = Path(k[0]).name.split("_")[0]
        new = self.words(k[1]) if not re.match(r"s[A-Z]", k[1]) else f"g{subject}{k[1][1:]}"
        new = OWN_NAMES.get(new, new)
        if here and (not PLACEHOLDER.match(here) or taken.get(new, p) != p):
            new = here
        if here:
            taken[new] = p
            self.local.setdefault(k[0], {})[k[1]] = new
            if new != here:
                self.rename[p] = here, new

    @staticmethod
    def words(t: str) -> str:
        return re.sub(r"(?<![A-Za-z])((?:g|s)?[oO][vV]|OV|overlay)(\d{3})(?!\d)", lambda m: m[1] + OVERLAYS.get(m[2], m[2]), t)

    def comment(self, t: str) -> str:
        """A comment without the sentences that rest on something only GX is known to have."""
        def bad(x: str) -> bool:
            words = set(IDENT.findall(x))
            return bool({w for w in words & self.symbols if w not in self.final and not PLACEHOLDER.match(w)}
                        or any(PLACEHOLDER.match(w) and w not in self.final for w in words)
                        or re.search(r"\b(0x)?022[0-9a-f]{5}\b|\bsrc/(usa|jpn)\b|\bUSA\b|\bJPN\b|\bWi-?Fi\b|\b\d+ (functions|users|callers|places|files|scenes)\b"
                                     r"|0x[0-9a-f]+ of the save", x)
                        or any(n.zfill(3) not in ("000", *OVERLAYS) for m in re.findall(r"[oO]verlays? (\d+(?:(?:, | and | to )\d+)*)", x)
                               for n in re.findall(r"\d+", m)))
        if not bad(t):
            return t
        lead, body = re.match(r"([ \t]*)/\*(.*)\*/", t, re.S).groups()
        rest = t[t.rindex("*/") + 2:]
        body = re.sub(r"\s*\n\s*\*?[ \t]*", " ", body).strip()
        parts = re.split(r"(?<=\.)\s+" if re.search(r"\.(\s|$)", body) else r"(?<=;)\s+", body)
        good = [x for i, x in enumerate(parts) if not bad(x) and not (i and bad(parts[i - 1]) and re.search(
            r"^(So|But|And|Both|These|This|The other)\b|\b([Ii]t|[Tt]hey|[Ii]ts|them|their|that)\b", x))]
        if not good or not re.search(r"\w{3}", " ".join(good)):
            return ""
        text = " ".join(good).rstrip(";: ")
        lines, line = [], lead + "/* "
        for w in f"{text} */".split(" "):
            if len(line) + len(w) > 100 and line.strip() not in ("/*", "*"):
                lines.append(line.rstrip())
                line = lead + " * "
            line += w + " "
        return "\n".join([*lines, line.rstrip()]) + rest

    def comments(self, t: str) -> str:
        for gx, here in card_names()[2].items():
            if gx in t:
                t = re.sub(r"/\*.*?\*/", lambda m, gx=gx, here=here: re.sub(rf"\b{re.escape(gx)}\b", here, m[0]), t, flags=re.S)
        t = re.sub(r'"(?:\\.|[^"\\\n])*"|[ \t]*/\*.*?\*/[ \t]*\n?', lambda m: m[0] if m[0][0] == '"' else self.tidy(m), t, flags=re.S)
        return t

    def tidy(self, m: re.Match) -> str:
        new = self.comment(m[0])
        if new or m[0].strip() == "":
            return new
        alone = m.start() == 0 or m.string[m.start() - 1] == "\n"
        return "" if alone or not m[0].endswith("\n") else "\n"

    def text(self, t: str, path: str = "") -> str:
        t = self.comments(t)
        own = self.local.get(path, {})

        def word(w: str) -> str:
            return own.get(w) or self.final.get(w) or (w if PLACEHOLDER.match(w) else self.words(w))
        return re.sub(r"[A-Za-z_]\w*", lambda m: word(m[0]), self.prose(t))

    @staticmethod
    def prose(t: str) -> str:
        return re.sub(r"\b([oO]verlay )(\d+)\b", lambda m: m[1] + str(int(OVERLAYS.get(m[2].zfill(3), m[2]))), t)

    def unknown(self, c: Chunk, local: set[str] = frozenset()) -> set[str]:
        """GX symbols in the code of a piece that this game is not known to have."""
        return {w for w in IDENT.findall(c.code) if w in self.symbols and w not in self.final and w not in local}


def drop_unknown(cs: list[Chunk], names: Names, gone: set[str]) -> list[Chunk]:
    """Leave out declarations and macros for things that only GX is known to have, with their comments."""
    keep = [True] * len(cs)
    changed = True
    while changed:
        changed = False
        for i, c in enumerate(cs):
            if not keep[i] or c.kind not in ("pre", "decl", "function") or c.kind == "pre" and not re.match(r"\s*#\s*define", c.text):
                continue
            words = set(IDENT.findall(c.code))
            own = defines(c)
            if c.kind == "function" and not re.match(r"[^{(]*\binline\b", c.code):
                continue
            if c.kind == "decl" and re.match(r"\s*typedef|\s*(struct|union|enum)\b[^()]*\{[^;]*\}\s*;", c.code):
                continue
            bad = names.unknown(c) | (words - own) & gone
            if bad and not (c.kind == "decl" and own - bad and own & set(names.final)):
                keep[i], changed = False, True
                if c.kind == "pre" or c.kind == "function":
                    gone |= own
    i = 0
    while i < len(cs):  # a comment goes with the lines directly below it
        if cs[i].kind == "comment":
            j = i + 1
            while j < len(cs) and cs[j].kind == "comment":
                j += 1
            k = j
            while k < len(cs) and cs[k].kind in ("decl", "function", "pre") and not re.match(r"\s*#\s*(if|el|end|inc)", cs[k].text):
                k += 1
            if k > j and not any(keep[j:k]):
                keep[i:j] = [False] * (j - i)
            i = j
        else:
            i += 1
    out = [c for c, y in zip(cs, keep, strict=True) if y]
    slim = [c for i, c in enumerate(out) if not (c.kind == "blank" and (i == 0 or out[i - 1].kind == "blank"))]
    while slim and slim[-1].kind == "blank":
        slim.pop()
    return slim


def extract(cs: list[Chunk], wanted: str) -> list[Chunk]:
    """One function of a file with several, and what it needs; the file's own data becomes `extern`."""
    made = [defines(c) for c in cs]
    need, keep = {wanted}, set()
    todo = [wanted]
    while todo:
        w = todo.pop()
        for i, c in enumerate(cs):
            if w in made[i] and i not in keep:
                if c.kind == "function" and w != wanted and not re.match(r"[^{(]*\binline\b", c.code):
                    keep.add(i)
                    head = c.code[:c.code.index("{")]
                    cs[i] = Chunk("decl", re.sub(r"^static\s+", "", " ".join(head.split())) + ";\n")
                else:
                    keep.add(i)
                for x in IDENT.findall(cs[i].code):
                    if x not in need:
                        need.add(x)
                        todo.append(x)
    out, declared = [], {wanted}
    for i, c in enumerate(cs):
        if c.kind == "pre" and re.match(r"\s*#\s*(include|pragma)", c.text):
            out.append(c)
        elif c.kind == "blank":
            out.append(c)
        elif c.kind == "comment" and i + 1 < len(cs) and i + 1 in keep and cs[i + 1].kind != "decl":
            out.append(c)
        elif i in keep:
            plain = re.sub(ALIGNMENT, "", c.code)
            if c.kind == "decl" and not re.match(r"\s*(typedef|extern|struct\s+\w+\s*[{;]|union\s+\w+\s*[{;]|enum)", plain) and ("(" not in plain or "=" in plain):
                t = re.sub(r"^\s*(static\s+)?", "extern ", c.code)  # data that stands in its own place here
                c = Chunk("decl", re.sub(r"\s*=.*;", ";", re.sub(ALIGNMENT, "", t), flags=re.S).rstrip() + "\n")
            if c.kind != "decl" or not made[i] or not made[i] <= declared:
                out.append(c)
            declared |= made[i] if c.kind == "decl" else set()
    return out


# Names of GX that say something wrong, also there.
OWN_NAMES = {"gWirelessTimer": "gWirelessActivity"}  # holds what the link is doing, 0 to 5: Wireless_SetActivity


# Kept out although exact: the source needs a trick that this project does not take.
HOLD = {"Snd_ResetInstrumentCursor": "a volatile local"}


class Writer:
    def __init__(self, s: Solver):
        self.s, self.names = s, Names(s)
        self.headers: dict[str, str] = {}  # path here -> text
        self.files: dict[str, tuple[str, Hit]] = {}
        self.extracted: set[str] = set()

    def path(self, gx: str) -> str:
        return self.names.words(gx)

    def header(self, gx: str) -> None:
        here = self.path(gx)
        if here in self.headers:
            return
        self.headers[here] = ""
        cs = drop_unknown(chunks((TREE / gx).read_text(encoding="utf-8")), self.names, set())
        self.headers[here] = self.names.text("".join(c.text for c in cs))
        self.includes(cs, gx)

    def wanted(self, root: Path) -> list[str]:
        """GX headers that C files of others include here."""
        back = {self.path(p.relative_to(GX).as_posix()): p.relative_to(GX).as_posix() for d in include_dirs(GX) for p in d.rglob("*.h")}
        dirs = [Path("include"), *(d.relative_to(GX) for d in include_dirs(GX)[1:])]
        out = []
        for d in ("src", "libs"):
            for f in (root / d).rglob("*.c"):
                for n in re.findall(r'(?m)^\s*#\s*include\s+["<]([^">]+)[">]', f.read_text(encoding="utf-8")):
                    out += [back[q] for r in dirs if (q := (r / n).as_posix()) in back][:1]
        return sorted(set(out))

    def includes(self, cs: list[Chunk], gx: str) -> None:
        for c in cs:
            if m := re.match(r'\s*#\s*include\s+["<]([^">]+)[">]', c.text):
                near = (GX / gx).parent / m[1]
                for q in [near, *(d / m[1] for d in include_dirs(GX))]:
                    if q.exists():
                        self.header(Path(os.path.normpath(q)).relative_to(GX).as_posix())
                        break
                else:
                    raise FileNotFoundError(f"{gx}: {m[1]}")

    def add(self, k: Key, h: Hit) -> None:
        name = self.names.final[h.body.name]
        gx = h.body.path
        cs = chunks((TREE / gx).read_text(encoding="utf-8"))
        folder, whole = gx.rsplit("/", 1)[0], True
        if len([c for c in cs if c.kind == "function"]) > 1 or any(b[0] and not b[2] for n, b in h.body.data.items() if n not in self.s.gx.g.funcs):
            cs, whole = extract(cs, h.body.name), False
        cs = drop_unknown(cs, self.names, set())
        self.includes(cs, gx)
        module = h.key[0]
        if module.startswith("ov"):
            folder = f"src/overlay{module[2:]}"
        elif folder.startswith("libs/") and re.match(r"(Ov\d|func_|Text_|Sprite_|Recipe_|Save_|Sound_|TextureVram_)", h.body.name):
            folder = "src/main"
        elif folder.startswith("src/overlay"):
            folder = "src/main" if module == "main" else f"src/main/{module}"
        if not whole:
            self.extracted.add(f"{folder}/{name}.c")
        self.files[f"{folder}/{name}.c"] = "".join(self.names.text(c.text, gx) for c in cs), h


def cmd_find(a) -> None:
    s = Solver(a.cc)
    print(f"{len(s.bodies)} GX functions, {len(s.hits)} occur here")
    s.run()
    pickle.dump(s, open(OUT / "solved.pickle", "wb"))
    n = collections.Counter()
    size = collections.Counter()
    for k, h in s.done.items():
        n[k[0], h.key[0], h.body.cc] += 1
        size[k[0], h.key[0], h.body.cc] += len(h.body.code)
    for x, c in n.most_common():
        print(*x, c, size[x])
    print("total", len(s.done), sum(size.values()), "conflicts", len(s.conflicts))
    n = collections.Counter((st, "function" if s.gx.g.at.get(k) in s.gx.g.funcs else "data") for k, _, st, _ in s.names())
    print(dict(n))


def config_dir(mod: str, region: str = "eur") -> Path:
    d = ROOT / "config" / region / "arm9"
    return d if mod == "main" else d / mod if mod.endswith("tcm") else d / "overlays" / mod


def put(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_text(encoding="utf-8") != text:
        path.write_text(text, encoding="utf-8", newline="\n")


def merge_header(old: str, new: str) -> str:
    """The header as it stands, plus the declarations that only the new text has."""
    have, want = chunks(old), chunks(new)
    known = set().union(*(defines(c) for c in have))
    for i, c in enumerate(want):
        d = defines(c)
        if not d or d & known or re.match(r"\s*#\s*define\s+\w+_H_?\s*$", c.text):
            continue
        at = next((n + 1 for w in reversed(want[:i]) if (e := defines(w)) for n, x in enumerate(have) if e & defines(x)), None)
        if at is None:
            at = next(n for n in range(len(have) - 1, -1, -1) if have[n].text.lstrip().startswith("#endif"))
        have.insert(at, c)
        known |= d
    return "".join(c.text for c in have)


def rename_symbols(rename: dict[Key, tuple[str, str]]) -> None:
    by_mod = collections.defaultdict(dict)
    for (mod, addr), names in rename.items():
        by_mod[mod][addr] = names
    for mod, at in by_mod.items():
        f, out = config_dir(mod) / "symbols.txt", []
        for line in f.read_text(encoding="utf-8").splitlines(keepends=True):
            m = re.match(r"(\S+)( kind:.* addr:)(0x[0-9a-f]+)", line)
            if m and (n := at.get(int(m[3], 16))) and n[0] == m[1]:
                line = n[1] + line[len(m[1]):]
            out.append(line)
        put(f, "".join(out))
    new = dict(rename.values())
    for d in ("src", "include", "libs"):
        for f in (ROOT / d).rglob("*.[ch]*"):
            if {"usa", "jpn"} & set(f.relative_to(ROOT).parts):
                continue
            t = f.read_text(encoding="utf-8")
            u = IDENT.sub(lambda m: new.get(m[0], m[0]), t)
            stem = f.name.split(".")[0]
            to = f.with_name(new.get(stem, stem) + f.name[len(stem):])
            if u != t:
                put(f, u)
            if to != f:
                f.rename(to)
                for x in (ROOT / "config/eur").rglob("delinks.txt"):
                    put(x, x.read_text(encoding="utf-8").replace(f.relative_to(ROOT).as_posix() + ":", to.relative_to(ROOT).as_posix() + ":"))


def read_units(mod: str) -> tuple[str, list[tuple[int, str]]]:
    """(the module's own lines, [(first address, unit text)]) of delinks.txt."""
    text = (config_dir(mod) / "delinks.txt").read_text(encoding="utf-8")
    head, *units = re.split(r"(?m)^(?=\S.*:\s*$)", text)
    return head.rstrip("\n") + "\n", [(int(re.search(r"start:(0x\w+)", u)[1], 16), u.strip("\n") + "\n") for u in units]


def write_ledger(s: Solver, w: Writer) -> None:
    """docs/ledger/port-names.tsv: why each name is here; port-doubtful.tsv: what is likely but not proven."""
    sure, doubt = [], []
    for k, p, status, why in s.names():
        old = s.gx.g.at.get(k)
        if not old or PLACEHOLDER.match(old):
            continue
        line = f"{p[0]}\t{p[1]:#010x}\t{w.names.words(old) if status == 'doubtful' else w.names.final.get(old, '')}\t{status}\t{why}\n"
        (doubt if status == "doubtful" else sure).append(line)
    done = {h.key for h in s.done.values()}
    for k, h in s.hits.items():  # identical code, but nothing says which function it is
        if k in s.done or k in s.place or len(h[0].body.code) < 24:
            continue
        for x in h:
            if len(h) <= 4 and x.key not in done and x.key not in s.back and not s.clash(x):
                doubt.append(f"{x.key[0]}\t{x.key[1]:#010x}\t{w.names.words(x.body.name)}\tdoubtful\t"
                             f"identical code, {len(h)} places, {len(s.rivals[x.key])} GX functions with it\n")
    head = "module\taddress\tname\tstatus\tevidence\n"
    put(ROOT / "docs/ledger/port-names.tsv", head + "".join(sorted(sure)))
    put(ROOT / "docs/ledger/port-doubtful.tsv", head + "".join(sorted(doubt)))


FILES = ROOT / "docs/ledger/port-files.tsv"  # what `write` made, with the hash of each file


def digest(text: str) -> str:
    return hashlib.sha1(text.encode()).hexdigest()


def cmd_clear(a) -> None:
    """Take back what an earlier `write` made and nobody has changed since: files, units and names."""
    kept = []
    gone = set()
    for line in FILES.read_text(encoding="utf-8").splitlines():
        path, mark = line.split("\t")
        f = ROOT / path
        if f.exists():
            if digest(f.read_text(encoding="utf-8")) == mark:
                f.unlink()
                gone.add(path)
            else:
                kept.append(path)
    g = match.Game("eur")
    for mod in g.image:
        head, units = read_units(mod)
        put(config_dir(mod) / "delinks.txt", head + "".join("\n" + u for _, u in units if u.split(":")[0] not in gone))
    rename = {}
    done = {Path(k).name.split(".")[0] for k in kept}
    for line in (ROOT / "docs/ledger/port-names.tsv").read_text(encoding="utf-8").splitlines()[1:]:
        mod, at, name = line.split("\t")[:3]
        p = (mod, int(at, 16))
        if name and g.at.get(p) == name and name not in done:
            kind = "func" if name in g.funcs else "data"
            rename[p] = name, f"{kind}_{mod + '_' if mod.startswith('ov') else ''}{p[1]:08x}"
    rename_symbols(rename)
    print(f"{len(gone)} files and {len(rename)} names taken back; changed since, so kept: {', '.join(kept) or 'none'}")


ARRAY = re.compile(r"((?:/\*.*?\*/\s*)*\s*extern\s[^;=()\[]*?)(\w+)\[[^\]]+\]", re.S)


def symbol_spans() -> dict[str, int]:
    """Bytes from each symbol to the next."""
    g, out = match.Game("eur"), {}
    last = {}
    for (mod, a), n in sorted(g.at.items()):
        if mod in last:
            out[last[mod][0]] = a - last[mod][1]
        last[mod] = n, a
    return out


def probe(headers: dict[str, str], roots: list[str], cc: str, jobs: int) -> dict[str, dict[heads.Field, tuple[int, int]]]:
    """For each header offset and size of the members of all its structures, as the compiler has them."""
    def one(path: str) -> dict:
        ask = []
        for c in chunks(headers[path]):
            st = heads.Struct(c.text) if c.kind == "decl" else None
            if st and st.ok:
                ask.append(heads.Field(st.name, ""))
                ask += [heads.Field(st.name, p) for _, p, bits in st.fields() if not bits]
            elif c.kind == "decl" and (m := ARRAY.match(c.text)):
                ask.append(heads.Field(m[2], ""))
        name = next(path[len(r) + 1:] for r in roots if path.startswith(r + "/"))
        f = OUT / "trial" / (path.replace("/", "_") + ".c")
        while ask:
            put(f, f"#include <{name}>\n" + "".join(
                f"unsigned int q{i}[2] = {{0, sizeof({q.type})}};\n" if not q.path else
                f"unsigned int q{i}[2] = {{(unsigned int)&((({q.type} *)0)->{q.path}), sizeof((({q.type} *)0)->{q.path})}};\n" for i, q in enumerate(ask)))
            obj, msg = match.compile_c(f, cc)
            if obj:
                data = parse_object(obj)[1]
                f.unlink()
                return {q: struct.unpack("<II", data[f"q{i}"][0]) for i, q in enumerate(ask)}
            bad = {int(n) - 2 for n in re.findall(re.escape(f.name) + r":(\d+):", msg)}
            if not bad:
                print(f"{path}: {' '.join(msg.split())[:200]}")
                return {}
            ask = [q for i, q in enumerate(ask) if i not in bad]
        return {}

    paths = [p for p in headers if any(p.startswith(r + "/") for r in roots)]
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        return collections.defaultdict(dict, zip(paths, ex.map(one, paths), strict=True))


def spare_numbers(headers: dict[str, str], texts: list[str]) -> dict[str, str]:
    """Without the numbers of cards and messages that this game has no text for, unless a file uses them."""
    used = {x for t in texts for x in IDENT.findall(strip_comments(t))}
    line = re.compile(r"(?m)^ +(CARD_ID_[0-9A-F]{4}|MSG_\d[0-9A-F]{3}) = 0x[0-9a-f]+,?\n")
    for t in headers.values():
        used.update(IDENT.findall(strip_comments(line.sub("", t))))
    out = {}
    for p, t in headers.items():
        t = line.sub(lambda m: m[0] if m[1] in used else "", t)
        out[p] = re.sub(r"(?:/\*[^*]*\*/\n)?enum \{\n*\};\n", "", t)
    return out


def proven_path(path: str, used: set[str]) -> bool:
    return all(x.split("[")[0] in used for x in path.split("."))


def arrange(w: Writer, others: dict[str, str], cc: str, jobs: int) -> dict[str, str]:
    """Settle the headers for all C files, mine and others; gives the other files that change with that."""
    for p, t in w.headers.items():  # with every member that GX knows, to look up what a member of a factory file is
        put(OUT / "full" / p, t)
    roots = ["include", *(d.relative_to(GX).as_posix() for d in include_dirs(GX)[1:])]
    a = heads.Arrange(spare_numbers(w.headers, [t for t, _ in w.files.values()] + list(others.values())),
                      {p: t for p, (t, _) in w.files.items()} | others, chunks, defines, roots)
    a.one_place()
    a.prune()
    a.hollow()
    a.empties()
    a.includes()
    a.local_externs()
    w.headers, files, w.full = a.texts()
    measured = set(re.findall(r"\bsizeof\s*\(\s*(\w+)\s*\)", "".join([*files.values(), *w.headers.values()])))
    for p, t in w.headers.items():
        put(ROOT / p, t)
    at = probe(w.headers, roots, cc, jobs)
    pieces = {p: chunks(t) for p, t in w.headers.items()}
    used = heads.used_by_struct(pieces, list(files.values()), defines, a.ids)
    spans = symbol_spans()
    for p, cs in pieces.items():
        out = []
        for i, c in enumerate(cs):
            st = heads.Struct(c.text) if c.kind == "decl" else None
            t = st.rewrite(used[p, i], at[p]) if st and st.ok else c.text
            if (m := ARRAY.match(t)) and m[2] not in measured and (q := at[p].get(heads.Field(m[2], ""))) and spans.get(m[2]) and not 0 <= spans[m[2]] - q[1] < 4:
                t = m[1] + m[2] + "[]" + t[m.end():]  # the table has another length here, not known by itself
            out.append(t)
        w.headers[p] = "".join(out)
        put(ROOT / p, w.headers[p])
    for whole in (True, False):  # an alternative of a union can have given it its size; if nothing helps, the text of GX stays
        after = probe(w.headers, roots, cc, jobs)
        for p, cs in pieces.items():
            out = []
            for i, (c, t) in enumerate(zip(cs, chunks(w.headers[p]), strict=True)):
                st = heads.Struct(c.text) if c.kind == "decl" else None
                if st and st.ok and any(after[p].get(q := heads.Field(st.name, x)) != at[p].get(q) for x in ["", *(x for _, x, bits in st.fields() if not bits and proven_path(x, used[p, i]))]):
                    print(f"{p}: {st.name} changed its layout, {'written again' if whole else 'left as in GX'}: "
                          + ", ".join(f"{x or 'size'} {at[p].get(heads.Field(st.name, x))} {after[p].get(heads.Field(st.name, x))}"
                                      for x in ["", *(x for _, x, bits in st.fields() if not bits and proven_path(x, used[p, i]))]
                                      if after[p].get(heads.Field(st.name, x)) != at[p].get(heads.Field(st.name, x)))[:200])
                    t = Chunk(c.kind, st.rewrite(used[p, i], at[p], whole=True) if whole else c.text)
                out.append(t.text)
            w.headers[p] = "".join(out)
            put(ROOT / p, w.headers[p])
    b = heads.Arrange(w.headers, files, chunks, defines, roots)  # without its spare members a structure needs fewer others
    b.prune()
    b.hollow()
    b.empties()
    b.includes()
    w.headers, files, _ = b.texts()
    gone = pieces.keys() - w.headers.keys()
    for p in gone:
        (ROOT / p).unlink()
    for p, t in w.headers.items():
        put(ROOT / p, t)
    lost = re.compile("|".join(rf'#include ["<]{re.escape(h.split("include/", 1)[1])}[">]\n' for h in sorted(gone)) or "$^")
    w.full = {p: lost.sub("", t) for p, t in w.full.items()}
    for p, (_, h) in w.files.items():
        w.files[p] = files[p], h
    return {p: files[p] for p in others if files[p] != others[p]}


def proven(g: match.Game, problem: str) -> bool:
    """A reference by an object's start where the original names a label inside it, for an object in proven_objects.txt."""
    m = re.search(r"`(\w+)`\+(0x[0-9a-f]+) is the right address, but the original names (\w+)", problem)
    f = ROOT / "config/eur" / proven_objects.FILE_NAME
    if not m or not f.exists():
        return False
    return any(x.base == m[1] and x.start + int(m[2], 16) < x.end for x in proven_objects.load(ROOT, "eur"))


def cmd_write(a) -> None:
    s = pickle.load(open(OUT / "solved.pickle", "rb"))
    w = Writer(s)
    taken = {}
    for mod in s.g.image:
        for _, u in read_units(mod)[1]:
            for m in re.finditer(r"\.text\s+start:(0x\w+) end:(0x\w+)", u):
                taken[mod, int(m[1], 16)] = u.split(":")[0]
    hold = set(a.hold) | set(HOLD)
    assembly = []
    for k, h in sorted(s.done.items()):
        f = s.here.get(h.key)
        if h.key in taken or not h.body.path.startswith(a.only) or h.body.name in hold:
            continue
        if not f or f.size != len(h.body.code):
            print(f"{h.body.name}: the function here has another size")
            continue
        if re.search(r"\basm\b", strip_comments((TREE / h.body.path).read_text(encoding="utf-8"))):
            assembly.append(h.body.name)
            continue
        w.add(k, h)
    print("assembly, not written:", *assembly)
    print("\n".join(w.names.trouble))
    rename_symbols(w.names.rename)
    for gx in w.wanted(ROOT):
        w.header(gx)
    others = {}
    for path in {p for d in ("src", "libs") for p in (ROOT / d).rglob("*.c")}:
        others[path.relative_to(ROOT).as_posix()] = path.read_text(encoding="utf-8")
    for path, text in w.headers.items():
        f = ROOT / path
        if f.exists():
            w.headers[path] = merge_header(f.read_text(encoding="utf-8"), text)
    for path, (text, _) in w.files.items():
        put(ROOT / path, text)
    changed = arrange(w, others, a.cc[0], a.jobs)
    print(f"{len(w.files)} files, {len(w.headers)} headers, {len(w.names.rename)} new names, {len(changed)} files of others to fit")
    match.game.cache_clear()
    g = match.Game("eur")

    def compare(path: str) -> str:
        obj, msg = match.compile_c(ROOT / path, a.cc[0])
        if not obj:
            return "does not compile: " + " ".join(msg.split())[:400]
        funcs = match.object_functions(obj)
        name, own = Path(path).stem, parse_object(obj)[1]
        if set(funcs) != {name} or own and path in w.files:
            return f"defines {', '.join([*funcs, *own])}"
        r = match.compare(g, g.funcs[name], funcs[name])
        problems = [x for x in r.problems if not proven(g, x)]
        return "" if r.exact or not problems else "; ".join(problems[:4])

    def settle(path: str, texts: list[str]) -> tuple[str, str]:
        """The first of some texts for a file that gives the original; the last one stays if none does."""
        first = ""
        for t in texts:
            put(ROOT / path, t)
            msg = compare(path)
            first = first or msg
            if not msg:
                return path, ""
        return path, first

    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        results = dict(ex.map(lambda p: settle(p, [w.files[p][0], w.full[p]]), w.files))
        theirs = dict(ex.map(lambda p: settle(p, [changed[p], others[p]] if p in changed else [others[p]]), others))
    bad = {p: m for p, m in results.items() if m}
    units = collections.defaultdict(list)
    for path, (_, h) in w.files.items():
        if path in bad:
            put(OUT / "refused" / path, (ROOT / path).read_text(encoding="utf-8"))
            (ROOT / path).unlink()
        else:
            units[h.key[0]].append((h.key[1], f"{path}:\n    complete\n    .text start:{h.key[1]:#010x} end:{h.key[1] + len(h.body.code):#010x}\n"))
    for mod, new in units.items():
        head, old = read_units(mod)
        put(config_dir(mod) / "delinks.txt", head + "".join("\n" + u for _, u in sorted(old + new)))
    write_ledger(s, w)
    put(FILES, "".join(f"{p}\t{digest((ROOT / p).read_text(encoding='utf-8'))}\n" for p in sorted([*w.headers, *(p for p in w.files if p not in bad)])))
    print(f"{len(results) - len(bad)} exact and written, {len(bad)} refused")
    for p, m in [*bad.items(), *((p, "(not mine) " + m) for p, m in theirs.items() if m)]:
        print(p, "|", m)


def cmd_check(a) -> None:
    """Compile every C unit of the EUR delinks and compare it with the original."""
    g, items = match.Game("eur"), []
    for mod in g.image:
        for _, u in read_units(mod)[1]:
            if (path := u.split(":")[0]).endswith(".c"):
                items.append((mod, path))

    def one(item):
        mod, path = item
        obj, msg = match.compile_c(ROOT / path, a.cc)
        if not obj:
            return path, "does not compile: " + " ".join(msg.split())[:300]
        r = [match.compare(g, g.funcs[n], o) if n in g.funcs else None for n, o in match.object_functions(obj).items()]
        return path, "" if r and all(x and x.exact for x in r) else "; ".join(p for x in r if x for p in x.problems[:3]) or "no known function"

    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        bad = [(p, m) for p, m in ex.map(one, items) if m]
    print(f"{len(items) - len(bad)} of {len(items)} C units are exact with {a.cc}")
    for p, m in bad:
        print(p, "|", m)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("compile")
    p.add_argument("--cc", nargs="*", default=COMPILERS)
    p.add_argument("--jobs", type=int, default=8)
    p.set_defaults(run=cmd_compile)
    p = sub.add_parser("find")
    p.add_argument("--cc", nargs="*", default=COMPILERS)
    p.set_defaults(run=cmd_find)
    p = sub.add_parser("write", help="write the files of the functions that are proven")
    p.add_argument("--only", default="", help="only GX paths that start with this")
    p.add_argument("--hold", nargs="*", default=[], help="GX names of functions to leave out")
    p.add_argument("--jobs", type=int, default=8)
    p.add_argument("--cc", nargs="*", default=COMPILERS)
    p.set_defaults(run=cmd_write)
    sub.add_parser("clear", help="take back what `write` made: files that nobody changed since, their units and the names").set_defaults(run=cmd_clear)
    p = sub.add_parser("check", help="compile every C unit and compare it with the original")
    p.add_argument("--cc", default=COMPILERS[0])
    p.add_argument("--jobs", type=int, default=8)
    p.set_defaults(run=cmd_check)
    a = ap.parse_args()
    a.run(a)
    return 0


if __name__ == "__main__":
    import port_gx  # pickles then name this module and not __main__
    sys.exit(port_gx.main())
