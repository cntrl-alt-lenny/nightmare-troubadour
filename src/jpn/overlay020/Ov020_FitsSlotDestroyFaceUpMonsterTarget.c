#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be07c(int player, int slot);

int Ov020_FitsSlotDestroyFaceUpMonsterTarget(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    return Ov020_CanEffectDestroySlot(effect, player, slot, 1) != 0;
}
