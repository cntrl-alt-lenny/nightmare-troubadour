#!/usr/bin/env python3
"""twins.py: for each function of this game (EUR), the GX Spirit Caller functions it most likely comes from.

    $env:GX_ROOT = "../gx-spirit-caller/brain"  # PowerShell
    python tools/twins.py                    # writes build/twins.json: under a minute, 10 minutes the first time
    python tools/twins.py func_02001234 ...  # print what the last run found for these

"twins": {function: [{gx_name, gx_file, score, alike, why}, ... at most 3]}. score = the chance that this is the same
function, measured on known pairs that were hidden; alike = share of the instructions that agree, registers and offsets
aside: a sure twin with a low `alike` was rewritten between the games. "here": the most similar functions of this game.
"families": groups of near copies in this game. The GX C is compiled with this game's compiler first; known pairs (the
same bytes, or the callee in the same place of such a pair) are the start, and calls, data and neighbours spread them.
Needs numpy, scipy and rapidfuzz.
"""
from __future__ import annotations

import argparse
import collections
import hashlib
import json
import os
import pickle
import re
import shutil
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402

ROOT = match.ROOT
GX = Path(os.environ["GX_ROOT"]).resolve() if os.environ.get("GX_ROOT") else None
CACHE = ROOT / "build" / "twins_cache"


def shadow(fresh: bool) -> Path:
    """The GX headers with the one construct compiler 1.2 refuses taken out, beside a copy of the compiler."""
    top = CACHE / "gx"
    if fresh and top.exists():
        shutil.rmtree(top)
    if not (top / "tools").exists():
        for d in ("include", "libs/nitro/include", "libs/runtime/include"):
            shutil.copytree(GX / d, top / d, dirs_exist_ok=True)
        h = top / "include/game/save_labels.h"  # an array of structs that end in an open array
        h.write_text(re.sub(r"(fields|paths)\[\];", r"\1[1];", h.read_text(encoding="utf-8")), encoding="utf-8")
        shutil.copytree(ROOT / "tools/mwccarm/1.2", top / "tools/mwccarm/1.2")
    return top


def compile_gx(jobs: int = 8, fresh: bool = False) -> dict[str, tuple[str, bytes, dict]]:
    """{function: (file, code, relocs)}: the GX C compiled with this game's compiler. Cached by file content."""
    CACHE.mkdir(parents=True, exist_ok=True)
    store = CACHE / "objects.pickle"
    old = pickle.loads(store.read_bytes()) if store.exists() and not fresh else {}
    files = [p for d in ("src/main", "libs", *(f"src/overlay{i:03d}" for i in range(24)))
             for p in sorted((GX / d).rglob("*")) if p.suffix in (".c", ".cpp") and p.is_file()]
    new, todo = {}, []
    for p in files:
        key = (p.relative_to(GX).as_posix(), hashlib.sha1(p.read_bytes()).hexdigest())
        if key in old:
            new[key] = old[key]
        else:
            todo.append((p, key))

    def one(job):
        p, key = job
        cc = "1.2/sp3" if ".legacy_sp3" in p.name else "1.2/sp2p3"
        try:
            obj, msg = match.compile_c(p, cc, extra=("-thumb",) if ".thumb" in p.name else (), root=root)
            fs = {n: (o.code, o.relocs) for n, o in match.object_functions(obj).items()} if obj else msg[:300]
        except Exception as e:  # one bad file must not stop the run
            fs = repr(e)[:300]
        return key, fs

    if todo:
        root = shadow(fresh)
        print(f"compiling {len(todo)} GX files", flush=True)
        with ThreadPoolExecutor(jobs) as ex:
            for i, (key, fs) in enumerate(ex.map(one, todo), 1):
                new[key] = fs
                if i % 2000 == 0:
                    print(f"  {i}", flush=True)
    if todo or len(new) != len(old):
        store.write_bytes(pickle.dumps(new))
    out = {}
    for (path, _), fs in new.items():
        if isinstance(fs, dict):
            for n, (code, rel) in fs.items():
                out.setdefault(n, (path, code, rel))
    bad = {k[0]: v for k, v in new.items() if not isinstance(v, dict)}
    if bad:
        print(f"{len(bad)} GX files do not compile here, for example {next(iter(bad.items()))}")
    return out


# ---------------------------------------------------------------- reading functions

