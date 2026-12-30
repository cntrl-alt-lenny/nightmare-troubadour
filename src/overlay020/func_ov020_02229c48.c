#include "game/ov020_player.h"

extern void func_ov020_021d3e0c(int player, int slot, int amount);

void func_ov020_02229c48(int player) {
    int slot;

    for (slot = 5; slot < 10; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id == 0x1405) {
            if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                    (Ov020_GetSlot(player, slot)->faceUp &
                     ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                func_ov020_021d3e0c(player, slot, 1);
            }
        }
    }
}
