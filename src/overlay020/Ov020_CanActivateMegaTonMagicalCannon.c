#include "game/ov020_effect.h"
#include "game/ov020_costs.h"
#include "game/ov020_counters.h"

int Ov020_CanActivateMegaTonMagicalCannon(Ov020Effect *effect) {
    int counters = Ov020_CountSpellCountersOf(effect->player);

    return counters >= Ov020_GetSpellCounterCost(effect);
}
