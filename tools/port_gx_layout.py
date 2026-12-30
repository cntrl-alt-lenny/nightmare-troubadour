"""port_gx_layout.py: where this game's structures and numbers differ from GX Spirit Caller's.

LAYOUT: GX file -> [(its text, the text for this game)] or a function that changes the text. RULES: the same for whole
folders. NEW: functions that this game has and GX lacks, by the name the changed GX files use for them. port_gx.py
applies all this before it compiles the GX C, so that a function that differs only in such an offset is found like any
other. The evidence is always the same: with the change, functions compile to the original bytes that did not before.
"""
from __future__ import annotations

import re
from collections.abc import Callable

COMMANDS_ONLY_IN_GX = {11, 69}  # the table of command functions here has no place for these


def command_ids(t: str) -> str:
    def line(m: re.Match) -> str:
        n = int(m[2])
        return "" if n in COMMANDS_ONLY_IN_GX else f"{m[1]}{n - sum(x < n for x in COMMANDS_ONLY_IN_GX)}{m[3]}"
    return re.sub(r"([ \t]*DUEL_CMD_\w+ = )(\d+)(,.*\n)", line, t)


def argument(t: str, i: int, stop: str) -> int:
    """The end of an expression that starts at i: the first `stop` outside of brackets."""
    depth = 0
    while depth or t[i] not in stop:
        depth += (t[i] in "([") - (t[i] in ")]")
        i += 1
    return i


def slot_calls(rel: str, t: str) -> str:
    """This game reaches a slot through a function; GX indexes the array in place."""
    if re.search(r"\bOv002_GetSlotCardId\(int ", t):
        return t
    for start in (r"(?:gOv002_Duel|DUEL)\.players\[", r"\bSLOT\(", r"\bOv002_GetSlotCardId\("):
        at = 0
        while m := re.compile(start).search(t, at):
            at = m.end()
            if "players" in start:
                end = argument(t, m.end(), "]")
                who = re.sub(r"\s+", " ", t[m.end():end])
                if not who.endswith("& 1") or not (n := re.compile(r"\]\.slots\[").match(t, end)):
                    continue
                stop = argument(t, n.end(), "]")
                who = who[:-3].strip()
                if who[0] == "(" and argument(who, 1, ")") == len(who) - 1:
                    who = who[1:-1]
                what = f"{who}, {t[n.end():stop]}"
            else:
                stop = argument(t, m.end(), ")")
                what = t[m.end():stop]
            call, after = f"Ov002_GetSlot({what})", t[stop + 1:]
            if "CardId" in start:
                call += "->card.id"
            elif after.startswith("."):
                call, after = call + "->", after[1:]
            elif t[:m.start()].endswith("&"):
                t, at = t[:m.start() - 1] + call + after, 0
                continue
            else:
                call = f"(*{call})"
            t, at = t[:m.start()] + call + after, 0
    # The flags have one bit less that switches an effect off, and the bits above it lie one lower.
    for v in {m[1] for m in re.finditer(r"([\w.>-]+(?:\([^()]*\)->\w+)?) >> 2\b", t)}:
        pair = re.compile(r"\(\(" + re.escape(v) + r" >> 1\) \| \(" + re.escape(v) + r" >> 2\)\)")
        if pair.search(t):
            t = pair.sub(lambda m, v=v: f"({v} >> 1)", t).replace(f"{v} >> 6", f"{v} >> 5")
    return t


REQUESTS_ONLY_IN_GX = {4, 11, 12, 19}  # what one player asks of the other: 23 kinds there, 19 here, in the same order


def duel_numbers(rel: str, t: str) -> str:
    """Numbers of the duel that GX writes out in its C files."""
    def request(m: re.Match) -> str:
        n = int(m[2])
        return m[0] if n in REQUESTS_ONLY_IN_GX else f"{m[1]}{n - sum(x < n for x in REQUESTS_ONLY_IN_GX)}{m[3]}"

    def flag(m: re.Match) -> str:  # one of the lowest flags is missing here
        n = int(m[2], 0)
        return f"{m[1]}{(hex if m[2].startswith('0x') else str)(n - 1 if n > 2 else n)}{m[3]}"

    t = re.sub(r"(Ov002_StartPlayerRequest\([^,;]*, )(\d+)(, )", request, t)
    t = re.sub(r"(Ov002_QueueSetSlotFlag\([^;]*, )(0x[0-9a-f]+|\d+)(, [^,;]*\);)", flag, t)
    t = re.sub(r"(Ov002_QueueSetPlayerFlag\([^;]*, )(0x[0-9a-f]+|\d+)(, [^,;]*\);)", flag, t)
    t = re.sub(r"(Ov002_StartSpecialSummonAskPosition\([^;]*, )0\);", r"\g<1>0x20);", t)
    # These two fields lie before the label at 0x1000 bytes here, after it in GX.
    t, n = re.subn(r"\b(?:TURN|data_ov002_022d016c)\.(flags|leavingSlots)\b", r"gOv002_Duel.\1", t)
    if n and '"game/ov002_duel.h"' not in t:
        t = t.replace("#include", '#include "game/ov002_duel.h"\n#include', 1)
    t = t.replace("FRAME_FUSION 3", "FRAME_FUSION 2").replace("FRAME_FUSION = 3", "FRAME_FUSION = 2").replace("FRAME_RITUAL = 2", "FRAME_RITUAL = 3")
    t = re.sub(r"\b(?:DUEL|gOv002_Duel)\.records\[((?:[^][]|\[[^][]*\])*)\]\.id\b(?! =[^=])", r"Ov002_GetCopyCardId(\1)", t)
    t = t.replace("define EVENTS_OFFSET 0x5dc", "define EVENTS_OFFSET 0x4d0")
    return t.replace("(char *)&DUEL + 0x418", "(char *)&DUEL + 0x414")


def fields(*changes: tuple[str, str]) -> Callable[[str], str]:
    def change(t: str) -> str:
        for old, new in changes:
            if old not in t:
                raise ValueError(f"no {old!r}")
            t = t.replace(old, new)
        return t
    return change


def then(first: Callable[[str], str], second: Callable[[str], str]) -> Callable[[str], str]:
    return lambda t: second(first(t))


