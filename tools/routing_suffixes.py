#!/usr/bin/env python3
"""routing_suffixes.py: the part of a file name that picks a compiler.

`func_X.thumb.c` is the function func_X, compiled by the compiler of the ".thumb.c"
line in tools/compilers.py. Here are the infixes of that table (".thumb"), and the
functions that take them off a name. Every tool that needs one imports it from here.
"""
from __future__ import annotations

try:
    from .compilers import COMPILERS
except ImportError:  # run as a script, or imported with tools/ on the path
    from compilers import COMPILERS

# ".legacy_sp3" from ".legacy_sp3.c"; the plain ".c" has none. Longest first.
ROUTING_SUFFIXES: tuple[str, ...] = tuple(sorted(
    (suffix.removesuffix(".c") for suffix in COMPILERS if suffix.endswith(".c") and suffix != ".c"),
    key=lambda infix: (-len(infix), infix),
))


def split_routing_suffix(stem: str) -> tuple[str, str]:
    """Split a filename `stem` (already stripped of its final extension,
    e.g. via `Path.stem`) into `(base_stem, routing_suffix)`.

    `routing_suffix` is one of `ROUTING_SUFFIXES`, or `""` if `stem`
    carries none. `base_stem + routing_suffix == stem` always holds.

        split_routing_suffix("func_abc.thumb")       -> ("func_abc", ".thumb")
        split_routing_suffix("func_abc.legacy_sp3")  -> ("func_abc", ".legacy_sp3")
        split_routing_suffix("func_abc")              -> ("func_abc", "")
    """
    for suf in ROUTING_SUFFIXES:
        if stem.endswith(suf):
            return stem[: -len(suf)], suf
    return stem, ""


def strip_routing_suffix(stem: str) -> str:
    """Convenience wrapper: just the base stem, for callers that don't
    need to know which suffix (if any) was present."""
    return split_routing_suffix(stem)[0]


def object_suffix_for_source(source_path: str) -> str | None:
    """Infer the compiled `.o` filename suffix for a `.c` source path,
    based on its routing-tier infix.

    dsd's objdiff metadata advertises a bare `<name>.o` in
    `target_path`/`base_path` even for a routed source (`<name>.legacy.c`
    compiles to `<name>.legacy.o`, not `<name>.o`) — callers needing the
    REAL on-disk artifact name use this to recover it.

    Returns `.legacy.o` / `.legacy_sp3.o` / `.sp1p2.o` / `.thumb.o` for
    a routed source, or `None` for a plain `.c`/`.cpp` (or any path not ending in
    `<suffix>.c`, including the empty string).

        object_suffix_for_source("src/main/func_abc.legacy.c")  -> ".legacy.o"
        object_suffix_for_source("src/overlay004/func_x.thumb.c") -> ".thumb.o"
        object_suffix_for_source("src/main/func_abc.c")          -> None
        object_suffix_for_source("src/main/legacy_helper.c")     -> None (no infix)
    """
    for suf in ROUTING_SUFFIXES:
        if source_path.endswith(f"{suf}.c"):
            return f"{suf}.o"
    return None
