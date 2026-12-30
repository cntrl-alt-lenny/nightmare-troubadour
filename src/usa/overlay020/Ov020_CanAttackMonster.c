#include "../game/ov020_attack.h"
#include "../game/ov020_player.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int func_ov020_021bad8c(int player, int slot, int sourceId);
extern int Ov020_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
extern int func_ov020_021baa28(int player, int sourceId);
extern int func_ov020_021badbc(int player, int slot, int sourceId);
extern int func_ov020_021bac78(int player, int slot, int sourceId, int sourcePlayer);
extern int func_ov020_021c208c(int player, int type, int exceptSlot);
extern int Card_IsArchfiend(int id);
extern int Card_IsMonster(int id);
extern int func_ov020_021c250c(int player, int cardId);
extern int func_ov020_021c1034(int player);
extern int Card_IsToon(int id);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_021c0cdc(int cardId);
extern int func_ov020_021c4b94(int a, int b);
extern int func_ov020_021c26c0(int player, int cardId, int exceptSlot);
extern int Ov020_CountFaceUpCardsOf(int player, int id);

int Ov020_CanAttackMonster(
        int player, int slot, int targetPlayer, int targetSlot, int checkRestrictions) {
    int i;
    int id;
    int targetId;
    int count;

    id = Ov020_GetSlot(player, slot)->card.id;
    targetId = Ov020_GetSlot(targetPlayer, targetSlot)->card.id;
    if (targetId == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x15ff) != 0) {
        if (Ov020_GetSlotEffectValue(1 - player, 11, 0x15ff) == 0) {
            return 0;
        }
        if (Ov020_SlotHasEffectValue(targetPlayer, targetSlot, 0x15ff, 0) != 0) {
            return 0;
        }
    }
    if (func_ov020_021bad8c(player, slot, 0x1561) != 0) {
        return 0;
    }
    if (func_ov020_021bad8c(player, slot, 0x1852) != 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x17fd) != 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x1669) != 0) {
        return Ov020_SlotHasEffect(targetPlayer, targetSlot, 0x1669);
    }
    if (Ov020_IsUnaffectedBySpell(player, slot, 1) == 0) {
        if (func_ov020_021baa28(targetPlayer, 0x1318) > 0) {
            return func_ov020_021badbc(targetPlayer, targetSlot, 0x1318);
        }
    }
    count = 0;
    for (i = 0; i <= 4; i++) {
        if (Ov020_GetSlot(targetPlayer, i)->card.id == 0) {
            continue;
        }
        if (Ov020_SlotHasEffect(targetPlayer, i, 0x17fc) != 0) {
            if (i == targetSlot) {
                return 1;
            }
            count++;
        }
    }
    if (count != 0) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (i == targetSlot || Ov020_GetSlot(targetPlayer, i)->card.id == 0) {
            continue;
        }
        if (func_ov020_021bac78(targetPlayer, i, 0x15ea, targetPlayer) != 0) {
            return 0;
        }
    }
    if (~((Ov020_GetSlot(targetPlayer, targetSlot)->flags >> 1) & 1) &
            (Ov020_GetSlot(targetPlayer, targetSlot)->faceUp &
             ~((Ov020_GetSlot(targetPlayer, targetSlot)->flags >> 5) & 1))) {
        switch (targetId) {
        case 0x1755:
            if (func_ov020_021c208c(targetPlayer, 3, targetSlot) != 0) {
                return 0;
            }
            break;
        case 0x1756:
            if (func_ov020_021c208c(targetPlayer, 4, targetSlot) != 0) {
                return 0;
            }
            break;
        }
    }
    if (Ov020_GetSlot(targetPlayer, targetSlot)->faceUp != 0
            && Card_IsArchfiend(targetId) != 0
            && Card_IsMonster(targetId) != 0
            && targetId != 0x168c
            && func_ov020_021c250c(targetPlayer, 0x168c) != 0) {
        return 0;
    }
    if (checkRestrictions != 0) {
        if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                (Ov020_GetSlot(player, slot)->faceUp &
                 ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
            switch (id) {
            case 0x127d:
            case 0x127e:
            case 0x127f:
            case 0x12a5:
            case 0x154a:
                if (func_ov020_021c1034(targetPlayer) != 0 &&
                        (Ov020_GetSlot(targetPlayer, targetSlot)->faceUp == 0 ||
                         Card_IsToon(targetId) == 0)) {
                    return 0;
                }
                break;
            }
        }
        if (~((Ov020_GetSlot(targetPlayer, targetSlot)->flags >> 1) & 1) &
                (Ov020_GetSlot(targetPlayer, targetSlot)->faceUp &
                 ~((Ov020_GetSlot(targetPlayer, targetSlot)->flags >> 5) & 1))) {
            switch (targetId) {
            case 0x1399:
                if (Ov020_CountMonsters(targetPlayer) > 1) {
                    return 0;
                }
                break;
            case 0x13cd:
                if (func_ov020_021c0cdc(0x10f4) != 0) {
                    return 0;
                }
                break;
            }
        }
        if (Ov020_GetSlot(targetPlayer, targetSlot)->faceUp != 0) {
            switch (func_ov020_021c4b94(targetPlayer, targetSlot)) {
            case 0x12:
                if (func_ov020_021c26c0(targetPlayer, 0x16ed, targetSlot) != 0) {
                    return 0;
                }
                break;
            case 0xf:
                if (func_ov020_021c26c0(targetPlayer, 0x14c6, targetSlot) != 0) {
                    return 0;
                }
                break;
            }
        }
        if (func_ov020_021c250c(targetPlayer, 0x1777) != 0
                && Ov020_CountFaceUpCardsOf(targetPlayer, 0x1770) != 0) {
            if (Ov020_GetSlot(targetPlayer, targetSlot)->faceUp == 0) {
                return 0;
            }
            if (targetId != 0x1770) {
                return 0;
            }
        }
        if (Ov020_SlotHasEffect(player, 11, 0x14d4) != 0
                && Ov020_GetSlot(targetPlayer, targetSlot)->faceUp == 0) {
            return 0;
        }
    }
    return 1;
}
