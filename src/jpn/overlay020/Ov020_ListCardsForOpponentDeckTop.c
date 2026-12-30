#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect_steps.h"

/* Lists the top card of the opponent's deck, if there is one. */
void Ov020_ListCardsForOpponentDeckTop(int player, int unusedEffectId, int unusedFilter) {
    int opponent = 1 - player;

    if (gOv020_Duel_DeckCount[opponent & 1].value == 0) {
        return;
    }
    Ov020_AddToCardList(opponent, DECK, 0);
}
