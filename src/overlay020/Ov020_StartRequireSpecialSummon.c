#include "game/ov020_effect_steps.h"
#include "game/ov020_activation_summon.h"

int Ov020_StartRequireSpecialSummon(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) != 0) {
        return 1;
    }
    return -1;
}
