#!/usr/bin/env python3
"""match.py: compile one C draft and compare it with the original function, without a build.

    python tools/match.py eur func_02001234 draft.c                 # default compiler
    python tools/match.py eur func_02001234 draft.c --cc 1.2/sp4    # another one
    python tools/match.py eur func_02001234 draft.c --cc all        # every compiler, score only

The original comes from extract/<region> (bytes) and config/<region> (names, sizes, references).
Every byte counts: a call or address must reach the symbol, module and offset that relocs.txt has.
A name that symbols.txt does not know is reported and is never a match. Exit 0 = 100% MATCH.
The ROM build and check_references.py stay the proof; this is the quick check while drafting.
"""
from __future__ import annotations

import argparse
import collections
import difflib
import functools
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import NamedTuple

sys.path.insert(0, str(Path(__file__).resolve().parent))
from compilers import CC_FLAGS, compiler_of  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_CC = compiler_of("draft.c")
COMPILERS = ["1.2/base", "1.2/b56", "1.2/sp2", "1.2/sp2p3", "1.2/sp3", "1.2/sp4", "2.0/base", "2.0/sp1", "2.0/sp1p2", "2.0/sp1p5"]
FLAGS = [f for flag in CC_FLAGS if flag != "-sym on" for f in flag.split()]  # the build's own; debug information is no help here


class Ref(NamedTuple):
    kind: str
    to: int  # address, offset included
    modules: tuple[str, ...]
    base: int = 0  # the symbol's own address
    add: int = 0


class Func(NamedTuple):
    name: str
    module: str
    addr: int
    size: int
    thumb: bool


class Game:
    """One region's original code, names and references."""

    def __init__(self, region: str, root: Path = ROOT):
        self.region, self.root = region, root
        self.image: dict[str, tuple[int, bytes]] = {}
        self.names: dict[str, list[tuple[str, int]]] = collections.defaultdict(list)
        self.funcs: dict[str, Func] = {}
        self.at: dict[tuple[str, int], str] = {}
        self.refs: dict[tuple[str, int], Ref] = {}
        self.consts: dict[tuple[str, int], str] = {}  # words only the linker knows, such as ARM9_CTOR_START
        arm9 = root / "extract" / region / "arm9"
        self.image["main"] = (0x02000000, (arm9 / "arm9.bin").read_bytes())
        for tcm in ("itcm", "dtcm"):
            y = (arm9 / f"{tcm}.yaml").read_text()
            self.image[tcm] = (int(re.search(r"base_address: (\d+)", y)[1]), (arm9 / f"{tcm}.bin").read_bytes())
        ovs = root / "extract" / region / "arm9_overlays"
        for part in re.split(r"(?m)^\s*- (?=id:)", (ovs / "overlays.yaml").read_text())[1:]:
            i, base = int(re.search(r"id: (\d+)", part)[1]), int(re.search(r"base_address: (\d+)", part)[1])
            self.image[f"ov{i:03d}"] = (base, (ovs / f"ov{i:03d}.bin").read_bytes())
        cfg = root / "config" / region / "arm9"
        for mod in self.image:
            d = cfg if mod == "main" else cfg / mod if mod.endswith("tcm") else cfg / "overlays" / mod
            for line in (d / "symbols.txt").read_text(encoding="utf-8").splitlines():
                m = re.match(r"(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:(0x[0-9a-f]+)", line)
                if not m:
                    continue
                a = int(m[4], 16)
                self.names[m[1]].append((mod, a))
                self.at.setdefault((mod, a), m[1])
                s = re.search(r"size=(0x[0-9a-f]+)", m[3] or "")
                if m[2] == "function" and s:
                    self.funcs[m[1]] = Func(m[1], mod, a, int(s[1], 16), m[3].startswith("thumb"))
            for line in (d / "relocs.txt").read_text(encoding="utf-8").splitlines():
                m = re.match(r"from:(0x[0-9a-f]+) kind:(\S+) to:(0x[0-9a-f]+)(?: add:(-?0x[0-9a-f]+))? module:(\S+)", line)
                if m:
                    o = re.match(r"overlays?\(([\d,]+)\)", m[5])
                    mods = tuple(f"ov{int(x):03d}" for x in o[1].split(",")) if o else (m[5],)
                    base, add = int(m[3], 16), int(m[4] or "0", 16)
                    self.refs[mod, int(m[1], 16)] = Ref(m[2], base + add, mods, base, add)
                elif m := re.match(r"from:(0x[0-9a-f]+) kind:link_time_const\((\w+)\)\s*$", line):
                    self.consts[mod, int(m[1], 16)] = m[2]
                elif line.strip():
                    raise ValueError(f"config/{region} {mod}: cannot read the reference `{line}`")

    def code(self, f: Func) -> bytes:
        base, data = self.image[f.module]
        code = data[f.addr - base:f.addr - base + f.size]
        if f.addr < base or len(code) != f.size:
            raise ValueError(f"{f.name} lies outside the bytes of {f.module}")
        return code


