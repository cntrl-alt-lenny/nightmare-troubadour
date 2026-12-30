#include "../game/ov020_player.h"

extern int Ov020_IsSlotProhibited(int player, int slot);

int func_ov020_021c1df0(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = 0; slot <= 10; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id == cardId) {
            if (Ov020_IsSlotProhibited(player, slot) == 0) {
                count++;
            }
        }
    }
    return count;
}
