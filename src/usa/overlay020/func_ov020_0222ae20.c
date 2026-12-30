#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int Ov020_PassesCardBanAndLifePointChecks(int player, int cardId);
extern u32 Card_GetType(int id);
extern int Ov020_HasSpellZoneForCard(int player, int cardId);
extern int Ov020_CanPlayHandCardById(int player, int handIndex, int id);
extern int func_ov020_021c8040(int player);
extern int Ov020_IsSpellTrapSetBlocked(int cardId);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_GetSpecialSummonMask(int player, int copy);
extern int func_ov020_0223aa8c(int player, int copy);
extern int func_0202a2bc(int id);
extern u32 Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int func_ov020_0222ae20(int id, int player, int handIndex) {
    Ov020CardWord *entry = &gOv020_Duel.players[player & 1].hand[handIndex];
    int actions;
    int copy = entry->player + (entry->index << 1);

    actions = 0;
    if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        return 0;
    }
    if (Ov020_IsCardProhibited(id, -1)) {
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0227fc6c.actionBlockReason = 0x10;
        }
        return 0;
    }
    if (!Ov020_PassesCardBanAndLifePointChecks(player, id)) {
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0227fc6c.actionBlockReason = 0x17;
        }
        return 0;
    }
    switch (data_ov020_0227fc6c.phase) {
    case 2:
    case 4:
        switch (Card_GetType(id)) {
        case 0x16:
        case 0x17:
            if (Ov020_HasSpellZoneForCard(player, id)) {
                if (Ov020_CanPlayHandCardById(player, handIndex, id)) {
                    actions |= 8;
                }
                if (func_ov020_021c8040(player)) {
                    if (!Ov020_IsSpellTrapSetBlocked(id)) {
                        actions |= 0x80;
                    }
                }
            } else {
                data_ov020_0227fc6c.actionBlockReason = 0xc;
            }
            break;
        default:
            if (Card_IsSpecialSummonOnly(id)) {
                data_ov020_0227fc6c.actionBlockReason = 0xd;
                actions |= Ov020_GetSpecialSummonMask(player, copy);
            } else if (!((Ov020_GetSlot(player, 0xb)->flags >> 17) & 1)) {
                actions |= func_ov020_0223aa8c(player, copy);
                actions |= Ov020_GetSpecialSummonMask(player, copy);
            } else {
                data_ov020_0227fc6c.actionBlockReason = 2;
                actions |= Ov020_GetSpecialSummonMask(player, copy);
            }
            if (func_0202a2bc(id)) {
                if (Ov020_CanPlayHandCardById(player, handIndex, id)) {
                    actions |= 8;
                }
            }
            break;
        }
        break;
    case 3:
        switch (Card_GetType(id)) {
        case 0x16:
            if (Card_GetIcon(id) != 5) {
                data_ov020_0227fc6c.actionBlockReason = 5;
            } else if (Ov020_HasSpellZoneForCard(player, id)) {
                if (Ov020_CanPlayHandCardById(player, handIndex, id)) {
                    actions |= 8;
                }
            } else {
                data_ov020_0227fc6c.actionBlockReason = 0xc;
            }
            break;
        case 0x17:
            data_ov020_0227fc6c.actionBlockReason = 0xf;
            if (Ov020_CanPlayHandCardById(player, handIndex, id)) {
                actions |= 8;
            }
            break;
        default:
            data_ov020_0227fc6c.actionBlockReason = 6;
            break;
        }
        break;
    }
    if (!Card_IsMonster(id)) {
        if (Ov020_SlotHasEffect(0, 0xb, 0x1407)) {
            actions &= ~0x88;
        }
    }
    return actions;
}
