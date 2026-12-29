#include "game/ov020_piles.h"
#include "game/ov020_queue_moves.h"

/* Queue a draw caused by a card effect. */

int Ov020_QueueEffectDraw(int player, int count) {
    return func_ov020_021dc4f0(player, count, 0x1);
}
