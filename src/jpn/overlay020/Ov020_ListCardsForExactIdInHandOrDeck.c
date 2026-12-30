#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForExactIdInHandOrDeck(int player, int unused, int card) {
    u32 i = 0;

    if (gOv020_HandCounts[player & 1].value > i) {
        do {
            if (card == gOv020_Duel.players[player & 1].hand[i].id) {
                Ov020_AddToCardList(player, 11, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    i = 0;
    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            if (card == gOv020_Duel.players[player & 1].deck[i].id) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
