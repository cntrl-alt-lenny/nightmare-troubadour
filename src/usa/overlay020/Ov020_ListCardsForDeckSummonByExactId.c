#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForDeckSummonByExactId(int player, int id, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            if (id == gOv020_Duel.players[player & 1].deck[i].id) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
