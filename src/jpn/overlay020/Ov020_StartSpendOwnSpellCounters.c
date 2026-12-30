#include "../game/ov020_costs.h"
#include "../game/ov020_queue.h"

int Ov020_StartSpendOwnSpellCounters(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int n = Ov020_GetSpellCounterCost(effect);

    Ov020_QueueChangeCappedCounters(effect->player, effect->slot, -n);
    return 1;
}
