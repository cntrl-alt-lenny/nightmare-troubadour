#include "../game/ov020_chain.h"
#include "../game/ov020_target_monster.h"

int Ov020_CanActivateOrderToCharge(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountSlotsWhere(effect,
                   Ov020_FitsSlotDestroyOpposingMonsters) > 0;
}
