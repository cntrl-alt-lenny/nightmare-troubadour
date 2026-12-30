#include "../game/ov020_player.h"

extern int func_ov020_021c41d4(int player, int slot, int attribute);

int func_ov020_02227b78(int player) {
    int slot;

    for (slot = 0; slot <= 4; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id != 0 && Ov020_GetSlot(player, slot)->faceUp != 0) {
            if (func_ov020_021c41d4(player, slot, 1) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
