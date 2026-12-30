#include "game/ov020_duel.h"
#include "game/ov020_piles.h"

/* Ov020_TakeDeckCardAt  takes a card out of the Deck */

/* Moves the top card of the Deck to the hand. Returns 0 if the Deck is empty. */
int Ov020_MoveDeckTopToHand(int player) {
    int word;
    int taken = Ov020_TakeDeckCardAt(player, 0, &word);
    if (taken == 0) {
        return taken;
    }
    return Ov020_AddToHand(player, (Ov020CardWord *)&word);
}
