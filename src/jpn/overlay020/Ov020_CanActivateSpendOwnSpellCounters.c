#include "../game/ov020_effect.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_costs.h"
#include "../game/ov020_counters.h"

int Ov020_CanActivateSpendOwnSpellCounters(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int counters = Ov020_GetSlotSpellCounterCount(effect->player, effect->slot);

    return counters >= Ov020_GetSpellCounterCost(effect);
}
