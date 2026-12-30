#include "game/ov020_effect_steps.h"
#include "game/ov020_summon_rules.h"

int Ov020_CanActivateTributeSelf(Ov020Effect *effect) {
    return Ov020_CanTribute(effect->player ^ effect->swapPlayer, effect->player, effect->slot) != 0;
}
