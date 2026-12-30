#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_queue_moves.h"

/* Queues the destruction of a card in the Extra Deck of player. */
void Ov020_DestroyExtraDeckCard(int player, int index, int opposing) {
    Ov020_QueueDestroyCardOutsideField(player, EXTRA_DECK, index,
            Ov020_GetCardWord(player, EXTRA_DECK, index), opposing);
}
