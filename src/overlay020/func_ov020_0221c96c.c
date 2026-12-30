#include "game/ov020_effect.h"
#include "game/ov020_player.h"

extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_HasChosenSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_0221c96c(Ov020Effect *effect, int player, int slot) {
    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return Ov020_HasChosenSlot(effect, player, slot) == 0;
}
