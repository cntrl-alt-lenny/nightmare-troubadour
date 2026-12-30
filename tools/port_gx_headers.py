#!/usr/bin/env python3
"""What port_gx.py keeps of the GX headers: only the pieces that a C file here needs, and of each structure only what the
code here proves.

A member that no C file here touches loses its GX name: it becomes unkXX, by its offset in this game's layout, and an
unused bit field loses its name altogether. The offsets and sizes in the comments come from this game's compiler.
"""

from __future__ import annotations

import collections
import re
from collections.abc import Callable
from typing import NamedTuple

OPEN, CLOSE = "([{", ")]}"
COMMENT = re.compile(r"/\*.*?\*/", re.S)
OFFSET = re.compile(r"(/\*\s*)(0x[0-9a-fA-F]+)(?=[\s:,;]|\*/)")
SIZE = re.compile(r"(/\*\s*)(0x[0-9a-fA-F]+)( bytes)")


class Field(NamedTuple):
    type: str        # the typedef's name, or "struct Tag"
    path: str        # a.b.c from there


def members(body: str) -> list[tuple[str, str, str]]:
    """The members between two braces: (comments and blanks before, declaration, `;` and the comment behind it)."""
    out, i, n = [], 0, len(body)
    while i < n:
        m = re.compile(r"(?:\s+|/\*.*?\*/)*", re.S).match(body, i)
        lead, i = m[0], m.end()
        if i >= n:
            out.append((lead, "", ""))
            break
        start, depth = i, 0
        while i < n:
            if body.startswith("/*", i):
                i = body.index("*/", i) + 2
                continue
            c = body[i]
            depth += (c in OPEN) - (c in CLOSE)
            if c == ";" and not depth:
                break
            i += 1
        decl = body[start:i]
        m = re.compile(r";[ \t]*(/\*.*?\*/)?[ \t]*", re.S).match(body, i)
        if not m:
            out.append((lead, decl, ""))
            break
        out.append((lead, decl, m[0]))
        i = m.end()
    return out


def split(t: str) -> list[str]:
    out, depth, last = [], 0, 0
    for i, c in enumerate(t):
        depth += (c in OPEN) - (c in CLOSE)
        if c == "," and not depth:
            out.append(t[last:i])
            last = i + 1
    return [*out, t[last:]]


def aggregate(decl: str) -> tuple[str, str, str] | None:
    """`struct { body } tail` -> (head with the brace, body, tail with the brace)."""
    m = re.match(r"(?:struct|union)\b[^{;(]*\{", decl)
    if not m:
        return None
    depth, i = 1, m.end()
    while depth:
        if decl.startswith("/*", i):
            i = decl.index("*/", i) + 2
            continue
        depth += (decl[i] == "{") - (decl[i] == "}")
        i += 1
    return decl[:m.end()], decl[m.end():i - 1], decl[i - 1:]


BUILT_IN = {"unsigned", "signed", "int", "char", "short", "long", "const", "volatile"}


def declared(part: str) -> str | None:
    """The name in one declarator, or in the first one with its type before it."""
    p = COMMENT.sub(" ", part)
    if m := re.search(r"\(\s*\*+\s*(?:const\s+|volatile\s+)?(\w+)", p):
        return m[1]
    p = re.sub(r"\[.*", "", re.sub(r":.*", "", p, flags=re.S), flags=re.S)
    ids = re.findall(r"[A-Za-z_]\w*", p)
    return ids[-1] if ids and ids[-1] not in BUILT_IN else None


