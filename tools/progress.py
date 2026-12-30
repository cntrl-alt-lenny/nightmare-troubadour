#!/usr/bin/env python3

"""
Reports decomp progress for Yu-Gi-Oh! Nightmare Troubadour.

Three sources, in order of preference (descending fidelity):

  1. build/<version>/report.json produced by `ninja report`
     (i.e. `objdiff-cli report generate`). Post-decomp + post-build, this
     is the source of truth — reports matched code %, matched data %,
     complete-unit counts, etc. Requires the full toolchain to generate.

  2. config/<version>/**/delinks.txt produced by `dsd init` + hand-carved
     TU headers. Sums the byte ranges of TUs marked `complete` as matched
     code/data, against the module section maps as totals. No build
     required — works in CI where the baserom and toolchain aren't
     available. A "complete" TU in delinks is a strong signal that
     objdiff agrees the bytes match (that's what the decomper types in
     once they verify 100% match).

  3. config/<version>/**/symbols.txt — the list of every known symbol.
     Pre-carve fallback: just counts function entries so the denominator
     is non-zero. Matched is always 0 here. Used only when neither
     report.json nor any TU-carved delinks.txt exists.

All three produce the same top-level shape when `--json` is passed so
downstream tools (update_progress_badge.py, generate_heatmap.py) don't
need to know which source was used.
"""

import argparse
import json
import re
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent

# Section classifications for the delinks.txt tier. Matches objdiff's
# own categorisation (.text + .init count as code; everything else that
# carries actual bytes counts as data).
CODE_SECTIONS = {".text", ".init"}
DATA_SECTIONS = {".data", ".rodata", ".ctor", ".dtor", ".bss"}

# A data TU is considered typed-array readable only when its source contains
# a file-scope array declaration. This deliberately does not infer types from
# comments or from a `data_*` filename alone.
_DATA_ARRAY_DECL_RE = re.compile(
    r"(?m)^\s*(?:(?:static|const|volatile|unsigned|signed|long|short|"
    r"struct|union|enum|u?int\d*|[A-Za-z_]\w*)\s+)+"
    r"[A-Za-z_]\w*\s*\[[^\]]*\]\s*(?:=|;)")


def _has_file_scope_array_decl(source_text: str) -> bool:
    """Return whether *source_text* declares an array at brace depth zero.

    The declaration regex is intentionally line-based, but a line match is
    only an owning data declaration when it is outside a struct/union/enum or
    function body.  Track braces while ignoring comments and literals so
    nested fields and locals cannot inflate the file-scope Typed-array tier.
    """
    brace_depth = 0
    in_block_comment = False
    quote = None

    for line in source_text.splitlines(keepends=True):
        if brace_depth == 0 and _DATA_ARRAY_DECL_RE.match(line):
            return True

        i = 0
        while i < len(line):
            char = line[i]
            next_char = line[i + 1] if i + 1 < len(line) else ""

            if in_block_comment:
                if char == "*" and next_char == "/":
                    in_block_comment = False
                    i += 2
                else:
                    i += 1
                continue

            if quote is not None:
                if char == "\\":
                    i += 2
                elif char == quote:
                    quote = None
                    i += 1
                else:
                    i += 1
                continue

            if char == "/" and next_char == "/":
                break
            if char == "/" and next_char == "*":
                in_block_comment = True
                i += 2
                continue
            if char in ("'", '"'):
                quote = char
            elif char == "{":
                brace_depth += 1
            elif char == "}":
                brace_depth = max(0, brace_depth - 1)
            i += 1

    return False

# Same shape as _DATA_ARRAY_DECL_RE but captures the type-clause (every
# qualifier/type token before the array name) so it can be checked for
# "is every token a primitive/qualifier keyword" — see
# _is_primitive_type_clause below.
_DATA_ARRAY_DECL_TYPE_CAPTURE_RE = re.compile(
    r"(?m)^\s*((?:(?:static|const|volatile|unsigned|signed|long|short|"
    r"struct|union|enum|u?int\d*|[A-Za-z_]\w*)\s+)+)"
    r"[A-Za-z_]\w*\s*\[[^\]]*\]\s*(?:=|;)")

# Same idea as _DATA_ARRAY_DECL_TYPE_CAPTURE_RE, but for a scalar/struct
# INSTANCE declaration with no array bracket at all (`Type name = {...};`
# / `Type name;`). A single struct instance never has `[N]` on its own
# symbol, so it's invisible to the array-only regex above even when its
# type is a genuine named struct -- see q-metric-singleton-struct-gap.
_DATA_SCALAR_DECL_TYPE_CAPTURE_RE = re.compile(
    r"(?m)^\s*((?:(?:static|const|volatile|unsigned|signed|long|short|"
    r"struct|union|enum|u?int\d*|[A-Za-z_]\w*)\s+)+)"
    r"[A-Za-z_]\w*\s*(?:=|;)")

