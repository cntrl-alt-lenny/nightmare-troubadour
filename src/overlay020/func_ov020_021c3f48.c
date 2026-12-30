#include "game/ov020_player.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);

int func_ov020_021c3f48(int player, u32 arg1, int arg2) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                Ov020_IsCardActiveAt(player, slot, arg1) != 0 &&
                arg2 == Ov020_GetSlot(player, slot)->battlePosition) {
            count++;
        }
    }
    return count;
}
