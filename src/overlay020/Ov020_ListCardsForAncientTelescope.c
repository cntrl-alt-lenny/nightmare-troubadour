#include "game/ov020_areas.h"
#include "game/ov020_field.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_effect_steps.h"

/* Up to five cards from the top of the other player's Deck. */
void Ov020_ListCardsForAncientTelescope(int player, int unusedEffectId, int unusedFilter) {
    int i = 0;
    int opponent = 1 - player;
    Ov020Player *row = &DUEL.players[opponent & 1];

    for (; (u32)i < row->deckCount && i < 5; i++) {
        Ov020_AddToCardList(opponent, DECK, i);
    }
}