# Narrow sub-tier for actual data of a named (non-primitive) type --
# either an array-of-struct or a single struct/typedef'd INSTANCE (no
# array bracket at all). The broad metric above intentionally retains
# historical coverage, including opaque ``unsigned char data_*[N]`` carve
# placeholders. This is the actionable typed-data tier: primitive-element
# declarations cannot count here. Classified by EXCLUSION rather than
# requiring the literal `struct` keyword, since this repo declares struct
# types by bare typedef name (`const CharParam gDuelistParams[96]` has no
# `struct` token at the
# declaration site) — a keyword requirement misses every such array.
_PRIMITIVE_TYPE_TOKENS = {
    "static", "const", "volatile",
    "void", "char", "short", "int", "long", "float", "double",
    "signed", "unsigned", "bool", "_Bool",
    "u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64",
    "vu8", "vu16", "vu32", "fx16", "fx32", "BOOL",
}
# `\d*` (zero-or-more) covers bare `int`/`uint` plus `int8`/`uint32`/etc; the
# second alternative separately covers the stdint.h `_t`-suffixed spellings
# (`uint32_t`), which require at least one digit before `_t`.
_PRIMITIVE_WIDTH_RE = re.compile(r"^u?int\d*$|^u?int\d+_t$")


def _is_primitive_type_clause(type_clause: str) -> bool:
    """True if every token in a declaration's type clause is a qualifier
    or a built-in/fixed-width primitive keyword — i.e. no struct/union/enum
    tag or typedef'd name appears. `struct Foo`/`union Foo` are never
    primitive: `struct`/`union` aren't in the primitive set, so their mere
    presence already fails the check regardless of the tag that follows.
    """
    return all(
        tok in _PRIMITIVE_TYPE_TOKENS or _PRIMITIVE_WIDTH_RE.match(tok)
        for tok in type_clause.split()
    )


def _tu_has_named_struct_decl(source_text: str) -> bool:
    """True if `source_text` contains at least one non-extern, file-scope
    declaration (array-bracketed OR a bracket-less scalar/struct instance)
    whose type clause is not primitive. Checks every match from both
    regexes rather than stopping at the first, since a TU can mix a
    primitive declaration with a later named-struct one in either order.
    """
    for pattern in (_DATA_ARRAY_DECL_TYPE_CAPTURE_RE, _DATA_SCALAR_DECL_TYPE_CAPTURE_RE):
        for type_match in pattern.finditer(source_text):
            if "extern" in type_match.group(1).split():
                continue
            if not _is_primitive_type_clause(type_match.group(1)):
                return True
    return False


def count_functions_in_symbols(symbols_file: Path) -> int:
    """Count how many symbols in a dsd symbols.txt file are functions.

    ds-decomp's symbols.txt uses a 'kind:function' field per line; if the
    schema changes this heuristic will under/over-count, which is fine for
    a 0% stub — replace with the real parser when it matters.
    """
    count = 0
    try:
        with symbols_file.open() as f:
            for line in f:
                line = line.strip()
                if not line or line.startswith("#"):
                    continue
                # Match both "kind:function" and "function" as token.
                if "kind:function" in line or " function " in f" {line} ":
                    count += 1
    except OSError:
        pass
    return count


def count_total_functions(config_dir: Path) -> int:
    total = 0
    for symbols in config_dir.rglob("symbols.txt"):
        total += count_functions_in_symbols(symbols)
    return total


# --------------------------------------------------------------------------- #
# delinks.txt tier
# --------------------------------------------------------------------------- #

def parse_delinks_file(delinks_file: Path) -> tuple[list[tuple[str, int, int]], list[dict]]:
    """Parse a dsd-produced delinks.txt.

    Returns a tuple `(module_sections, tus)`:

      module_sections: list of (section_name, start, end) tuples for the
        module-wide section map at the top of the file — the
        authoritative byte-range totals for this module.

      tus: list of TU dicts, each
          {"source": "src/...c" or "_dsd_gap@...",
           "status": "complete" | None,
           "sections": [(name, start, end), ...]}

    File layout:

        .text       start:0x... end:0x... kind:code align:32   <-- module map
        .rodata     start:...                                  <-- module map
        ...                                                    <-- blank line
        src/path/foo.c:                                        <-- TU header
            complete                                           <-- optional
            .text start:0x... end:0x...                        <-- section
        _dsd_gap@mod_N:                                        <-- gap TU
            .text start:...
    """
    module_sections: list[tuple[str, int, int]] = []
    tus: list[dict] = []
    current_tu: dict | None = None
    in_tu_section = False  # False while we're still in the leading module map

    if not delinks_file.is_file():
        return module_sections, tus

    try:
        with delinks_file.open() as f:
            for raw in f:
                line = raw.rstrip()
                stripped = line.strip()
                if not stripped or stripped.startswith("#"):
                    continue

                # TU header: `src/...:` or `_dsd_gap@...:`
                if stripped.endswith(":") and not stripped.startswith("."):
                    if current_tu is not None:
                        tus.append(current_tu)
                    current_tu = {
                        "source": stripped.rstrip(":"),
                        "status": None,
                        "sections": [],
                    }
                    in_tu_section = True
                    continue

                # Status line: `complete` (or other bare keyword). Only
                # meaningful once we're inside a TU.
                if in_tu_section and current_tu is not None and \
                   stripped in ("complete", "incomplete"):
                    current_tu["status"] = stripped
                    continue

                # Section line: starts with a dot.
                if stripped.startswith("."):
                    parts = stripped.split()
                    section_name = parts[0]
                    start = end = None
                    for p in parts[1:]:
                        if p.startswith("start:0x"):
                            start = int(p[len("start:0x"):], 16)
                        elif p.startswith("end:0x"):
                            end = int(p[len("end:0x"):], 16)
                    if start is None or end is None:
                        continue
                    if in_tu_section and current_tu is not None:
                        current_tu["sections"].append((section_name, start, end))
                    else:
                        module_sections.append((section_name, start, end))
                    continue
                # Any other line (unrecognised): leave TU context alone.
        if current_tu is not None:
            tus.append(current_tu)
    except OSError:
        pass
    return module_sections, tus


