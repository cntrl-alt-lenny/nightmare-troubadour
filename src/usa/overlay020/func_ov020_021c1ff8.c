#include "../game/ov020_player.h"

extern int func_ov020_021c4318(int player, int slot, int attribute);

int func_ov020_021c1ff8(int player, int attribute, int exceptSlot) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        if (slot != exceptSlot
                && Ov020_GetSlot(player, slot)->card.id != 0
                && Ov020_GetSlot(player, slot)->faceUp != 0
                && func_ov020_021c4318(player, slot, attribute) != 0) {
            count++;
        }
    }
    return count;
}
