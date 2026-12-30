#include "game/ov020_effect_steps.h"
#include "game/ov020_activation_summon.h"
#include "game/ov020_start_effect.h"

int Ov020_StartOptionalSpecialSummon(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return -1;
    }
    return Ov020_StartOptionalActivation(effect, previous);
}