def _strip_c_comments_and_literals(source: str) -> str:
    """Blank comments and string/char literals without joining tokens.

    The readable-C classifier must not turn a documentation example such as
    ``/* asm void fake() */`` into ASM-C. Blanking rather than deleting keeps
    token boundaries and line structure stable for the small lexical scan.
    """
    out: list[str] = []
    i = 0
    state = "code"
    while i < len(source):
        ch = source[i]
        nxt = source[i + 1] if i + 1 < len(source) else ""
        if state == "code":
            if ch == "/" and nxt == "/":
                out.extend("  ")
                i += 2
                state = "line-comment"
            elif ch == "/" and nxt == "*":
                out.extend("  ")
                i += 2
                state = "block-comment"
            elif ch in ('"', "'"):
                out.append(" ")
                i += 1
                state = "string" if ch == '"' else "char"
            else:
                out.append(ch)
                i += 1
        elif state == "line-comment":
            if ch == "\n":
                out.append("\n")
                state = "code"
            else:
                out.append(" ")
            i += 1
        elif state == "block-comment":
            if ch == "*" and nxt == "/":
                out.extend("  ")
                i += 2
                state = "code"
            else:
                out.append("\n" if ch == "\n" else " ")
                i += 1
        else:  # string or character literal
            if ch == "\\" and i + 1 < len(source):
                out.extend("  ")
                i += 2
            elif (state == "string" and ch == '"') or (
                state == "char" and ch == "'"
            ):
                out.append(" ")
                i += 1
                state = "code"
            else:
                out.append("\n" if ch == "\n" else " ")
                i += 1
    return "".join(out)


def classify_c_source(source: str) -> str:
    """Return ``natural-c`` or ``asm-c`` for a C/C++ source body.

    The project uses Metrowerks' declaration-style ``asm`` escape hatch;
    retain a generic ``asm`` token fallback for non-void return types and
    statement-style/extension spellings. Comments and literals are blanked
    first so prose mentioning asm remains Natural-C.
    """
    clean = _strip_c_comments_and_literals(source)
    if re.search(r"\b(?:__asm|asm)\b", clean, flags=re.IGNORECASE):
        return "asm-c"
    return "natural-c"


def c_code_bytes_by_class(
    config_dir: Path, *, require_complete: bool = False,
) -> dict[str, int]:
    """Return readable-C `.text` bytes split into natural-C and ASM-C.

    This is deliberately the same delinks walk as :func:`c_code_bytes`;
    keeping the aggregate as the sum of these two buckets makes the metric
    split backward-compatible and mechanically sum-preserving.
    """
    totals = {"natural-c": 0, "asm-c": 0}
    source_classes: dict[str, str] = {}
    for delinks in config_dir.rglob("delinks.txt"):
        _module_sections, tus = parse_delinks_file(delinks)
        for tu in tus:
            source = tu.get("source", "")
            if not (source.endswith(".c") or source.endswith(".cpp")):
                continue
            if require_complete and tu.get("status") != "complete":
                continue
            category = source_classes.get(source)
            if category is None:
                source_path = ROOT / Path(source)
                try:
                    text = source_path.read_text(encoding="utf-8")
                except OSError:
                    # Preserve the old metric's behavior for synthetic or
                    # incomplete fixtures whose source body is unavailable.
                    category = "natural-c"
                else:
                    category = classify_c_source(text)
                source_classes[source] = category
            for name, start, end in tu.get("sections", []):
                if name == ".text":
                    totals[category] += max(0, end - start)
    return totals


