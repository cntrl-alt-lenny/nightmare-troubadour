#include "../game/ov020_slot_effects.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateWithSourceSlotEffect(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_SlotHasEffect(effect->player, effect->slot, effect->id) != 0;
}
