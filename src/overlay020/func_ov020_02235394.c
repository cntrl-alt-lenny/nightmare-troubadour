#include "game/ov020_player.h"

extern int Ov020_CountActiveCards(int id);
extern int Card_IsSpirit(int id);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02235394(int turnPlayer) {
    int side;

    if (Ov020_CountActiveCards(0x150e) != 0) {
        return 1;
    }
    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        int slot;

        for (slot = 0; slot <= 4; slot++) {
            int id = Ov020_GetSlot(player, slot)->card.id;

            if (Card_IsSpirit(id) != 0) {
                if (((Ov020_GetSlot(player, slot)->flags >> 16) & 1) ||
                    ((Ov020_GetSlot(player, slot)->flags >> 18) & 1)) {
                    if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                        (Ov020_GetSlot(player, slot)->faceUp &
                         ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                        func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0xa200000 | ((slot << 16) & 0x1f0000) | (id & 0xffff),
                                (u16)(Ov020_GetSlot(player, slot)->card.index * 2 + Ov020_GetSlot(player, slot)->card.player), 0);
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