def c_code_bytes(config_dir: Path, *, require_complete: bool = False) -> int:
    """Sum of `.text` bytes for TUs sourced from a `.c`/`.cpp` file (never
    `.s`) across every `config_dir/**/delinks.txt`.

    This is the metric `matched_code` (above) and `complete_units` CANNOT
    give you: both of those count a `.s` ship (a byte-identical assembly
    escape hatch, never hand-decompiled) identically to a real C match —
    see the improvement-swarm r3 report's REFRAME finding. `c_code_bytes`
    is the true "readable C" numerator; pair it against
    `c_code_total_bytes`'s `.text`-only denominator for the % line (NOT
    `summarize_delinks`'s `total_code`, which also includes `.init` —
    see `c_code_total_bytes`'s docstring for why that mismatch matters).

    Pass `require_complete=True` for the stricter "verified byte-
    matching only" view (gates on `status == "complete"`, the same
    status `summarize_delinks` requires for `matched_code`). The
    default (`False`) counts any `.c`/`.cpp`-sourced TU regardless of
    match state — an in-progress draft is still real C on disk,
    arguably readable, just not yet byte-verified.

    No build required — same delinks.txt-only data source as
    `summarize_delinks`. Originally lived in `generate_progress_bars.py`
    (which now imports it from here) — moved to `progress.py` so the
    headline text/JSON reporter can carry the same honest number, not
    just the SVG badge.

    Uses the canonical `parse_delinks_file` (brief 566 / improvement-
    swarm r4 A3) rather than a bespoke regex scan — the earlier regex
    tracked "current TU's source extension" as a variable that
    persisted across TU boundaries, so a `_dsd_gap@...` TU immediately
    following a `.c`/`.cpp` TU had its `.text` bytes silently
    misattributed to C (gap TU headers never match the src/libs regex,
    so the leaked `ext` value was never reset). Iterating `tus` gives
    each TU its own correctly-scoped `source` field, eliminating that
    leak by construction.
    """
    return sum(c_code_bytes_by_class(
        config_dir, require_complete=require_complete,
    ).values())


def c_code_total_bytes(config_dir: Path) -> int:
    """Sum of `.text`-only bytes from the MODULE-LEVEL section map
    across every `config_dir/**/delinks.txt` — the correct denominator
    for `c_code_bytes()`'s ratio (brief 566 / improvement-swarm r4 A3).

    `summarize_delinks`'s `total_code` sums `.text` + `.init`
    (`CODE_SECTIONS`), which is right for the "byte-matched" line
    (`.init` genuinely is code, and a `.s` or `.c` TU can occupy
    either section). But `c_code_bytes()`'s numerator only ever scans
    `.text` ranges — even for a `.c`/`.cpp` TU that also owns `.init`
    bytes (e.g. `sinit_*.c` static-initializer glue) — so pairing that
    numerator against a `.text`+`.init` denominator means the ratio
    can never reach 100% even at full decomp: it's structurally capped
    at `1 - init_bytes/total_code` (~99.907% for EUR at the time of
    writing). This function gives the `.text`-only total so both sides
    of the ratio count exactly the same section set.
    """
    total = 0
    for delinks in config_dir.rglob("delinks.txt"):
        module_sections, _tus = parse_delinks_file(delinks)
        for name, start, end in module_sections:
            if name == ".text":
                total += max(0, end - start)
    return total


def summarize_delinks(config_dir: Path) -> dict | None:
    """Walk every config/<ver>/**/delinks.txt and aggregate byte totals
    into a report.json-shaped dict. Returns None if no delinks.txt
    files are found.

    Totals come from the module section maps (authoritative). Matched
    sums sections from TUs whose status is `complete`.
    """
    all_delinks = list(config_dir.rglob("delinks.txt"))
    if not all_delinks:
        return None

    matched_code = total_code = matched_data = total_data = 0
    matched_units = total_units = 0

    for delinks in all_delinks:
        module_sections, tus = parse_delinks_file(delinks)

        # Totals — from the module-level section map.
        for name, start, end in module_sections:
            size = max(0, end - start)
            if name in CODE_SECTIONS:
                total_code += size
            elif name in DATA_SECTIONS:
                total_data += size

        # Matched — from TUs with status=complete. Gap entries
        # (`_dsd_gap@...`) are uncarved TUs that count toward the
        # denominator (they're chunks to eventually match) but never
        # toward matched (status=complete is typed by the decomper once
        # objdiff agrees).
        for tu in tus:
            total_units += 1
            if tu.get("source", "").startswith("_dsd_gap"):
                continue
            if tu.get("status") != "complete":
                continue
            matched_units += 1
            for name, start, end in tu.get("sections", []):
                size = max(0, end - start)
                if name in CODE_SECTIONS:
                    matched_code += size
                elif name in DATA_SECTIONS:
                    matched_data += size

    return {
        "source": "delinks",
        "measures": {
            # Match report.json's str-bytes convention for values that
            # could overflow JS safe-int range in downstream tooling.
            "matched_code":    str(matched_code),
            "total_code":      str(total_code),
            "matched_data":    str(matched_data),
            "total_data":      str(total_data),
            "complete_units":  matched_units,
            "total_units":     total_units,
        },
    }


