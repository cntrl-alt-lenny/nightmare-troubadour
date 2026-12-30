#!/usr/bin/env python3
"""Card names for port_gx.py. The cards are called what this game's own English list calls them, not what GX says.

A card number that has no name in this game becomes CARD_ID_XXXX; in the name of a function it becomes CardXXXX.
"""

from __future__ import annotations

import functools
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FIRST_ID = 4000
HEADERS = [f"include/game/{n}.h" for n in (
    "card_ids", "ov002_ai_cards", "ov002_decision_cards", "ov002_display_cards", "ov002_effect_cards", "ov002_extra_cards")]
CONSTANT = re.compile(r"(?m)^( +)(\w+)( = )(0x[0-9a-f]+)(,?)( */\*[^\n]*?\*/)?$")


@functools.lru_cache(2)
def titles(root: Path = ROOT) -> dict[int, str]:
    """Card number -> English title, from a game's CARD_IntID, CARD_Indx_E and CARD_Name_E."""
    d = root / "extract/eur/files/bin"
    row, at, text = ((d / f"CARD_{n}.bin").read_bytes() for n in ("IntID", "Indx_E", "Name_E"))
    out = {}
    for i in range(len(row) // 2):
        r = struct.unpack_from("<H", row, 2 * i)[0]
        if r:
            start = struct.unpack_from("<I", at, 8 * r)[0]
            out[FIRST_ID + i] = text[start:text.index(b"\0", start)].decode("cp1252")
    return out


@functools.lru_cache(1)
def end() -> int:
    """The first number past this game's card list."""
    return FIRST_ID + (ROOT / "extract/eur/files/bin/CARD_IntID.bin").stat().st_size // 2


def constant(title: str) -> str:
    t = title.replace("'", "").replace("#", "").replace("&", " AND ")
    return re.sub(r"\W+", "_", t).strip("_").upper()


def camel(title: str) -> str:
    words = re.sub(r"[^\w ]", "", title.replace("-", " ").replace("/", " ")).split()
    return "".join(w[0].upper() + w[1:] for w in words)


def plain(name: str) -> str:
    return re.sub(r"[^a-z0-9]", "", name.lower())


def renamed(texts: dict[str, str], gx: Path) -> tuple[dict[str, str], dict[str, str], dict[str, str]]:
    """Where this game's list differs from GX's: constants, CamelCase titles in names, and titles in comments."""
    const, name, prose = {}, {}, {}
    have = titles()
    for h in HEADERS:
        for m in CONSTANT.finditer(texts[h]):
            old, n = m[2], int(m[4], 16)
            suffix = f"_{n:04X}" if old.endswith(f"_{n:04X}") else ""
            if old.startswith("CARD_ID_"):
                continue
            here = have.get(n)
            if not here:
                const[old] = f"CARD_ID_{n:04X}"
            elif plain(old[:len(old) - len(suffix)]).replace("card7", "7") != plain(constant(here)) and "SHIELD_SWORD" not in old:
                const[old] = constant(here) + suffix
    for n, there in titles(gx).items():
        here = have.get(n)
        if len(plain(there)) > 4 and (not here or plain(here) != plain(there)) and plain(there) not in {plain(t) for t in have.values()}:
            name[camel(there)] = camel(here) if here else f"Card{n:04X}" if n < end() else ""
            prose[there] = here or f"card {n:#06x}"
    return const, name, prose


def in_name(name: str, changed: dict[str, str]) -> str:
    """The name of a function with this game's card titles; empty if it is about a card that this game cannot have."""
    for gx, here in changed.items():
        if re.search(rf"(?<![a-z]){gx}(?![a-z])", name) and not any(gx in t and t in name for t in map(camel, titles().values())):
            return name.replace(gx, here) if here else ""
    return name


def header(text: str) -> str:
    """One of the headers with the titles of this game in its comments."""
    have = titles()

    def line(m: re.Match) -> str:
        here = have.get(int(m[4], 16))
        c = m[6] or ""
        if c:
            c = re.sub(r"/\*.*\*/", lambda _: f"/* {here} */", c) if here else ""
        return m[1] + m[2] + m[3] + m[4] + m[5] + c
    return CONSTANT.sub(line, text)
