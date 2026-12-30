#include "game/ov020_effect_steps.h"
#include "game/ov020_activation.h"
#include "game/ov020_activation_summon.h"

int Ov020_CanActivateSummonFromListWithDiscard(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateSpecialSummonFromList(effect, context) == 0) {
        return 0;
    }
    return Ov020_CanActivateWithDiscardCost(effect, context) != 0;
}
