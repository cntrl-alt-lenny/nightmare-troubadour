#include "game/ov020_effect.h"
#include "game/ov020_piles.h"

/* Ov020_ResolveTheBistroButcher: helper(1-bit0, 2); return 0.
 *
 *   ldrh r0; mov r1, #2; lsl/lsr → bit0; rsb r0, r0, #1 → !bit0
 *   bl helper(!bit0, 2); mov r0, #0; pop
 */

int Ov020_ResolveTheBistroButcher(Ov020Effect *self) {
    Ov020_QueueEffectDraw(1 - self->player, 2);
    return 0;
}
