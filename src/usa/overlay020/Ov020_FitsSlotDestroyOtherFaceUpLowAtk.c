#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021be1c0(int player, int slot);

int Ov020_FitsSlotDestroyOtherFaceUpLowAtk(Ov020Effect *effect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_GetSlotAttack(player, slot) > 1000) {
        return 0;
    }
    if (effect->copy == Ov020_GetSlot(player, slot)->card.player + Ov020_GetSlot(player, slot)->card.index * 2) {
        return 0;
    }
    if (Ov020_CanEffectDestroySlot(effect, player, slot, 1) == 0) {
        return 0;
    }
    return func_ov020_021be1c0(player, slot) != 0;
}