H = "include/game/ov002_"
LAYOUT: dict[str, Callable[[str], str]] = {
    H + "command_ids.h": command_ids,
    H + "player.h": fields(
        ("""    u16 serial;                     /* 0x04: counts up with every card placed */
    union { u16 battlePosition; u16 value; }; /* 0x06 */
    union { u16 faceUp; u16 active; }; /* 0x08 */
    u16 chain;                      /* 0x0a: first entry in Ov002Duel.nodes */
    u32 counter;                    /* 0x0c */
    u32 flags;                      /* 0x10 */
} Ov002Slot;                        /* 0x14 bytes */
""", """    u32 serial;                     /* 0x04: counts up with every card placed */
    union { int battlePosition; int value; }; /* 0x08 */
    union { int faceUp; int active; }; /* 0x0c */
    u16 counter;                    /* 0x10 */
    u16 chain;                      /* 0x12: first entry in Ov002Duel.nodes */
    u32 flags;                      /* 0x14 */
} Ov002Slot;                        /* 0x18 bytes */
"""),
        ("""    Ov002Slot slots[12];            /* 0x030 */
    Ov002CardWord hand[80];         /* 0x120 */
    Ov002CardWord deck[80];         /* 0x260 */
    Ov002CardWord extra[30];        /* 0x3a0 */
    Ov002CardWord grave[110];       /* 0x418 */
    Ov002CardWord removed[110];     /* 0x5d0 */
    u16 removedValues[112];         /* 0x788: one for each removed card */
} Ov002Player;                      /* 0x868 bytes */
""", """    int unk30[2];
    Ov002Slot slots[12];            /* 0x038 */
    Ov002CardWord hand[80];         /* 0x158 */
    Ov002CardWord deck[80];         /* 0x298 */
    Ov002CardWord extra[15];        /* 0x3d8 */
    Ov002CardWord grave[95];        /* 0x414 */
    Ov002CardWord removed[95];      /* 0x590 */
    u16 removedValues[96];          /* 0x70c: one for each removed card */
} Ov002Player;                      /* 0x7cc bytes */

Ov002Slot *Ov002_GetSlot(int player, int slot);
/* The card id of a copy (index * 2 + player), wherever that copy is. */
int Ov002_GetCopyCardId(int copy);
""")),
    H + "card_word.h": fields(("u32 index : 8;\n            u32 unk30 : 2;", "u32 index : 7;\n            u32 unk29 : 3;")),
    H + "duel.h": fields(
        ("""    union {
        struct {
            u16 id : 13;
            u16 count : 2;
            u16 known : 1;
        };
        u16 idFlags;
    };
    union { u16 chain; u16 unk2; };
} Ov002CardRecord;""", """    u16 count : 2;
    u16 unk2 : 14;
} Ov002CardRecord;"""),
        ("""/* 0x10d0: bit 0""", "/* 0xf98: bit 0"),
        ("/* 0x10d4: bit slot", "/* 0xf9c: bit slot"),
        ("""    u32 removeInstead;              /* 0x10d8: which cards are removed from play instead of going to the grave */
    int fieldSpell;                 /* 0x10dc: id of the field spell in force, 0 for none */
    int over;                       /* 0x10e0 */
""", """    int fieldSpell;                 /* 0xfa0: id of the field spell in force, 0 for none */
    int over;                       /* 0xfa4 */
"""),
        ("/* 0x10e4: by index", "/* 0xfa8: by index"), ("/* 0x14e4 */", "/* 0x11a8 */"), ("/* 0x1ce4 */", "/* 0x19a8 */"),
        ("/* 0x1ce8 */", "/* 0x19ac */"), ("/* 0x1cec */", "/* 0x19b0 */"), ("/* 0x1cf0: turns", "/* 0x19b4: turns"),
        ("    int timeUpTurn;                 /* 0x1cf4: turnCount when the time ran out, 0xffff before */\n", ""),
        ("/* 0x1cf8 */\n    int savedPhase;                 /* 0x1cfc: phase that Last Turn came in */\n", "/* 0x19b8 */\n"),
        ("/* 0x1d00 */", "/* 0x19bc */"), ("/* 0x1d04: 3", "/* 0x19c0: 3"), ("/* 0x1d08: id", "/* 0x19c4: id"),
        ("/* 0x1d0c: one", "/* 0x19c8: one"),
        ("    int linkEnded;                  /* 0x1d10 */\n", "    int unk19cc;\n    int linkEnded;                  /* 0x19d0 */\n"),
        *((f"/* {a:#x}{e}", f"/* {a - 0x340:#x}{e}") for a, e in (
            (0x1D14, ": nothing"), (0x1D18, ": index"), (0x1D1C, ": index"), (0x1D20, ": state"), (0x1D28, ": place"), (0x1D2C, ": index"),
            (0x1D30, ": state"), (0x1D34, ": no"), (0x1D38, ": state"), (0x1D3C, ": a command"), (0x1D40, ": stops"), (0x1D44, ": what"))),
        # Func 0222c098 notes a picked card, 0222c508 to 0222c608 start a selection, Ov020_IsTargetPicked asks for the result.
        ("""    int selectionKind;              /* 0x1d48:""", """    int selectedId;                 /* 0x1a08: card that was picked */
    int selectedCopy;               /* 0x1a0c: its index * 2 + player */
    int selectionKind;              /* 0x1a10:"""),
        ("/* 0x1d4c */", "/* 0x1a14 */"), ("/* 0x1d50: a card", "/* 0x1a18: a card"), ("/* 0x1d54: selected", "/* 0x1a1c: selected"),
        ("    int selectionCard;              /* 0x1d58: id of the card that asks for it, or a small number */\n    int selectedId;                 /* 0x1d5c: card that was picked */\n"
         "    int selectedCopy;               /* 0x1d60: its index * 2 + player */\n", ""),
        *((f"/* {a:#x}{e}", f"/* {a - 0x344:#x}{e}") for a, e in (
            (0x1D64, ": 11"), (0x1D68, " */"), (0x1D6C, ": who"), (0x1D70, ": whose"), (0x1D74, ": under"), (0x1D78, ": place"),
            (0x1D7C, ": slot"), (0x1D84, ": function"), (0x1D88, ": state"), (0x1D8C, ": 2"), (0x1D90, " */"), (0x1D94, ": who"),
            (0x1D98, ": 1"), (0x1D9C, " */"), (0x1DA0, ": the"), (0x1DB0, ": the"))),
        ("/* 0x1dc0 bytes */", "/* 0x1a7c bytes */")),
    H + "effect.h": fields(
        ("""        u32 copy : 9;
        u32 controller : 1;""", """        u32 copy : 8;
        u32 controller : 1;"""),
        ("        u32 pad24 : 8;", "        u32 pad23 : 9;"),
        ("""        u32 copy : 9;
        u32 handPlayer : 1;
        u32 bit10 : 1;""", """        u32 copy : 8;
        u32 handPlayer : 1;
        u32 bit9 : 1;"""),
        ("        u32 destination : 4;\n        u32 : 16;", "        u32 destination : 4;\n        u32 : 17;"),
        ("struct { u32 : 9, player : 1, : 22; };", "struct { u32 : 8, player : 1, : 23; };"),
        ("""    u32 copy : 9;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;""", """    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;"""),
        ("repeats count as one tribute */\n    u32 : 12;", "repeats count as one tribute */\n    u32 : 13;"),
        ("""        u32 copy : 9;
        u32 player : 1;
        u32 slot : 4;
        u32 : 2;
        u32 bit16 : 1;
        u32 : 15;""", """        u32 copy : 8;
        u32 player : 1;
        u32 slot : 4;
        u32 : 2;
        u32 bit15 : 1;
        u32 : 16;"""),
        ("struct { u32 : 10, bit10 : 1, : 21; };", "struct { u32 : 9, bit9 : 1, : 22; };"),
        ("struct { u32 copy : 9, player : 1, hasReason : 1, : 21; } draw;", "struct { u32 copy : 8, player : 1, hasReason : 1, : 22; } draw;"),
        ("u16 player : 1, slot : 4, copy : 9, state : 2;", "u16 player : 1, slot : 4, copy : 8, state : 2;"),
        ("""            u16 sendToGrave : 1;
            u16 trapsProtected : 1;
            u16 modifiedByReply : 1;
            u16 copy : 9;
            u16 unk15 : 1;
""", """            u16 sendToGrave : 1;
            u16 trapsProtected : 1;
            u16 copy : 8;
            u16 targetCount : 3;
"""),
        ("""        struct { u16 targetCount : 8, choiceCount : 8; };
""", """        struct { u16 choiceCount : 3, : 13; };
"""),
        ("        u16 targets[5];             /* Further targets use the shared ring at 022ce720. */\n", "        u16 targets[5];\n"),
        ("""            u32 eventCopy : 9;
            u32 eventPlayer : 1;
            u32 eventSlot : 4;
            u32 valueBit14 : 1;
            u32 valueBit15 : 1;
            u32 : 1;
            u32 valueBit17 : 1;
            u32 valueBit18 : 1;
            u32 valueBits19_22 : 4;
            u32 : 9;""", """            u32 eventCopy : 8;
            u32 eventPlayer : 1;
            u32 eventSlot : 4;
            u32 valueBit13 : 1;
            u32 valueBit14 : 1;
            u32 : 1;
            u32 valueBit16 : 1;
            u32 valueBit17 : 1;
            u32 valueBits18_21 : 4;
            u32 : 10;"""),
        ("""            u32 : 11;
            u32 valueBit11 : 1;
            u32 : 6;
            u32 valueBits18_19 : 2;
            u32 : 1;
            u32 valueBit21 : 1;
            u32 : 10;""", """            u32 : 10;
            u32 valueBit10 : 1;
            u32 : 6;
            u32 valueBits17_18 : 2;
            u32 : 1;
            u32 valueBit20 : 1;
            u32 : 11;""")),
    H + "chain_state.h": fields(
        ("""    int count;                      /* 0x480: links remaining */
    int current;
    union {
        int scan;                   /* 0x488: next link to show while building */
        int chainLength;            /* saved before resolution consumes the links */
    };
""", "    int count;                      /* 0x480: links remaining */\n"),
        ("/* 0x300: separately addressed at 022ce588 */", "/* 0x300 */"),
        ("/* 0x494: next place to write in extraTargets */\n    };\n    union { u16 extraTargets[128], copies[128]; }; /* 0x498 */\n    int building;                   /* 0x598 */",
         "\n    };\n    int building;                   /* 0x490 */"),
        ("/* 0x5a8: zero", "/* 0x4a0: zero"),
        ("    int recheckingSlot;             /* 0x5c0 */\n    union {\n        char pad5c4[8];\n        struct { int ignoreSpellTrapImmunity, blockSpecialSummon; };\n    };\n",
         "    int unk4b8;\n    int recheckingSlot;             /* 0x4bc */\n"),
        ("/* 0x5cc: nested", "/* 0x4c0: nested"), ("/* 0x5dc */", "/* 0x4d0 */"), ("/* 0x5fc */", "/* 0x4f0 */"),
        ("/* 0x67c */", "/* 0x570 */"), ("/* 0x69c */", "/* 0x590 */"), ("int unk690;", "int unk584;"),
        ("""    /* Step 0x64 reuses the match count and material codes for attack and slot indices. */
    union { int summonValue6a8, ambiguousMatches, totalAttack; };
""", ""), ("summonValue6a4", "summonValue598"), ("/* 0x6c8 bytes, cleared", "/* 0x5b8 bytes, cleared")),
    H + "field.h": fields(
        ("""    SLOT_ATTACK_USED = 0x400000,
    SLOT_SECOND_ATTACK_USED = 0x800000,
    SLOT_POSITION_CHANGE_BLOCKED = 0x200000,
    SLOT_SET_THIS_TURN = 0x100000
""", """    SLOT_ATTACK_USED = 0x200000,
    SLOT_SECOND_ATTACK_USED = 0x400000,
    SLOT_POSITION_CHANGE_BLOCKED = 0x100000,
    SLOT_SET_THIS_TURN = 0x80000
"""),
        ("#define PLAYER_SUMMON_USED_BIT 17", "#define PLAYER_SUMMON_USED_BIT 16"),
        ("#define SLOT(p, s) (DUEL.players[(p) & 1].slots[s])", "#define SLOT(p, s) (*Ov002_GetSlot(p, s))"),
        ("(((face) & ~(((flags) >> 6) & 1)) & ~((((flags) >> 1) | ((flags) >> 2)) & 1))",
         "(((face) & ~(((flags) >> 5) & 1)) & ~(((flags) >> 1) & 1))")),
    H + "battle.h": fields(
        ("""    int baseDefense;
    int atk;                        /* 0x1c */
    int def;                        /* 0x20 */
    int type;                       /* 0x24 */
    int level;                      /* 0x28: stats +0x10 from Ov002_GetSlotLevel */
    int destroy;                    /* 0x2c */
""", """    int baseDefense;
    int destroy;                    /* 0x1c */
"""),
        ("/* 0x38 bytes */", "/* 0x28 bytes */"),
        ("""    int packed;                     /* 0x28: the attacking copy, index * 2 + player */
    Ov002BattleCard sides[2];       /* 0x2c */
    Ov002BattleDamage damage[2];    /* 0x9c */
    Ov002Slot savedSlots[2];        /* 0xc4:""", """    Ov002BattleCard sides[2];       /* 0x28 */
    Ov002BattleDamage damage[2];    /* 0x78 */
    Ov002Slot savedSlots[2];        /* 0xa0:"""),
        ("/* 0xec */", "/* 0xd0 */"), ("/* 0x130 bytes */", "/* 0x114 bytes */"),
        ("        u32 copy : 9;\n", "        u32 copy : 8;\n"), ("u32 unk16 : 1;\n        u32 unk17 : 1;\n        u32 pad18 : 14;",
                                                           "u32 unk15 : 1;\n        u32 unk16 : 1;\n        u32 pad17 : 15;"),
        ("clears all 0x130 bytes", "clears all 0x114 bytes")),
}
LAYOUT |= {
    H + "turn_view.h": fields(
        ("    char pad0[0xd0];\n    u32 flags;\n    u32 leavingSlots;               /* 0xd4: DUEL.leavingSlots */\n    char padd8[8];\n    int over;\n"
         "    char pade4[0xc00];\n", "    char pad0[0x9a8];\n"),
        ("/* 0xcec */", "/* 0x9b0 */"), ("    int timeUpTurn;\n", ""), ("    int savedPhase;\n", ""), ("/* 0xd0c */\n", "/* 0x9c8 */\n    int unk9cc;\n"),
        ("/* 0xd8c */", "/* 0xa48 */"),
        ("char padd30[12];", "char pad9f0[12];"),
        ("    union {\n        char padd48[8];\n        struct { int selectionKind, selectionActive; };\n    };\n",
         "    int selectedId, selectedCopy;   /* 0xa08 */\n    int selectionKind, selectionActive;\n"),
        ("    int selectionCard;\n    int selectedId;\n    int selectedCopy;\n", ""),
        ("char padd7c[4];", "char pada38[4];"),
        ("unkd80", "unka3c"), ("char padd88[4];", "char pada44[4];")),
    H + "records.h": fields(
        ("The original treats IDs below 53 as counters and subtracts 54 for a bit index.\n * No meaning is assumed for the gap at 53.",
         "The original treats IDs below 24 as counters and subtracts 25 for a bit index.\n * No meaning is assumed for the gap at 24."),
        ("RECORD_COUNTERS = 53, FIRST_RECORD_BIT = 54", "RECORD_COUNTERS = 24, FIRST_RECORD_BIT = 25")),
    H + "core.h": fields(
        ("    int kind;           /* 0x04 */\n    int attribute;\n    u32 flags;          /* 0x0c */\n    int level;\n    int attack;         /* 0x14 */\n"
         "    int defense;        /* 0x18 */\n    int baseAttack;     /* 0x1c */\n    int baseDefense;    /* 0x20 */\n    int mask24;\n    int mask28;\n",
         "    int unk04[3];\n    int attack;         /* 0x10 */\n    int defense;        /* 0x14 */\n")),
    "libs/nitro/include/nitro/os_thread_queue.h": fields(
        ("/* Threads that wait for something, 8 bytes. Evidence: OSi_RemoveSpecifiedLinkFromQueue unlinks from\n * both ends. */\n",
         "/* Threads that wait for something: one bit for each thread's id. Evidence: OS_SleepThread sets the bit,\n"
         " * OS_WakeupThread wakes every thread whose bit is set. */\n"),
        ("    OSThread *head;\n    OSThread *tail;\n", "    u16 waiting;\n"),
        ("#define NITRO_OS_THREAD_QUEUE_H_\n", "#define NITRO_OS_THREAD_QUEUE_H_\n\n#include <nitro/types.h>\n")),
    "libs/nitro/include/nitro/os_thread.h": fields(
        ("/* 0x08: the owner, NULL when free */", "/* 0x04: the owner, NULL when free */"), ("/* 0x0c: how often the owner", "/* 0x08: how often the owner"),
        ("    OSMutex *next;         /* 0x10: in the owner's list */\n    OSMutex *prev;         /* 0x14 */\n",
         "    OSMutex *prev;         /* 0x0c: in the owner's list */\n    OSMutex *next;         /* 0x10 */\n"), ("0x18 bytes: gSoundStreamMutex", "0x14 bytes: gSoundStreamMutex"),
        ("    OSThreadQueue *queue; /* 0x78: the queue it waits in */\n    OSThread *prev;       /* 0x7c: in that queue */\n    OSThread *next;       /* 0x80 */\n", ""),
        ("/* 0x84: set by OS_LockMutex", "/* 0x78: set by OS_LockMutex"), ("/* 0x88: the mutexes it holds */", "/* 0x7c: the mutexes it holds */"),
        ("/* 0x90: OS_CreateThread writes", "/* 0x84: OS_CreateThread writes"), ("/* 0x94 */", "/* 0x88 */"),
        ("    OSThread *current; /* 0x04 */\n    OSThread *list;    /* 0x08: the first that can run is next, OS_SelectThread */\n",
         "    u32 unk04;\n    OSThread *current; /* 0x08 */\n    OSThread *list;    /* 0x0c: the first that can run is next, OS_SelectThread */\n")),
    "libs/nitro/include/nitro/fs_archive.h": lambda t: re.sub(
        r"\+0x([1-5][0-9a-f])", lambda m: f"+0x{(int(m[1], 16) - 12 if int(m[1], 16) > 0x14 else 0xe):02x}", t).replace("0x5c (92) bytes", "0x50 (80) bytes"),
    "include/game/card_service.h": fields(
        ("/* 0x018: CARD_RESOURCE_... */", "/* 0x014: CARD_RESOURCE_... */"), ("/* 0x01c: these three", "/* 0x018: these three"), ("/* 0x020 */\n    unsigned int remaining;     /* 0x024 */", "/* 0x01c */\n    unsigned int remaining;     /* 0x020 */"),
        ("/* 0x028: above 3", "/* 0x024: above 3"),
        ("    int backupRequest;          /* 0x02c: these three: CARDi_RequestStreamCommand */\n    int backupTries;            /* 0x030 */\n    int backupMode;             /* 0x034 */\n", ""),
        ("/* 0x038 */", "/* 0x028 */"), ("/* 0x03c */", "/* 0x02c */"), ("/* 0x040: what the thread", "/* 0x030: what the thread"),
        ("    OSThread taskThread;        /* 0x044 */\n", "    volatile unsigned int flags; /* 0x034: CARD_FLAG_... */\n    unsigned char taskThread[0x98]; /* 0x038 */\n"),
        ("/* 0x104: woken", "/* 0x0d0: woken"), ("    int taskPriority;           /* 0x108 */\n", ""), ("/* 0x10c: waiting", "/* 0x0d4: waiting"),
        ("    volatile unsigned int flags; /* 0x114: CARD_FLAG_... */\n    int unk118[2];\n    unsigned char buffer[0x100]; /* 0x120: for the backup memory */\n"
         "    unsigned char taskStack[0x400]; /* 0x220 */\n} CardService;                  /* 0x620 bytes */", "} CardService;                  /* what follows is not known yet */")),
    "src/main/FS_InitFile.c": fields(("    self->queue.tail = 0;\n    self->queue.head = self->queue.tail;\n", "    self->queue.waiting = 0;\n")),
    "src/main/FS_InitArchive.legacy.c": fields(
        ("    volatile FSArchive *queues = archive; /* volatile: each tail is read back for the head */\n\n", ""),
        ("    queues->syncQueue.tail = 0;\n    queues->syncQueue.head = queues->syncQueue.tail;\n    queues->waitQueue.tail = 0;\n"
         "    queues->waitQueue.head = queues->waitQueue.tail;\n", "    archive->syncQueue.waiting = 0;\n    archive->waitQueue.waiting = 0;\n")),
    "src/main/OS_InitMutex.c": fields(
        ("    ((volatile OSMutex *)p)->waiting.tail = 0;\n    p->waiting.head = ((volatile OSMutex *)p)->waiting.tail;\n", "    p->waiting.waiting = 0;\n")),
    "src/main/OS_SleepThread.legacy.c": fields(
        ("extern void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *item);\n\n", ""), ("void OS_SleepThread(void *q)", "void OS_SleepThread(OSThreadQueue *q)"),
        ("        item->queue = q;\n        OSi_InsertLinkToQueue(q, item);\n", "        q->waiting |= 1 << item->id;\n")),
    "src/main/OS_WakeupThread.legacy.c": fields(
        ("extern OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue);\n", ""),
        ("    if (c->head != 0) {\n        while (c->head != 0) {\n            OSThread *n = OSi_RemoveLinkFromQueue(c);\n            n->state = 1;\n            n->queue = 0;\n"
         "            n->next = 0;\n            n->prev = n->next;\n        }\n        c->tail = 0;\n        c->head = c->tail;\n",
         "    if (c->waiting != 0) {\n        OSThread *n;\n        for (n = gOsThreadInfo.list; n != 0; n = n->nextInList) {\n"
         "            if (c->waiting & (1 << n->id)) {\n                n->state = OS_THREAD_READY;\n            }\n        }\n        c->waiting = 0;\n")),
    "include/game/sound_archive.h": fields(
        ("unsigned char file[0x48]", "unsigned char file[0x44]"), ("/* 0x7c */", "/* 0x78 */"), ("/* 0x84 */", "/* 0x80 */"), ("/* 0x90 bytes */", "/* 0x8c bytes */")),
    "src/main/FS_ConvertPathToFileID.legacy.c": fields(("char ctx[0x4c]", "char ctx[0x44]")),
    "src/overlay002/Ov002_FindInDeckByName.c": fields(("0x260", "0x298")),
    "src/main/Card_IsFusion.c": fields(("== 3", "== 2")),
    "src/main/Card_IsRitualMonster.c": fields(("== 2", "== 3")),
    "src/main/Card_GetFrame.c": fields(("case 2:  return 3;\n    case 3:  return 3;\n    case 4:  return 2;\n    case 5:  return 2;",
                                         "case 2:  return 2;\n    case 3:  return 2;\n    case 4:  return 3;\n    case 5:  return 3;")),
    "src/overlay002/Ov002_HasChosenSlot.c": fields(
        ("typedef unsigned char u8;\n\n/* Reading targetCount directly drops the halfword load and shifts. */\n"
         "#define TARGET_COUNT(effect) ((int)((u32)(*(u16 *)((char *)(effect) + 6) << 24) >> 24))\n\n", ""), ("TARGET_COUNT(effect)", "effect->choiceCount")),
    "src/overlay002/Ov002_CanActivateLastWill.c": fields((">> 25) & 0x7f", ">> 24) & 0xff")),
    "src/overlay002/Ov002_ShowPrompt.c": fields(("PLAYER_TYPE[player] != 0", "PLAYER_TYPE[player] == COMPUTER_PLAYER")),
    "src/overlay002/Ov002_ListCardsForDeckRitualMonsters.c": fields(("Card_GetFrame(id) == 2", "Card_GetFrame(id) == 3")),
}
SHARED = "include/game/shared_scene.h"
LAYOUT |= {
    # Labels of this game stand at each of these places; the steps of eleven scenes count at 0xb54.
    # The first words are those that the interrupt handler 02006a34 and the main loop 0200683c read and write.
    SHARED: fields(
        ("    int creditsByPassword;          /* the password scene started the credits, they return to it */\n"
         "    int searchPlace;                /* 0x28: where Array_FindSorted stopped, or what it found */\n"
         "    int vblanks;                   /* 0x2c: since the main loop last woke */\n"
         "    int extraFrames;                /* 0x30: to catch up after a slow frame */\n"
         "    int version;                    /* of the game; 0 is the Japanese one */\n    int frame;                      /* 0x38: counts all the time */\n",
         "    int vblanks;                    /* 0x24: since the main loop last woke */\n"
         "    int extraFrames;                /* 0x28: to catch up after a slow frame */\n    int frame;                      /* 0x2c: counts all the time */\n"),
        ("/* 0x40: more of the same */", "/* 0x34: more of the same */"), ("    int unk044; ", "    int unk038; "),
        ("/* 0x48: the map takes the player there */", "/* 0x3c: the map takes the player there */"), ("    char pad04c[0xab4];",
         # Three names of GX without a place here; the union keeps the GX files that use them compiling.
         "    union { char pad040[0xac0]; int version, creditsByPassword, searchPlace; };"),
        ("    Keys keys;                      /* 0xb00 */\n    char padb60[4];\n    int mode;                       /* 0xb64: index in the scene table */\n",
         "    union { Keys keys; char padb00[0x4c]; }; /* 0xb00 */\n    int mode;\n"),
        ("/* 0xb6c: of the scene that runs */", "/* 0xb54: of the scene that runs */"),
        ("/* 0xb7c */", "/* 0xb64 */"), ("/* 0xb88: 0 a", "/* 0xb70: 0 a"), ("/* 0xb8c: the", "/* 0xb74: the"), ("/* 0xb90: in", "/* 0xb78: in"),
        ("/* 0xb94: in", "/* 0xb7c: in"), ("/* 0xb9c: 0", "/* 0xb84: 0"), ("/* 0xba0: of", "/* 0xb88: of"), ("/* 0xba4 */", "/* 0xb8c */"),
        ("    u32 opponentLooks;              /* 0xba8: LOOKS_... */\n    int opponentFriend;             /* 0xbac: the record of a Wi-Fi friend, or -1 */\n"
         "    int timedDuel;                  /* 0xbb0: the duel has a clock */\n    int timeLimit;                  /* 0xbb4: of the duel, in frames; -1: none */\n"
         "    /* 0xbb8: cleared when a duel starts; Ov002_StartScreenCommand sets it for the opponent's\n     * Uria, Hamon or Raviel */\n"
         "    int opponentSummonedUriaHamonOrRaviel;\n",
         # Two of these words exist here, which is not known; the unions keep the GX files that use them compiling.
         "    union {\n        int unkb90[2];\n        struct { u32 opponentLooks; int opponentFriend; };\n        struct { int timedDuel, timeLimit; };\n"
         "        int opponentSummonedUriaHamonOrRaviel;\n    };\n"),
        ("/* 0xbcc: the two", "/* 0xba8: the two"), ("    char names[2][26];", "    char names[2][24];"), ("/* 0xc02 */", "/* 0xbda */"),
        ("    char deckNames[2][26];", "    char deckNames[2][24];"), ("/* 0xc38: the same", "/* 0xc0c: the same"), ("/* 0xc3c: 0 or 1", "/* 0xc10: 0 or 1"),
        ("/* 0xc40: 0 this", "/* 0xc14: 0 this"), ("/* 0xc48: who begins the duel; from 2 on overlay 3 finds out */", "/* 0xc1c: who begins the duel */"),
        ("/* 0xc4c: one per", "/* 0xc20: one per"),
        ("""            char padc4c[0x108];
            int newCards;           /* 0xd54: copies received in a trade */
""", """            char padc20[0xe8];
            int newCards;
"""),
        ("/* 0xe5c: of one", "/* 0xdf0: of one"),
        ("    u16 wifiExperience, experience, points;     /* 0xe68: before a duel, they come back after it */\n    u16 pade6e;\n", "    union {\n        struct { int unkdfc, unke00; };\n        struct { u16 wifiExperience, experience, points, pade6e; };\n    };\n"),
        ("/* 0xe70 bytes */", "/* 0xe04 bytes */")),
    "include/game/keys.h": fields(("    char pad00[0x50];\n", "    char pad00[0x38];\n")),  # the keys take 0x18 bytes less
    "include/game/deck_cards.h": fields(("fusion[31]", "fusion[15]"), ("/* 0x108 bytes */", "/* 0xe8 bytes */")),
    "include/game/script_player.h": fields(
        ("    int options[3];\n    int limits[SCRIPT_TYPES];\n", "    union { int options[2], limits[2]; };\n"), ("/* 0x34 */", "/* 0x14 */"), ("/* 0x30f4 bytes */", "/* 0x30d4 bytes */"),
        ("/* Each callback takes one pointer. The attack scene passes a Script ** and the\n * duel passes an int *, so leave the callback's parameter type open here. */\n", "")),
    H + "duel_info.h": fields(("char pad14[0x210]", "char pad14[0x1d0]"), ("    int winner;\n    int result;\n} Ov002DuelInfo;", "    int winner;                     /* 0x1e4 */\n"
                                "    int result;                     /* 0x1e8 */\n} Ov002DuelInfo;                    /* 0x1ec bytes */")),
    H + "choice_ids.h": fields(
        ("LIST_CAPACITY = 256", "LIST_CAPACITY = 128"), *((f"    {old} = ", f"    MSG_{n:04X} = ") for old, n in (  # these texts are "?" in this game
            ("MSG_CHOOSE_MATERIAL_COUNT", 0xC), ("MSG_VIEW_HAND", 0x106), ("MSG_ASK_SEND", 0x142), ("MSG_MOVE_ZONE", 0x145),
            ("MSG_ACTIVATE_FROM_HAND", 0x148), ("MSG_ACTIVATE_IN_GRAVE", 0x149)))),
    H + "list.h": fields(("hold 256 entries. AddToCardList stops advancing the count at 255.", "hold 128 entries. AddToCardList stops advancing the count at 127.")),
    H + "command.h": fields(("    u16 index : 10;                 /* Copy", "    u16 index : 8;                  /* Copy"), ("move. */\n", "move. */\n    u16 : 2;\n"), ("also labelled at 022cf168", "also labelled at 02281048")),
    H + "duel_tables.h": fields(("/* The label at 0x022cc822 falls on levels[0].exp, two bytes into the first record. */\n", "")),
    H + "card_tables.h": fields(*((f"{name}[{gx}]", f"{name}[{n}]") for name, gx, n in (
        ("gOv002_AreaActions", 27, 11), ("gOv002_CardListHandlers", 391, 186), ("gOv002_AiChainReplyRules", 93, 44), ("gOv002_AiEventReplyCards", 202, 130),
        ("gOv002_AiClosingPlayCards", 87, 43), ("gOv002_AiOpeningPlayRules", 67, 46), ("gOv002_AiCardRules", 276, 97), ("gOv002_AiMainPhaseOneCards", 185, 139),
        ("gOv002_Category0Effects", 812, 574), ("gOv002_Category1EffectRecords", 477, 226), ("gOv002_Category2EffectRecords", 193, 94),
        ("gOv002_PlayerStartedEffects", 224, 107)))),
    "include/game/card_ids.h": fields(("    /* Attacking monsters such as Giant Orc and Dasher must switch to defence. */\n", "    /* Attacking monsters must switch to defence. */\n")),
    "include/game/scene.h": fields(("gSceneModeTargets[58]", "gSceneModeTargets[69]")),
    # The size and the offsets that GX checks here are those of its own save.
    "include/game/save.h": lambda t: re.sub(r"(?m)^CHECK_SAVE_OFFSET.*\n|^#undef CHECK_SAVE_OFFSET\n|^#define CHECK_SAVE_OFFSET.*\n.*\n|^typedef char SaveSizeCheck.*\n", "", t),
    "include/game/fixed_math.h": fields(("gAtanIndexTable[130]", "gAtanIndexTable[128]")),
    "include/game/model_callbacks.h": lambda t: t.replace("Handler_02084dc0", "SbcCommandHandler"),
    "include/game/scene2d.h": lambda t: re.sub(r"\A/\*.*?\*/", "/* game/scene2d.h: what the 2D scenes share: registers, sprites, backgrounds and the functions of main for them. */", t, count=1, flags=re.S),
    "include/game/ov004_core.h": lambda t: re.sub(r"\A/\*.*?\*/", "/* game/ov004_core.h: overlay 4, the wireless scenes for two consoles. */", t, count=1, flags=re.S),
}
LAYOUT[H + "player_fields.h"] = then(LAYOUT.get(H + "player_fields.h", lambda t: t), fields(
    ("extern Ov002PlayerWord gOv002_HandCounts[];\n", "extern Ov002PlayerWord gOv002_HandCounts[];\n/* extraCount and removedCount of the first player */\n"
     "extern Ov002PlayerWord gOv020_ExtraCounts[];\nextern Ov002PlayerWord gOv020_RemovedCounts[];\n")))
