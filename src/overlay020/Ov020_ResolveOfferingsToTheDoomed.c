/* Ov020_ResolveOfferingsToTheDoomed: helper1(self); helper2(bit0, 0, 1); return 0.
 *
 *   push {r4, lr}; mov r4, r0
 *   bl helper1(self)                  ; r0 still = self at this point
 *   ldrh r0, [r4, #2]; mov r1, #0; mov r2, #1; lsl/lsr → bit0
 *   bl helper2(bit0, 0, 1)
 *   mov r0, #0; pop
 */

#include "game/ov020_effect.h"
#include "game/ov020_choose_targets.h"
#include "game/ov020_queue.h"

int Ov020_ResolveOfferingsToTheDoomed(Ov020Effect *effect) {
    Ov020_TryDestroyFirstTarget(effect);
    Ov020_QueueSetPlayerFlag(effect->player, 0, 1);
    return 0;
}
