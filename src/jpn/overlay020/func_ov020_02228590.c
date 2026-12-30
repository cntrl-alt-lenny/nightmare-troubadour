#include "../game/ov020_player.h"

extern void func_ov020_021d1b88(int player, int slot, int amount);

void func_ov020_02228590(int player, int amount) {
    int opponent = 1 - player;
    int slot;

    for (slot = 5; slot < 10; slot++) {
        if (Ov020_GetSlot(opponent, slot)->card.id == 0x1306) {
            if (~((Ov020_GetSlot(opponent, slot)->flags >> 1) & 1) &
                    (Ov020_GetSlot(opponent, slot)->faceUp &
                     ~((Ov020_GetSlot(opponent, slot)->flags >> 5) & 1))) {
                func_ov020_021d1b88(opponent, slot, amount);
            }
        }
    }
}
