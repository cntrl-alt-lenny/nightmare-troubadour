#include "game/ov020_effect.h"
#include "game/ov020_request.h"

/* Ov020_StartCursedSealOfTheForbiddenSpell: helper(bit0, 1, 0, 1); return 1.
 *
 *   ldrh r0; mov r1, #1; mov r3, r1 (=1); lsl/lsr → bit0; mov r2, #0
 *   bl helper(bit0, 1, 0, 1); mov r0, #1; pop
 */

int Ov020_StartCursedSealOfTheForbiddenSpell(Ov020Effect *self) {
    Ov020_RequestDiscardAsCost(self->player, 1, 0, 1);
    return 1;
}