def summarize_functions(config_dir: Path) -> dict[str, int]:
    """Count function symbols and a lexical proxy for readability, per module.

    Only count explicit definitions. Macros, headers and mangled C++ names
    can hide definitions or placeholders. This cannot judge a name's accuracy.
    """
    from check_call_mismatches import blank, closing

    address = re.compile(r"_[0-9a-fA-F]{8}\b")
    placeholder = re.compile(r"\b(?:arg\d+|asm|__asm)\b")
    definition = re.compile(r"(?m)^[\w \t*]+?\b(\w+)\s*\([^;{}]*\)\s*\{")
    total = named = clear = 0
    for symbols in config_dir.rglob("symbols.txt"):
        names = re.findall(r"(?m)^\s*(\S+)\s+kind:function\b", symbols.read_text(encoding="utf-8"))
        total += len(names)
        full = [name for name in names if not address.search(name)]
        named += len(full)
        wanted = set(full)
        found = set()
        _, units = parse_delinks_file(symbols.with_name("delinks.txt"))
        for unit in units:
            path = ROOT / unit["source"]
            if unit["status"] != "complete" or path.suffix not in (".c", ".cpp"):
                continue
            if not any(section == ".text" for section, _, _ in unit["sections"]):
                continue
            code = blank(path.read_text(encoding="utf-8"))
            for match in definition.finditer(code):
                if match[1] not in wanted:
                    continue
                end = closing(code, match.end() - 1)
                body = code[match.start():end + 1]
                if end >= 0 and not address.search(body) and not placeholder.search(body):
                    found.add(match[1])
        clear += sum(name in found for name in full)
    return {"total_functions": total, "named_functions": named, "without_placeholders": clear}


def summarize_data_readability(config_dir: Path) -> dict[str, int | float]:
    """Return build-free data naming and typed-array readability metrics.

    Named-data is a symbol-count metric: only real names are counted, while
    ``data_*`` placeholders and dsd synthetic names are excluded from the
    denominator. Typed-array bytes are the DATA_SECTIONS bytes owned by a
    ``.c``/``.cpp`` TU whose source contains a file-scope typed-array
    declaration. ``named_struct_bytes`` is the sub-tier for arrays whose
    element type is NOT a primitive/qualifier keyword — this repo declares
    struct types by bare typedef name (``const CharParam data_X[96]``, no
    ``struct`` token at the declaration site), so the tier is classified by
    excluding known-primitive type clauses rather than requiring the
    literal ``struct`` keyword; a literal ``struct Foo name[N]`` still
    counts too, since ``struct``/``union``/``enum`` were never added to the
    primitive set. Both walks use the same module-level delinks ranges as
    the existing data% fallback.

    These are TU-level buckets, not declaration-level byte partitions. For
    each C/C++ TU, its complete DATA_SECTIONS byte range is added once to
    Typed-array when any file-scope array declaration is present, and once
    to Named-struct when any qualifying non-extern named-struct declaration
    is present. The same bytes therefore intentionally contribute to both
    buckets when a TU has a non-primitive array (or separate array and
    struct-instance declarations). Replacing a primitive array with a
    bracketed named-struct array leaves Typed-array unchanged and adds the
    bytes to Named-struct; replacing it with a bracketless named-struct
    instance removes the bytes from Typed-array and adds them to
    Named-struct — a SWAP, not a free addition.

    The named_struct_bytes walk (`_tu_has_named_struct_decl`) checks every
    declaration in a TU (`finditer`, not `.search()`'s first-match-only)
    -- a TU can mix a primitive declaration with a later named-struct one,
    and stopping at the first match would silently miss the second. It
    also skips any declaration whose type clause contains `extern`: an
    extern declaration is a forward reference to bytes a DIFFERENT TU
    owns, so its presence says nothing about the type of bytes THIS TU
    itself owns. It checks BOTH an array-bracketed declaration
    (`Type name[N]`) and a bracket-less scalar/struct INSTANCE declaration
    (`Type name = {...};` / `Type name;`) -- a single struct instance never
    carries `[N]` on its own symbol, so the array-only regex alone is
    blind to it even when its type is a genuine named struct (see
    q-metric-singleton-struct-gap). This means named_struct_bytes is no
    longer strictly a subset of typed_array_bytes: a TU whose only
    qualifying declaration is a bracket-less named-struct instance
    contributes 0 to typed_array_bytes (it has no array at all) but
    nonzero to named_struct_bytes.
    """
    named_symbols = placeholder_symbols = 0
    for symbols_file in config_dir.rglob("symbols.txt"):
        try:
            lines = symbols_file.read_text(encoding="utf-8").splitlines()
        except OSError:
            continue
        for line in lines:
            if "kind:data" not in line:
                continue
            name = line.split(None, 1)[0]
            if name.startswith("data_"):
                placeholder_symbols += 1
            elif name.startswith(".p_") or name.startswith("SecureAreaData_"):
                continue
            else:
                named_symbols += 1

    data_total_bytes = typed_array_bytes = named_struct_bytes = 0
    for delinks in config_dir.rglob("delinks.txt"):
        module_sections, tus = parse_delinks_file(delinks)
        data_total_bytes += sum(
            max(0, end - start)
            for name, start, end in module_sections
            if name in DATA_SECTIONS
        )
        for tu in tus:
            source = tu.get("source", "")
            if not (source.endswith(".c") or source.endswith(".cpp")):
                continue
            try:
                source_text = (ROOT / Path(source)).read_text(encoding="utf-8")
            except OSError:
                continue
            data_bytes = sum(
                max(0, end - start)
                for name, start, end in tu.get("sections", [])
                if name in DATA_SECTIONS
            )
            if _has_file_scope_array_decl(source_text):
                typed_array_bytes += data_bytes
            if _tu_has_named_struct_decl(source_text):
                named_struct_bytes += data_bytes

    total_symbols = named_symbols + placeholder_symbols
    return {
        "named_data_symbols": named_symbols,
        "total_data_symbols": total_symbols,
        "named_data_pct": (named_symbols / total_symbols * 100.0)
        if total_symbols else 0.0,
        "typed_array_bytes": typed_array_bytes,
        "data_total_bytes": data_total_bytes,
        "typed_array_pct": (typed_array_bytes / data_total_bytes * 100.0)
        if data_total_bytes else 0.0,
        "named_struct_bytes": named_struct_bytes,
        "named_struct_pct": (named_struct_bytes / data_total_bytes * 100.0)
        if data_total_bytes else 0.0,
    }


