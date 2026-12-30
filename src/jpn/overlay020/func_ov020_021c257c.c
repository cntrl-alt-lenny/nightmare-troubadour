#include "../game/ov020_duel.h"

extern int Card_IsMonster(int id);

int func_ov020_021c257c(int player, int cardId, int exceptSlot) {
    int slot;
    int count = 0;

    if (Card_IsMonster(cardId) != 0) {
        for (slot = 0; slot < 5; slot++) {
            int id = Ov020_GetSlot(player, slot)->card.id;

            if (id > 0 && slot != exceptSlot && id == cardId) {
                Ov020Slot *a = Ov020_GetSlot(player, slot);
                Ov020Slot *b = Ov020_GetSlot(player, slot);

                if (~((a->flags >> 1) & 1) & (b->faceUp & ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                    if ((gOv020_Duel.leavingSlots & (1 << ((player << 4) + slot))) == 0) {
                        count++;
                    }
                }
            }
        }
    } else {
        for (slot = 5; slot <= 10; slot++) {
            int id = Ov020_GetSlot(player, slot)->card.id;

            if (id > 0 && slot != exceptSlot && id == cardId) {
                Ov020Slot *a = Ov020_GetSlot(player, slot);
                Ov020Slot *b = Ov020_GetSlot(player, slot);

                if (~((a->flags >> 1) & 1) & (b->faceUp & ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                    count++;
                }
            }
        }
    }
    return count;
}
