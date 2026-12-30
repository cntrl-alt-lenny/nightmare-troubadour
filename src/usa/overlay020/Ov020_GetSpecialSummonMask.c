#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_GetCopyCardId(int copy);
extern int Card_IsMonster(int id);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_PassesCardBanAndLifePointChecks(int player, int cardId);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_0223b8f8(int player, int id);
extern int func_ov020_021bbdb8(int player, int copy);
extern int func_ov020_0223b858(int player, int id);
extern int func_ov020_0223b6fc(int player);
extern int func_ov020_0223b590(int player);
extern int func_ov020_0223b01c(int player, int card);
extern int func_ov020_0223aef0(int player, int card);
extern int Ov020_HasTributesForCard5097(int player);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int func_ov020_0223b434(int player);
extern int func_ov020_0223b2c0(int player, int cardId);
extern int Ov020_HasFaceUpToonWorld(int arg);
extern int func_ov020_021c3fbc(int player, int copy);
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
extern int func_ov020_0223ae64(int player, int a);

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
            data_ov020_0227fc6c.actionBlockReason = 0x10;
        }
        return 0;
    }
    if (Ov020_CanSpecialSummon(player) == 0) {
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0227fc6c.actionBlockReason = 0x11;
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
        if (data_ov020_0227fc6c.phase != 2 && data_ov020_0227fc6c.phase != 4) {
            return 0;
        }
        if (data_ov020_0227fc6c.turnPlayer != player) {
            return 0;
        }
        break;
    default:
        if (Ov020_PassesCardBanAndLifePointChecks(player, id) == 0) {
            if (player == gOv020_DuelInfo.localPlayer) {
                data_ov020_0227fc6c.actionBlockReason = 0x17;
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
            if (Ov020_CountMonsters(player) + 1 < Ov020_CountMonsters(1 - player)) {
                flags |= 4;
            }
        }
        break;
    case 0xfde:
    case 0xfdf:
    case 0xfe9:
        if (func_ov020_0223b8f8(player, id) != 0) {
            flags |= 4;
        }
        break;
    case 0x112e:
    case 0x128c:
        if (func_ov020_021bbdb8(player, copy) >= 0) {
            if (func_ov020_0223b858(player, id) != 0) {
                flags |= 4;
            }
        }
        break;
    case 0x111c:
        if (func_ov020_0223b6fc(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x138a:
        if (func_ov020_0223b590(player) != 0) {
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
        if (func_ov020_0223b01c(player, (u16)id) != 0) {
            flags |= 4;
        }
        break;
    case 0x16c9:
    case 0x16cb:
    case 0x16e4:
        if (func_ov020_0223aef0(player, (u16)id) != 0) {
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
        if (func_ov020_0223b434(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
        if (func_ov020_0223b2c0(player, id) != 0) {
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
        switch (func_ov020_021c3fbc(player, copy)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            if (Ov020_CountFreeMonsterZones(player) == 0) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227fc6c.actionBlockReason = 0xb;
                }
            } else {
                flags |= 4;
            }
            break;
        case 5:
        case 6:
            if (Ov020_CountTributableMonstersExcept(player, -1) < 1) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227fc6c.actionBlockReason = 0;
                }
            } else if (func_ov020_0223ae64(player, 1) == 0) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227fc6c.actionBlockReason = 0xb;
                }
            } else {
                flags |= 4;
            }
            break;
        default:
            if (Ov020_CountTributableMonstersExcept(player, -1) < 2) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227fc6c.actionBlockReason = 0;
                }
            } else if (func_ov020_0223ae64(player, 1) == 0) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227fc6c.actionBlockReason = 0xb;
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
