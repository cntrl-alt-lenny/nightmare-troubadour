#include "../game/ov020_effect.h"
#include "../game/ov020_activation_summon.h"

int Ov020_StartRequireSummonFromList(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CanActivateSpecialSummonFromList(effect, previous) != 0) return 1;
    return -1;
}
