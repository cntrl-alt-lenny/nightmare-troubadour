#include "../game/ov020_player_fields.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_summon_rules.h"

enum { TYPE_SPELLCASTER = 18 };

/* Needs a face-up Spellcaster and a hand card that can be listed. The list filter is the index of the
 * hand card to test. */
int Ov020_CanActivateDimensionMagic(Ov020Effect *effect, Ov020Effect *unusedContext) {
    u32 handIndex;

    if (!Ov020_CountFaceUpMonstersOfType(effect->player, TYPE_SPELLCASTER)) {
        return 0;
    }
    if (!Ov020_CanSpecialSummon(effect->player)) {
        return 0;
    }
    handIndex = 0;
    if (handIndex < gOv020_HandCounts[effect->player & 1].value) {
        do {
            if (Ov020_CountListableCards(effect->player, effect->id, handIndex)) {
                return 1;
            }
            handIndex++;
        } while (handIndex < gOv020_Duel.players[effect->player & 1].handCount);
    }
    return 0;
}
