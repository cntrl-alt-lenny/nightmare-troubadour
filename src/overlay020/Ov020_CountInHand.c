#include "game/ov020_duel.h"
#include "game/ov020_card_search.h"

extern int Card_HasSameName(int first, int second);

/* Cards in the player's hand with the same name as cardId. */
int Ov020_CountInHand(int player, int cardId) {
    u32 i;
    int count = 0;

    i = count;

    if (i < gOv020_Duel.players[player & 1].handCount) {
        do {
            if (Card_HasSameName(gOv020_Duel.players[player & 1].hand[i].id, cardId) != 0) {
                count++;
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    return count;
}
