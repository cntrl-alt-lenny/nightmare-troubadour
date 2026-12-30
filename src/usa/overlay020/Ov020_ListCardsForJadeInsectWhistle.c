#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

extern unsigned int Card_GetType(int id);
void Ov020_ListCardsForJadeInsectWhistle(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = gOv020_Duel_DeckCount[side].value;
    if (count > idx) {
        Ov020CardWord *row = gOv020_Duel.players[side].deck;
        Ov020Player *base = &gOv020_Duel.players[side];
        do {
            if (Card_GetType(row->id) == 10) {
                Ov020_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
