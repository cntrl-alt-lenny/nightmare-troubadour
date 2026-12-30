#include "game/ov020_list_actions.h"
#include "game/ov020_field.h"
#include "game/ov020_effect.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_summon_rules.h"

/* The filter of these lists is a place in the hand: one of the hand cards must be listed. */
int Ov020_CanActivateSummonByHandEntry(Ov020Effect *effect) {
    u32 handIndex;

    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    for (handIndex = 0; handIndex < DUEL.players[effect->player & 1].handCount; handIndex++) {
        if (Ov020_CountListableCards(effect->player, effect->id, handIndex) != 0) {
            return 1;
        }
    }
    return 0;
}
