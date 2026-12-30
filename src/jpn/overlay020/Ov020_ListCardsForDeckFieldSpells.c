#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_effect_steps.h"

extern unsigned int Card_GetIcon(int id);

void Ov020_ListCardsForDeckFieldSpells(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    Ov020CardWord *slot;

    if (gOv020_Duel_DeckCount[player & 1].value <= i) {
        return;
    }
    slot = DUEL.players[player & 1].deck;
    do {
        if (Card_GetIcon(slot->id) == 2) {
            Ov020_AddToCardList(player, DECK, i);
        }
        i++;
        slot++;
    } while (i < gOv020_Duel.players[player & 1].deckCount);
}