@functools.lru_cache(None)
def game(region: str) -> Game:
    return Game(region)


def compile_c(source: Path, cc: str = DEFAULT_CC, region: str = "eur", extra: tuple[str, ...] = (), root: Path = ROOT) -> tuple[bytes, str]:
    """(object, messages); the object is empty when the compiler refuses the file."""
    inc = [root / "include", *sorted(p for p in (root / "libs").rglob("include") if p.is_dir())]
    lang = "c++" if source.suffix == ".cpp" else "c99"
    with tempfile.TemporaryDirectory(prefix="nt_") as t:
        out = Path(t) / "o.o"
        cmd = [str(root / "tools/mwccarm" / cc / "mwccarm.exe"), *FLAGS, *(x for i in inc for x in ("-i", str(i))),
               f"-lang={lang}", "-d", region, *extra, "-c", str(source), "-o", str(out)]
        try:
            p = subprocess.run(cmd, cwd=root, capture_output=True, text=True, errors="replace", timeout=60)
        except subprocess.TimeoutExpired:
            return b"", "the compiler did not finish within 60 s"
        return (out.read_bytes() if out.exists() and p.returncode == 0 else b""), (p.stdout + p.stderr).strip()


class ObjFunc(NamedTuple):
    name: str
    code: bytes
    relocs: dict[int, tuple[int, str, int]]  # offset -> type, symbol, addend
    thumb: bool = False
    defined: dict[str, str] = {}  # what this object defines itself -> "arm", "thumb" or "data"
    data: dict[str, bytes | None] = {}  # its own data without references; None if it has any or has no bytes


def object_functions(obj: bytes) -> dict[str, ObjFunc]:
    sh, = struct.unpack_from("<I", obj, 32)
    n, = struct.unpack_from("<H", obj, 48)
    sec = [struct.unpack_from("<10I", obj, sh + 40 * i) for i in range(n)]
    symtab = next(s for s in sec if s[1] == 2)
    strs = sec[symtab[6]][4]

    def cstr(o: int) -> str:
        return obj[strs + o:obj.index(b"\0", strs + o)].decode("latin1")

    syms = []
    for p in range(symtab[4], symtab[4] + symtab[5], 16):
        nm, v, sz, inf, _, ix = struct.unpack_from("<IIIBBH", obj, p)
        syms.append((cstr(nm), v, sz, inf & 15, ix))
    rel: dict[int, dict[int, tuple[int, str, int]]] = collections.defaultdict(dict)
    for s in sec:
        if s[1] in (4, 9):
            for p in range(s[4], s[4] + s[5], 12 if s[1] == 4 else 8):
                off, info = struct.unpack_from("<II", obj, p)
                add = struct.unpack_from("<i", obj, p + 8)[0] if s[1] == 4 else 0
                name, v, _, kind, ix = syms[info >> 8]
                if kind == 3 or not name:  # a section symbol: name what lies there
                    hit = next((x for x in syms if x[4] == ix and x[3] in (1, 2) and x[1] <= add < x[1] + max(x[2], 1)), None)
                    name, add = (hit[0], add - hit[1]) if hit else (f"<section {ix}>", add)
                rel[s[7]][off] = (info & 255, name, add)
    out = {}
    marks = sorted((x[4], x[1], x[0][:2] == "$t") for x in syms if x[0][:2] in ("$a", "$t", "$d"))  # ARM or Thumb from here on

    def is_thumb(v: int, ix: int) -> bool:
        before = [t for i, a, t in marks if i == ix and a <= v & ~1]
        return bool(v & 1) or bool(before and before[-1])

    own = [x for x in syms if x[0] and x[3] in (0, 1, 2) and 0 < x[4] < n and x[0][0] != "$"]
    defined = {x[0]: "data" if x[3] != 2 else "thumb" if is_thumb(x[1], x[4]) else "arm" for x in own}
    data = {name: obj[sec[ix][4] + v:sec[ix][4] + v + sz] if sz and sec[ix][1] == 1 and not any(v <= a < v + sz for a in rel.get(ix, {})) else None
            for name, v, sz, kind, ix in own if kind != 2}
    for name, v, sz, kind, ix in syms:
        if kind == 2 and 0 < ix < n and sz:
            v &= ~1
            o = sec[ix][4] + v
            out[name] = ObjFunc(name, obj[o:o + sz], {a - v: r for a, r in rel[ix].items() if v <= a < v + sz}, defined[name] == "thumb", defined, data)
    return out


