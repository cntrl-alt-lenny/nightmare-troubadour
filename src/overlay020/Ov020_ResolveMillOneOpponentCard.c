#include "game/ov020_effect.h"
#include "game/ov020_piles.h"

/* Ov020_ResolveMillOneOpponentCard: helper(1-bit0, 1, 1); return 0.
 *
 *   ldrh r0; mov r1, #1; mov r2, r1 (=1); lsl/lsr; rsb r0, r0, #1
 *   bl helper(1-bit0, 1, 1); mov r0, #0; pop
 */

int Ov020_ResolveMillOneOpponentCard(Ov020Effect *self) {
    Ov020_SendDeckTopToGrave(1 - self->player, 1, 1);
    return 0;
}
