#include "../game/ov020_player.h"

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);

int func_ov020_02233a40(int player) {
    int slot;

    for (slot = 0; slot <= 4; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id != 0) {
            if (Ov020_GetSlotEffectValue(player, slot, 0x151e) == 0) {
                return slot;
            }
        }
    }
    return -1;
}
