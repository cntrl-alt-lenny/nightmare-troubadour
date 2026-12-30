#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

extern unsigned int Card_GetType(int id);

void Ov020_ListCardsForDarkSage(int player, int unused1, int unused2) {
    unsigned idx = 0;
    if (gOv020_Duel_DeckCount[player & 1].value > idx) {
        Ov020CardWord *row = gOv020_Duel.players[player & 1].deck;
        Ov020Player *p = &gOv020_Duel.players[player & 1];
        do {
            if (Card_GetType(row->id) == 0x16) {
                Ov020_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < p->deckCount);
    }
}
