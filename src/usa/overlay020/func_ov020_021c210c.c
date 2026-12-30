#include "../game/ov020_player.h"

int func_ov020_021c210c(int player, int cardId, int minimum) {
    int slot;
    int count = 0;

    for (slot = 5; slot <= 10; slot++) {
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (id > 0 && id == cardId) {
            if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                (Ov020_GetSlot(player, slot)->faceUp &
                 ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                if (Ov020_GetSlot(player, slot)->counter >= minimum) {
                    count++;
                }
            }
        }
    }
    return count;
}
