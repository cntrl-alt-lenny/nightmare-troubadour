#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanChangeControl(int player, int slot, int unused);

int Ov020_FitsSlotOwnersSeal(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (player == Ov020_GetSlot(player, slot)->card.player) {
        return 0;
    }
    if (Ov020_CanChangeControl(player, slot, effect->id) == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