# --------------------------------------------------------------------------- #
# Per-module breakdown
# --------------------------------------------------------------------------- #

def _discover_module_delinks(config_dir: Path) -> list[tuple[str, Path]]:
    """[(module_name, delinks_path)] in main/itcm/dtcm/ovNNN order."""
    arm9 = config_dir / "arm9"
    out: list[tuple[str, Path]] = []
    if not arm9.is_dir():
        return out
    main_delinks = arm9 / "delinks.txt"
    if main_delinks.is_file():
        out.append(("main", main_delinks))
    for name in ("itcm", "dtcm"):
        d = arm9 / name / "delinks.txt"
        if d.is_file():
            out.append((name, d))
    ov_root = arm9 / "overlays"
    if ov_root.is_dir():
        for sub in sorted(ov_root.iterdir()):
            if sub.is_dir() and sub.name.startswith("ov"):
                d = sub / "delinks.txt"
                if d.is_file():
                    out.append((sub.name, d))
    return out


def summarize_by_module(config_dir: Path) -> list[dict]:
    """Matched code and C of each module, from delinks.txt alone, in the order main, itcm, dtcm,
    ov000 ... The values are bytes: `matched_code` of `total_code` (`CODE_SECTIONS`), and
    `c_bytes` of `c_total` (`.text` only, as in `c_code_bytes`).
    """
    rows: list[dict] = []
    for module, delinks in _discover_module_delinks(config_dir):
        module_sections, tus = parse_delinks_file(delinks)

        total_code = matched_code = 0
        c_total = 0
        for name, start, end in module_sections:
            size = max(0, end - start)
            if name in CODE_SECTIONS:
                total_code += size
            if name == ".text":
                c_total += size

        c_bytes = 0
        for tu in tus:
            source = tu.get("source", "")
            is_gap = source.startswith("_dsd_gap")
            complete = tu.get("status") == "complete"
            for name, start, end in tu.get("sections", []):
                size = max(0, end - start)
                if not is_gap and complete and name in CODE_SECTIONS:
                    matched_code += size
                if complete and name == ".text" and (
                    source.endswith(".c") or source.endswith(".cpp")):
                    c_bytes += size

        rows.append({
            "module": module,
            "matched_code": matched_code, "total_code": total_code,
            "c_bytes": c_bytes, "c_total": c_total,
        })
    return rows


def print_by_module(version: str, rows: list[dict]) -> None:
    def line(name: str, row: dict[str, int]) -> str:
        cells = []
        for done, total in ((row["matched_code"], row["total_code"]), (row["c_bytes"], row["c_total"])):
            percent = done / total * 100.0 if total else 0.0
            cells.append(f"{percent:6.2f}%  {f'{done}/{total}':>24}")
        return f"  {name:<8} " + "  ".join(cells)

    print(f"Yu-Gi-Oh! Nightmare Troubadour ({version}): each module")
    print()
    header = f"  {'module':<8} {'code':>7}  {'matched/total (B)':>24}  {'C':>7}  {'C/.text (B)':>24}"
    print(header)
    print("  " + "-" * (len(header) - 2))
    for row in rows:
        print(line(row["module"], row))
    print("  " + "-" * (len(header) - 2))
    print(line("TOTAL", {key: sum(row[key] for row in rows)
                         for key in ("matched_code", "total_code", "c_bytes", "c_total")}))


