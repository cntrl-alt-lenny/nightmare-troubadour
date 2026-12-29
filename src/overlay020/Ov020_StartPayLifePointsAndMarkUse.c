#include "game/ov020_effect_steps.h"
#include "game/ov020_start_effect.h"

int Ov020_StartPayLifePointsAndMarkUse(Ov020Effect *effect, Ov020Effect *previous) {
    Ov020_StartPayLifePoints(effect, previous);
    Ov020_StartMarkOncePerTurn(effect, previous);
    return 1;
}
