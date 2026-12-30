#include "game/ov020_areas.h"
#include "game/ov020_field.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_effect_steps.h"

void Ov020_ListCardsForTopThreeDeckCards(int player, int unusedEffectId, int unusedFilter) {
    int i = 0;
    Ov020Player *row = &DUEL.players[player & 1];

    while ((u32)i < row->deckCount && i < 3) {
        Ov020_AddToCardList(player, DECK, i);
        i++;
    }
}
