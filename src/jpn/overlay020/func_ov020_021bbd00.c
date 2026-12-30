#include "../game/ov020_player.h"

int func_ov020_021bbd00(int copy) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id != 0
                && copy == Ov020_GetSlot(player, slot)->card.player
                              + Ov020_GetSlot(player, slot)->card.index * 2) {
                return (u16)((u8)player | ((u8)slot << 8));
            }
        }
    }
    return -1;
}
