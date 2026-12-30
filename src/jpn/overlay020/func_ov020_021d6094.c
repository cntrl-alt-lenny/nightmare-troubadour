#include "../game/ov020_duel.h"
#include "../game/ov020_turn_view.h"

extern int Card_IsToon(int id);
extern int Card_IsSpirit(int id);
extern int func_ov020_021d5adc(int player, int slot, int kind, int flags, int id);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021bde74(int player, int slot, int cardId, int sourceSlot, int check);
extern int func_ov020_021c23c8(int player, int cardId);
extern int func_ov020_021b9ca8(Ov020Node *node, int a);

void func_ov020_021d6094(Ov020Slot *saved, int player, int slot, int flags) {
    int index;
    int id = saved->card.id;
    int flag2 = (flags & 2) ? 1 : 0;
    int flag4 = (flags & 4) ? 1 : 0;
    int base = flags & 0x10000;

    switch (id) {
    case 0x12be:
        if (flag2) {
            int side;

            for (side = 0; side < 2; side++) {
                int owner = data_ov020_0227f9cc.turnPlayer ^ side;
                int i;

                for (i = 0; i < 5; i++) {
                    if ((~((Ov020_GetSlot(owner, i)->flags >> 1) & 1) &
                         (Ov020_GetSlot(owner, i)->faceUp &
                          ~((Ov020_GetSlot(owner, i)->flags >> 5) & 1))) &&
                        Card_IsToon(Ov020_GetSlot(owner, i)->card.id)) {
                        func_ov020_021d5adc(owner, i, 0xe, base + 2 + (owner != player ? 1 : 0), id);
                    }
                }
            }
        }
        break;
    case 0x137d:
    case 0x16a2:
    case 0x1768:
    case 0x17b7:
        if (id == Ov020_GetSlot(player, slot)->card.id &&
            (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
             (Ov020_GetSlot(player, slot)->faceUp &
              ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1)))) {
            int target = Ov020_GetEquippedSlot(player, slot);

            if (target != 0xffff) {
                int targetPlayer = (u8)target;
                int targetSlot = (u8)(target >> 8);

                if (Ov020_GetSlot(targetPlayer, targetSlot)->card.id != 0 &&
                    func_ov020_021bde74(targetPlayer, targetSlot, id, slot, 1)) {
                    func_ov020_021d5adc(targetPlayer, targetSlot, 0xe,
                        base + 2 + (targetPlayer != player ? 1 : 0), id);
                }
            }
        }
        break;
    case 0x1366:
    case 0x1880:
    case 0x1881:
        if (!flag2) {
            break;
        }
        /* fall through */
    case 0x12d3:
    case 0x15e6:
    case 0x1625:
        if (id == Ov020_GetSlot(player, slot)->card.id &&
            (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
             (Ov020_GetSlot(player, slot)->faceUp &
              ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1)))) {
            int target = Ov020_GetEquippedSlot(player, slot);

            if (target != 0xffff) {
                int targetPlayer = (u8)target;
                int targetSlot = (u8)(target >> 8);

                if (Ov020_GetSlot(targetPlayer, targetSlot)->card.id != 0 &&
                    Ov020_GetSlot(targetPlayer, targetSlot)->faceUp != 0) {
                    if (!(id != 0x1625 && id != 0x1880 && id != 0x1881)) {
                        func_ov020_021d5adc(targetPlayer, targetSlot, 0xf,
                            base + (targetPlayer != player ? 1 : 0), id);
                    } else if (func_ov020_021bde74(targetPlayer, targetSlot, id, slot, 1)) {
                        func_ov020_021d5adc(targetPlayer, targetSlot, 0xe,
                            base + 2 + (targetPlayer != player ? 1 : 0), id);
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
        if (slot >= 5 && func_ov020_021c23c8(player, 0x1468)) {
            int i;

            for (i = 5; i < 10; i++) {
                if (i != slot && Ov020_GetSlot(player, i)->card.id != 0 &&
                    Ov020_GetSlot(player, i)->faceUp != 0) {
                    switch (Ov020_GetSlot(player, i)->card.id) {
                    case 0x1468:
                    case 0x1497:
                    case 0x1498:
                    case 0x1499:
                    case 0x149a:
                        func_ov020_021d5adc(player, i, 0xe, base + 2, 0x1468);
                        break;
                    }
                }
            }
        }
        break;
    case 0x150e:
        if (slot >= 5 &&
            (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
             (Ov020_GetSlot(player, slot)->faceUp &
              ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1)))) {
            int side;

            for (side = 0; side < 2; side++) {
                int owner = data_ov020_0227f9cc.turnPlayer ^ side;
                int i;

                for (i = 0; i < 5; i++) {
                    if (Ov020_GetSlot(owner, i)->faceUp != 0 &&
                        Card_IsSpirit(Ov020_GetSlot(owner, i)->card.id)) {
                        func_ov020_021d5adc(owner, i, 0xb, 0, 0x150e);
                    }
                }
            }
        }
        break;
    }

    index = saved->chain;
    if (index != 0) {
        int linkFlags = base + 2 + (flag2 << 19) + (flag4 << 20);

        do {
            Ov020Node *node = &data_ov020_0227fb74[index];

            index = node->next;
            if (func_ov020_021b9ca8(node, flag2)) {
                int source = node->pair;

                func_ov020_021d5adc((u8)source, (u8)((u16)source >> 8), 0xe, linkFlags, 0);
            }
        } while (index != 0);
    }
}
