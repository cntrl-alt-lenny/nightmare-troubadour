#!/usr/bin/env python3
"""check_signatures.py: do our C definitions and declarations agree with the original machine code?

A wrapper `void f(void) { g(); }` compiles to the same bytes as one that takes three arguments and
returns what g returns, so no comparison of bytes finds the loss. config/<region>/signatures.tsv
holds what the original code itself says about every function (see tools/signatures.py); this tool
compares with it every definition and every declaration of a function in the sources and headers:

  * arguments:  it takes fewer words of arguments than the original function needs;
  * result:     it is `void`, but in the original somebody uses the result;
  * half:       it returns 32 bits, but in the original somebody uses all 64;
  * number:     an argument or result that is used as an address is declared as a number;
  * too many:   it takes more than some caller supplies: that caller leaves the register undefined;
  * open list:  empty brackets for a function that takes something.

Only strong facts count, or with --likely the others too; signatures.py says what "strong" rests on and
what can fool it, so a finding is a reason to look, not a verdict. Honest and therefore not reported: a call
that ignores a result, a parameter that the function gets and never uses, an argument that is
an address for one caller and a number for another.

    python tools/check_signatures.py [--version eur] [--list] [--likely] [FILE ...]
    python tools/check_signatures.py --table    # is signatures.tsv up to date? Needs the unpacked game

A structure of up to four bytes comes back in r0, a larger one through an address that is a hidden
first argument. Not seen: static functions, functions with a structure or an unknown type among the
arguments or as the result where its size is not known, and what a pointer points to.
Exit codes: 0 clean, 1 something does not fit, 2 input error. Python alone: no game, no build.
"""
from __future__ import annotations

import argparse
import collections
import re
import sys
from collections.abc import Iterator
from pathlib import Path
from typing import NamedTuple

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_call_mismatches as calls  # noqa: E402
import signatures  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
KINDS = ("arguments", "result", "half", "number", "too many", "open list")
WORDS = {"number": 1, "pointer": 1, "float": 1, "double": 2, "64 bits": 2}


class Shape(NamedTuple):
    """How one definition or declaration passes its values."""
    result: str | None  # a class of check_call_mismatches.type_class, or "void"
    parameters: tuple[str | None, ...]
    open: bool = False  # (): nothing is said
    dots: bool = False
    size: int | None = None  # of a structure that it returns, in bytes; None: not known

    def words(self) -> int | None:
        """How many words of arguments; None if one of them has an unknown size."""
        sizes = [WORDS.get(p or "") for p in self.parameters]
        return None if None in sizes or self.result is None or self.hidden() is None else sum(sizes) + self.hidden()

    def hidden(self) -> int | None:
        """A structure of more than a word is returned through an address that comes before the arguments."""
        return 0 if self.result != "structure" else None if self.size is None else int(self.size > 4)

    def position(self, word: int) -> int | None:
        """The parameter that begins at this word (1, 2, ..)."""
        if self.hidden() is None:
            return None
        at = 1 + self.hidden()
        for i, p in enumerate(self.parameters):
            if at == word:
                return i
            size = WORDS.get(p or "")
            if size is None:
                return None
            at += size
        return None


class Finding(NamedTuple):
    file: str
    line: int
    function: str
    kind: str
    role: str  # definition or declaration
    text: str
    sure: bool


def shape(result: str, parameters: list[str], names: dict[str, str], is_open: bool = False, sizes: dict[str, int | None] | None = None) -> Shape:
    words = [w for w in result.split() if w not in ("const", "volatile", "extern", "static")]
    kind = "void" if words == ["void"] else calls.type_class(result, names)
    dots = any("..." in p for p in parameters)
    return Shape(kind, tuple(_parameter(p, names) for p in parameters if "..." not in p), is_open, dots, size_of(result, names, sizes or {}) if kind == "structure" else None)


def _parameter(text: str, names: dict[str, str]) -> str | None:
    got = calls.type_class(text, names)
    if got is None:  # `Type name` where Type is a typedef of a structure without a body here
        return None
    return got


def size_of(text: str, names: dict[str, str], sizes: dict[str, int | None]) -> int | None:
    """The bytes of a type, as far as they matter: exact up to a word."""
    kind = calls.type_class(text, names)
    if kind == "pointer":
        return 4
    if kind != "structure" and kind is not None:
        words = text.split()
        while words and words[-1] in names and "*" not in text:
            words = names[words[-1]].split()
        return 1 if "char" in words else 2 if "short" in words else 4 * WORDS[kind]
    seen = set()
    while True:
        word = next((w for w in reversed(text.split()) if w in sizes or w in names), None)
        if word is None or word in seen:
            return None
        if word in sizes:
            return sizes[word]
        seen.add(word)
        text = names[word]


