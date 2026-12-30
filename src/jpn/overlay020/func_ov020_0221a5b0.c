#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be07c(int player, int slot);
extern int Ov020_HasChosenSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_0221a5b0(Ov020Effect *effect, int player, int slot) {
    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return Ov020_HasChosenSlot(effect, player, slot) == 0;
}