def newer_than_report(report: Path, config_dir: Path, root: Path) -> Path | None:
    """A file under config/<region>/, or a source it names, that changed after the report was made."""
    made = report.stat().st_mtime
    for path in sorted(config_dir.rglob("*.txt")):
        files = [path]
        if path.name == "delinks.txt":
            files += [root / tu["source"] for tu in parse_delinks_file(path)[1]
                      if tu["source"].startswith(("src/", "libs/"))]
        for file in files:
            if not file.is_file() or file.stat().st_mtime > made:
                return file
    return None


def print_stub(version: str, total: int) -> None:
    if total == 0:
        print(f"{version}: no symbols.txt files found yet.")
        print("  run: python tools/configure.py <version> && ninja delink")
        return
    pct = 0.0
    print(f"Yu-Gi-Oh! Nightmare Troubadour ({version}) — decomp progress")
    print()
    print(f"  functions matched:  0 / {total}  ({pct:5.2f}%)")
    print("  data matched:       (no report yet)")
    print()
    print("  Run `ninja report` after compiling any source to produce a real report.")


def print_report(version: str, report: dict, config_dir: Path | None = None) -> None:
    print(f"Yu-Gi-Oh! Nightmare Troubadour ({version}) — decomp progress")
    print()
    measures = report.get("measures", {})

    def pct(matched, total):
        return (matched / total * 100.0) if total else 0.0

    # objdiff v2.7+ emits byte totals as strings (values exceed JS safe-int range).
    def as_int(v) -> int:
        return int(v) if v is not None else 0

    code_matched = as_int(measures.get("matched_code"))
    code_total   = as_int(measures.get("total_code"))
    data_matched = as_int(measures.get("matched_data"))
    data_total   = as_int(measures.get("total_data"))
    units_done   = as_int(measures.get("complete_units"))
    units_total  = as_int(measures.get("total_units"))

    print(f"  code:   {code_matched:>10} / {code_total:<10} bytes  ({pct(code_matched, code_total):5.2f}%)")
    print(f"  data:   {data_matched:>10} / {data_total:<10} bytes  ({pct(data_matched, data_total):5.2f}%)")
    print(f"  units:  {units_done:>10} / {units_total:<10}        ({pct(units_done, units_total):5.2f}%)")
    # 4th line (improvement-swarm r3 REFRAME): code/data/units above all
    # count a `.s` ship identically to a real C match, so none of them
    # can see the "readable C" goal. c_code_bytes is the true numerator.
    # Denominator is c_code_total_bytes (`.text`-only), NOT code_total
    # (`.text`+`.init`) — pairing the .text-only numerator against a
    # .text+.init denominator structurally caps the ratio below 100%
    # even at full decomp (brief 566 / improvement-swarm r4 A3).
    if config_dir is not None:
        c_split = c_code_bytes_by_class(config_dir)
        c_total = c_code_total_bytes(config_dir)
        c_matched = sum(c_split.values())
        print(f"  Natural-C:    {c_split['natural-c']:>10} / {c_total:<10} bytes  "
              f"({pct(c_split['natural-c'], c_total):5.2f}%)")
        print(f"  asm-C:        {c_split['asm-c']:>10} / {c_total:<10} bytes  "
              f"({pct(c_split['asm-c'], c_total):5.2f}%)")
        print(f"  C-decompiled: {c_matched:>10} / {c_total:<10} bytes  "
              f"({pct(c_matched, c_total):5.2f}%)  <- sum of Natural-C + asm-C")
        data_metric = summarize_data_readability(config_dir)
        print(f"  Named-data:   {data_metric['named_data_symbols']:>10} / "
              f"{data_metric['total_data_symbols']:<10} symbols  "
              f"({data_metric['named_data_pct']:5.2f}%)")
        print(f"  Typed-array:  {data_metric['typed_array_bytes']:>10} / "
              f"{data_metric['data_total_bytes']:<10} data bytes  "
              f"({data_metric['typed_array_pct']:5.2f}%)")
        print(f"  Named-struct: {data_metric['named_struct_bytes']:>10} / "
              f"{data_metric['data_total_bytes']:<10} data bytes  "
              f"({data_metric['named_struct_pct']:5.2f}%)")
    print()

    if report.get("categories"):
        print("  by category:")
        for cat in report["categories"]:
            name = cat.get("name", "?")
            m = cat.get("measures", {})
            print(f"    {name:<20} code {pct(as_int(m.get('matched_code')), as_int(m.get('total_code'))):5.2f}%   "
                  f"data {pct(as_int(m.get('matched_data')), as_int(m.get('total_data'))):5.2f}%")


