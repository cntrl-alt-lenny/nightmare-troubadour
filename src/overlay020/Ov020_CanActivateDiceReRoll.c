#include "game/ov020_effect.h"
#include "game/ov020_areas.h"
#include "game/ov020_slot_effects.h"

/* Ov020_CanActivateDiceReRoll: helper(bit0, 11, f0, 2) == 0.
 *
 *     push {r3, lr}; ldrh r3; ldrh r2 (f0); mov r1, #11
 *     lsl/lsr → bit0; mov r3, #2; bl helper(bit0, 11, f0, 2)
 *     cmp #0; moveq #1; movne #0; pop
 *
 * Brief 228 leftover — V8-extended (4-arg with 2 literals).
 */

int Ov020_CanActivateDiceReRoll(Ov020Effect *self) {
    return Ov020_SlotHasEffectKind(self->player, PLAYER_EFFECTS, self->id, 2) == 0;
}
