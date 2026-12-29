#include "game/ov020_effect_steps.h"
#include "game/ov020_costs.h"
#include "game/ov020_queue.h"
#include "game/ov020_start_effect.h"

int Ov020_StartPayLifePoints(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int cost = func_ov020_021edb44(effect);

    Ov020_QueueLoseLifePointsAsCost(effect->player ^ effect->swapPlayer, cost);
    return 1;
}
