#include "../game/ov020_effect.h"
#include "game/ov020_effect_cards.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_summon_rules.h"

int Ov020_CanActivateValkyrionTheMagnaWarrior(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int actingPlayer = effect->player ^ effect->swapPlayer;

    if (Ov020_CanTribute(actingPlayer, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZonesFor(effect, actingPlayer) <
            (actingPlayer != effect->player) + 2) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(actingPlayer) == 0) {
        return 0;
    }
    if (Ov020_CountInGraveByExactId(actingPlayer, ALPHA_THE_MAGNET_WARRIOR) == 0) {
        return 0;
    }
    if (Ov020_CountInGraveByExactId(actingPlayer, BETA_THE_MAGNET_WARRIOR) == 0) {
        return 0;
    }
    if (Ov020_CountInGraveByExactId(actingPlayer, GAMMA_THE_MAGNET_WARRIOR) == 0) {
        return 0;
    }
    return 2;
}