class Struct:
    """One typedef or tagged structure of a header, as text that can be asked for its members and written again."""

    def __init__(self, text: str):
        self.text = text
        m = re.match(r"((?:\s|/\*.*?\*/)*)(typedef\s+)?(?=(?:struct|union)\b[^{;()]*\{)", text, re.S)
        self.ok = bool(m)
        if not m:
            return
        self.before = text[:m.end()]
        self.head, self.body, tail = aggregate(text[m.end():])
        self.tail = tail
        name = re.match(r"\}\s*(\w+)\s*;", tail) if m[2] else None
        tag = re.match(r"(struct|union)\s+(\w+)", self.head)
        self.name = name[1] if name else f"{tag[1]} {tag[2]}" if tag else ""
        self.ok = bool(self.name) and "#" not in self.body and (bool(m[2]) or bool(re.match(r"\}\s*;", tail)))

    def walk(self, body: str, path: str, see: Callable[[str, str, bool], None]) -> None:
        for _, decl, _ in members(body):
            if not decl:
                continue
            if a := aggregate(decl):
                name = declared(a[2][1:])
                if name:
                    see(name, path + name, False)
                self.walk(a[1], path + (name + "." if name and "[" not in a[2] else name + "[0]." if name else ""), see)
                continue
            for i, part in enumerate(split(decl)):
                name = declared(part)
                if name and not (i == 0 and re.fullmatch(r"[\w\s]*:\s*.*", COMMENT.sub("", part), re.S) and len(re.findall(r"[A-Za-z_]\w*", part.split(":")[0])) < 2):
                    see(name, path + name, ":" in COMMENT.sub("", part))

    def fields(self) -> list[tuple[str, str, bool]]:
        out = []
        self.walk(self.body, "", lambda n, p, b: out.append((n, p, b)))
        return out

    def rewrite(self, used: set[str], at: dict[Field, tuple[int, int]], whole: bool = False) -> str:
        """With `whole` a union keeps all its alternatives."""
        taken = {n for n, _, _ in self.fields() if n in used}

        def new(name: str, path: str) -> str:
            where = at.get(Field(self.name, path))
            if name in used or where is None:
                return name
            n = self.fresh(where[0], taken)
            taken.add(n)
            return n

        def go(body: str, path: str, union: bool) -> tuple[str, bool]:
            out, any_used = [], False
            ms = members(body)
            alive = []
            for _, decl, _ in ms:
                hit = []
                self.walk(decl + ";", path, lambda n, p, b, hit=hit: hit.append(n in used))
                alive.append(any(hit))
            done = -1
            for i, ((lead, decl, end), live) in enumerate(zip(ms, alive, strict=True)):
                any_used |= live
                if i <= done:
                    continue
                if not union and not live and (run := self.run(ms, alive, i, path, at)):
                    done, first, size = run
                    name = self.fresh(first, taken)
                    taken.add(name)
                    out.append(self.quiet(lead) + f"char {name}[{size:#x}];")
                    continue
                if not decl:
                    out.append(lead)
                    continue
                here = None
                if a := aggregate(decl):
                    name = declared(a[2][1:])
                    inner = path + (name + "." if name and "[" not in a[2] else name + "[0]." if name else "")
                    if union and not live and any(alive) and not whole:
                        out.append(self.empty(lead))
                        continue
                    if name and not live and (w := at.get(Field(self.name, path + name))):
                        n = self.fresh(w[0], taken)
                        taken.add(n)
                        out.append(self.quiet(lead) + f"char {n}[{w[1]:#x}];")
                        continue
                    body2, _ = go(a[1], inner, a[0].startswith("union"))
                    tail = a[2] if not name else re.sub(rf"\b{name}\b", new(name, path + name), a[2])
                    here = at.get(Field(self.name, path + name)) if name else None
                    decl = a[0] + body2 + tail
                    if not name and a[0].startswith("union") and (x := self.only(body2)):
                        decl = x
                    out.append(lead + decl + self.offset(end, here, live))
                    continue
                if union and not live and any(alive) and not whole:
                    out.append(self.empty(lead))
                    continue
                parts, bits = split(decl), ":" in COMMENT.sub("", decl) and "?" not in decl
                for i, part in enumerate(parts):
                    name = declared(part)
                    p = COMMENT.sub("", part)
                    if not name or i == 0 and bits and len(re.findall(r"[A-Za-z_]\w*", p.split(":")[0])) < 2:
                        continue
                    here = here or at.get(Field(self.name, path + name))
                    if name in used:
                        continue
                    if union and i and not whole and not bits:
                        parts[i] = ""
                    elif bits:
                        parts[i] = re.sub(rf"\b{name}\b\s*(?=:)", "", part)
                    else:
                        parts[i] = re.sub(rf"\b{name}\b", new(name, path + name), part)
                out.append((lead if live else self.quiet(lead)) + ",".join(filter(None, parts)) + self.offset(end, here, live))
            return "".join(out), any_used

        body, _ = go(self.body, "", self.head.startswith("union"))
        size = at.get(Field(self.name, ""))
        tail = SIZE.sub(lambda m: f"{m[1]}{size[1]:#x}{m[3]}", self.tail) if size else self.tail
        return self.before + self.head + body + tail

    @staticmethod
    def only(body: str) -> str | None:
        """The one member of a union without a name, which then can stand by itself."""
        ms = [m for m in members(body) if m[1]]
        if len(ms) != 1 or ":" in COMMENT.sub("", ms[0][1]) and not aggregate(ms[0][1]) or not aggregate(ms[0][1]) and len(split(ms[0][1])) > 1:
            return None
        return ms[0][1].replace("\n    ", "\n")

    @staticmethod
    def fresh(offset: int, taken: set[str]) -> str:
        """unkXX, or unkXXb and so on where a union has several members at one offset."""
        return next(n for x in ["", *"bcdefghijklmnopqrstuvwxyz"] if (n := f"unk{offset:02x}{'_' if x else ''}{x}") not in taken)

    def start(self, decl: str, path: str, at: dict[Field, tuple[int, int]]) -> int | None:
        first = []
        self.walk(decl + ";", path, lambda n, p, b: first.append((p, b)))
        if not first or first[0][1]:
            return None
        w = at.get(Field(self.name, first[0][0]))
        return w[0] if w else None

    def run(self, ms: list, alive: list[bool], i: int, path: str, at: dict[Field, tuple[int, int]]) -> tuple[int, int, int] | None:
        """Members from i on that nothing uses: (the last one, their offset, their size), where they are worth one array."""
        j = i
        while j < len(ms) and not alive[j] and (not ms[j][1] or self.start(ms[j][1], path, at) is not None):
            j += 1
        first = self.start(ms[i][1], path, at) if ms[i][1] else None
        real = [m[1] for m in ms[i:j] if m[1]]
        if first is None or len(real) < 2 and not aggregate(real[0]):
            return None
        if j < len(ms):
            after = self.start(ms[j][1], path, at) if ms[j][1] else None
        else:
            whole = at.get(Field(self.name, path.rstrip(".")))
            after = whole[0] + whole[1] if whole else None
        while j > i and not ms[j - 1][1]:
            j -= 1
        return (j - 1, first, after - first) if after else None

    @staticmethod
    def quiet(lead: str) -> str:
        """The blanks before a member without the comment, which spoke of what the member was in GX."""
        return re.sub(r"[ \t]*/\*.*?\*/[ \t]*\n?", lambda m: "\n" if not m.start() and m[0][-1] == "\n" else "", lead, flags=re.S)

    @staticmethod
    def empty(lead: str) -> str:
        return ""

    @staticmethod
    def offset(end: str, here: tuple[int, int] | None, live: bool) -> str:
        if not live:
            return ";"
        if here:
            return OFFSET.sub(lambda m: f"{m[1]}{here[0]:#04x}", end, count=1)
        return end


