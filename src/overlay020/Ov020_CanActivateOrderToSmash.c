#include "game/ov020_chain.h"
#include "game/ov020_target_slot.h"

int Ov020_CanActivateOrderToSmash(Ov020Effect *effect) {
    return Ov020_CountSlotsWhere(effect,
                   (Ov020SlotTest)func_ov020_021e5638) > 0;
}