LAYOUT[H + "chain_state.h"] = then(LAYOUT[H + "chain_state.h"], fields(
    ("    union { int materialCodes[5], materialBySlot[5]; };\n", "    union { int materialCodes[5], materialBySlot[5]; };\n    int unk5b8;\n"),
    ("/* 0x5b8 bytes, cleared", "/* 0x5bc bytes, cleared")))
# Members that only this game's own functions prove. A GX name in a union stands for a member that is elsewhere here: it
# keeps the GX sources that use it compiling, and goes with the unused members.
LAYOUT[H + "chain_state.h"] = then(LAYOUT[H + "chain_state.h"], fields(
    ("    int building;                   /* 0x490 */\n    int buildState;\n", ""),
    ("        u32 start;  ", "        int unk494;\n        u32 start;  "),
    ("    u32 pendingCount;\n", "    u32 pendingCount;\n    int building;                   /* 0x48c: not 0 while effects join the chain */\n    int buildState;\n"),
    ("    int fusionId;                   /* 0x590 */\n    int fusionCopy;\n    union { int summonValue598; u32 required; };\n",
     "    union { int unk590, fusionCopy; };\n    int fusionId;                   /* 0x594 */\n    union { int materialCount, summonValue598; u32 required; }; /* how many cards the fusion takes */\n"),
    ("    int blockSubstitutes;\n    union { int materialCodes[5], materialBySlot[5]; };\n    int unk5b8;\n",
     "    int blockSubstitutes;           /* 0x5a0: one of the chosen cards already is a substitute */\n"
     "    union { int materialCodes[3], materialBySlot[3]; }; /* 0x5a4: what is still needed */\n"
     "    int chosenCopies[3];            /* 0x5b0: index * 2 + player */\n")))
