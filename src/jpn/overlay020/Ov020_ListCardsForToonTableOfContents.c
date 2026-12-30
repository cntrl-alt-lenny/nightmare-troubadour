#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"

extern int Card_HasToonName(int id);

void Ov020_ListCardsForToonTableOfContents(int player, int unusedEffectId, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            if (Card_HasToonName(DUEL.players[player & 1].deck[i].id) != 0) {
                Ov020_AddToCardList(player, DECK, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
