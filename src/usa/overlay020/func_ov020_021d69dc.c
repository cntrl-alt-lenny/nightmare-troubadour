#include "../game/ov020_duel.h"

extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern u32 Card_GetType(int id);
extern int Ov020_IsUnaffectedBySpell(int player, int slot, int check);
extern int Card_IsToon(int id);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021bdfb8(int player, int slot, int cardId, int sourceSlot, int check);
extern int func_ov020_021c250c(int player, int cardId);
extern int Card_IsSpirit(int id);
extern int func_ov020_021b9dec(Ov020Node *node, int a);

void func_ov020_021d69dc(int player, int slot, int mode, int sourceCardId, int check) {
    int cardId;
    int side;
    int i;
    int target;
    int targetPlayer;
    int targetSlot;
    int index;
    int source;
    Ov020Node *node;

    cardId = Ov020_GetRawCardIdAt(player, slot, 0);
    if (Card_GetType(sourceCardId) == 0x16 && Ov020_IsUnaffectedBySpell(player, slot, check) != 0) {
        return;
    }
    if (cardId == 0) {
        return;
    }
    if (gOv020_Duel.leavingSlots & (1 << (slot + player * 16))) {
        return;
    }
    gOv020_Duel.leavingSlots |= 1 << (slot + player * 16);

    switch (cardId) {
    case 0x12be:
        if (mode != 0) {
            for (side = 0; side < 2; side++) {
                for (i = 0; i < 5; i++) {
                    if ((Ov020_GetSlot(side, i)->faceUp &
                         ~((Ov020_GetSlot(side, i)->flags >> 5) & 1) &
                         ~((Ov020_GetSlot(side, i)->flags >> 1) & 1)) != 0 &&
                        Card_IsToon(Ov020_GetSlot(side, i)->card.id) != 0) {
                        func_ov020_021d69dc(side, i, 1, 0, side != player);
                    }
                }
            }
        }
        break;
    case 0x137d:
    case 0x16a2:
    case 0x1768:
    case 0x17b7:
        if ((Ov020_GetSlot(player, slot)->faceUp &
             ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1) &
             ~((Ov020_GetSlot(player, slot)->flags >> 1) & 1)) != 0) {
            target = Ov020_GetEquippedSlot(player, slot);
            if (target != 0xffff) {
                targetPlayer = (u8)target;
                targetSlot = (u8)(target >> 8);
                if (Ov020_GetSlot(targetPlayer, targetSlot)->card.id != 0 &&
                    func_ov020_021bdfb8(targetPlayer, targetSlot, cardId, slot, 1) != 0) {
                    func_ov020_021d69dc(targetPlayer, targetSlot, 1, cardId, targetPlayer != player);
                }
            }
        }
        break;
    case 0x1366:
    case 0x1880:
    case 0x1881:
        if (mode == 0) {
            break;
        }
        /* fall through */
    case 0x12d3:
    case 0x15e6:
    case 0x1625:
        if ((Ov020_GetSlot(player, slot)->faceUp &
             ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1) &
             ~((Ov020_GetSlot(player, slot)->flags >> 1) & 1)) != 0) {
            target = Ov020_GetEquippedSlot(player, slot);
            if (target != 0xffff) {
                targetPlayer = (u8)target;
                targetSlot = (u8)(target >> 8);
                if (Ov020_GetSlot(targetPlayer, targetSlot)->card.id != 0 &&
                    Ov020_GetSlot(targetPlayer, targetSlot)->faceUp != 0) {
                    switch (cardId) {
                    case 0x1625:
                    case 0x1880:
                    case 0x1881:
                        func_ov020_021d69dc(targetPlayer, targetSlot, 0, cardId, targetPlayer != player);
                        break;
                    default:
                        if (func_ov020_021bdfb8(targetPlayer, targetSlot, cardId, slot, 1) != 0) {
                            func_ov020_021d69dc(targetPlayer, targetSlot, mode, cardId, targetPlayer != player);
                        }
                        break;
                    }
                }
            }
        }
        break;
    case 0x1468:
    case 0x1497:
    case 0x1498:
    case 0x1499:
    case 0x149a:
        if (slot >= 5 && Ov020_GetSlot(player, slot)->faceUp != 0 &&
            func_ov020_021c250c(player, 0x1468) != 0) {
            for (i = 5; i < 10; i++) {
                if (i != slot && Ov020_GetSlot(player, i)->card.id != 0 &&
                    Ov020_GetSlot(player, i)->faceUp != 0) {
                    switch (Ov020_GetSlot(player, i)->card.id) {
                    case 0x1468:
                    case 0x1497:
                    case 0x1498:
                    case 0x1499:
                    case 0x149a:
                        func_ov020_021d69dc(player, i, 1, 0x1468, 0);
                        break;
                    }
                }
            }
        }
        break;
    case 0x150e:
        if (slot >= 5 &&
            (Ov020_GetSlot(player, slot)->faceUp &
             ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1) &
             ~((Ov020_GetSlot(player, slot)->flags >> 1) & 1)) != 0) {
            for (side = 0; side < 2; side++) {
                for (i = 0; i < 5; i++) {
                    if (Ov020_GetSlot(side, i)->faceUp != 0 &&
                        Card_IsSpirit(Ov020_GetSlot(side, i)->card.id) != 0) {
                        func_ov020_021d69dc(side, i, 0, 0x150e, side != player);
                    }
                }
            }
        }
        break;
    }

    index = Ov020_GetSlot(player, slot)->chain;
    while (index != 0) {
        node = &data_ov020_0227fe14[index];
        index = node->next;
        if (func_ov020_021b9dec(node, mode) != 0) {
            source = node->pair;
            targetPlayer = (u8)source;
            targetSlot = (u8)((u16)source >> 8);
            func_ov020_021d69dc(targetPlayer, targetSlot, 1, 0, targetPlayer != player);
        }
    }
}