LAYOUT[H + "duel.h"] = then(LAYOUT[H + "duel.h"], fields(
    ("    int winner;                     /* 0x19bc */\n    int duelKind;                   /* 0x19c0: 3 for a puzzle */\n"
     "    int lethalCard;                 /* 0x19c4: id of the card that took the last life points */\n",
     "    union { int unk19bc, lethalCard; };\n    int winner;                     /* 0x19c0: 1 this player, 2 the other one, 3 nobody */\n"
     "    union { int puzzle, duelKind; }; /* 0x19c4: 1 in a duel from a puzzle script */\n"),
    ("extern Ov002Duel gOv002_Duel;\n", "extern Ov002Duel gOv002_Duel;\nextern Ov002Node data_ov020_022821f4[]; /* gOv002_Duel.nodes */\nextern Ov002CardRecord data_ov020_02281ff4[]; /* gOv002_Duel.records */\n")))
LAYOUT[H + "turn_view.h"] = then(LAYOUT[H + "turn_view.h"], fields(
    ("    int phase;\n", "    u32 phase;\n"),
    ("    int winner;\n    int duelKind;\n    int lethalCard;\n", "    union { int unk9bc, lethalCard; };\n    int winner;                     /* 0x9c0 */\n    union { int puzzle, duelKind; };\n"),
    ("    char pad9f0[12];", "    int battleStepState;            /* 0x9f0 */\n    char pad9f4[8];"), ("    char pada38[4];", "    int actionSlot;                 /* 0xa38 */")))
