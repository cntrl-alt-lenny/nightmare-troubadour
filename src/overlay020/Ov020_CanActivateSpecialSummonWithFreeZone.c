#include "game/ov020_effect_steps.h"
#include "game/ov020_activation_summon.h"
#include "game/ov020_field_counts.h"
#include "game/ov020_summon_rules.h"

int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int player = effect->player ^ effect->swapPlayer;

    if (Ov020_CountFreeMonsterZonesFor(effect, player) == 0) {
        return 0;
    }
    return Ov020_CanSpecialSummon(player) != 0;
}
