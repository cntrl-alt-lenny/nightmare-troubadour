#include "game/ov020_shared.h"
#include "game/ov020_player.h"
#include "game/ov020_core.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u8 pad4[0xc];
    u16 unk10;
    u8 pad12[2];
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_Player gOv020_Duel_DeckCount[];
extern UnkPlayer gOv020_Duel[];

extern int Ov020_IsSlotProhibited(int player, int slot);
extern int func_ov020_021c4294(int player, int cardId, int limit);
extern int func_ov020_021bce40(int player, int slot, int sourceId);
extern int func_ov020_021c44b4(int cardId, int player, int slot);
extern int func_ov020_021bce70(int player, int slot, int sourceId);
extern int func_ov020_021c41c8(int player, int cardId, int minimum);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int func_ov020_021c10c0(int player);
extern int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int func_ov020_021c45c8(int player, int cardId);
extern int func_ov020_021c25d4(int arg);
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);

int func_ov020_021c1980(int player, int slot, int declaring) {
    int stats[7];
    int value;
    u32 level;
    int unkFlag;
    u32 cardId;
    int type;
    u32 attack;
    int cost;
    int flags;

    cardId = ((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->id;
    flags = func_ov020_021c0448(player, slot);
    unkFlag = ((((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->unk14 >> 5) & 1) == 0;

    if ((((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->unk14 >> 23) & 1) {
        goto refuse;
    }
    if (Ov020_IsSlotProhibited(player, slot) != 0) {
        if (player == gOv020_DuelInfo.unk4) {
            data_ov020_0228204c.actionBlockReason = 0x10;
        }
        return 0;
    }

    Ov020_ComputeCardStats(player, slot, (Ov020CardStats *)stats);
    type = stats[1];
    level = stats[3];
    attack = stats[4];

    if ((flags & 1) == 0 && func_ov020_021c4294(player, 0x1400, 2) != 0) {
        goto refuse;
    }
    flags &= 2;
    if (flags == 0 && func_ov020_021c4294(1 - player, 0x1400, 2) != 0) {
        goto refuse;
    }
    if (func_ov020_021bce40(player, slot, 0x149d) != 0) {
        goto refuse;
    }
    if (func_ov020_021bce40(player, slot, 0x13f3) != 0) {
        goto refuse;
    }
    if (func_ov020_021bce40(player, slot, 0x1842) != 0) {
        goto refuse;
    }
    if (func_ov020_021c44b4(0x14a1, player, slot) != 0) {
        if ((((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->unk14 >> 16) & 1) {
            goto refuse;
        }
        if ((((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->unk14 >> 17) & 1) {
            goto refuse;
        }
    }
    if (func_ov020_021bce70(player, slot, 0x1103) != 0) {
        goto refuse;
    }
    if (func_ov020_021bce70(player, slot, 0x1243) != 0) {
        goto refuse;
    }
    if (func_ov020_021bce70(player, slot, 0x14b2) != 0) {
        goto refuse;
    }
    if (func_ov020_021c41c8(1 - player, 0x1766, attack) != 0) {
        goto refuse;
    }
    if (func_ov020_021bce70(player, slot, 0x1280) != 0) {
        goto refuse;
    }
    if (func_ov020_021bce70(player, slot, 0x128a) != 0) {
        goto refuse;
    }
    if (level >= 4 && Ov020_CountActiveCards(0x140e) != 0) {
        goto refuse;
    }
    if (Ov020_CountActiveCards(0x1284) - (cardId == 0x1284) > 0) {
        goto refuse;
    }
    if (Ov020_SlotHasEffect(player, slot, 0x1208) != 0) {
        goto refuse;
    }
    if (Ov020_SlotHasEffect(player, slot, 0x15ed) != 0) {
        goto refuse;
    }
    if (Ov020_SlotHasEffect(player, slot, 0x14f7) != 0) {
        goto refuse;
    }
    if (func_ov020_021bce70(player, slot, 0x1743) != 0) {
        goto refuse;
    }
    if (Ov020_SlotHasEffectValue(player, slot, 0x1819, 0) != 0) {
        goto refuse;
    }
    if (Ov020_SlotHasEffectValue(player, slot, 0x1890, 1) != 0) {
        goto refuse;
    }
    if (Ov020_CountActiveCards(0x1469) != 0) {
        value = Ov020_GetSlotEffectValue(player, 11, 0x1469);
        if (value >= 0 && value != ((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->copyLow
                                       + ((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->copyHigh * 2) {
            goto refuse;
        }
    }
    if (Ov020_SlotHasEffect(player, 11, 0x15ff) != 0
        && Ov020_SlotHasEffect(player, slot, 0x15ff) == 0) {
        goto refuse;
    }

    switch (cardId) {
    case 0x1636:
    case 0x1639:
        goto refuse;
    case 0xfa6:
    case 0xfa7:
        if (Ov020_SlotHasEffect(player, slot, 0x175b) == 0
            && Ov020_SlotHasEffect(player, 11, 0x175b) != 0) {
            goto refuse;
        }
        if (Ov020_SlotHasEffect(player, 11, 0x15e0) != 0) {
            goto refuse;
        }
        break;
    case 0xff8:
        if (Ov020_SlotHasEffect(player, 11, 0x17f6) != 0) {
            goto refuse;
        }
        break;
    case 0x16c9:
    case 0x16cb:
        if (Ov020_SlotHasEffect(player, slot, 0xfb6) != 0) {
            goto refuse;
        }
        break;
    }

    if (func_ov020_021c10c0(1 - player) == 0
        && Ov020_CanAttackDirectlyWithoutBlockers(player, slot) == 0) {
        goto refuse;
    }

    if (declaring != 0) {
        if (flags == 0 && func_ov020_021c4294(1 - player, 0x1102, 3) != 0) {
            goto refuse;
        }
        if (type != 7 && func_ov020_021bce40(player, slot, 0x130e) != 0) {
            goto refuse;
        }
        if (attack >= 1500 && func_ov020_021c44b4(0x134a, player, slot) != 0) {
            goto refuse;
        }
        if (type == 10 && flags == 0 && func_ov020_021c45c8(1 - player, 0x12e0) != 0) {
            goto refuse;
        }
        if (Ov020_SlotHasEffect(player, slot, 0x12d1) != 0) {
            goto refuse;
        }
        if (func_ov020_021c44b4(0x14d1, player, slot) != 0
            && (((((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->unk14 >> 16) & 1)
                || ((((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->unk14 >> 17) & 1))) {
            if (type == ((Unk_021ca8b8 *)Ov020_GetSlot(player, 10))->unk10) {
                goto refuse;
            }
            if (type == ((Unk_021ca8b8 *)Ov020_GetSlot(1 - player, 10))->unk10) {
                goto refuse;
            }
        }
        if (func_ov020_021c25d4(type) != 0) {
            goto refuse;
        }
        if (attack >= 1900 && Ov020_CountActiveCards(0x1523) != 0) {
            goto refuse;
        }
        if (Ov020_SlotHasEffect(player, slot, 0x182c) != 0) {
            goto refuse;
        }
        if (Ov020_SlotHasEffect(player, 11, 0x1886) != 0) {
            goto refuse;
        }
        if (cardId == 0x180d) {
            goto refuse;
        }
    }

    if (declaring != 0) {
        cost = 0;
        if (unkFlag != 0) {
            switch (cardId) {
            case 0x11cd:
                cost = 1000;
                break;
            case 0x127d:
            case 0x127e:
            case 0x127f:
            case 0x12a5:
                cost = 500;
                break;
            case 0x128f:
            case 0x12a0:
                if (Ov020_CountTributableMonstersExcept(player, (u16)((u8)player | ((u8)slot << 8))) == 0) {
                    return 0;
                }
                break;
            }
        }
        if (flags == 0
            && gOv020_Duel_DeckCount[player & 1].unk0 < func_ov020_021c45c8(1 - player, 0x131d)) {
            goto refuse;
        }
        cost += func_ov020_021c44b4(0x1320, player, slot) * 500;
        if (gOv020_Duel[player & 1].unk0 <= cost) {
            goto refuse;
        }
    }
    return 1;

refuse: /* Report the common attack refusal once, leaving the special reasons intact. */
    if (player == gOv020_DuelInfo.unk4) {
        data_ov020_0228204c.actionBlockReason = 0x13;
    }
    return 0;
}
