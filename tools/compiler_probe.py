#!/usr/bin/env python3
"""compiler_probe.py: which mwccarm built which part of the game?

    python tools/compiler_probe.py corpus --sister C:/Users/leona/Dev/gx-spirit-caller/brain
    python tools/compiler_probe.py probes
    python tools/compiler_probe.py map > docs/compiler-map.tsv

corpus  compiles the C of the sister project with every candidate and looks for each function in the
        original (call targets and addresses masked). A function that occurs with one compiler's code and not
        with another's tells the two apart. Only files that every compiler accepts are counted.
probes  compiles the small sources of docs/compiler-probes/ and prints which compilers agree.
        (one that names an original function must give its code, and not with -d OTHER).
flags   compiles the files that fit once more with one flag changed and counts what still fits.
map     prints the table of docs/compiler-map.tsv from the returns and the corpus.

Objects are not kept; the results of `corpus` go to build/compiler_probe.json.
"""
from __future__ import annotations

import argparse
import collections
import concurrent.futures as cf
import functools
import hashlib
import json
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import FLAGS, ROOT, Func, Game, ObjFunc, compile_c, game, object_functions  # noqa: E402

ALL = ["1.2/b56", "1.2/base", "1.2/sp2", "1.2/sp2p3", "1.2/sp3", "1.2/sp4", "2.0/base", "2.0/sp1p5"]
RESULT = ROOT / "build/compiler_probe.json"
BATCH = 40


@functools.lru_cache(None)
def includes(root: Path) -> tuple[str, ...]:
    """Include flags. 1.2/sp2 and sp2p3 refuse the nested `[]` members of one sister header that base accepts, so
    every compiler gets a copy of the headers with `[1]` instead; the code is the same. The copy is of the whole
    folder, because the other headers find that one beside themselves."""
    patched = ROOT / "build/compiler_probe_include"
    shutil.rmtree(patched, ignore_errors=True)
    shutil.copytree(root / "include", patched)
    header = patched / "game/save_labels.h"
    if header.exists():
        text, n = re.subn(r"(?m)^(    Save\w+ \w+)\[\];", r"\1[1];", header.read_text(encoding="utf-8"))
        assert n == 2, f"{header}: expected two nested unsized arrays, found {n}"
        header.write_text(text, encoding="utf-8")
    dirs = [patched, *sorted(p for p in (root / "libs").rglob("include") if p.is_dir())]
    return tuple(x for d in dirs for x in ("-i", str(d)))


def compile_many(files: list[Path], cc: str, root: Path, flags: list[str] = FLAGS) -> dict[Path, bytes]:
    """Objects of many files; one process takes a batch, which is seven times faster than one each."""
    exe = str(ROOT / "tools/mwccarm" / cc / "mwccarm.exe")
    out: dict[Path, bytes] = {}
    with tempfile.TemporaryDirectory(prefix="ntp_") as t:
        lang = "c++" if files[0].suffix == ".cpp" else "c99"
        cmd = [exe, *flags, *includes(root), f"-lang={lang}", "-d", "eur", "-c", *map(str, files), "-o", t]
        p = subprocess.run(cmd, cwd=root, capture_output=True, timeout=300)
        if p.returncode == 0:
            for f in files:
                o = Path(t) / (f.stem + ".o")
                if o.exists():
                    out[f] = o.read_bytes()
    if len(files) > 1 and len(out) < len(files):  # one refused file spoils its batch
        half = len(files) // 2
        return compile_many(files[:half], cc, root, flags) | compile_many(files[half:], cc, root, flags)
    return out


def sources(sister: Path) -> list[Path]:
    files = [p for d in ("src/main", *(f"src/{o.name}" for o in sorted((sister / "src").glob("overlay*"))), "libs")
             for p in sorted((sister / d).rglob("*.c*")) if p.suffix in (".c", ".cpp")]
    return files


