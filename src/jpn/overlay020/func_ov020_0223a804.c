#include "../game/ov020_duel_info.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int Card_IsMonster(int id);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int Ov020_PassesCardBanAndLifePointChecks(int player, int cardId);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c7d7c(int player);
extern int func_ov020_021c7e54(int player);
extern int func_ov020_021c126c(int player, int cardId, int exceptPosition);
extern int func_ov020_0223abdc(int player, int a);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3e78(int player, int copy);

int func_ov020_0223a804(int player, int copy) {
    int cardId = Ov020_GetCopyCardId(copy);
    int result = 0;
    int attack = 0x10;
    int set = 0x40;

    if (cardId == 0) {
        return result;
    }
    if (Card_IsMonster(cardId) == 0) {
        return result;
    }
    if (Ov020_IsCardProhibited(cardId, -1) != 0) {
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0227f9cc.actionBlockReason = 0x10;
        }
        return 0;
    }
    if (Ov020_PassesCardBanAndLifePointChecks(player, cardId) == 0) {
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0227f9cc.actionBlockReason = 0x17;
        }
        return 0;
    }
    if (Card_IsSpecialSummonOnly(cardId) != 0) {
        return result;
    }
    if (Ov020_CountActiveCards(0x135d) != 0) {
        attack = 0x50;
    }
    if (func_ov020_021c7d7c(player) == 0) {
        attack = 0;
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0227f9cc.actionBlockReason = 0x11;
        }
    }
    if (func_ov020_021c7e54(player) == 0) {
        set = 0;
    }

    switch (cardId) {
    case 0x1386:
    case 0x1387:
    case 0x1388:
        if (func_ov020_021c126c(player, cardId, -1) < 3) {
            if (player == gOv020_DuelInfo.localPlayer) {
                data_ov020_0227f9cc.actionBlockReason = 0;
            }
            return 0;
        }
        if (func_ov020_0223abdc(player, 0) == 0) {
            if (player == gOv020_DuelInfo.localPlayer) {
                data_ov020_0227f9cc.actionBlockReason = 0xb;
            }
            return 0;
        }
        result |= attack | set;
        return result;
    case 0x147b:
        if (gOv020_HandCounts[player & 1].value == 1) {
            if (Ov020_CountFreeMonsterZones(player) != 0) {
                result |= attack;
            }
        }
        break;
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
            result |= attack | set;
        }
        break;
    case 5:
    case 6:
        if (func_ov020_0223abdc(player, 0) == 0) {
            if (player == gOv020_DuelInfo.localPlayer) {
                data_ov020_0227f9cc.actionBlockReason = 0xb;
            }
        } else {
            if (func_ov020_021c126c(player, cardId, -1) >= 1) {
                result |= attack;
            }
            if (func_ov020_021c126c(player, 0, -1) >= 1) {
                result |= set;
            }
            if (result == 0) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227f9cc.actionBlockReason = 0;
                }
            }
        }
        break;
    default:
        if (func_ov020_0223abdc(player, 0) == 0) {
            if (player == gOv020_DuelInfo.localPlayer) {
                data_ov020_0227f9cc.actionBlockReason = 0xb;
            }
        } else {
            if (func_ov020_021c126c(player, cardId, -1) >= 2) {
                result |= attack;
            }
            if (func_ov020_021c126c(player, 0, -1) >= 2) {
                result |= set;
            }
            if (result == 0) {
                if (player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0227f9cc.actionBlockReason = 0;
                }
            }
        }
        break;
    }
    return result;
}
