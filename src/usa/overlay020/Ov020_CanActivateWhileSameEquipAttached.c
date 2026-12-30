#include "../game/ov020_field.h"
#include "../game/ov020_slot_effects.h"

int Ov020_CanActivateWhileSameEquipAttached(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->copy != COPY(Ov020_GetSlot(effect->player, effect->slot)->card)) {
        return 0;
    }
    return Ov020_GetEquippedSlot(effect->player, effect->slot) != 0xffff;
}
