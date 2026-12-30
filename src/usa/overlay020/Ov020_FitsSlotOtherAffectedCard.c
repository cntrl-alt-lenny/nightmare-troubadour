#include "../game/ov020_field.h"
#include "../game/ov020_target_slot.h"

int Ov020_FitsSlotOtherAffectedCard(Ov020Effect *effect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (COPY(Ov020_GetSlot(player, slot)->card) == effect->copy) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
