#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

extern u32 Card_GetIcon(int id);

void Ov020_ListCardsForArsenalRobber(int player, int unused1, int unused2)
{
    u32 i = 0;
    Ov020CardWord *card;

    if (i >= gOv020_Duel_DeckCount[player & 1].value) {
        return;
    }
    card = gOv020_Duel.players[player & 1].deck;
    do {
        if (Card_GetIcon(card->id) == 3) {
            Ov020_AddToCardList(player, DECK, i);
        }
        i++;
        card++;
    } while (i < gOv020_Duel.players[player & 1].deckCount);
}
