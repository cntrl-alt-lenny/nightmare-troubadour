#include "../game/ov020_effect.h"
#include "../game/ov020_summon_rules.h"

int Ov020_CanActivateTributeSelf(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CanTribute(effect->player ^ effect->swapPlayer, effect->player, effect->slot) != 0;
}
