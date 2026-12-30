#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player, int targetSlot);

int Ov020_FitsSlotCardAttachedToMonster(Ov020Effect *unusedEffect, int player, int slot) {
    int side;
    int monsterSlot;

    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    for (side = 0; side < 2; side++) {
        for (monsterSlot = 0; monsterSlot <= 4; monsterSlot++) {
            if (Ov020_GetSlot(side, monsterSlot)->card.id != 0) {
                if (Ov020_HasAttachmentFromSlot(player, slot, side, monsterSlot) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
