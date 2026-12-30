#include "game/ov020_effect_steps.h"
#include "game/ov020_activation_summon.h"
#include "game/ov020_field_counts.h"
#include "game/ov020_summon_rules.h"

int Ov020_CanActivateSpecialSummonFromList(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int player;
    int filter;

    player = effect->player ^ effect->swapPlayer;
    if (Ov020_CountFreeMonsterZonesFor(effect, player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    filter = func_ov020_0221e0b8(effect);
    return Ov020_CountListableCards(player, effect->id, filter) != 0;
}
