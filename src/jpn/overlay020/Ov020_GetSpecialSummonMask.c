#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_GetCopyCardId(int copy);
extern int Card_IsMonster(int id);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_PassesCardBanAndLifePointChecks(int player, int cardId);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c1c68(int player);
extern int func_ov020_0223b670(int player, int id);
extern int func_ov020_021bbc74(int player, int copy);
extern int func_ov020_0223b5d0(int player, int id);
extern int func_ov020_0223b474(int player);
extern int func_ov020_0223b308(int player);
extern int func_ov020_0223ad94(int player, int card);
extern int func_ov020_0223ac68(int player, int card);
extern int Ov020_HasTributesForCard5097(int player);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int func_ov020_0223b1ac(int player);
extern int func_ov020_0223b038(int player, int cardId);
extern int Ov020_HasFaceUpToonWorld(int arg);
extern int func_ov020_021c3e78(int player, int copy);
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
extern int func_ov020_0223abdc(int player, int a);

int Ov020_GetSpecialSummonMask(int player, int copy) {
    int id;
    int flags;

    id = Ov020_GetCopyCardId(copy);
    flags = 0;
    if (id == 0) {
        return flags;
    }
    if (Card_IsMonster(id) == 0) {
        return flags;
    }
    if (Ov020_IsCardProhibited(id, -1) != 0) {
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0227f9cc.actionBlockReason = 0x10;
        }
        return 0;
    }
    if (Ov020_CanSpecialSummon(player) == 0) {
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0227f9cc.actionBlockReason = 0x11;
        }
        return 0;
    }

    switch (id) {
    case 0x112e:
    case 0x128c:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
        if (data_ov020_0227f9cc.phase != 2 && data_ov020_0227f9cc.phase != 4) {
            return 0;
        }
        if (data_ov020_0227f9cc.turnPlayer != player) {
            return 0;
        }
        break;
    default:
        if (Ov020_PassesCardBanAndLifePointChecks(player, id) == 0) {
            if (player == gOv020_DuelInfo.localPlayer) {
                data_ov020_0227f9cc.actionBlockReason = 0x17;
            }
            return 0;
        }
        break;
    }

    switch (id) {
    case 0x1488:
        if (Ov020_CountFreeMonsterZones(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x1299:
        if (Ov020_CountFreeMonsterZones(player) != 0) {
            if (func_ov020_021c1c68(player) + 1 < func_ov020_021c1c68(1 - player)) {
                flags |= 4;
            }
        }
        break;
    case 0xfde:
    case 0xfdf:
    case 0xfe9:
        if (func_ov020_0223b670(player, id) != 0) {
            flags |= 4;
        }
        break;
    case 0x112e:
    case 0x128c:
        if (func_ov020_021bbc74(player, copy) >= 0) {
            if (func_ov020_0223b5d0(player, id) != 0) {
                flags |= 4;
            }
        }
        break;
    case 0x111c:
        if (func_ov020_0223b474(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x138a:
        if (func_ov020_0223b308(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x1466:
    case 0x1483:
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case 0x16c5:
    case 0x16c6:
    case 0x16c7:
    case 0x16c8:
        if (func_ov020_0223ad94(player, (u16)id) != 0) {
            flags |= 4;
        }
        break;
    case 0x16c9:
    case 0x16cb:
    case 0x16e4:
        if (func_ov020_0223ac68(player, (u16)id) != 0) {
            flags |= 4;
        }
        break;
    case 0x13e9:
        if (Ov020_HasTributesForCard5097(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x14fc:
        if (Ov020_CountFreeMonsterZones(player) != 0) {
            if (Ov020_CountFaceUpCardsOf(player, 0x1414) != 0) {
                flags |= 4;
            }
        }
        break;
    case 0x1578:
        if (func_ov020_0223b1ac(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
        if (func_ov020_0223b038(player, id) != 0) {
            flags |= 4;
        }
        break;
    case 0x127d:
    case 0x127e:
    case 0x127f:
    case 0x12a5:
    case 0x154a:
        if (Ov020_HasFaceUpToonWorld(player) == 0) {
            return 0;
        }
        switch (func_ov020_021c3e78(player, copy)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            if (Ov020_CountFreeMonsterZones(player) == 0) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227f9cc.actionBlockReason = 0xb;
                }
            } else {
                flags |= 4;
            }
            break;
        case 5:
        case 6:
            if (Ov020_CountTributableMonstersExcept(player, -1) < 1) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227f9cc.actionBlockReason = 0;
                }
            } else if (func_ov020_0223abdc(player, 1) == 0) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227f9cc.actionBlockReason = 0xb;
                }
            } else {
                flags |= 4;
            }
            break;
        default:
            if (Ov020_CountTributableMonstersExcept(player, -1) < 2) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227f9cc.actionBlockReason = 0;
                }
            } else if (func_ov020_0223abdc(player, 1) == 0) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227f9cc.actionBlockReason = 0xb;
                }
            } else {
                flags |= 4;
            }
            break;
        }
        break;
    }
    return flags;
}
