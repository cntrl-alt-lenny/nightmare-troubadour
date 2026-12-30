#include "../game/ov020_duel.h"
#include "../game/ov020_piles.h"

/* Ov020_TakeDeckCardAt  takes a card out of the Deck */

/* Moves the top card of the Deck to the hand. */
void Ov020_MoveDeckTopToHand(int player) {
    int word;
    if (Ov020_TakeDeckCardAt(player, 0, &word) == 0) {
        return;
    }
    Ov020_AddToHand(player, (Ov020CardWord *)&word);
}
