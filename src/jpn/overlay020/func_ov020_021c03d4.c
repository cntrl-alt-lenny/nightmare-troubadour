#include "../game/ov020_player.h"

int func_ov020_021c03d4(int arg) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                    (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                     (Ov020_GetSlot(player, slot)->faceUp &
                      ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) != 0 &&
                    Ov020_GetSlot(player, slot)->card.id == 0x1358 &&
                    arg == Ov020_GetSlot(player, slot)->counter) {
                return 1;
            }
        }
    }
    return 0;
}