LAYOUT[H + "player.h"] = then(LAYOUT[H + "player.h"], fields(
    ("    int failedDraw;                 /* 0x020: tried to draw from an empty deck */\n    char pad24[4];\n"
     "    int matchWinCard;               /* 0x028: lethal direct attack, checked for result 8 */\n"
     "    int result;                     /* 0x02c: how the player won */\n",
     "    int failedDraw;                 /* 0x020: tried to draw from an empty deck */\n    int unk24;\n    union { int unk28, matchWinCard; };\n    union { int unk2c, result; };\n")))
# func_0201bafc clears 0x24 bytes, func_0201b54c reads the palette size at 0x1c and func_0201ad74 the area at 0x20 to 0x23.
LAYOUT["include/game/background_load.h"] = fields(
    ("    unsigned int width : 8;                  /* 32, set by GraphicsLoad_Init */\n    unsigned int height : 8;\n    unsigned int : 16;\n", ""),
    ("    int paletteBytes;           /* zero", "    int paletteBytes;           /* 0x1c: zero"), ("/* 0x28 bytes */", "/* 0x24 bytes */"))


def save(t: str) -> str:
    """Scene_Push has the scene stack at 0x548, and eleven files read the language of the name right behind it."""
    old = "        SavedSystem system;         /* 0x00c */\n"
    if old not in t:
        raise ValueError("save.h: no system")
    t = t.replace(old, "        char pad00c[0x4bc];\n")
    at = lambda m: f"/* 0x{int(m[1], 16) - 0x470:x}{m[2]}" if int(m[1], 16) < 0xb00 else f"/*{m[2].removeprefix(':')}"
    old = "        u32 language : 3, duelLayout : 2, : 27;\n"
    if old not in t:
        raise ValueError("save.h: no language")
    t = t.replace(old, "        union {\n            struct { u32 language : 3, duelLayout : 2, : 27; };\n            struct { u32 : 3, unk4_3 : 1, unk4_4 : 1, : 27; };\n        };\n")
    t = t.replace("u8 nameLanguage : 3, : 5;", "u8 nameLanguage : 3, unk5cc_3 : 3, : 2;")
    head, tail = t.split("SceneStack sceneStack;", 1)
    tail = re.sub(r" */\* *\*/", "", re.sub(r"/\* 0x([0-9a-f]{3,4})\b(:?)", at, tail))
    tail = re.sub(r"/\* Check the structured view.*?#undef CHECK_SAVE_OFFSET\n", "", tail.replace("    };\n} Save;", "        SavedSystem system;\n    };\n} Save;"), flags=re.S)
    return head + "SceneStack sceneStack;" + tail.replace("typedef char SaveSizeCheck[sizeof(Save) == 0x1b0c ? 1 : -1];\n", "").replace("} Save;                             /* bytes */\n",
                                                                       "} Save; /* 0xc94 bytes: func_020081c4 clears that many */\n#define SAVE_OFFSET(member) ((u32)&((Save *)0)->member)\n")


