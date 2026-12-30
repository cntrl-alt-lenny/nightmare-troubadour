#include "game/ov020_list_actions.h"
#include "game/ov020_field.h"
#include "game/ov020_effect.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_field_counts.h"
#include "game/ov020_summon_rules.h"

enum { TYPE_SPELLCASTER = 18 };

/* Needs a face-up Spellcaster and a hand card that can be listed. The list filter is the index of the
 * hand card to test. */
int Ov020_CanActivateMagicalDimension(Ov020Effect *effect) {
    u32 handIndex;

    if (!Ov020_CountFaceUpMonstersOfType(effect->player, TYPE_SPELLCASTER)) {
        return 0;
    }
    if (!Ov020_CanSpecialSummon(effect->player)) {
        return 0;
    }
    for (handIndex = 0; handIndex < DUEL.players[effect->player & 1].handCount; handIndex++) {
        if (Ov020_CountListableCards(effect->player, effect->id, handIndex)) {
            return 1;
        }
    }
    return 0;
}