class Fn:
    """One function, compiler output or original, reduced to what survives other registers and offsets."""
    __slots__ = ("name", "module", "addr", "size", "file", "words", "pool", "thumb", "refs", "slots", "strings",
                 "consts", "coarse", "fine", "rank", "masked")

    def __init__(self, name, module, addr, code, thumb, file=""):
        self.name, self.module, self.addr, self.size, self.thumb, self.file = name, module, addr, len(code), thumb, file
        self.words = np.frombuffer(code[:len(code) // 4 * 4], "<u4")
        self.refs: list[str] = []  # names reached, in code order
        self.slots: dict[int, str] = {}  # offset -> name reached
        self.strings: set[str] = set()
        self.consts: set = set()


def text_at(data: bytes, o: int) -> str | None:
    e = data.find(b"\0", o, o + 200)
    s = data[o:e] if e > 0 else b""
    if len(s) >= 4 and all(32 <= c < 127 or c >= 128 or c in (9, 10, 13) for c in s) and sum(32 <= c < 127 for c in s) * 2 >= len(s):
        return s.decode("latin1")
    return None


def game_functions(g: match.Game, gx_objects=None) -> dict[str, Fn]:
    by_mod: dict[str, list[tuple[int, str]]] = collections.defaultdict(list)
    for (m, a), n in g.at.items():
        by_mod[m].append((a, n))
    for v in by_mod.values():
        v.sort()
    addrs = {m: np.array([a for a, _ in v]) for m, v in by_mod.items()}
    refs = collections.defaultdict(list)
    for (m, a), r in g.refs.items():
        refs[m].append((a, r))
    for v in refs.values():
        v.sort(key=lambda x: x[0])
    raddr = {m: np.array([a for a, _ in v]) for m, v in refs.items()}
    fns = {}
    for f in sorted(g.funcs.values(), key=lambda f: (f.module, f.addr)):
        path, code, rel = (gx_objects or {}).get(f.name, ("", None, None))
        x = Fn(f.name, f.module, f.addr, g.code(f) if code is None else code, f.thumb, path)
        lo, hi = np.searchsorted(raddr.get(f.module, np.zeros(0)), [f.addr, f.addr + f.size])
        for a, r in refs[f.module][lo:hi] if f.module in refs else []:
            name = None
            for m in r.modules:
                m = m if m in g.image else "main"
                if m not in addrs:
                    continue
                i = int(np.searchsorted(addrs[m], r.to, "right")) - 1
                if i >= 0 and (name is None or addrs[m][i] == r.to):
                    name = by_mod[m][i][1]
                base, data = g.image[m]
                if r.kind == "load" and base <= r.to < base + len(data):
                    s = text_at(data, r.to - base)
                    if s:
                        x.strings.add(s)
            if name and code is None:
                x.slots[a - f.addr] = name
        if code is not None:
            x.slots = {o: r[1] for o, r in sorted(rel.items())}
        x.refs = [x.slots[o] for o in sorted(x.slots)]
        fns[f.name] = x
    return fns


def tokenise(groups: list[dict[str, Fn]]) -> None:
    """Give every instruction one character: without registers (coarse), and with its small numbers (fine)."""
    fns = [f for g in groups for f in g.values()]
    start = np.cumsum([0] + [len(f.words) for f in fns])
    w = np.concatenate([f.words for f in fns]).astype(np.int64)
    pos = np.arange(len(w))
    owner = np.repeat(np.arange(len(fns)), np.diff(start))
    pool = np.zeros(len(w), bool)
    isref = np.zeros(len(w), bool)
    for i, f in enumerate(fns):
        for o in f.slots:
            if o // 4 < len(f.words):
                isref[start[i] + o // 4] = True
    lit = (w & 0x0F7F0000) == 0x051F0000
    tgt = pos + 2 + np.where(w >> 23 & 1, 1, -1) * ((w & 0xFFF) >> 2)
    ok = lit & (tgt >= start[owner]) & (tgt < start[owner + 1])
    pool[tgt[ok]] = True
    pool |= isref & (w >> 25 & 7 != 5)
    cond, op, b2024 = w >> 28, w >> 25 & 7, w >> 20 & 31
    dp, S = w >> 21 & 15, w >> 20 & 1
    x74 = (w & 0x90) == 0x90
    shift = np.where((w & 0xFF0) != 0, 1 + (w >> 5 & 3) + 4 * (w >> 4 & 1), 0)
    rot = (w >> 8 & 15) * 2
    imm = ((w & 255) >> rot | (w & 255) << (32 - rot)) & 0xFFFFFFFF
    sp = (w >> 16 & 15) == 13
    misc = (op == 0) & ((w & 0x01900000) == 0x01000000) & ~x74
    key = np.select(
        [misc, (op == 0) & x74 & ((w & 0x60) == 0), (op == 0) & x74, op == 0, op == 1, lit, op == 2, op == 3, op == 4, op == 5],
        [1 << 12 | (w >> 21 & 3) << 8 | (w >> 4 & 15) << 1 | ((w & 15) == 14), 2 << 12 | b2024, 3 << 12 | (w >> 5 & 3) << 6 | b2024,
         4 << 12 | dp << 8 | S << 7 | shift, 5 << 12 | dp << 8 | S << 7 | (sp & (dp != 13)), 6 << 12,
         7 << 12 | b2024 & 0b10111 | sp << 6, 8 << 12 | b2024 | shift << 6, 9 << 12 | b2024 | sp << 6, 10 << 12 | (w >> 24 & 1)],
        11 << 12 | (w >> 20 & 0xFF)) | cond << 20
    off = np.where(op == 2, w & 0xFFF, w >> 4 & 0xF0 | w & 15)
    num = np.select([(op == 1) & ~sp, lit, (op == 2) & ~sp, (op == 0) & x74 & ((w & 0x60) != 0),
                     (op == 0) & ~misc & ~x74], [imm, 0, off, off, w >> 7 & 31], 0)
    litv = np.zeros(len(w), np.int64)
    litv[ok] = np.where(isref[tgt[ok]], 1, w[tgt[ok]])
    num = np.where(lit, litv, num)
    fine = key << 32 | num
    chars = []
    for k in (key, fine):
        _, ids = np.unique(k, return_inverse=True)
        ids = ids + 0x100
        chars.append((ids + np.where(ids >= 0xD800, 0x800, 0)).astype("<u4"))
    big = np.where((op == 1) & ~sp & (dp != 4) & (dp != 2), imm, 0)
    for i, f in enumerate(fns):
        a, b = start[i], start[i + 1]
        keep = ~pool[a:b]
        f.pool = ~keep
        if f.thumb:
            h = f.words.view("<u2") >> 8
            f.coarse = f.fine = "".join(chr(0x80 + int(x)) for x in h)
            f.masked = b""
            continue
        f.coarse = chars[0][a:b][keep].tobytes().decode("utf-32-le")
        f.fine = chars[1][a:b][keep].tobytes().decode("utf-32-le")
        f.consts = {int(v) for v in w[a:b][pool[a:b] & ~isref[a:b]]} | {int(v) for v in big[a:b][keep] if v >= 0x20}
        m = w[a:b].copy()
        r = isref[a:b]
        m[r] = np.where(op[a:b][r] == 5, m[r] & 0xFF000000, 0)
        f.masked = m.tobytes()
    for g in groups:
        last, k = None, 0
        for f in g.values():
            k = k + 1 if f.module == last else 0
            f.rank, last = k, f.module


# ---------------------------------------------------------------- known pairs

class Known:
    """Pairs that need no guess. exact: the same bytes, once in each game. slot: called from the same place of an exact pair."""

    def __init__(self, A: dict[str, Fn], B: dict[str, Fn]):
        ia, ib = collections.defaultdict(list), collections.defaultdict(list)
        for f in A.values():
            ia[f.masked].append(f.name)
        for f in B.values():
            ib[f.masked].append(f.name)
        self.same = {a: ib[k] for k, v in ia.items() if k and k in ib for a in v}
        self.exact = {ia[k][0]: ib[k][0] for k in ia if len(k) >= 32 and k in ib and len(ia[k]) == len(ib[k]) == 1}
        self.votes = {(x, B[b].slots[o], a) for a, b in self.exact.items() for o, x in A[a].slots.items() if o in B[b].slots}
        to, fro = collections.defaultdict(set), collections.defaultdict(set)
        for x, y, _ in self.votes:
            to[x].add(y)
            fro[y].add(x)
        self.slot = {x: next(iter(ys)) for x, ys in to.items()
                     if x in A and len(ys) == 1 and next(iter(ys)) in B and len(fro[next(iter(ys))]) == 1}
        both = [x for x in self.slot if x in self.exact]
        self.agree = (sum(self.slot[x] == self.exact[x] for x in both), len(both))
        self.pairs = {**self.exact, **self.slot}
        self.changed = {x for x, y in self.slot.items() if A[x].masked != B[y].masked}


# ---------------------------------------------------------------- scoring

FEATURES = ["coarse", "fine", "coarse*size", "fine*size", "same length", "constants shared", "constants only one side", "strings shared",
            "strings only one side", "callees agree", "callees agree share", "callees contradict", "callers agree", "callers share",
            "callers contradict", "neighbours", "near neighbours", "neighbours turned round", "module", "rival", "identical", "nearly alike and long", "bias"]


def candidates(A: list[Fn], B: list[Fn], jobs: int, top: int = 40) -> set[tuple[int, int]]:
    from rapidfuzz.distance import Indel
    from rapidfuzz.process import cdist
    key = hashlib.sha1("\0".join([f.coarse for f in A] + ["|"] + [f.coarse for f in B]).encode("utf-8", "surrogatepass")).hexdigest()
    store = CACHE / "candidates.pickle"
    if store.exists():
        k, v = pickle.loads(store.read_bytes())
        if k == key:
            return v
    out, bt, bs = set(), None, None
    cb = [f.coarse for f in B]
    for lo in range(0, len(A), 512):
        m = cdist([f.coarse for f in A[lo:lo + 512]], cb, scorer=Indel.normalized_similarity, score_cutoff=0.35, workers=jobs, dtype=np.float32)
        idx = np.argpartition(-m, top, axis=1)[:, :top]
        out |= {(lo + i, int(j)) for i in range(len(m)) for j in idx[i] if m[i, j] > 0}
        s = m if bs is None else np.vstack([bs, m])
        t = np.arange(lo, lo + len(m))[:, None].repeat(len(B), 1).astype(np.int32)
        t = t if bt is None else np.vstack([bt, t])
        o = np.argsort(-s, axis=0)[:8]
        bs, bt = np.take_along_axis(s, o, 0), np.take_along_axis(t, o, 0)
    out |= {(int(bt[k, j]), j) for k in range(len(bs)) for j in range(len(B)) if bs[k, j] > 0}
    store.write_bytes(pickle.dumps((key, out)))
    return out


class Matcher:
    def __init__(self, A: dict[str, Fn], B: dict[str, Fn], known: Known, jobs: int = 8, folds: int = 3, seed: int = 1):
        import scipy.sparse as sp
        self.sp, self.A, self.B, self.known, self.folds = sp, list(A.values()), list(B.values()), known, folds
        self.sa = {n: i for i, n in enumerate(A)}
        self.sb = {n: i for i, n in enumerate(B)}
        for fs, s in ((self.A, self.sa), (self.B, self.sb)):
            for f in fs:
                for r in f.refs:
                    s.setdefault(r, len(s))
        na, nb = len(self.A), len(self.B)
        self.truth = np.full(na, -1)
        for x, y in known.pairs.items():
            self.truth[self.sa[x]] = self.sb[y]
        self.fold = np.random.default_rng(seed).integers(0, folds, na)

        def graph(fs, s, drop=()):
            e = {(i, s[r]) for i, f in enumerate(fs) for r in f.refs if s[r] != i and (f.name, r) not in drop}
            r, c = zip(*e, strict=False)
            return sp.csr_matrix((np.ones(len(e), np.float32), (r, c)), (len(s), len(s)))

        self.Ca, self.Cb = graph(self.A, self.sa), graph(self.B, self.sb)
        # The caller that proved a slot pair must not count as evidence for it, or the measured accuracy is a sham.
        proof = {(a, x) for x, _, a in known.votes if x in known.slot}
        self.Ra, self.Rb = graph(self.A, self.sa, proof).T.tocsr(), self.Cb.T.tocsr()
        self.wa = 1 / np.log2(2 + np.asarray(self.Ca.sum(0)).ravel())

        def band(fs, s, near):
            r, c, v = [], [], []
            for i, f in enumerate(fs):
                for d in range(1, near + 1):
                    if i + d < len(fs) and fs[i + d].module == f.module:
                        r.append(i), c.append(i + d), v.append(1 / d ** 0.5)
            return sp.csr_matrix((np.array(v, np.float32), (r, c)), (len(s), len(s)))

        self.bands = [(band(self.A, self.sa, k), band(self.B, self.sb, k)) for k in (10, 2)]
        self.pairs = candidates(self.A, self.B, jobs)
        self.static: dict[tuple[int, int], tuple] = {}
        df = collections.Counter(("c", v) for fs in (self.A, self.B) for f in fs for v in f.consts)
        ds = collections.Counter(v for fs in (self.A, self.B) for f in fs for v in f.strings)
        n = na + nb
        self.cw = {v: np.log(n / c) / 9 for (_, v), c in df.items()}
        self.sw = {v: np.log(n / c) / 9 for v, c in ds.items()}
        self.mods = sorted({f.module for f in self.A}), sorted({f.module for f in self.B})
        self.ma = np.array([self.mods[0].index(f.module) for f in self.A])
        self.mb = np.array([self.mods[1].index(f.module) for f in self.B])

    def still(self, i: int, j: int) -> tuple:
        from rapidfuzz.distance import Indel
        a, b = self.A[i], self.B[j]
        co, fi = Indel.normalized_similarity(a.coarse, b.coarse), Indel.normalized_similarity(a.fine, b.fine)
        la, lb = max(len(a.coarse), 1), max(len(b.coarse), 1)
        size = min(np.log2(la), 8) / 8
        sc = sum(self.cw[v] for v in a.consts & b.consts)
        oc = sum(self.cw[v] for v in a.consts ^ b.consts)
        ss = sum(self.sw[v] for v in a.strings & b.strings)
        so = sum(self.sw[v] for v in a.strings ^ b.strings)
        return (co, fi, co * size, fi * size, min(la, lb) / max(la, lb), min(sc, 4) ** 0.5, min(oc, 6) ** 0.5, min(ss, 3) ** 0.5,
                min(so, 4) ** 0.5, float(a.masked == b.masked), max(co - 0.75, 0) * 4 * min(la, lb) ** 0.5 / 10)

    def propose(self, P) -> None:
        """More candidates from the graph and the address order, for functions whose code changed much."""
        na, nb = len(self.A), len(self.B)
        X = self.Ra @ P @ self.Rb.T + self.Ca.multiply(self.wa) @ P @ self.Cb.T
        Na, Nb = self.bands[1]
        X = (X + Na @ P @ Nb.T + Na.T @ P @ Nb + Na @ P @ Nb + Na.T @ P @ Nb.T).tocsr()[:na]
        for i in range(na):
            lo, hi = X.indptr[i], X.indptr[i + 1]
            c, v = X.indices[lo:hi], X.data[lo:hi]
            ok = c < nb
            c, v = c[ok], v[ok]
            for j in c[np.argsort(-v)[:12]]:
                self.pairs.add((i, int(j)))

    def freeze(self) -> None:
        new = [p for p in self.pairs if p not in self.static]
        for p in new:
            self.static[p] = self.still(*p)
        ps = sorted(self.pairs)
        self.I, self.J = np.array([p[0] for p in ps]), np.array([p[1] for p in ps])
        self.S = np.array([self.static[p] for p in ps], np.float32)

    def symbols(self, fn_p: np.ndarray, exact_votes) -> object:
        """P over all names: functions from the pair scores, data from references in the same place of likely pairs."""
        sp, shape = self.sp, (len(self.sa), len(self.sb))
        P = sp.csr_matrix((fn_p, (self.I, self.J)), shape)
        votes = collections.Counter(exact_votes)
        for k in np.flatnonzero(fn_p > 0.85):
            a, b = self.A[self.I[k]].refs, self.B[self.J[k]].refs
            if len(a) == len(b):
                for x, y in zip(a, b, strict=False):
                    votes[self.sa[x], self.sb[y]] += 0.7 * float(fn_p[k])
        r, c, v = [], [], []
        ta, tb = collections.Counter(), collections.Counter()
        for (x, y), n in votes.items():
            ta[x] += n
            tb[y] += n
        for (x, y), n in votes.items():
            if x >= len(self.A) and y >= len(self.B):
                r.append(x), c.append(y), v.append(n / max(ta[x], tb[y]) * n / (n + 0.3))
        return (P + sp.csr_matrix((v, (r, c)), shape)).tocsr()

    def features(self, P, prev) -> np.ndarray:
        I, J = self.I, self.J

        def at(X, Y):  # row products of X[i] and Y[j]
            out = np.empty(len(I), np.float32)
            for lo in range(0, len(I), 50000):
                s = slice(lo, lo + 50000)
                out[s] = np.asarray(X[I[s]].multiply(Y[J[s]]).sum(1)).ravel()
            return out

        W = self.Ca.multiply(self.wa).tocsr()
        Q = (W @ P).tocsr()
        ce, tot, mapped = at(Q, self.Cb), np.asarray(W.sum(1)).ravel()[I], np.asarray(Q.sum(1)).ravel()[I]
        gt = np.asarray(self.Cb.sum(1)).ravel()[J] * 0.4
        R = (self.Ra @ P).tocsr()
        cr, rtot, rmap = at(R, self.Rb), np.asarray(self.Ra.sum(1)).ravel()[I], np.asarray(R.sum(1)).ravel()[I]
        nb = []
        for Na, Nb in self.bands:
            down, up, Nt = (Na @ P).tocsr(), (Na.T @ P).tocsr(), Nb.T.tocsr()
            nb.append(at(down, Nb) + at(up, Nt))
            # this game's compiler or linker often put the functions of a file in the opposite order
            nb.append(at(down, Nt) + at(up, Nb))
        best = np.zeros((len(self.mods[0]), len(self.mods[1])))
        np.add.at(best, (self.ma[I], self.mb[J]), prev)
        best = (best + 2) / (best.max(1, keepdims=True) + 2)  # 1 where nothing is known about a module
        # the best claim another function of this game has on the same GX function
        o = np.lexsort((-prev, J))
        first = np.r_[True, J[o][1:] != J[o][:-1]]
        top1, top2 = np.zeros(len(self.B)), np.zeros(len(self.B))
        who = np.full(len(self.B), -1)
        top1[J[o][first]], who[J[o][first]] = prev[o][first], I[o][first]
        second = np.r_[False, first[:-1]] & ~first
        top2[J[o][second]] = prev[o][second]
        rival = np.where(who[J] == I, top2[J], top1[J])
        s = self.S
        dyn = [np.sqrt(np.minimum(ce, 9)), ce / np.maximum(np.maximum(tot, gt), 0.3), np.sqrt(np.maximum(mapped - ce, 0)),
               np.sqrt(np.minimum(cr, 9)), cr / np.maximum(rtot, 1), np.sqrt(np.minimum(np.maximum(rmap - cr, 0), 9)),
               np.sqrt(np.minimum(nb[0] + nb[1], 9)), np.minimum(nb[2], 3), np.minimum(nb[3], 3), np.log(best[self.ma[I], self.mb[J]]) / 4, rival]
        return np.column_stack([s[:, :9], *dyn, s[:, 9:], np.ones(len(I))]).astype(np.float32)

    # -- a choice model: P(j | i) = exp(w.x_ij) / (1 + sum_k exp(w.x_ik)); the 1 stands for "no twin among the candidates"

    def softmax(self, z: np.ndarray, rows: np.ndarray, n: int) -> np.ndarray:
        e = np.exp(np.minimum(z, 50))
        return e / (1 + np.bincount(rows, e, n))[rows]

    def fit(self, X, rows, hit, weight, absent, l2=0.5) -> np.ndarray:
        """hit: row is the true twin. Each known function counts once with its twin present and `absent` times with it removed."""
        from scipy.optimize import minimize
        n = rows.max() + 1
        w1 = np.bincount(rows, weight * hit, n)

        def f(w):
            z = np.minimum(X @ w, 50)
            e = np.exp(z)
            s1 = 1 + np.bincount(rows, e, n)
            s0 = 1 + np.bincount(rows, e * ~hit, n)
            loss = -(z * hit * w1[rows]).sum() + (w1 * (np.log(s1) + absent * np.log(s0))).sum() + l2 * (w[:-1] ** 2).sum()
            g = w1[rows] * (e / s1[rows] - hit + absent * e * ~hit / s0[rows])
            grad = X.T @ g + 2 * l2 * np.r_[w[:-1], 0]
            return loss, grad

        return minimize(f, np.zeros(X.shape[1]), jac=True, method="L-BFGS-B", options={"maxiter": 300}).x

    def run(self, rounds: int = 4, log=print):
        """Worlds 0..folds-1 each hide a part of the known pairs; the last one uses them all and gives the answer."""
        na = len(self.A)
        ev = [(self.sa[x], self.sb[y], self.sa[a]) for x, y, a in self.known.votes]
        worlds = list(range(self.folds + 1))
        hidden = [(self.truth >= 0) & (self.fold == k) for k in worlds]
        self.freeze()
        self.pi = 0.3
        exact = np.array([f.name in self.known.exact for f in self.A])
        slot = np.array([f.name in self.known.slot for f in self.A])
        changed = np.array([f.name in self.known.changed for f in self.A])
        p = None
        for rnd in range(rounds):
            if rnd:
                self.pairs = {(int(i), int(j)) for i, j in zip(*(v[np.max(p, axis=0) > 1e-5] for v in (self.I, self.J)), strict=False)}
                self.propose(self.symbols(p[-1], []))
                old = dict(zip(zip(self.I.tolist(), self.J.tolist(), strict=False), range(len(self.I)), strict=False))
                self.freeze()
                m = np.array([old.get(t, -1) for t in zip(self.I.tolist(), self.J.tolist(), strict=False)])
                p = [np.where(m >= 0, q[m], 0) for q in p]
            true = self.J == self.truth[self.I]

            def world(k, p=p, true=true):
                fixed = (self.truth >= 0) & ~hidden[k]
                q = np.zeros(len(self.I)) if p is None else p[k].copy()
                q[fixed[self.I]] = true[fixed[self.I]]
                P = self.symbols(q.astype(np.float32), [(x, y) for x, y, a in ev if fixed[a]])
                return self.features(P, q)

            with ThreadPoolExecutor(len(worlds)) as ex:
                Xs = list(ex.map(world, worlds))
            # each known function with the features of the world that hides it
            T = np.zeros(len(self.I), bool)
            Xt = np.zeros_like(Xs[0])
            for k in range(self.folds):
                m = hidden[k][self.I]
                Xt[m], T = Xs[k][m], T | m
            wt = np.where(changed, 3.0, np.where(slot, 1.0, 0.3))[self.I]
            absent = self.pi / (1 - self.pi)
            p, self.test = [], np.zeros(len(self.I))
            self.test0 = np.zeros(len(self.I))

            def learn(k, T=T, Xt=Xt, true=true, wt=wt, absent=absent):
                tr = T & (self.fold[self.I] != k)
                return self.fit(Xt[tr].astype(np.float64), self.I[tr], true[tr], wt[tr], absent)

            with ThreadPoolExecutor(len(worlds)) as ex:
                ws = list(ex.map(learn, worlds))
            for k, w in zip(worlds, ws, strict=False):
                z = Xs[k] @ w
                p.append(self.softmax(z, self.I, na))
                m = hidden[k][self.I]
                self.test[m] = p[k][m]
                self.test0[m] = self.softmax(np.where(true, -99, z), self.I, na)[m]
            self.w, self.right = w, true
            free = (self.truth < 0)
            some = np.bincount(self.I, p[-1], na)[free]
            self.pi = float(np.clip(1 - some.mean(), 0.05, 0.9))
            right = np.zeros(na, bool)
            o = np.lexsort((-self.test, self.I))
            o = o[np.r_[True, self.I[o][1:] != self.I[o][:-1]]]
            right[self.I[o]] = true[o]
            log(f"round {rnd + 1}: {len(self.I)} pairs; hidden pairs found first: exact {right[exact].mean():.3f}, "
                f"changed {right[changed].mean():.3f}; share without twin {self.pi:.2f}")
        self.changed, self.X = changed, Xs[-1]
        return p[-1]


# ---------------------------------------------------------------- how often a score is right

EDGES = [0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 0.95, 0.99, 1.0001]


def best_of(p: np.ndarray, rows: np.ndarray, right: np.ndarray, n: int) -> tuple[np.ndarray, np.ndarray]:
    """Per function: the best score, and whether that choice is right."""
    o = np.lexsort((-p, rows))
    o = o[np.r_[True, rows[o][1:] != rows[o][:-1]]]
    top, ok = np.zeros(n), np.zeros(n, bool)
    top[rows[o]], ok[rows[o]] = p[o], right[o]
    return top, ok


def calibrate(m: Matcher) -> tuple[object, list]:
    """Raw score -> chance that the top choice is right, from the hidden pairs whose code differs, and the same with the twin taken away."""
    from scipy.optimize import isotonic_regression
    n = len(m.A)
    top, ok = best_of(m.test, m.I, m.right, n)
    top0, _ = best_of(m.test0, m.I, m.right, n)
    c = m.changed
    x = np.r_[top[c], top0[c]]
    y = np.r_[ok[c], np.zeros(c.sum())].astype(float)
    w = np.r_[np.full(c.sum(), 1 - m.pi), np.full(c.sum(), m.pi)]
    o = np.argsort(x)
    x, y, w = x[o], y[o], w[o]
    # two made-up observations at each end keep the ends off 0 and 1
    iso = isotonic_regression(np.r_[0.0, 1, y, 0, 1], weights=np.r_[0.5, 0.05, w, 0.5, 0.5]).x[2:-2]
    curve = []
    for lo, hi in zip(EDGES, EDGES[1:], strict=False):
        b = (x >= lo) & (x < hi)
        t, t0 = c & (top >= lo) & (top < hi), c & (top0 >= lo) & (top0 < hi)
        curve.append((lo, hi, int(t.sum()), int((t & ok).sum()), int(t0.sum()), float((y[b] * w[b]).sum() / w[b].sum()) if b.any() else None))
    xs, at = np.unique(x, return_index=True)
    return (lambda v: np.interp(v, xs, iso[at])), curve


# ---------------------------------------------------------------- the same game

def relatives(A: list[Fn], jobs: int, least: int = 6) -> tuple[dict[str, list], list[list[str]]]:
    """Per function the most similar ones here, and families: members at least 0.85 like the family's first."""
    from rapidfuzz.distance import Indel
    from rapidfuzz.process import cdist
    A = sorted((f for f in A if len(f.coarse) >= least), key=lambda f: (-f.size, f.name))
    key = hashlib.sha1("\0".join(f.name + f.fine for f in A).encode("utf-8", "surrogatepass")).hexdigest()
    store = CACHE / "relatives.pickle"
    if store.exists():
        k, v = pickle.loads(store.read_bytes())
        if k == key:
            return v
    near, home, fam = {}, np.full(len(A), -1), collections.defaultdict(list)
    fine = [f.fine for f in A]
    for lo in range(0, len(A), 512):
        m = cdist(fine[lo:lo + 512], fine, scorer=Indel.normalized_similarity, score_cutoff=0.7, workers=jobs, dtype=np.float32)
        for i, row in enumerate(m, lo):
            row[i] = 0
            js = np.flatnonzero(row)
            js = js[np.argsort(-row[js], kind="stable")]
            near[A[i].name] = [(A[j].name, round(float(row[j]), 3)) for j in js[:8]]
            if home[i] < 0:
                home[i] = i
                js = js[(row[js] >= 0.85) & (home[js] < 0)]
                home[js] = i
    for i, h in enumerate(home):
        fam[h].append(A[i].name)
    out = near, sorted((v for v in fam.values() if len(v) > 1), key=len, reverse=True)
    store.write_bytes(pickle.dumps((key, out)))
    return out


# ---------------------------------------------------------------- the report

def reasons(m: Matcher, k: int, X: np.ndarray) -> str:
    a, b, x = m.A[m.I[k]], m.B[m.J[k]], dict(zip(FEATURES, X[k], strict=False))
    out = [f"instructions {x['coarse']:.0%} alike, with numbers {x['fine']:.0%}"]
    if x["identical"]:
        out[0] = "same bytes"
    ss = sorted(a.strings & b.strings, key=len, reverse=True)
    if ss:
        out.append("text " + ", ".join(repr(s[:40]) for s in ss[:2]))
    cs = sorted((v for v in a.consts & b.consts if m.cw[v] > 0.6), key=lambda v: -m.cw[v])
    if cs:
        out.append("numbers " + ", ".join(hex(v) for v in cs[:4]))
    if x["callees agree"] > 0.5:
        out.append(f"calls and data agree ({x['callees agree share']:.0%})")
    if x["callers agree"] > 0.5:
        out.append("same callers")
    if max(x["near neighbours"], x["neighbours turned round"]) > 0.7:
        out.append("same neighbours")
    if x["rival"] > 0.3:
        out.append("another function here claims it too")
    return "; ".join(out)


def load(jobs: int = 8, fresh: bool = False, no_strings: bool = False):
    objects = compile_gx(jobs, fresh)
    A, B = game_functions(match.Game("eur")), game_functions(match.Game("eur", GX), objects)
    tokenise([A, B])
    if no_strings:
        for f in (*A.values(), *B.values()):
            f.strings = set()
    return A, B


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", nargs="*", help="print these functions from the last run instead of running")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--fresh", action="store_true", help="compile all GX files again (about 10 minutes)")
    ap.add_argument("--check-strings", action="store_true", help="hide all texts, then test against functions that alone use a text")
    ap.add_argument("-o", "--out", type=Path, default=ROOT / "build" / "twins.json")
    a = ap.parse_args()
    if a.func:
        d = json.loads(a.out.read_text(encoding="utf-8"))
        for f in a.func:
            print(f, json.dumps({"twins": d["twins"].get(f), "here": d["here"].get(f)}, indent=1, ensure_ascii=False))
        return 0
    if GX is None or not (GX / "src/main").is_dir():
        ap.error("set GX_ROOT to the Spirit Caller checkout")
    t = time.time()

    def log(s):
        print(f"[{time.time() - t:5.1f} s] {s}", flush=True)

    A, B = load(a.jobs, a.fresh, a.check_strings)
    known = Known(A, B)
    log(f"{len(A)} functions here, {len(B)} in GX; known: {len(known.exact)} exact, {len(known.slot)} by call "
        f"({len(known.changed)} with other code); the two ways agree {known.agree[0]}/{known.agree[1]}")
    m = Matcher(A, B, known, a.jobs)
    log(f"{len(m.pairs)} candidate pairs")
    p = m.run(log=log)
    chance, curve = calibrate(m)
    log("score        hidden pairs, right    twin taken away    chance that the top choice is right")
    for lo, hi, n, r, n0, c in curve:
        print(f"  {lo:.2f}-{min(hi, 1):.2f}  {n:6} {r:6}       {n0:6}              {'-' if c is None else f'{c:.2f}'}")
    top, ok = best_of(m.test, m.I, m.right, len(m.A))
    like = {(int(i), int(j)): c for i, j, c in zip(m.I[m.right], m.J[m.right], m.S[m.right, 0], strict=False)}
    like = {i: c for (i, _), c in like.items()}
    for lo, hi in ((0, 0.6), (0.6, 0.8), (0.8, 1.1)):
        r = [ok[i] for i in np.flatnonzero(m.changed) if lo <= like.get(i, 0) < hi and chance(top[i]) >= 0.9]
        n = sum(lo <= like.get(i, 0) < hi for i in np.flatnonzero(m.changed))
        print(f"  hidden pairs with instructions {lo:.0%}-{min(hi, 1):.0%} alike: {n}; scored 0.9 or more {len(r)}, right {sum(r)}")
    if a.check_strings:
        check_strings(m, p, chance)
        return 0
    twins = {}
    order = np.lexsort((-p, m.I))
    rows = collections.defaultdict(list)
    for k in order:
        if len(rows[m.I[k]]) < 3 and p[k] > 0.005:
            rows[m.I[k]].append(int(k))
    for i, f in enumerate(m.A):
        ks, res = rows.get(i, []), []
        sure = known.pairs.get(f.name)
        if sure:
            how = "same bytes, found once in each game" if known.exact.get(f.name) == sure else "called from the same place of an exact pair"
            res.append({"gx_name": sure, "gx_file": B[sure].file, "score": 0.99 if f.name in known.exact else 0.98,
                        "alike": round(m.still(i, m.sb[sure])[0], 2), "why": how})
        left = 1 - (res[0]["score"] if res else 0)
        top = float(chance(p[ks[0]])) if ks else 0
        for r, k in enumerate(ks):
            b = m.B[m.J[k]]
            if b.name == sure:
                continue
            s = min(top if r == 0 else float(p[k]) * (1 - top) / max(1 - p[ks[0]], 1e-6), left, top)
            res.append({"gx_name": b.name, "gx_file": b.file, "score": round(s, 3), "alike": round(float(m.S[k, 0]), 2), "why": reasons(m, k, m.X)})
        twins[f.name] = res[:3]
    claims = collections.defaultdict(list)
    for n, r in twins.items():
        if r:
            claims[r[0]["gx_name"]].append(n)
    for g, ns in claims.items():  # one GX function has one twin; only equal copies share it
        for n in sorted(ns, key=lambda n: -twins[n][0]["score"])[1:]:
            top = twins[n][0]
            if top["score"] > 0.5 and A[n].masked != B[g].masked:
                top["score"] = 0.5
                top["why"] += "; another function here fits it better, probably a relative"
                twins[n].sort(key=lambda x: -x["score"])
    near, families = relatives(m.A, a.jobs)
    log('weights: ' + ', '.join(f'{n} {w:.2f}' for n, w in zip(FEATURES, m.w, strict=False)))
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_text(json.dumps({"twins": twins, "here": near, "families": families, "curve": curve}, indent=0, ensure_ascii=False), encoding="utf-8")
    log(f"wrote {a.out}")
    summary(A, B, twins, families)
    return 0


def check_strings(m: Matcher, p: np.ndarray, chance) -> None:
    g = [match.Game("eur"), match.Game("eur", GX)]
    use = []
    for fs in map(game_functions, g):
        u = collections.defaultdict(set)
        for f in fs.values():
            for s in f.strings:
                u[s].add(f.name)
        use.append(u)
    want = collections.defaultdict(set)
    for s in use[0].keys() & use[1].keys():
        if len(use[0][s]) == len(use[1][s]) == 1 and len(s) >= 6:
            want[next(iter(use[0][s]))] |= use[1][s]
    top, _ = best_of(p, m.I, m.right, len(m.A))
    pick = {}
    for k in np.flatnonzero(p == top[m.I]):
        pick[m.A[m.I[k]].name] = m.B[m.J[k]].name
    rows = [(float(chance(top[m.sa[x]])), pick.get(x) in ys) for x, ys in want.items() if x not in m.known.pairs]
    print(f"{len(rows)} functions that alone use a text, not among the known pairs (they may also have been split or merged):")
    for lo, hi in ((0.9, 1.1), (0.7, 0.9), (0.5, 0.7), (0.3, 0.5), (0, 0.3)):
        r = [ok for s, ok in rows if lo <= s < hi]
        print(f"  score {lo:.1f}-{min(hi, 1):.1f}: {sum(r)} right of {len(r)}")


def summary(A, B, twins, families) -> None:
    for lo, hi in ((0.9, 1.1), (0.7, 0.9), (0.5, 0.7), (0, 0.5)):
        fs = [A[n] for n, r in twins.items() if lo <= (r[0]["score"] if r else 0) < hi]
        print(f"  top score {lo:.1f}-{min(hi, 1):.1f}: {len(fs)} functions, {sum(f.size for f in fs)} bytes")
        print("    of these, instructions alike by " + ", ".join(
            f"{a:.0%}: {sum(x >= a for x, _ in v)} ({sum(z for x, z in v if x >= a)} bytes)" for v in [[(twins[f.name][0]["alike"], f.size) for f in fs if twins[f.name]]]
            for a in (0.95, 0.8, 0.6)) + " or more")
    print("largest families here (members, bytes, first):")
    for v in sorted(families, key=lambda v: -sum(A[n].size for n in v[1:]))[:15]:
        print(f"  {len(v):4} {sum(A[n].size for n in v):7}  {v[0]} ({A[v[0]].size} bytes) {v[1]}")
    print("modules: share of the bytes with a twin at 0.7 or more, and where the twins are")
    for mod in sorted({f.module for f in A.values()}):
        fs = [f for f in A.values() if f.module == mod]
        to = collections.Counter()
        for f in fs:
            if twins[f.name] and twins[f.name][0]["score"] >= 0.7:
                to[B[twins[f.name][0]["gx_name"]].module] += f.size
        total = sum(f.size for f in fs)
        print(f"  {mod:6} {len(fs):5} {total:7} {sum(to.values()) / total:5.0%}  " + ", ".join(f"{k} {v}" for k, v in to.most_common(5)))


if __name__ == "__main__":
    sys.exit(main())
