#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"

extern unsigned int Card_GetIcon(int id);

void Ov020_ListCardsForDeckEquipSpells(int player, int unusedCard, int unusedArg) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].value <= i) {
        return;
    }
    do {
        if (Card_GetIcon(DUEL.players[player & 1].deck[i].id) == 3) {
            Ov020_AddToCardList(player, DECK, i);
        }
        i++;
    } while (i < gOv020_Duel.players[player & 1].deckCount);
}
