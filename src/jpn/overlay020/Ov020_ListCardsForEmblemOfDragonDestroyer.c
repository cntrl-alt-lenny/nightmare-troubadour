#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_HasSameName(int first, int second);
extern int Ov020_CountActiveCards(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForEmblemOfDragonDestroyer(int player, int card, int unusedFilter) {
    u32 i;
    int wantedId; /* Not set for any other card. */

    if (card == 0x1629) {
        wantedId = 0x1377;
    }
    i = 0;
    if (i < gOv020_Duel_DeckCount[player & 1].value) {
        do {
            if (Card_HasSameName(gOv020_Duel.players[player & 1].deck[i].id, wantedId) != 0) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
    if (Ov020_CountActiveCards(0x159d) != 0) {
        return;
    }
    i = 0;
    if (i < gOv020_Duel_GraveCount[player & 1].value) {
        do {
            if (Card_HasSameName(gOv020_Duel.players[player & 1].grave[i].id, wantedId) != 0) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
