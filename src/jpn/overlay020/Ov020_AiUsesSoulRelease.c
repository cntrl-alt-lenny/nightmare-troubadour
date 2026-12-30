#include "../game/ov020_player_fields.h"
#include "game/ov020_ai_cards.h"
#include "../game/ov020_ai.h"
#include "../game/ov020_field.h"
#include "game/ov020_decision_cards.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_field_counts.h"

/* Five opposing Graveyard cards suffice. The Reversal of Graves route needs
 * over 1000 LP and at least 15 cards in our Graveyard. */
int Ov020_AiUsesSoulRelease(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player;

    if (gOv020_Duel_GraveCount[(1 - player) & 1].value >= 5) {
        return 1;
    }
    if (Ov020_CountInHand(player, REVERSAL_OF_GRAVES) != 0 ||
            Ov020_CountSlotMatches(effect->player, REVERSAL_OF_GRAVES) != 0) {
        if (DUEL.players[effect->player & 1].lifePoints > 1000) {
            if (gOv020_Duel_GraveCount[effect->player & 1].value >= 15) {
                return 1;
            }
        }
    }
    return 0;
}
