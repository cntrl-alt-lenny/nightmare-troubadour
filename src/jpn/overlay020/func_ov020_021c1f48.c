#include "../game/ov020_player.h"

extern int func_ov020_021c4a50(int player, int slot);

int func_ov020_021c1f48(int player, int type, int exceptSlot) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        if (slot != exceptSlot
                && Ov020_GetSlot(player, slot)->card.id != 0
                && Ov020_GetSlot(player, slot)->faceUp != 0
                && type == func_ov020_021c4a50(player, slot)) {
            count++;
        }
    }
    return count;
}