def members(body: str) -> Iterator[str]:
    """The members of a structure's body one by one: `int x, *y` gives `int x` and `int *y`."""
    for line in body.split(";"):
        first, *more = line.split(",") if "(" not in line else [line]
        yield first
        base = re.match(r"\s*(.*?)[\s*]*\w+\s*(?:\[[^]]*\]\s*)*(?::\s*\d+\s*)?$", first, re.DOTALL)
        yield from (f"{base[1]} {x.strip()}" if base else "?" for x in more)


def structure_sizes(text: str, names: dict[str, str], known: dict[str, int | None]) -> dict[str, int | None]:
    """The size of each structure that a blanked text spells out; None if a member's type is not known."""
    found: dict[str, int | None] = {}
    for m in re.finditer(r"\b(struct|union)\s*(\w*)\s*\{", text):
        end = calls.closing(text, m.end() - 1)
        if end < 0:
            continue
        at, widest, bits, total = 0, 1, 0, 0
        body = text[m.end():end]
        for member in members(body) if "{" not in body else ["?"]:
            if not member.strip():
                continue
            field = re.fullmatch(r"\s*(.*?[\s*])(\w*)\s*((?:\[\s*(?:0x)?[\da-fA-F]+\s*\]\s*)*)(?::\s*(\d+)\s*)?", member, re.DOTALL)
            size = size_of(field[1], names, {**known, **found}) if field else None
            if size is None:
                total = None
                break
            align = min(size, 4)
            if field[4]:
                bits = bits + int(field[4]) if bits else int(field[4])
                count = 0
            else:
                at, bits, count = at + (bits + 7) // 8, 0, 1
                for n in re.findall(r"\[\s*(\w+)\s*\]", field[3]):
                    count *= int(n, 0)
            widest = max(widest, align)
            if m[1] == "union":
                total = max(total, size * count, (int(field[4] or 0) + 7) // 8)
                continue
            if count:
                at = -(-at // align) * align + size * count
            total = at + (bits + 7) // 8
        size = None if total is None else -(-total // widest) * widest
        for name in (m[2], (re.match(r"\s*(\w+)", text[end + 1:]) or [None, ""])[1]):
            if name:
                found[name] = size
    return found


def compare(s: Shape, f: signatures.Fact) -> Iterator[tuple[str, str, bool]]:
    """(kind, what is wrong, does it rest on a strong fact)"""
    args_sure, result_sure = f.sure_args == "strong", f.sure_returns == "strong"
    words = s.words()
    if s.open:
        if f.args or f.likely_args:
            yield "open list", f"empty brackets, but it takes {max(f.args, f.likely_args)} argument(s)", args_sure and f.args > 0
    elif words is not None:
        if s.dots and not f.dots:
            pass  # the missing ones may be in the variable list
        elif words < f.args:
            yield "arguments", f"takes {words} word(s) of arguments, the original needs {f.args}", args_sure
        elif words < f.likely_args and not s.dots:
            yield "arguments", f"takes {words} word(s) of arguments, the original probably {f.likely_args}", False
        if f.most is not None and words > f.most and not s.dots and f.args <= f.most:
            yield "too many", f"takes {words} words of arguments, but a caller supplies only {f.most}", False
    if s.result == "void":
        if f.returns in ("value", "value64"):
            yield "result", "is void, but callers use its result" if f.sure_returns != "unknown" else "is void, but perhaps its result is used", result_sure
    elif f.returns == "value64" and (
        WORDS.get(s.result or "") == 1 or (s.result == "structure" and s.hidden() == 0)
    ):
        yield "half", "returns 32 bits, but callers use 64", result_sure
    if f.pointer_result and s.result == "number":
        yield "number", "returns an address, declared as a number", result_sure
    if not s.open:
        for word in sorted(f.pointers):
            i = s.position(word)
            if i is not None and s.parameters[i] == "number":
                yield "number", f"argument {i + 1} is an address, declared as a number", args_sure and word <= f.args


def type_names(sources: dict[str, str]) -> dict[str, dict[str, str]]:
    """For each file the names of types it can know: its own, then those of all headers."""
    own = {file: calls.typedefs(text) for file, text in sources.items()}
    shared: dict[str, str] = {}
    for file, found in own.items():
        if file.endswith(".h"):
            for name, base in found.items():
                shared[name] = base if calls.type_class(shared.get(name, base), {}) == calls.type_class(base, {}) else ""
    return {file: {**shared, **found} for file, found in own.items()}


def shapes(sources: dict[str, str], wanted: set[str] | None = None) -> Iterator[tuple[str, int, str, str, Shape]]:
    """(file, line, function, role, shape) of everything the blanked sources define or declare."""
    names = type_names(sources)
    shared: dict[str, int | None] = {}
    for _ in range(2):  # a header may use the structures of another
        for file, text in sources.items():
            if file.endswith(".h"):
                shared.update(structure_sizes(text, names[file], shared))
    sizes: dict[str, dict[str, int | None]] = {}

    def of_file(file: str) -> dict[str, int | None]:
        if file not in sizes:
            sizes[file] = {**shared, **structure_sizes(sources[file], names[file], shared)}
        return sizes[file]

    found, local = calls.definitions(sources)
    for name, d in found.items():
        if wanted is None or d.file in wanted:
            at = next((m.start(2) for m in calls._DEFINITION_RE.finditer(sources[d.file]) if m[2] == name
                       and sources[d.file][calls.closing(sources[d.file], m.end() - 1) + 1:].lstrip().startswith("{")), 0)
            yield d.file, sources[d.file].count("\n", 0, at) + 1, name, "definition", shape(d.result, d.parameters, names[d.file], sizes=of_file(d.file))
    for file, text in sources.items():
        if wanted is not None and file not in wanted:
            continue
        for item in calls.declarations(text):
            if item.function not in local[file]:
                line = text.count("\n", 0, item.start) + 1
                yield file, line, item.function, "declaration", shape(item.result, calls.split_list(item.parameters), names[file], not item.parameters.strip(), of_file(file))


def findings(sources: dict[str, str], facts: dict[str, signatures.Fact], wanted: set[str] | None = None) -> Iterator[Finding]:
    for file, line, name, role, s in shapes(sources, wanted):
        if name in facts:
            for kind, text, sure in compare(s, facts[name]):
                yield Finding(file, line, name, kind, role, text, sure)


def region_table(path: Path) -> dict[str, signatures.Fact]:
    """Check coverage against every module, including the overlays, without the game."""
    facts = signatures.read_table(path)
    expected = set()
    for symbols in (path.parent / "arm9").rglob("symbols.txt"):
        for line in symbols.read_text(encoding="utf-8").splitlines():
            if m := re.match(r"\s*(\S+)\s+kind:function\b", line):
                expected.add(m[1])
    if not expected:
        raise ValueError(f"{path.parent.name}: no functions in symbols.txt")
    for problem, names in (("missing", expected - facts.keys()), ("unexpected", facts.keys() - expected)):
        if names:
            raise ValueError(f"{path.name}: {len(names)} {problem} functions, including {min(names)}")
    return facts


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", help="only what these files say")
    ap.add_argument("--version", choices=calls.REGIONS, default="eur")
    ap.add_argument("--list", action="store_true", help="print every finding, not the first 40")
    ap.add_argument("--likely", action="store_true", help="also what is only likely")
    ap.add_argument("--table", action="store_true", help="only: does signatures.tsv still say what the game says?")
    a = ap.parse_args()
    path = ROOT / "config" / a.version / "signatures.tsv"
    if a.table:
        if not (ROOT / "extract" / a.version).exists():
            print(f"--table needs the unpacked game, extract/{a.version}")
            return 2
        facts, _ = signatures.of(a.version)
        if not path.exists() or path.read_text(encoding="utf-8") != signatures.table(facts):
            print(f"config/{a.version}/signatures.tsv is out of date: python tools/signatures.py {a.version} --write")
            return 1
        print(f"config/{a.version}/signatures.tsv is up to date")
        return 0
    try:
        facts = region_table(path)
        sources = calls.read_sources(ROOT, a.version)
    except (OSError, ValueError) as e:
        print(e)
        return 2
    wanted = {Path(f).resolve().relative_to(ROOT).as_posix() for f in a.files} if a.files else None
    got = [f for f in findings(sources, facts, wanted) if a.likely or f.sure]
    for f in got if a.list or a.files else got[:40]:
        print(f"{f.file}:{f.line}: {f.function}: {f.kind}: {f.role} {f.text}" + ("" if f.sure else " (likely)"))
    if len(got) > 40 and not (a.list or a.files):
        print(f"... {len(got) - 40} more, --list shows them")
    count = collections.Counter(f.kind for f in got)
    print(f"check_signatures {a.version}: {len(got)} do not fit" + (": " + ", ".join(f"{k} {count[k]}" for k in KINDS if count[k]) if got else ""))
    return 1 if got else 0


if __name__ == "__main__":
    sys.exit(main())
