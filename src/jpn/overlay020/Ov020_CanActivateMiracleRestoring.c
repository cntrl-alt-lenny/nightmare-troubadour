#include "../game/ov020_effect.h"
#include "../game/ov020_activation_summon.h"
#include "../game/ov020_costs.h"
#include "../game/ov020_counters.h"

int Ov020_CanActivateMiracleRestoring(Ov020Effect *effect, Ov020Effect *previous) {
    int counters = Ov020_CountSpellCountersOf(effect->player);

    if (counters < Ov020_GetSpellCounterCost(effect)) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonFromList(effect, previous);
}