class Result(NamedTuple):
    exact: bool
    score: float  # share of words alike once both sides are lined up
    problems: list[str]
    unknown: dict[str, tuple[str, int]]  # name the config lacks -> module, address the original has there
    owned: dict[str, tuple[str, int, int]] = {}  # data the draft defines itself -> module, address, size: the file must own that range


def _target(word: int, at: int) -> int:
    off = (word & 0xFFFFFF) << 2
    off -= (off & 0x2000000) << 1
    return (at + 8 + off + ((word >> 23 & 2) if word >> 28 == 0xF else 0)) & 0xFFFFFFFF


def linked(kind: int, word: int, at: int, to: int, add: int, to_thumb: bool) -> int | None:
    """The word mwldarm writes for one relocation; None for one this tool does not know."""
    if kind == 2:  # ABS32
        return (to + add + to_thumb) & 0xFFFFFFFF
    if kind == 1 and word >> 25 & 7 == 5 and word >> 28 != 0xF:  # ARM b, bl
        off = to - at - 8
        if to_thumb:
            return 0xFA000000 | (off >> 1 & 1) << 24 | off >> 2 & 0xFFFFFF if word >> 24 == 0xEB else None
        return word & 0xFF000000 | off >> 2 & 0xFFFFFF
    if kind == 10 and word & 0xF800F800 == 0xF800F000:  # Thumb bl
        off = to - ((at + 4) & (~0 if to_thumb else ~3))
        return 0xF000 | off >> 12 & 0x7FF | ((0xF800 if to_thumb else 0xE800) | off >> 1 & 0x7FF) << 16
    return None


def _own(g: Game, o: ObjFunc, name: str, mod: str, to: int, owned: dict) -> str:
    """Data the draft defines itself: it must hold what the original holds at `to`, and lie at one place only."""
    held, (base, image) = o.data.get(name), g.image.get(mod, (0, b""))
    if not held:
        return f"the draft defines `{name}` itself, and what it holds cannot be compared: declare it extern"
    if to < base or image[to - base:to - base + len(held)] != held:
        return f"`{name}` (data of the draft) holds something else than {_name(g, (mod,), to)}"
    if owned.get(name, (mod, to, len(held))) != (mod, to, len(held)):
        return f"`{name}` is one object, but would have to lie at {owned[name][1]:#010x} and at {to:#010x}"
    for other, (m, a, n) in owned.items():
        if other != name and m == mod and a < to + len(held) and to < a + n:
            return f"`{name}` and `{other}` are two objects, but would lie at the same place, {to:#010x}"
    owned[name] = (mod, to, len(held))
    return ""


def _reference(g: Game, f: Func, o: ObjFunc, i: int, unknown: dict, owned: dict) -> str:
    """What is wrong with the draft's relocation at offset i; empty if nothing is."""
    kind, name, add = o.relocs[i]
    at, code = f.addr + i, g.code(f)
    want, word = struct.unpack_from("<I", code, i)[0], struct.unpack_from("<I", o.code, i)[0]
    const = g.consts.get((f.module, at))
    if const:
        return "" if (kind, name, add) == (2, const, 0) and name not in o.defined else f"`{name}`, the original has the linker's {const}"
    ref = g.refs.get((f.module, at))
    if not ref:
        return f"`{name}` where the original holds the plain word {want:#x}"
    if (kind == 2) != (ref.kind == "load"):
        return f"relocation type {kind} for `{name}`, the original has {ref.kind}"
    if kind != 2:
        add = 0
    places = g.names.get(name, [])
    if not places:
        if name not in o.defined:
            unknown[name] = (ref.modules[0], (ref.to - add) & 0xFFFFFFFF)
            return ""
        if kind == 2 and len(ref.modules) == 1 and re.match(r"@\d+$|\w+\$\d+$", name):  # a string or static local
            return _own(g, o, name, ref.modules[0], ref.to - add, owned)
        return f"`{name}` is defined in the draft but is no known name; the original has {_name(g, ref.modules, ref.to)}"
    if len(places) > 1:
        return f"`{name}` stands for {len(places)} places"
    (mod, to), = places
    thumb = name in g.funcs and g.funcs[name].thumb
    if name in o.defined and (mod != f.module or o.defined[name] != ("data" if name not in g.funcs else "thumb" if thumb else "arm")):
        return f"the draft defines `{name}` itself, not as the original does"
    if mod not in ref.modules and ref.modules[0] not in ("none", "autoload"):
        return f"`{name}` is in {mod}, the original reaches {_name(g, ref.modules, ref.to)}"
    if to + add != ref.to:
        return f"`{name}`{f'+{add:#x}' if add else ''}, the original has {_name(g, ref.modules, ref.to)}"
    if kind == 2 and (to, add) != (ref.base, ref.add):
        return f"`{name}`+{add:#x} is the right address, but the original names {_name(g, ref.modules, ref.base)}"
    if o.defined.get(name) == "data" and (p := _own(g, o, name, mod, to, owned)):
        return p
    got = linked(kind, word, at, to, add, thumb)
    if got is None:
        return f"relocation type {kind} on {word:#010x} for `{name}` cannot be linked here"
    return "" if got == want else f"`{name}` links to {got:#010x}, the original has {want:#010x}"