def used_members(texts: list[str]) -> set[str]:
    out = set()
    for t in texts:
        t = COMMENT.sub(" ", t)
        out |= set(re.findall(r"(?:\.|->)\s*([A-Za-z_]\w*)", t))
        out |= {m for a in re.findall(r"\boffsetof\s*\(\s*\w+\s*,\s*([\w.]+)", t) for m in a.split(".")}
    return out


def used_by_struct(headers: dict[str, list], texts: list[str], defines: Callable, idents: Callable[[str], set[str]]) -> dict[tuple[str, int], set[str]]:
    """For each piece of a header the member names that the C files which reach that piece use."""
    where = collections.defaultdict(list)
    for h, cs in headers.items():
        for i, c in enumerate(cs):
            for n in defines(c):
                where[n].append((h, i))
    ids = {(h, i): [n for n in idents(c.text) if n in where] for h, cs in headers.items() for i, c in enumerate(cs)}
    code = {(h, i): used_members([c.text]) for h, cs in headers.items() for i, c in enumerate(cs) if c.kind in ("pre", "function")}
    out = collections.defaultdict(set)
    for t in texts:
        todo = [n for n in idents(t) if n in where]
        names, pieces = set(todo), set()
        while todo:
            for q in where[todo.pop()]:
                if q not in pieces:
                    pieces.add(q)
                    new = [n for n in ids[q] if n not in names]
                    names.update(new)
                    todo += new
        members = used_members([t]).union(*(code[q] for q in pieces if q in code))
        for q in pieces:
            out[q] |= members
    return out


