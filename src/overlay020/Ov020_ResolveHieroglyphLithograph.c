#include "game/ov020_effect.h"
#include "game/ov020_slot_effects.h"

/* Ov020_ResolveHieroglyphLithograph: helper(bit0, f0, 5, 0); return 0.
 *
 *   ldrh r3 (f2); ldrh r1 (f0); mov r2, #5; lsl/lsr → bit0; mov r3, #0
 *   bl helper; mov r0, #0; pop
 */

int Ov020_ResolveHieroglyphLithograph(Ov020Effect *self) {
    Ov020_QueueAddPlayerEffect(self->player, self->id, 5, 0);
    return 0;
}
