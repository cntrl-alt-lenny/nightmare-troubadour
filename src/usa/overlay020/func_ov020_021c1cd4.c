#include "../game/ov020_player.h"

extern int func_0202bde0(int id);

int func_ov020_021c1cd4(int player) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        if (Ov020_GetSlot(player, slot)->faceUp != 0 &&
                func_0202bde0(Ov020_GetSlot(player, slot)->card.id) != 0) {
            count++;
        }
    }
    return count;
}
