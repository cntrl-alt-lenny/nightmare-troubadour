#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern u32 Card_GetType(int id);

int func_ov020_021d7018(Ov020Effect *effect, int player, int slot, int destroys) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0) {
        return 0;
    }
    if (gOv020_Duel.leavingSlots & (1 << (slot + (player << 4)))) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (destroys != 0) {
        if (Ov020_CanEffectDestroySlot(effect, player, slot, 0) == 0) {
            return 0;
        }
    }
    if (effect->trapsProtected && destroys != 0 &&
            player == 1 - (effect->player ^ effect->swapPlayer) &&
            slot >= 5 && Card_GetType(id) == 0x17) {
        if (id != 0x1258 || !((Ov020_GetSlot(player, slot)->flags >> 2) & 1)) {
            return 0;
        }
    }
    return 1;
}
