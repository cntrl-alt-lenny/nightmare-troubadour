#include "../game/ov020_effect.h"

extern int Ov020_StartOptionalActivation(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_021eb880(Ov020Effect *effect);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int Ov020_StartOptionalLifePointCost(Ov020Effect *effect, Ov020Effect *previous) {
    int result = Ov020_StartOptionalActivation(effect, previous);

    if (result == 1) {
        Ov020_QueueLoseLifePointsAsCost(effect->player, func_ov020_021eb880(effect));
    }
    return result;
}
