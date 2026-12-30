#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_queue_moves.h"

/* Queues the destruction of a card in the Deck of player. */
void Ov020_DestroyDeckCard(int player, int index, int opposing) {
    Ov020_QueueDestroyCardOutsideField(player, DECK, index, Ov020_GetCardWord(player, DECK, index),
            opposing);
}