def needed(headers: dict[str, list], texts: list[str], defines: Callable, idents: Callable[[str], set[str]]) -> dict[str, set[int]]:
    """For each header the pieces that some C text needs, directly or through other pieces."""
    where = collections.defaultdict(list)
    for h, cs in headers.items():
        for i, c in enumerate(cs):
            for n in defines(c):
                where[n].append((h, i))
    todo = list({x for t in texts for x in idents(t)})
    seen, keep = set(todo), {h: set() for h in headers}
    while todo:
        for h, i in where.get(todo.pop(), ()):
            if i not in keep[h]:
                keep[h].add(i)
                new = idents(headers[h][i].text) - seen
                seen |= new
                todo += new
    return keep


INCLUDE = re.compile(r'\s*#\s*include\s+(["<])([^">]+)[">]')
FORWARD = re.compile(r"(?:\s|/\*.*?\*/)*(?:typedef\s+)?(?:struct|union)\s+\w+(?:\s+\w+)?\s*;", re.S)
GUARD = re.compile(r"\s*#\s*define\s+\w+_H_?\s*$")


def is_declaration(c) -> bool:
    """`extern` data or a prototype, and neither a type nor a definition."""
    return c.kind == "decl" and "=" not in c.code and not re.match(r"\s*(typedef\b|(struct|union|enum)\b[^()]*\{|(struct|union)\s+\w+\s*;)", c.code)


