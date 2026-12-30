#include "game/ov020_effect.h"
#include "game/ov020_field_counts.h"

/* Ov020_CanActivateSpatialCollapse: helper(!bit0)>5 early + helper(bit0)<=5 tail.
 *
 *     bl helper(1-bit0); cmp r0, #5; movgt #0; popgt
 *     bl helper(bit0); cmp r0, #5; movle #1; movgt #0; pop
 *
 * if (helper(1-bit0) > 5) return 0; return helper(bit0) <= 5;
 */

int Ov020_CanActivateSpatialCollapse(Ov020Effect *self) {
    if (Ov020_CountFieldCardsIncludingBattle(1 - self->player) > 5) return 0;
    return Ov020_CountFieldCardsIncludingBattle(self->player) <= 5;
}
