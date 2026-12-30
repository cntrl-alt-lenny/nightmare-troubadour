#include "../game/ov020_player.h"

extern void func_ov020_021d1d50(int player, int slot, int amount);

void func_ov020_02227284(int side, int count) {
    int player;
    int slot;
    int amount = count << (side * 8);

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id == 0x14bf) {
                if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                        (Ov020_GetSlot(player, slot)->faceUp &
                         ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                    func_ov020_021d1d50(player, slot, amount);
                }
            }
        }
    }
}
