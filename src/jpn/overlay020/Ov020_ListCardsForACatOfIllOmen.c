#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

extern unsigned int Card_GetType(int id);

void Ov020_ListCardsForACatOfIllOmen(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    if (gOv020_Duel_DeckCount[player & 1].value <= i) return;
    do {
        if (Card_GetType(gOv020_Duel.players[player & 1].deck[i].id) == 0x17)
            Ov020_AddToCardList(player, DECK, i);
        i++;
    } while (i < gOv020_Duel.players[player & 1].deckCount);
}