def compare(g: Game, f: Func, o: ObjFunc, owned: dict[str, tuple[str, int, int]] | None = None) -> Result:
    """`owned`: pass one dictionary for all functions of one file, so that they agree on where its data lies."""
    code, problems, unknown, owned = g.code(f), [], {}, {} if owned is None else owned

    def norm(b: bytes, is_ref) -> list:
        ws = struct.unpack(f"<{len(b) // 4}I", b[:len(b) // 4 * 4])
        return [("ref", w >> 24 if w >> 25 & 7 == 5 else 0) if is_ref(4 * i) else w for i, w in enumerate(ws)] + [b[len(ws) * 4:]]

    if o.thumb != f.thumb:
        problems.append(f"the original is {'Thumb' if f.thumb else 'ARM'} code, the draft is not")
    a = norm(code, lambda i: (f.module, f.addr + i) in g.refs or (f.module, f.addr + i) in g.consts)
    b = norm(o.code, lambda i: i in o.relocs)
    score = 100.0 if a == b else 100 * difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()
    if len(code) != len(o.code):
        problems.append(f"size: original {len(code):#x}, draft {len(o.code):#x}")
    else:
        i, step = 0, 2 if f.thumb else 4
        while i < len(code):
            if i in o.relocs:
                if i + 4 > len(code):
                    problems.append(f"+{i:#x}: a relocation beyond the end")
                elif p := _reference(g, f, o, i, unknown, owned):
                    problems.append(f"+{i:#x}: {p}")
                i += 4
                continue
            at = f.module, f.addr + i
            if at in g.refs or at in g.consts:
                problems.append(f"+{i:#x}: no reference, the original names {_label(g, g.refs[at]) if at in g.refs else g.consts[at]}")
            elif code[i:i + step] != o.code[i:i + step]:
                problems.append(f"+{i:#x}: other bytes")
            i += step
        problems += [f"+{k:#x}: a relocation between two instructions" for k in o.relocs if k % step]
    if unknown:
        problems += [f"`{n}` is no known name; the original has {_name(g, (m,), a)} there" for n, (m, a) in unknown.items()]
    return Result(not problems, score, problems, unknown, owned)


def _name(g: Game, mods: tuple[str, ...], addr: int) -> str:
    for m in mods:
        if (m, addr) in g.at:
            return f"{g.at[m, addr]}"
    for m in mods:
        near = sorted(a for (x, a) in g.at if x == m and a <= addr)
        if near:
            return f"{g.at[m, near[-1]]}+{addr - near[-1]:#x}"
    return f"{addr:#010x} in {'/'.join(mods)}"


def _label(g: Game, ref: Ref) -> str:
    return _name(g, ref.modules, ref.to)


def disasm(g: Game, f: Func, o: ObjFunc | None = None) -> list[str]:
    """The original (or the draft `o`) as text, with names in place of addresses."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if f.thumb else capstone.CS_MODE_ARM)
    code = o.code if o else g.code(f)
    pool = set()
    out, i, step = [], 0, 2 if f.thumb else 4
    labels = set()
    while i < len(code):
        ins = next(md.disasm(code[i:i + 4], f.addr + i, 1), None)
        ref = o.relocs.get(i) if o else g.refs.get((f.module, f.addr + i))
        if i in pool or ins is None:
            w = struct.unpack_from("<I", code.ljust(i + 4, b"\0"), i)[0]
            v = (ref[1] + (f"+{ref[2]:#x}" if ref[2] else "") if o else _label(g, ref)) if ref else f"{w:#x}"
            out.append((i, f".word {v}"))
            i += 4
            continue
        t = f"{ins.mnemonic} {ins.op_str}"
        m = re.search(r"\[pc(?:, #(-?0x[0-9a-f]+|-?\d+))?\]", ins.op_str)
        if m and ins.mnemonic.startswith("ldr"):
            p = ((f.addr + i + (4 if f.thumb else 8)) & ~3) + int(m[1] or "0", 0) - f.addr
            if 0 <= p < len(code):
                pool.add(p)
                r = o.relocs.get(p) if o else g.refs.get((f.module, f.addr + p))
                v = (r[1] + (f"+{r[2]:#x}" if r[2] else "") if o else _label(g, r)) if r else f"{struct.unpack_from('<I', code.ljust(p + 4, bytes(1)), p)[0]:#x}"
                t = t.replace(m[0], f"={v}")
        elif ins.mnemonic[0] == "b" and ins.op_str.startswith("#"):  # not bic
            if ref and (o or ref.kind != "load"):
                t = f"{ins.mnemonic} {ref[1] if o else _label(g, ref)}"
            else:
                to = int(ins.op_str.lstrip("#"), 0) - f.addr
                labels.add(to)
                t = f"{ins.mnemonic} .L{to:x}"
        out.append((i, t))
        i += ins.size or step
    return [f"{f'.L{i:x}:' if i in labels else '':8}{i:5x}  {t}" for i, t in out]


def show(g: Game, f: Func, o: ObjFunc, limit: int = 60) -> str:
    def key(line: str) -> str:
        return re.sub(r"\.L[0-9a-f]+", ".L", line[8:].split("  ", 1)[1])
    a, b = disasm(g, f), disasm(g, f, o)
    out = []
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, [*map(key, a)], [*map(key, b)], autojunk=False).get_opcodes():
        if op == "equal":
            if i2 - i1 > 4:
                out += ["  " + a[i1], f"   ... {i2 - i1 - 2} lines alike", "  " + a[i2 - 1]]
            else:
                out += ["  " + x for x in a[i1:i2]]
        else:
            out += ["O " + x for x in a[i1:i2]] + ["D " + x for x in b[j1:j2]]
    return "\n".join(out[:limit] + ([f"... {len(out) - limit} more lines"] if len(out) > limit else []))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("region", choices=("eur", "usa", "jpn"))
    ap.add_argument("func")
    ap.add_argument("draft", type=Path, nargs="?")
    ap.add_argument("--cc", default=DEFAULT_CC, help=f"one of {', '.join(COMPILERS)}, or all")
    ap.add_argument("--dis", action="store_true", help="only print the original")
    ap.add_argument("--limit", type=int, default=60)
    a = ap.parse_args()
    try:
        g = game(a.region)
    except (OSError, ValueError) as e:
        print(e)
        return 2
    f = g.funcs.get(a.func)
    if not f:
        print(f"no function {a.func} in config/{a.region}")
        return 2
    if a.dis or not a.draft:
        print(f"{f.name} {f.module} {f.addr:#010x} size {f.size:#x}{' thumb' if f.thumb else ''}")
        print("\n".join(disasm(g, f)))
        return 0
    best = 1
    for cc in COMPILERS if a.cc == "all" else [a.cc]:
        obj, msg = compile_c(a.draft.resolve(), cc, a.region)
        if not obj:
            print(f"[{cc}] does not compile:\n{msg[:3000]}")
            continue
        o = object_functions(obj).get(f.name)
        if not o:
            print(f"[{cc}] the draft defines no {f.name}")
            continue
        r = compare(g, f, o)
        log = os.environ.get("NT_TRYLOG")
        if log:
            with open(log, "a", encoding="utf-8") as fh:
                fh.write(f"{f.name}\t{cc}\t{100.0 if r.exact else min(r.score, 99.9):.1f}\n")
        if r.exact:
            print(f"[{cc}] 100% MATCH")
            for name, (m, at, size) in r.owned.items():
                print(f"  the file must also own {m} {at:#010x}..{at + size:#010x} ({name})")
            best = 0
            continue
        print(f"[{cc}] {min(r.score, 99.9):.1f}% alike, {len(r.problems)} differences")
        if a.cc != "all":
            print("\n".join(r.problems[:12]))
            try:
                print("O = original, D = draft\n" + show(g, f, o, a.limit))
            except ImportError:
                print("(no listing: the Python package capstone is missing)")
    return best


if __name__ == "__main__":
    sys.exit(main())