def main() -> int:
    ap = argparse.ArgumentParser(description="Report decomp progress")
    ap.add_argument("--version", default="usa", help='Game version (default: "usa")')
    ap.add_argument("--json", action="store_true", help="Emit machine-readable JSON")
    ap.add_argument("--functions", action="store_true",
                    help="Count named symbols and C/C++ definitions without address names, argN or asm")
    ap.add_argument("--by-module", action="store_true",
                    help="Matched code and C of each module, from delinks.txt")
    args = ap.parse_args()

    report_path = ROOT / "build" / args.version / "report.json"
    config_dir  = ROOT / "config" / args.version

    if args.functions:
        counts = summarize_functions(config_dir)
        total = counts["total_functions"]
        if not total:
            print(f"error: no function symbols under {config_dir}", file=sys.stderr)
            return 2
        if args.json:
            print(json.dumps(counts, indent=2))
        else:
            print(f"{args.version} named function symbols: {counts['named_functions']} / {total}")
            print(f"  of those, C/C++ definitions without address names, argN or asm: "
                  f"{counts['without_placeholders']} (readability estimate only)")
        return 0

    if args.by_module:
        rows = summarize_by_module(config_dir)
        if not rows:
            print(f"error: no config under config/{args.version} (wrong region?)",
                  file=sys.stderr)
            return 1
        if args.json:
            json.dump({"version": args.version, "modules": rows}, sys.stdout, indent=2)
            print()
        else:
            print_by_module(args.version, rows)
        return 0

    # Tier 1 — objdiff-generated report.json. Highest fidelity; requires
    # a post-`ninja report` local build.
    changed = newer_than_report(report_path, config_dir, ROOT) if report_path.is_file() else None
    if changed:
        print(f"note: {report_path.relative_to(ROOT).as_posix()} is older than "
              f"{changed.relative_to(ROOT).as_posix()} and is not used; run `ninja report` for a new one",
              file=sys.stderr)
    elif report_path.is_file():
        with report_path.open() as f:
            report = json.load(f)
        measures = report.get("measures", {})
        if not isinstance(measures, dict) or not any(
            int(measures.get(key) or 0) > 0
            for key in ("total_code", "total_data", "total_units")
        ):
            print(
                f"error: {report_path} contains no measured totals",
                file=sys.stderr,
            )
            return 2
        if args.json:
            payload = dict(report)
            c_split = c_code_bytes_by_class(config_dir)
            data_metric = summarize_data_readability(config_dir)
            payload["c_code_bytes"] = sum(c_split.values())
            payload["c_code_natural_bytes"] = c_split["natural-c"]
            payload["c_code_asm_bytes"] = c_split["asm-c"]
            payload["c_code_total_bytes"] = c_code_total_bytes(config_dir)
            payload.update(data_metric)
            json.dump(payload, sys.stdout, indent=2)
            print()
        else:
            print_report(args.version, report, config_dir)
        return 0

    # Tier 2 — delinks.txt-derived summary. Works in CI (no toolchain
    # or baserom needed); counts bytes in TUs the decomper has marked
    # `complete`. Approximate but correct-directional.
    delinks_summary = summarize_delinks(config_dir)
    if delinks_summary is not None and delinks_summary["measures"]["total_units"]:
        if args.json:
            # Merge a `state: delinks` tag so downstream tools can see
            # the provenance without changing their measures-reading code.
            c_split = c_code_bytes_by_class(config_dir)
            data_metric = summarize_data_readability(config_dir)
            payload = {"version": args.version, "state": "delinks",
                       "c_code_bytes": sum(c_split.values()),
                       "c_code_natural_bytes": c_split["natural-c"],
                       "c_code_asm_bytes": c_split["asm-c"],
                       "c_code_total_bytes": c_code_total_bytes(config_dir),
                       **data_metric,
                       **delinks_summary}
            json.dump(payload, sys.stdout, indent=2)
            print()
        else:
            print_report(args.version, delinks_summary, config_dir)
            print("  source: delinks.txt (approximate — run `ninja report` locally "
                  "for objdiff-verified numbers)")
        return 0

    # Tier 3 — pre-carve stub. Only runs when there is no delinks.txt
    # TU graph yet. Matched is always 0; just shows the denominator so
    # the badge says 0.00% of N functions instead of 0.00% of nothing.
    total = count_total_functions(config_dir)
    if total == 0:
        if args.json:
            json.dump({
                "version": args.version,
                "state": "error",
                "error": "no symbols.txt function entries found",
            }, sys.stdout, indent=2)
            print()
        else:
            print_stub(args.version, total)
        return 2
    if args.json:
        json.dump({
            "version": args.version,
            "state": "stub",
            "total_functions": total,
            "matched_functions": 0,
        }, sys.stdout, indent=2)
        print()
    else:
        print_stub(args.version, total)
    return 0


if __name__ == "__main__":
    sys.exit(main())
