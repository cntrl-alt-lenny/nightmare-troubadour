#include "game/ov020_duel.h"
#include "game/card_text.h"
#include "game/ov020_card_search.h"

int Ov020_CountMonstersInDeck(int player) {
    u32 i = 0;
    int count = 0;

    if (i < gOv020_Duel.players[player & 1].deckCount) {
        do {
            if (Card_IsMonster(gOv020_Duel.players[player & 1].deck[i].id) != 0) {
                count++;
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
    return count;
}
