#include "../game/ov020_player.h"

extern int Card_HasSameName(int first, int second);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int Ov020_IsCardProhibited(int cardId, int copy) {
    int player;
    int slot;

    if (copy == 0) {
        return 0;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id == 0x1368) {
                if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                        (Ov020_GetSlot(player, slot)->faceUp &
                         ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                    if (Card_HasSameName(cardId, Ov020_GetSlot(player, slot)->counter) != 0) {
                        if (copy < 0) {
                            return 1;
                        }
                        if (Ov020_SlotHasEffectValue(player, slot, 0x1368, copy) == 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