LAYOUT["include/game/save.h"] = save
LAYOUT["include/game/ov000_story.h"] = then(LAYOUT.get("include/game/ov000_story.h", lambda t: t), fields(  # as Ov000_UpdateScreens reads them
    ("    u32 blendFirst : 7, blendSecond : 7;    /* planes */\n    u32 blendChanged : 1;\n"
     "    u32 weightsChanged : 1;         /* set and cleared, never read */\n    u32 firstWeight : 5, secondWeight : 5, : 6;\n",
     "    u32 blendFirst : 8, blendSecond : 8;    /* planes */\n    u32 blendChanged : 1;\n    u32 firstWeight : 5, secondWeight : 5, : 5;\n"),
    ("    u32 wholeScreen : 1;            /* bright: all planes */\n", ""), ("    u32 : 10;\n    u32 planes : 8", "    u32 : 11;\n    u32 planes : 8"),
    ("} Script;", "} StoryScript;"), ("extern Script gOv000_Script;", "extern StoryScript gOv000_Script;")))  # Script is the record of script_player.h


A = "src/overlay000/Ov000_"  # without the members that this game does not have
LAYOUT[A + "AddBrightPlanes.c"] = fields(
    ("    if (all == PLANES_AND_BACKDROP) {\n        gOv000_Screens.states[screen].wholeScreen = 1;\n    }\n", ""))
