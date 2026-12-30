#include "game/ov020_areas.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_field.h"
#include "game/ov020_effect_steps.h"

extern unsigned int Card_GetIcon(int id);

void Ov020_ListCardsForDeckEquipSpells(int player, int unusedCard, int unusedArg) {
    u32 i = 0;

    if (DUEL.players[player & 1].deckCount <= i) {
        return;
    }
    do {
        if (Card_GetIcon(DUEL.players[player & 1].deck[i].id) == 3) {
            Ov020_AddToCardList(player, DECK, i);
        }
        i++;
    } while (i < DUEL.players[player & 1].deckCount);
}
