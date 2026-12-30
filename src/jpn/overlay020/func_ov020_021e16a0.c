#include "../game/ov020_battle.h"

extern int func_ov020_021be07c(int player, int slot);

int func_ov020_021e16a0(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id != 0x13c7) {
        return 0;
    }
    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    if (gOv020_Battle.other == player && gOv020_Battle.otherSlot == slot) {
        return 0;
    }
    return Ov020_GetSlot(player, slot)->faceUp != 0;
}
