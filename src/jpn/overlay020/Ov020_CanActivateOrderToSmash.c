#include "../game/ov020_chain.h"
#include "../game/ov020_target_slot.h"

int Ov020_CanActivateOrderToSmash(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountSlotsWhere(effect,
                   Ov020_FitsSlotDestroyOpposingSpellTrapTarget) > 0;
}