class Arrange:
    """Headers and C files as one whole: every name declared once, and each file includes what it uses."""

    def __init__(self, headers: dict[str, str], files: dict[str, str], chunks: Callable, defines: Callable, roots: list[str]):
        self.chunks, self.defines, self.roots = chunks, defines, roots
        self.h = {p: chunks(t) for p, t in headers.items()}
        self.c = {p: chunks(t) for p, t in files.items()}
        self.closure()
        declared_in = {h: {n for c in cs for n in defines(c)} for h, cs in self.h.items()}
        self.saw, self.first = {}, {}  # what each file could see at the start: headers, and names
        for p, cs in [*self.h.items(), *self.c.items()]:
            reach = set().union(*(self.reach[q] for c in cs if (m := INCLUDE.match(c.text)) and (q := self.find(p, m[2]))), set())
            self.saw[p] = reach
            self.first[p] = set().union(*(declared_in[q] for q in reach), declared_in.get(p, ()))

    @staticmethod
    def ids(t: str) -> set[str]:
        return set(re.findall(r"[A-Za-z_]\w*", re.sub(r'"(?:\\.|[^"\\\n])*"|/\*.*?\*/|//[^\n]*', " ", t, flags=re.S)))

    def find(self, at: str, name: str) -> str | None:
        here = at.rsplit("/", 1)[0]
        for r in [here, *self.roots]:
            parts = []
            for x in f"{r}/{name}".split("/"):
                if x == "..":
                    parts.pop()
                elif x != ".":
                    parts.append(x)
            if (q := "/".join(parts)) in self.h:
                return q
        return None

    def line(self, header: str) -> str:
        for r in self.roots:
            if header.startswith(r + "/"):
                n = header[len(r) + 1:]
                return f'#include "{n}"\n' if r == "include" else f"#include <{n}>\n"
        return f'#include "{header.rsplit("/", 1)[1]}"\n'

    def one_place(self) -> None:
        """Of several headers that declare a function or an object one keeps the declaration."""
        where = collections.defaultdict(list)
        for h, cs in self.h.items():
            for i, c in enumerate(cs):
                if is_declaration(c):
                    for n in self.defines(c):
                        where[n].append((h, i))
        gone = collections.defaultdict(set)
        for places in where.values():
            if len(places) > 1:
                def rank(p):
                    return (p[0].endswith("game/prototypes.h"), not p[0].startswith("libs/"), "ov0" in p[0], -len(self.h[p[0]][p[1]].text), p[0], p[1])
                for h, i in sorted(places, key=rank)[1:]:
                    gone[h].add(i)
        for h, i in ((h, i) for h, s in gone.items() for i in s):
            if not self.defines(self.h[h][i]) <= {n for n, p in where.items() if len(p) > 1}:
                gone[h] = gone[h] - {i}
        self.h = {h: [c for i, c in enumerate(cs) if i not in gone[h]] for h, cs in self.h.items()}

    def local_externs(self) -> None:
        """A C file does not declare again what one of its headers declares."""
        gives = self.closure()
        for p, cs in self.c.items():
            known = set().union(*(gives[q] for c in cs if (m := INCLUDE.match(c.text)) and (q := self.find(p, m[2]))), set())
            self.c[p] = [c for c in cs if not (is_declaration(c) and (d := self.defines(c)) and d <= known)]

    def prune(self) -> None:
        texts = ["".join(c.text for c in cs if not INCLUDE.match(c.text)) for cs in self.c.values()]
        keep = needed(self.h, texts, self.defines, self.ids)
        for h, cs in self.h.items():
            out = []
            for i, c in enumerate(cs):
                if c.kind == "comment":
                    j = i
                    while j < len(cs) and cs[j].kind == "comment":
                        j += 1
                    if j < len(cs) and cs[j].kind == "blank" and i == 0 or j < len(cs) and j in keep[h] or i == 0 and cs[j].kind == "pre":
                        out.append(c)
                elif c.kind == "blank" or c.kind == "pre" and (GUARD.match(c.text) or not re.match(r"\s*#\s*define", c.text)) or i in keep[h]:
                    out.append(c)
            self.h[h] = out

    def hollow(self) -> None:
        """Drop `#if` blocks with nothing left between their lines."""
        for h, cs in self.h.items():
            again = True
            while again:
                again = False
                solid = [i for i, c in enumerate(cs) if c.kind != "blank"]
                for a, b in zip(solid, solid[1:], strict=False):
                    x, y = cs[a].text, cs[b].text
                    if re.match(r"\s*#\s*if", x) and re.match(r"\s*#\s*endif", y) or re.match(r'extern "C"', x) and re.match(r"\}", y):
                        cs = [c for i, c in enumerate(cs) if i not in (a, b)]
                        again = True
                        break
            self.h[h] = cs

    def empties(self) -> list[str]:
        """Headers that declare nothing go; who included one gets what it included."""
        none = {h for h, cs in self.h.items() if not any(c.kind in ("decl", "function") or c.kind == "pre" and re.match(r"\s*#\s*define", c.text)
                                                       and not GUARD.match(c.text) for c in cs)}

        def through(h: str, seen: set[str]) -> list[str]:
            out = []
            for c in self.h[h]:
                if (m := INCLUDE.match(c.text)) and (q := self.find(h, m[2])) and q not in seen:
                    seen.add(q)
                    out += through(q, seen) if q in none else [q]
            return out

        for group in (self.c, self.h):
            for p, cs in group.items():
                if p in none:
                    continue
                out, have = [], {q for c in cs if (m := INCLUDE.match(c.text)) and (q := self.find(p, m[2]))}
                for c in cs:
                    m = INCLUDE.match(c.text) if c.kind == "pre" else None
                    q = self.find(p, m[2]) if m else None
                    if q in none:
                        for x in through(q, {q}):
                            if x not in have and x != p:
                                have.add(x)
                                out.append(type(c)("pre", self.line(x)))
                    else:
                        out.append(c)
                group[p] = out
        for h in none:
            del self.h[h]
        return sorted(none)

    def closure(self) -> dict[str, set[str]]:
        """Header -> all names that including it makes known."""
        direct = {h: {q for c in cs if (m := INCLUDE.match(c.text)) and (q := self.find(h, m[2]))} for h, cs in self.h.items()}
        own = {h: {n for c in cs for n in self.defines(c)} for h, cs in self.h.items()}
        out = {}
        self.reach = {}
        for h in self.h:
            seen, todo = {h}, [h]
            while todo:
                for q in direct[todo.pop()]:
                    if q not in seen:
                        seen.add(q)
                        todo.append(q)
            self.reach[h] = seen
            out[h] = set().union(*(own[q] for q in seen))
        self.own = own
        return out

    def provider(self, p: str, name: str) -> str | None:
        """The header that p takes a name from: one that p has always seen if possible."""
        have = [h for h in self.where.get(name, ()) if h != p]
        old = [h for h in have if h in self.saw[p]]
        if not old and name not in self.first[p]:
            return None  # a word that only looks like the name of something
        new = [h for h in have if p not in self.saw[h]]
        return next(iter(sorted(old or new, key=lambda h: (h not in self.whole[name], h.endswith("prototypes.h"), len(self.saw[h]), h))), None)

    def includes(self) -> None:
        """Each header includes the headers of the names it uses; a C file may also get a name through one of them."""
        self.full = {}
        self.where, self.whole = collections.defaultdict(list), collections.defaultdict(set)
        for h, cs in self.h.items():
            for c in cs:
                for n in self.defines(c):
                    self.where[n].append(h)
                    if not FORWARD.match(c.text):
                        self.whole[n].add(h)
        for group in (self.h, self.c):
            strict = group is self.h
            gives = {} if strict else self.closure()
            for p, cs in group.items():
                saw = self.saw[p]

                def covers(q: str, saw: set[str] = saw, gives: dict = gives) -> set[str]:  # a tag alone does not do for a whole structure
                    return {n for n in gives[q] if not self.whole[n] & saw or self.whole[n] & self.reach[q]}
                made = {n for c in cs for n in self.defines(c)
                        if (strict or c.kind != "function") and not (FORWARD.match(c.text) and self.whole[n] & self.saw[p])}
                uses = self.ids("".join(c.text for c in cs if not INCLUDE.match(c.text))) - made
                want = {n: q for n in sorted(uses) if (q := self.provider(p, n))}
                need = set(want.values())
                out, full, done, got = [], [], set(), set()  # full: with every include that the file had
                for c in cs:
                    m = INCLUDE.match(c.text) if c.kind == "pre" else None
                    q = self.find(p, m[2]) if m else None
                    if q:
                        full.append(c)
                        if q in done or (q not in need if strict else not covers(q) & want.keys() - got):
                            continue
                        done.add(q)
                        got |= set() if strict else covers(q)
                    else:
                        full.append(c)
                    out.append(c)
                more = []
                for n, q in want.items():
                    if q not in done and n not in got:
                        done.add(q)
                        got |= set() if strict else covers(q)
                        more.append(self.line(q))
                if more:
                    at = next((i for i, c in enumerate(out) if INCLUDE.match(c.text)), None)
                    if at is None:
                        at = next((i + 1 for i, c in enumerate(out) if GUARD.match(c.text)), 0) if strict else 0
                        while not strict and at + 1 < len(out) and out[at].kind == "comment" and out[at + 1].kind == "blank":
                            at += 1
                        more.append("\n")
                        if strict:
                            more.insert(0, "\n")
                    kind = type(cs[0])
                    out[at:at] = [kind("blank" if x == "\n" else "pre", x) for x in more]
                    full[:0] = [kind("blank" if x == "\n" else "pre", x) for x in more]
                group[p] = out
                if not strict:
                    self.full[p] = full

    def texts(self) -> tuple[dict[str, str], dict[str, str], dict[str, str]]:
        """The headers, the C files, and the C files with all their includes, for one that needs a type it does not name."""
        def join(cs: list) -> str:
            t = re.sub(r"\n{3,}", "\n\n", "".join(c.text for c in cs)).strip("\n") + "\n"
            return re.sub(r"\n\n(#endif)", r"\n\n\1", t)
        return {p: join(cs) for p, cs in self.h.items()}, {p: join(cs) for p, cs in self.c.items()}, {p: join(cs) for p, cs in self.full.items()}
