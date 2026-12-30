#include "game/ov020_field.h"
#include "game/ov020_card_search.h"

/* Returns where in the player's hand a copy is, or -1. The copy number is index * 2 + player with
 * the index and player of the card word. */
int Ov020_FindInHand(int player, u32 copy) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].handCount; i++) {
        if (copy == COPY(DUEL.players[player & 1].hand[i])) {
            return i;
        }
    }
    return -1;
}
