#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"

/* Ov020_CanActivateAxeOfDespair: helper(bit0, -1); bool tail.
 *
 * Variant V1, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

int Ov020_CanActivateAxeOfDespair(Ov020Effect *self, Ov020Effect *unusedContext) {
    return Ov020_CountTributableMonstersExcept(self->player, ~0) != 0;
}
