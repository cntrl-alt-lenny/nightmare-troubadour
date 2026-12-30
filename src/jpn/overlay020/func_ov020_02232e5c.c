#include "../game/ov020_player.h"

extern void func_ov020_021db984(int player, u16 a, int b);
extern int Ov020_SendSlotToGraveBySourceCardId(int player, int slot, int opposingEffect, unsigned short sourceCardId);

int func_ov020_02232e5c(int turnPlayer) {
    int side;

    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        int slot;

        for (slot = 0; slot <= 4; slot++) {
            int id = Ov020_GetSlot(player, slot)->card.id;

            if ((Ov020_GetSlot(player, slot)->flags >> 3) & 1) {
                if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                    (Ov020_GetSlot(player, slot)->faceUp &
                     ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                    if (id != 0x1386 && id != 0x1387 && id != 0x1388) {
                        continue;
                    }
                    func_ov020_021db984(player, id, slot);
                    Ov020_SendSlotToGraveBySourceCardId(player, slot, 0, 0);
                    return 0;
                }
            }
        }
    }
    return 1;
}