def mask_words(code: bytes, thumb: bool, refs) -> tuple:
    """Code with everything that depends on the place in memory taken out."""
    if thumb:
        hs = list(struct.unpack(f"<{len(code) // 2}H", code[:len(code) // 2 * 2]))
        for i in range(len(hs) - 1):
            if hs[i] >> 11 == 0x1E and hs[i + 1] >> 11 in (0x1F, 0x1D):
                hs[i] = hs[i + 1] = -1
        for i in refs:
            if 0 <= i < len(code) - 3 and hs[i // 2] != -1:
                hs[i // 2] = hs[i // 2 + 1] = -2
        return ("t", *hs)
    ws = list(struct.unpack(f"<{len(code) // 4}I", code[:len(code) // 4 * 4]))
    refs = set(refs)
    for i, w in enumerate(ws):
        if w >> 28 == 0xF and w >> 25 & 7 == 5 or w >> 24 & 0xF == 0xB:
            ws[i] = -1  # bl or blx to a label
        elif 4 * i in refs:
            ws[i] = -1 - (w >> 24) if w >> 24 & 0xF == 0xA else -2
    return tuple(ws)


def original_index(g: Game) -> dict[tuple, list[Func]]:
    idx = collections.defaultdict(list)
    refs = collections.defaultdict(list)
    for (mod, a) in g.refs:
        refs[mod].append(a)
    for mod in refs:
        refs[mod].sort()
    import bisect
    for f in g.funcs.values():
        r = refs[f.module]
        inside = r[bisect.bisect_left(r, f.addr):bisect.bisect_left(r, f.addr + f.size)]
        idx[mask_words(g.code(f), f.thumb, [a - f.addr for a in inside])].append(f)
    return idx


def is_thumb(source: Path) -> bool:
    return source.name.endswith(".thumb.c")


def key_of(o: ObjFunc, thumb: bool) -> tuple:
    return mask_words(o.code, thumb, o.relocs)


def corpus(sister: Path, ccs: list[str], jobs: int, sample: int) -> dict:
    g = game("eur")
    idx = original_index(g)
    files = sources(sister)[::sample]
    includes(sister)  # makes the copy of the headers, before the threads need it
    groups = collections.defaultdict(list)
    for f in files:
        groups[f.suffix].append(f)
    batches = []
    for fs in groups.values():
        cur: dict[str, list[Path]] = collections.defaultdict(list)  # no two files of one name in a batch
        for f in fs:
            cur[str(f.parent)].append(f)
        for same in cur.values():
            batches += [same[i:i + BATCH] for i in range(0, len(same), BATCH)]
    hits: dict[str, dict[str, list[str]]] = collections.defaultdict(dict)  # draft -> compiler -> originals
    refused: dict[str, list[str]] = collections.defaultdict(list)

    def one(job):
        cc, batch = job
        res = []
        objs = compile_many(batch, cc, sister)
        for f, obj in objs.items():
            for o in object_functions(obj).values():
                if len(o.code) >= 8:
                    k = key_of(o, is_thumb(f))
                    found = idx.get(k)
                    res.append((f"{f.relative_to(sister).as_posix()}:{o.name}", len(o.code), [x.name for x in found or []],
                                hashlib.md5(repr(k).encode()).hexdigest()[:10]))
        return cc, [f.relative_to(sister).as_posix() for f in batch if f not in objs], res

    size = {}
    code: dict[str, dict[str, str]] = collections.defaultdict(dict)  # draft -> compiler -> hash of its code
    with cf.ThreadPoolExecutor(jobs) as ex:
        for cc, n, res in ex.map(one, [(cc, b) for cc in ccs for b in batches]):
            refused[cc] += n
            for name, sz, found, h in res:
                code[name][cc] = h
                size[name] = max(sz, size.get(name, 0))
                hits[name][cc] = found
    return {"compilers": ccs, "files": len(files), "refused": refused, "size": size, "code": code,
            "hits": {k: v for k, v in hits.items() if any(v.values())}}


def fair_hits(r: dict) -> dict[str, set[str]]:
    """compiler -> originals it gives, from the drafts that EVERY compiler accepted. A compiler that refuses a
    file says nothing about the code of the game, so such a draft must not count against it."""
    fits: dict[str, set[str]] = {cc: set() for cc in r["compilers"]}
    for draft, by in r["hits"].items():
        if len(r["code"][draft]) == len(fits):
            for cc, names in by.items():
                fits[cc].update(names)
    return fits


def report(r: dict, g: Game, least: int) -> None:
    ccs = r["compilers"]
    print("files", r["files"], "refused", {k: len(v) for k, v in r["refused"].items()})
    fits = fair_hits(r)
    pat = collections.defaultdict(set)
    for name in set().union(*fits.values()):
        if g.funcs[name].size >= least:
            pat[g.funcs[name].module, tuple(name in fits[cc] for cc in ccs)].add(name)
    known = {n for by in r["hits"].values() for v in by.values() for n in v if g.funcs[n].size >= least}
    print("originals found", len(known), "of which only by drafts that some compiler refused:", len(known - set().union(*fits.values())))
    print("module    count bytes  " + " ".join(ccs))
    for (mod, p), names in sorted(pat.items(), key=lambda x: (x[0][0], -len(x[1]))):
        print(f"{mod:8} {len(names):5} {sum(g.funcs[n].size for n in names):6}  " + " ".join(("x" if y else ".").center(len(cc)) for y, cc in zip(p, ccs, strict=True))
              + "  " + " ".join(sorted(names)[:3]))


VARIANTS = {"as is": [], "-O4,s": ["-O4,s"], "-O3,p": ["-O3,p"], "-O2,p": ["-O2,p"], "-O1": ["-O1"], "-O0": ["-O0"],
            "-inline auto": ["-inline", "auto"], "-inline off": ["-inline", "off"], "-inline deferred": ["-inline", "noauto,deferred"],
            "-char unsigned": ["-char", "unsigned"], "-enum min": ["-enum", "min"], "-str reuse": ["-str", "reuse"],
            "-str pool": ["-str", "pool"], "-nointerworking": ["-nointerworking"], "-proc arm7tdmi": ["-proc", "arm7tdmi"],
            "-proc v5te": ["-proc", "v5te"], "-gccext off": ["-gccext,off"], "-ipa file": ["-ipa", "file"], "-lang=c++": ["-lang=c++"],
            "-sym on": ["-sym", "on"]}


def flags_test(sister: Path, r: dict, cc: str, jobs: int, least: int) -> None:
    """Compile every file with a hit once more with one flag changed and count the functions that survive."""
    g = game("eur")
    idx = original_index(g)
    includes(sister)
    want: dict[str, set[str]] = collections.defaultdict(set)
    for draft, by in r["hits"].items():
        path, fn = draft.rsplit(":", 1)
        if any(g.funcs[n].size >= least for n in by.get(cc, [])) and path.endswith(".c"):
            want[path].add(fn)
    by_dir = collections.defaultdict(list)
    for p in sorted(want):
        by_dir[str(Path(p).parent)].append(sister / p)
    batches = [v[i:i + BATCH] for v in by_dir.values() for i in range(0, len(v), BATCH)]
    for label, change in VARIANTS.items():
        flags = list(FLAGS)
        lost: list[str] = []
        n = same = refused = 0

        def one(b, flags=flags + change):
            return b, compile_many(b, cc, sister, flags)
        with cf.ThreadPoolExecutor(jobs) as ex:
            for b, objs in ex.map(one, batches):
                for f in b:
                    rel = f.relative_to(sister).as_posix()
                    if f not in objs:
                        refused += 1
                        continue
                    fs = object_functions(objs[f])
                    for fn in want[rel]:
                        o = fs.get(fn) or next((x for k, x in fs.items() if fn in k), None)
                        n += 1
                        hit = o and idx.get(key_of(o, is_thumb(f)))
                        same += bool(hit)
                        if not hit:
                            lost += r["hits"][f"{rel}:{fn}"][cc][:1]
        mods = collections.Counter(g.funcs[x].module for x in lost)
        print(f"{label:18} {same:5} of {n} still match, {refused} files refused; lost {dict(mods.most_common(6))} {' '.join(lost[:4])}", flush=True)


OLD = ["1.2/b56", "1.2/base", "1.2/sp2", "1.2/sp2p3", "1.2/sp3", "1.2/sp4", "2.0/sp1p5"]


def probes() -> int:
    """docs/compiler-probes: a file whose comment names an original function must give that code, and must not with
    -d OTHER. Any other file shows which compilers agree. Exit 1 when a function probe fails with 1.2/base."""
    g = game("eur")
    idx = original_index(g)
    bad = 0
    for f in sorted((ROOT / "docs/compiler-probes").glob("*.c*")):
        text = f.read_text(encoding="utf-8")
        want = re.search(r"(func_\w+|__sinit_\w+)", text.split("*/")[0])
        if f.name.startswith("version_"):
            by: dict[tuple, list[str]] = collections.defaultdict(list)
            for cc in OLD:
                obj, _ = compile_c(f, cc)
                by[tuple(key_of(o, is_thumb(f)) for o in object_functions(obj).values()) if obj else ("refused",)].append(cc)
            print(f"{f.name:28} " + " | ".join(" ".join(v) for v in by.values()))
            continue
        assert want, f.name
        row = {}
        for variant in ([], ["-d", "OTHER"]) if "OTHER" in text else ([],):
            fits = []
            for cc in OLD:
                obj, _ = compile_c(f, cc, extra=tuple(variant))
                keys = [idx.get(key_of(o, False), []) for o in object_functions(obj).values()] if obj else []
                if any(x.name == want[1] for k in keys for x in k):
                    fits.append(cc)
            row["other shape" if variant else "fits"] = " ".join(fits) or "none"
        bad += "1.2/base" not in row["fits"] or "1.2/base" in row.get("other shape", "")
        print(f"{f.name:28} {want[1]}: " + "; ".join(f"{k}: {v}" for k, v in row.items()))
    return bool(bad)


# Bounds inside itcm and main: the first and last functions whose names are known on both sides. Those of the
# libraries are exact to a few functions, not to the byte.
PARTS = [("itcm", 0x01FF8000, 0x01FF81D4, "sound decoder, owner not known"), ("itcm", 0x01FF81D4, 0x01FF889C, "NitroSDK"),
         ("main", 0x02000000, 0x02000800, "SVC thunks (assembly, Thumb)"), ("main", 0x02000800, 0x02000CF4, "start-up code"),
         ("main", 0x02000CF4, 0x020331D0, "Konami"), ("main", 0x020331D0, 0x020420C8, "NitroSystem (NNS)"),
         ("main", 0x020420C8, 0x02055818, "NitroSDK"), ("main", 0x02055818, 0x02060928, "runtime library (MSL)")]
SAME = ["1.2/base", "1.2/sp2", "1.2/sp2p3"]


def table(r: dict) -> list[tuple]:
    """module, start, end, what, functions, two-step returns, one-step returns, compiler -> functions it gives."""
    g = game("eur")
    fits = {cc: {n for n in names if g.funcs[n].size >= 32} for cc, names in fair_hits(r).items()}
    parts = list(PARTS)
    for mod, (base, _) in g.image.items():
        if mod.startswith("ov"):
            fs = [f for f in g.funcs.values() if f.module == mod]
            parts.append((mod, base, max(f.addr + f.size for f in fs), "Konami"))
    out = []
    for mod, lo, hi, what in parts:
        fs = [f for f in g.funcs.values() if f.module == mod and lo <= f.addr < hi]
        two = one = 0
        for f in fs:
            if f.thumb:
                continue
            ws = struct.unpack(f"<{f.size // 4}I", g.code(f)[:f.size // 4 * 4])
            two += any(w & 0x0FFFC000 == 0x08BD4000 and v & 0x0FFFFFFF == 0x012FFF1E for w, v in zip(ws, ws[1:], strict=False))
            one += any(w & 0x0FFF8000 == 0x08BD8000 for w in ws)
        out.append((mod, lo, hi, what, len(fs), two, one, {cc: sum(f.name in fits[cc] for f in fs) for cc in r["compilers"]}))
    return out


def print_map(r: dict) -> None:
    """`compiler` is the one to use. `fits` lists every compiler the evidence of that part leaves over."""
    print("module\tstart\tend\tcompiler\tconfidence\tfits\tevidence")
    print("*\t-\t-\t1.2/base\tmedium\t" + " ".join(SAME) + "\tdefault; the three are the same on every sample, base is chosen by date")
    for mod, lo, hi, what, n, two, one, c in table(r):
        where = f"{mod}\t{lo:#010x}\t{hi:#010x}"
        if "assembly" in what:
            print(f"{where}\tassembler\thigh\t-\t{what}")
            continue
        three = [c[cc] for cc in SAME]
        fits, level = list(SAME), "high"
        if c["1.2/b56"] == max(three):  # nothing in this part speaks against build 56
            fits.insert(0, "1.2/b56")
            level = "good" if max(three) > max(c["1.2/sp3"], c["1.2/sp4"], c["2.0/base"], c["2.0/sp1p5"]) else "return shape only"
        counts = ", ".join(f"{cc[4:] if cc[0] == '1' else cc} {k}" for cc, k in c.items())
        print(f"{where}\t1.2/base\t{level}\t{' '.join(fits)}\t{what}; {n} functions, returns: {two} two-step, {one} one-step; known C that fits: {counts}")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("what", choices=("corpus", "flags", "probes", "map"))
    ap.add_argument("--sister", type=Path, default=Path("C:/Users/leona/Dev/gx-spirit-caller/brain"))
    ap.add_argument("--cc", default=",".join(ALL), help="compilers, with commas")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--sample", type=int, default=1, help="take every n-th file")
    ap.add_argument("--least", type=int, default=32, help="shortest function that counts, in bytes")
    a = ap.parse_args()
    if a.what == "corpus":
        r = corpus(a.sister, a.cc.split(','), a.jobs, a.sample)
        RESULT.parent.mkdir(exist_ok=True)
        RESULT.write_text(json.dumps(r))
        report(r, game("eur"), a.least)
    elif a.what == "flags":
        flags_test(a.sister, json.loads(RESULT.read_text()), a.cc.split(",")[0] if a.cc != ",".join(ALL) else "1.2/base", a.jobs, a.least)
    elif a.what == "probes":
        return probes()
    else:
        print_map(json.loads(RESULT.read_text()))
    return 0


if __name__ == "__main__":
    sys.exit(main())