LAYOUT[A + "RemoveBrightPlanes.c"] = fields(
    ("    if (rest != PLANES_AND_BACKDROP) {\n        gOv000_Screens.states[screen].wholeScreen = 0;\n    }\n", ""))
LAYOUT[A + "SetBlendWeights.c"] = fields(("    gOv000_Screens.states[screen].weightsChanged = 1;\n", ""))


MESSAGES = {"MSG_CHOOSE_MATERIAL_COUNT": "MSG_000C", "MSG_VIEW_HAND": "MSG_0106", "MSG_ASK_SEND": "MSG_0142", "MSG_MOVE_ZONE": "MSG_0145",
            "MSG_ACTIVATE_FROM_HAND": "MSG_0148", "MSG_ACTIVATE_IN_GRAVE": "MSG_0149"}


def duel_file(rel: str, t: str) -> str:
    t = re.sub(r"\bMSG_\w+", lambda m: MESSAGES.get(m[0], m[0]), t)
    return slot_calls(rel, duel_numbers(rel, t))


def shared_words(rel: str, t: str) -> str:
    """Three words of gSharedState without a real name; the number is where they are."""
    t = t.replace("gSharedState.unk044", "gSharedState.unk038")
    return re.sub(r"\bunkb(68|74|78)\b", lambda m: f"unkb{int(m[1], 16) - 0x18:02x}", t) if "gSharedState" in t else t


RULES = {"src/overlay002/": duel_file, "src/": shared_words, "include/game/shared_scene.h": shared_words}
NEW = {"Ov002_GetSlot": ("ov020", 0x021CA8B8), "Ov002_GetCopyCardId": ("ov020", 0x021BDBE4)}
