#include "game/ov020_areas.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_chain.h"
#include "game/ov020_field.h"
#include "game/ov020_effect_steps.h"

extern u32 Card_GetType(int id);

void Ov020_ListCardsForDeckSpells(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        if (Card_GetType(DUEL.players[player & 1].deck[i].id) == CARD_TYPE_SPELL) {
            Ov020_AddToCardList(player, DECK, i);
        }
    }
}
