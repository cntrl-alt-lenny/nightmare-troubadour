#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_queue_moves.h"

/* Queues the destruction of a card in the hand of player. */
void Ov020_DestroyHandCard(int player, int index, const Ov020CardWord *card, int opposing) {
    Ov020_QueueDestroyCardOutsideField(player, HAND, index, card, opposing);
}
