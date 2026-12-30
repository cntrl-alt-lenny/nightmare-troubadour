#include "../game/ov020_player_fields.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_summon_rules.h"

/* The filter of these lists is a place in the hand: one of the hand cards must be listed. */
int Ov020_CanActivateSummonByHandEntry(Ov020Effect *effect, Ov020Effect *unusedContext) {
    u32 handIndex;

    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    handIndex = 0;
    if (handIndex < gOv020_HandCounts[effect->player & 1].value) {
        do {
            if (Ov020_CountListableCards(effect->player, effect->id, handIndex) != 0) {
                return 1;
            }
            handIndex++;
        } while (handIndex < gOv020_Duel.players[effect->player & 1].handCount);
    }
    return 0;
}
