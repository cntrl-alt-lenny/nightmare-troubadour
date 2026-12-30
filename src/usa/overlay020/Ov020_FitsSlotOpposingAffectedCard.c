#include "../game/ov020_player.h"
#include "../game/ov020_target_slot.h"

int Ov020_FitsSlotOpposingAffectedCard(Ov020Effect *effect, int player, int slot) {
    Ov020Slot *sr;

    if (player == effect->player) {
        return 0;
    }
    sr = Ov020_GetSlot(player, slot);
    if (sr->card.id == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
