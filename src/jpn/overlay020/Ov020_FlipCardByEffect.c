#include "../game/ov020_chain.h"
#include "../game/ov020_queue.h"

/* Queues the flip of a slot with the effect's card as the cause; the last argument of
 * func_ov020_021d3c64 says whether the slot is on the other side than the effect's player. */
void Ov020_FlipCardByEffect(const Ov020Effect *effect, int player, int slot, int checkFlip) {
    func_ov020_021d3c64(player, slot, checkFlip, effect->id, player != effect->player);
}
