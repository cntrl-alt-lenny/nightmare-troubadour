"""Which Metrowerks compiler builds which file, and with which flags. The only place that says so.

The end of a source file's name picks the compiler: `func_X.c` gets the ".c" line of the table,
`func_X.thumb.c` the ".thumb.c" line. To move a tier to another compiler, edit its line. To add a
tier, add a line; everything else (configure.py, match.py, region_sync.py, fastmatch.py, the
objects.txt repair, the renaming tools) reads this table. Every compiler named here must have its
checksum in tools/tool_hashes.json; a test says so when one is missing.
"""
from __future__ import annotations

COMPILERS = {
    ".c": "1.2/base",  # the default: functions end `pop {.., lr}; bx lr`. Evidence: docs/compiler-map.md
    ".cpp": "1.2/base",  # C++ on the default compiler
    ".legacy.c": "1.2/sp2p3",  # the oldest compiler Spirit Caller needed; no file here uses it
    ".legacy_sp3.c": "1.2/sp4",  # functions end `pop {.., pc}`, on `sub sp, #4`
    ".sp1p2.c": "2.0/sp1p2",
    ".thumb.c": "1.2/base",  # Thumb code, with `#pragma thumb on` in the file
}

# The linker and the assembler, for the whole game.
LINKER = "2.0/sp1p5"

CC_FLAGS = [
    "-O4,p",                # Optimise for speed
    "-enum int",            # Use int-sized enums
    "-char signed",         # Char type is signed
    "-str noreuse",         # Equivalent strings are different objects
    "-proc arm946e",        # Target processor
    "-gccext,on",           # Enable GCC extensions
    "-fp soft",             # Compute float operations in software
    "-inline noauto",       # Inline only functions marked with 'inline'
    "-Cpp_exceptions off",  # Disable C++ exceptions
    "-RTTI off",            # Disable runtime type information
    "-interworking",        # Enable ARM/Thumb interworking
    "-w off",               # Disable warnings
    "-requireprotos",       # A call without a prototype is an error
    "-sym on",              # Debug info, including line numbers
    "-gccinc",              # Interpret #include "..." and #include <...> equally
    "-nolink",              # Do not link
    "-msgstyle gcc",        # Use GCC-like messages
]


def suffix_of(path: object) -> str | None:
    """The table line a source path belongs to: the longest suffix that fits, None for no C or C++ file."""
    fits = [suffix for suffix in COMPILERS if str(path).endswith(suffix)]
    return max(fits, key=len) if fits else None


def compiler_of(path: object) -> str:
    """The compiler of a source path, such as "1.2/sp2p3"."""
    suffix = suffix_of(path)
    if suffix is None:
        raise ValueError(f"no C or C++ file: {path}")
    return COMPILERS[suffix]


def language_flag(path: object) -> str:
    return "-lang=c++" if str(path).endswith(".cpp") else "-lang=c99"
